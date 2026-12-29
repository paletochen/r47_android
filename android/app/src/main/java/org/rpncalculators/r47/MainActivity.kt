package org.rpncalculators.r47

import android.app.Activity
import android.app.PictureInPictureParams
import android.content.Context
import android.content.Intent
import android.graphics.Color
import android.media.AudioManager
import android.net.Uri
import android.os.*
import android.util.Log
import android.util.Rational
import android.view.*
import androidx.activity.result.contract.ActivityResultContracts
import androidx.annotation.Keep
import androidx.annotation.VisibleForTesting
import androidx.appcompat.app.AppCompatActivity
import androidx.core.graphics.ColorUtils
import androidx.core.view.WindowCompat
import androidx.core.view.WindowInsetsCompat
import androidx.core.view.WindowInsetsControllerCompat
import org.rpncalculators.r47.databinding.ActivityMainBinding
import android.content.SharedPreferences
import android.content.res.Configuration

@Keep
class MainActivity : AppCompatActivity(), SharedPreferences.OnSharedPreferenceChangeListener {

    private data class LcdPalette(val text: Int, val background: Int)

    private val TAG = "R47Activity"
    private lateinit var binding: ActivityMainBinding
    private lateinit var replicaOverlay: ReplicaOverlay
    private lateinit var coreRuntime: NativeCoreRuntime
    private lateinit var storageAccessCoordinator: StorageAccessCoordinator
    private lateinit var displayActionController: DisplayActionController
    private lateinit var factoryResetController: FactoryResetController
    private val appPreferences by lazy {
        getSharedPreferences(SlotStore.APP_PREFS_NAME, MODE_PRIVATE)
    }
    private val slotStore by lazy { SlotStore(this) }
    
    private val mainHandler = Handler(Looper.getMainLooper())
    private var isHapticEnabled = true
    private var isHighFidelityHapticEnabled = true
    private var hapticIntensity = DEFAULT_HAPTIC_INTENSITY
    private var beeperVolume = 20

    companion object {
        private const val DEFAULT_HAPTIC_INTENSITY = 64
        private const val DEFAULT_CHROME_MODE = ReplicaOverlay.CHROME_MODE_BACKGROUND
        private const val DEFAULT_LCD_MODE = "vintage"
        private const val DEFAULT_SCALING_MODE = "full_width"

        init {
            System.loadLibrary("c47-android")
        }
    }

    private var isMovingToPiP = false

    private var slotsList = mutableListOf<CalculatorSlot>()
    private var currentSlotId = 0
    private var pendingSlotId: Int? = null 

    private var chromeMode = DEFAULT_CHROME_MODE
    private var lcdMode = DEFAULT_LCD_MODE
    private var scalingMode = DEFAULT_SCALING_MODE

    private val VINTAGE_TEXT = 0xFF303030.toInt()
    private val VINTAGE_BG = 0xFFDFF5CC.toInt()
    private val BW_TEXT = Color.BLACK
    private val BW_BG = Color.parseColor("#E0E0E0")
    private val YELLOW_SHIFT = Color.parseColor("#FFBF00")

    private var isBeeperEnabled = true
    private var showTouchZones = false
    internal var isDynamicShiftEnabled = true
    internal var isDynamicUserEnabled = true


    private fun performHapticClick() {
        if (!isHapticEnabled || hapticIntensity <= 0) return
        val vibrator = if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.S) {
            val vibratorManager = getSystemService(Context.VIBRATOR_MANAGER_SERVICE) as? VibratorManager
            vibratorManager?.defaultVibrator
        } else {
            @Suppress("DEPRECATION")
            getSystemService(Context.VIBRATOR_SERVICE) as? Vibrator
        } ?: return

        if (!vibrator.hasVibrator()) return

        if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.O) {
            val effect = if (isHighFidelityHapticEnabled) {
                // Modern powerful haptics: Custom waveform scaled by intensity
                VibrationEffect.createWaveform(
                    longArrayOf(0, 10, 20, 5),
                    intArrayOf(0, hapticIntensity, 0, hapticIntensity / 2),
                    -1
                )
            } else {
                // Standard mode: Simple one-shot pulse scaled by intensity
                VibrationEffect.createOneShot(15, hapticIntensity)
            }
            vibrator.vibrate(effect)
        } else {
            @Suppress("DEPRECATION")
            vibrator.vibrate(15)
        }
    }

    private fun syncAudioSettings() {
        AudioEngine.updateSettings(isBeeperEnabled, beeperVolume)
    }

    private fun applySelectedSlotUri(uri: Uri, loadState: Boolean) {
        contentResolver.takePersistableUriPermission(
            uri,
            Intent.FLAG_GRANT_READ_URI_PERMISSION or Intent.FLAG_GRANT_WRITE_URI_PERMISSION,
        )

        val id = pendingSlotId ?: return
        slotsList[id].uri = uri.toString()
        slotStore.saveSlots(slotsList)
        currentSlotId = id
        setSlotNative(id)
        slotStore.writeCurrentSlotId(id)

        offerCoreTask {
            if (loadState) {
                loadStateNative()
            } else {
                saveStateNative()
            }
        }

        val verb = if (loadState) "Loaded" else "Created"
        android.widget.Toast.makeText(this, "$verb ${slotsList[id].name}", android.widget.Toast.LENGTH_SHORT).show()
    }

    @Keep
    fun playTone(milliHz: Int, durationMs: Int) {
        AudioEngine.playTone(milliHz, durationMs)
    }

    @Keep
    fun stopTone() {}

    @Keep
    fun setBeeperVolume(volume: Int) {
        AudioEngine.setBeeperVolume(volume)
        beeperVolume = volume.coerceIn(0, 100)
        appPreferences.edit().putInt("beeper_volume", beeperVolume).apply()
    }

    @Keep
    fun getBeeperVolume(): Int {
        return AudioEngine.getBeeperVolume()
    }

    @Keep
    fun getBatteryVoltageMv(): Int {
        val intent = registerReceiver(null, android.content.IntentFilter(Intent.ACTION_BATTERY_CHANGED))
        return intent?.getIntExtra(BatteryManager.EXTRA_VOLTAGE, 3800) ?: 3800
    }

    @Keep
    fun getStorageInfo(): String {
        return try {
            val stat = StatFs(filesDir.absolutePath)
            val freeMb = stat.availableBytes / (1024 * 1024)
            val totalMb = stat.totalBytes / (1024 * 1024)
            "Disk Info\n\nInternal Flash:\nFree: ${freeMb} MB\nTotal: ${totalMb} MB"
        } catch (e: Exception) {
            "Disk Info\n\nInternal Flash:\nUnavailable"
        }
    }

    private fun applyLcdMode(mode: String, luminancePercent: Int) {
        lcdMode = mode
        val palette = resolveLcdPalette(mode, luminancePercent)
        setLcdColors(palette.text, palette.background)
    }

    private fun resolveLcdPalette(mode: String, luminancePercent: Int): LcdPalette {
        val basePalette = when (mode) {
            "vintage" -> LcdPalette(VINTAGE_TEXT, VINTAGE_BG)
            else -> LcdPalette(BW_TEXT, BW_BG)
        }
        val toneScale = luminancePercent / 100f
        val background = adjustTone(basePalette.background, toneScale, minTone = 30f, maxTone = 97f)
        val minContrast = if (mode == "vintage") 9.0 else 7.0
        val text = ensureTextContrast(basePalette.text, background, minContrast)
        return LcdPalette(text = text, background = background)
    }

    private fun adjustTone(color: Int, toneScale: Float, minTone: Float, maxTone: Float): Int {
        val hct = FloatArray(3)
        ColorUtils.colorToM3HCT(color, hct)
        val targetTone = (hct[2] * toneScale).coerceIn(minTone, maxTone)
        return ColorUtils.M3HCTToColor(hct[0], hct[1], targetTone)
    }

    private fun ensureTextContrast(baseText: Int, background: Int, minContrast: Double): Int {
        if (ColorUtils.calculateContrast(baseText, background) >= minContrast) {
            return baseText
        }

        val hct = FloatArray(3)
        ColorUtils.colorToM3HCT(baseText, hct)
        val darkBackground = ColorUtils.calculateLuminance(background) < 0.5

        for (step in 1..20) {
            val ratio = step / 20f
            val targetTone = if (darkBackground) {
                hct[2] + ((100f - hct[2]) * ratio)
            } else {
                hct[2] * (1f - ratio)
            }
            val candidate = ColorUtils.M3HCTToColor(hct[0], hct[1], targetTone.coerceIn(0f, 100f))
            if (ColorUtils.calculateContrast(candidate, background) >= minContrast) {
                return candidate
            }
        }

        return if (darkBackground) Color.WHITE else Color.BLACK
    }

    private fun normalizeChromeMode(mode: String?): String {
        return when {
            mode == null -> DEFAULT_CHROME_MODE
            mode == ReplicaOverlay.CHROME_MODE_NATIVE ||
                mode == ReplicaOverlay.CHROME_MODE_TEXTURE ||
                mode == ReplicaOverlay.CHROME_MODE_BACKGROUND ||
                mode == ReplicaOverlay.CHROME_MODE_DAS_KALKULATOR ||
                mode == ReplicaOverlay.CHROME_MODE_SIMULATOR -> mode
            else -> DEFAULT_CHROME_MODE
        }
    }



    private fun applyChromeMode(mode: String) {
        chromeMode = normalizeChromeMode(mode)
        if (::replicaOverlay.isInitialized) {
            replicaOverlay.setChromeMode(chromeMode)
            setupInteractiveZones()
            if (::coreRuntime.isInitialized && chromeMode != ReplicaOverlay.CHROME_MODE_TEXTURE) {
                updateDynamicKeys()
            }
        }
    }

    private fun applyFullscreenMode(isFullscreen: Boolean) {
        val win = window ?: return
        try {
            WindowCompat.setDecorFitsSystemWindows(win, !isFullscreen)
            val decorView = win.decorView
            WindowInsetsControllerCompat(win, decorView).apply {
                if (isFullscreen) {
                    systemBarsBehavior = WindowInsetsControllerCompat.BEHAVIOR_SHOW_TRANSIENT_BARS_BY_SWIPE
                    hide(WindowInsetsCompat.Type.systemBars())
                    win.addFlags(WindowManager.LayoutParams.FLAG_LAYOUT_NO_LIMITS)
                } else {
                    show(WindowInsetsCompat.Type.systemBars())
                    win.clearFlags(WindowManager.LayoutParams.FLAG_LAYOUT_NO_LIMITS)
                }
            }
        } catch (e: Exception) { Log.e(TAG, "Failed to apply fullscreen mode", e) }
    }

    override fun onSharedPreferenceChanged(prefs: SharedPreferences?, key: String?) {
        if (prefs == null || key == null) return
        when (key) {
            WorkDirectory.KEY_TREE_URI -> checkPendingAutoLoad()
            "haptic_enabled" -> isHapticEnabled = prefs.getBoolean(key, true)
            "haptic_hifi_enabled" -> isHighFidelityHapticEnabled = prefs.getBoolean(key, true)
            "haptic_intensity" -> hapticIntensity = prefs.getInt(key, DEFAULT_HAPTIC_INTENSITY)
            "beeper_volume" -> {
                beeperVolume = prefs.getInt(key, 20)
                syncAudioSettings()
            }
            "keep_screen_on" -> {
                val enabled = prefs.getBoolean(key, false)
                if (enabled) window?.addFlags(WindowManager.LayoutParams.FLAG_KEEP_SCREEN_ON)
                else window?.clearFlags(WindowManager.LayoutParams.FLAG_KEEP_SCREEN_ON)
            }
            "beeper_enabled" -> {
                isBeeperEnabled = prefs.getBoolean(key, true)
                syncAudioSettings()
            }
            "lcd_mode" -> {
                lcdMode = prefs.getString(key, DEFAULT_LCD_MODE) ?: DEFAULT_LCD_MODE
                applyLcdMode(lcdMode, prefs.getInt("lcd_luminance", 100))
            }
            "lcd_luminance" -> {
                val luminance = prefs.getInt(key, 100)
                applyLcdMode(lcdMode, luminance)
            }
            "chrome_mode" -> {
                applyChromeMode(prefs.getString(key, DEFAULT_CHROME_MODE) ?: DEFAULT_CHROME_MODE)
            }
            "scaling_mode" -> {
                scalingMode = prefs.getString(key, DEFAULT_SCALING_MODE) ?: DEFAULT_SCALING_MODE
                replicaOverlay.setScalingMode(scalingMode)
            }
            "show_touch_zones" -> {
                showTouchZones = prefs.getBoolean(key, false)
                replicaOverlay.setShowTouchZones(showTouchZones)
            }
            "dynamic_shift_labels" -> {
                isDynamicShiftEnabled = prefs.getBoolean(key, true)
                updateDynamicKeys()
            }
            "dynamic_user_labels" -> {
                isDynamicUserEnabled = prefs.getBoolean(key, true)
                updateDynamicKeys()
            }

            "fullscreen_mode" -> {
                applyFullscreenMode(prefs.getBoolean(key, true))
            }
        }
    }

    private var isPhysicalShiftHeld = false
    private var isPhysicalCtrlHeld = false
    private var interceptedWhileHeld = false
    private val activeKeyIdMap = mutableMapOf<Int, PhysicalKeyboardAction>()

    override fun onKeyDown(keyCode: Int, event: KeyEvent?): Boolean {
        if (keyCode == KeyEvent.KEYCODE_VOLUME_UP || keyCode == KeyEvent.KEYCODE_VOLUME_DOWN) return false
        if (keyCode == KeyEvent.KEYCODE_SHIFT_LEFT || keyCode == KeyEvent.KEYCODE_SHIFT_RIGHT) {
            isPhysicalShiftHeld = true; interceptedWhileHeld = false; return true
        }
        if (keyCode == KeyEvent.KEYCODE_CTRL_LEFT || keyCode == KeyEvent.KEYCODE_CTRL_RIGHT) {
            isPhysicalCtrlHeld = true; interceptedWhileHeld = false; return true
        }
        if (isPhysicalShiftHeld || isPhysicalCtrlHeld) interceptedWhileHeld = true
        if (event?.repeatCount ?: 0 > 0) return true

        PhysicalKeyboardMapper.resolve(keyCode, event)?.let { action ->
            activeKeyIdMap[keyCode] = action
            when (action) {
                is PhysicalKeyboardAction.NativeKey -> {
                    offerCoreTask { sendSimKeyNative(action.id, action.isFunctionKey, false) }
                }
                is PhysicalKeyboardAction.Shortcut -> {
                    PhysicalKeyboardShortcuts.dispatch(
                        action,
                        ::offerCoreTask,
                        ::sendSimKeyNative,
                        ::sendSimMenuNative,
                    )
                }
            }
            return true
        }
        return super.onKeyDown(keyCode, event)
    }

    override fun onKeyUp(keyCode: Int, event: KeyEvent?): Boolean {
        if (keyCode == KeyEvent.KEYCODE_VOLUME_UP || keyCode == KeyEvent.KEYCODE_VOLUME_DOWN) return false
        if (keyCode == KeyEvent.KEYCODE_SHIFT_LEFT || keyCode == KeyEvent.KEYCODE_SHIFT_RIGHT) {
            if (!interceptedWhileHeld) {
                offerCoreTask {
                    sendSimKeyNative("10", false, false)
                    sendSimKeyNative("10", false, true)
                }
            }
            isPhysicalShiftHeld = false; return true
        }
        if (keyCode == KeyEvent.KEYCODE_CTRL_LEFT || keyCode == KeyEvent.KEYCODE_CTRL_RIGHT) {
            if (!interceptedWhileHeld) {
                offerCoreTask {
                    sendSimKeyNative("11", false, false)
                    sendSimKeyNative("11", false, true)
                }
            }
            isPhysicalCtrlHeld = false; return true
        }
        activeKeyIdMap.remove(keyCode)?.let { action ->
            if (action is PhysicalKeyboardAction.NativeKey) {
                offerCoreTask { sendSimKeyNative(action.id, action.isFunctionKey, true) }
            }
            return true
        }
        return super.onKeyUp(keyCode, event)
    }

    private var lastKeypadSnapshot: KeypadSnapshot? = null

    internal fun currentKeypadSnapshot(meta: IntArray? = null): KeypadSnapshot? {
        val resolvedMeta = meta ?: getKeypadMetaNative(isDynamicShiftEnabled, isDynamicUserEnabled) ?: return null
        val labels = getKeypadLabelsNative(isDynamicShiftEnabled, isDynamicUserEnabled) ?: return null
        return KeypadSnapshot.fromNative(resolvedMeta, labels).also { lastKeypadSnapshot = it }
    }

    internal fun currentKeypadSnapshotOrCached(): KeypadSnapshot? {
        currentKeypadSnapshot()?.let { return it }
        invalidateKeypadRefreshCache()
        return lastKeypadSnapshot
    }

    private fun invalidateKeypadRefreshCache() {
        if (::coreRuntime.isInitialized) {
            coreRuntime.invalidateKeypadCache()
        }
    }

    private fun updateDynamicKeys(snapshot: KeypadSnapshot? = null) {
        val resolvedSnapshot = snapshot ?: currentKeypadSnapshot() ?: run {
            invalidateKeypadRefreshCache()
            return
        }
        lastKeypadSnapshot = resolvedSnapshot
        ReplicaKeypadLayout.updateDynamicKeys(replicaOverlay, resolvedSnapshot)
    }

    private fun offerCoreTask(task: Runnable) {
        coreRuntime.offerTask(task)
    }

    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)
        volumeControlStream = AudioManager.STREAM_MUSIC
        binding = ActivityMainBinding.inflate(layoutInflater)
        setContentView(binding.root)
        
        val prefs = appPreferences
        prefs.registerOnSharedPreferenceChangeListener(this)

        storageAccessCoordinator = StorageAccessCoordinator(
            activity = this,
            appPreferences = prefs,
            rootView = binding.root,
            launchSettings = {
                startActivity(Intent(this, SettingsActivity::class.java).apply {
                    putExtra("trigger_work_dir_picker", true)
                })
            },
            onNativeFileSelected = ::onFileSelectedNative,
            onNativeFileCancelled = ::onFileCancelledNative,
        )

        displayActionController = DisplayActionController(
            context = this,
            mainHandler = mainHandler,
            offerCoreTask = ::offerCoreTask,
            getXRegisterNative = ::getXRegisterNative,
            getAllRegistersNative = ::getAllRegistersNative,
            pasteTextNative = ::pasteTextNative,
            sendSimFuncNative = ::sendSimFuncNative,
            sendSimKeyNative = ::sendSimKeyNative,
            enterPiP = ::enterPiP,
            isProgramModeNative = ::isProgramModeNative,
            copyProgramNative = ::copyProgramNative,
            pasteProgramNative = ::pasteProgramNative,
        )
        
        factoryResetController = FactoryResetController(
            activity = this,
            onResetRequested = {
                // Let onDestroy handle dispose and stop
            },
            onDestroyFactoryReset = {
                NativeCoreRuntime.resetSharedState()
            },
            onDestroyFinish = {
                // Handled by onActualStop in dispose
            },
        )

        
        window.attributes.layoutInDisplayCutoutMode = WindowManager.LayoutParams.LAYOUT_IN_DISPLAY_CUTOUT_MODE_SHORT_EDGES
        val isFullscreen = prefs.getBoolean("fullscreen_mode", true)
        applyFullscreenMode(isFullscreen)

        replicaOverlay = binding.replicaOverlay
        replicaOverlay.onPiPKeyEvent = { code ->
            offerCoreTask { sendKey(code) }
        }
        
        isHapticEnabled = prefs.getBoolean("haptic_enabled", true)
        isHighFidelityHapticEnabled = prefs.getBoolean("haptic_hifi_enabled", true)
        hapticIntensity = prefs.getInt("haptic_intensity", DEFAULT_HAPTIC_INTENSITY)
        beeperVolume = prefs.getInt("beeper_volume", 20)
        val storedChromeMode = prefs.getString("chrome_mode", DEFAULT_CHROME_MODE)
        chromeMode = normalizeChromeMode(storedChromeMode)
        if (storedChromeMode != chromeMode) {
            prefs.edit().putString("chrome_mode", chromeMode).apply()
        }
        lcdMode = prefs.getString("lcd_mode", DEFAULT_LCD_MODE) ?: DEFAULT_LCD_MODE
        scalingMode = prefs.getString("scaling_mode", DEFAULT_SCALING_MODE) ?: DEFAULT_SCALING_MODE
        isBeeperEnabled = prefs.getBoolean("beeper_enabled", true)
        showTouchZones = prefs.getBoolean("show_touch_zones", false)
        isDynamicShiftEnabled = prefs.getBoolean("dynamic_shift_labels", true)
        isDynamicUserEnabled = prefs.getBoolean("dynamic_user_labels", true)
        if (prefs.getBoolean("keep_screen_on", false)) window?.addFlags(WindowManager.LayoutParams.FLAG_KEEP_SCREEN_ON)

        syncAudioSettings()

        WorkDirectory.syncBundledTestPrograms(this)

        replicaOverlay.setChromeMode(chromeMode)
        setupInteractiveZones()
        slotsList = slotStore.loadSlots()
        currentSlotId = slotStore.readCurrentSlotId()

        coreRuntime = NativeCoreRuntime(
            filesDirPath = filesDir.absolutePath,
            currentSlotIdProvider = { currentSlotId },
            nativePreInit = ::nativePreInit,
            initNative = ::initNative,
            updateNativeActivityRef = ::updateNativeActivityRef,
            tick = ::tick,
            saveStateNative = ::saveStateNative,
            forceRefreshNative = ::forceRefreshNative,
            getDisplayPixels = ::getDisplayPixels,
            getKeypadMetaNative = { shift, user -> getKeypadMetaNative(shift, user) },
            useSceneDrivenKeypadProvider = { true },
            getKeypadSnapshot = ::currentKeypadSnapshot,
            onLcdPixels = { pixels -> replicaOverlay.updateLcd(pixels) },
            onDynamicRefresh = ::updateDynamicKeys,
            requestNativeShutdown = ::requestNativeShutdown,
        )
        
        replicaOverlay.post {
            replicaOverlay.setShowTouchZones(showTouchZones)
            replicaOverlay.setScalingMode(scalingMode)
            applyLcdMode(lcdMode, prefs.getInt("lcd_luminance", 100))
            if (chromeMode != ReplicaOverlay.CHROME_MODE_TEXTURE) {
                updateDynamicKeys()
            }
        }

        displayActionController.bindOverlay(replicaOverlay)
        
        replicaOverlay.onSettingsTapListener = {
            Log.i(TAG, "Settings tap received in MainActivity")
            startActivity(Intent(this, SettingsActivity::class.java))
        }

        coreRuntime.attach()
        AudioEngine.start { NativeCoreRuntime.isAppRunning() }

        if (factoryResetController.isFactoryResetIntent(intent)) {
            binding.root.post { factoryResetController.handleResetRequest() }
        }
    }

    private external fun updateNativeActivityRef()

    override fun onDestroy() { 
        Log.i(TAG, "onDestroy: isFinishing=$isFinishing isFactoryResetInProgress=${factoryResetController.isResetInProgress}")
        val shouldStopApp = isFinishing || factoryResetController.isResetInProgress
        coreRuntime.dispose(
            stopApp = shouldStopApp,
            onActualStop = {
                Log.i(TAG, "Actual stop of native core: running cleanup")
                AudioEngine.stop()
                releaseNativeRuntime()
            }
        )
        appPreferences.unregisterOnSharedPreferenceChangeListener(this)
        factoryResetController.handleDestroy(shouldStopApp)
        super.onDestroy() 
    }


    override fun onNewIntent(intent: Intent) {
        super.onNewIntent(intent)
        setIntent(intent)
        if (factoryResetController.isFactoryResetIntent(intent)) {
            factoryResetController.handleResetRequest()
        }
    }

    override fun onResume() {
        super.onResume()
        coreRuntime.requestForceRefresh()
        storageAccessCoordinator.handleResume()
        checkPendingAutoLoad()
    }

    private fun checkPendingAutoLoad() {
        val pendingAutoLoad = WorkDirectory.consumePendingAutoLoad(this)
        val pendingLoadTestPgms = WorkDirectory.consumePendingLoadTestPgms(this)
        when (WorkDirectory.resolvePendingInitAction(pendingAutoLoad, pendingLoadTestPgms)) {
            WorkDirectory.PendingInitAction.LOAD_AUTO_SAVE -> {
                Log.i(TAG, "Triggering auto-load of auto-save file from Work Directory")
                offerCoreTask {
                    val success = loadAutoSaveNative()
                    mainHandler.post {
                        if (success) {
                            android.widget.Toast.makeText(this, "Auto-loaded calculator state from SAVFILES", android.widget.Toast.LENGTH_LONG).show()
                        }
                    }
                }
            }
            WorkDirectory.PendingInitAction.LOAD_TEST_PGMS -> {
                Log.i(TAG, "Triggering load of bundled sample programs (testPgms.bin)")
                val synced = WorkDirectory.syncBundledTestPrograms(this)
                offerCoreTask {
                    val loadedPrograms = if (synced) loadTestProgramsNative() else -1
                    mainHandler.post {
                        if (loadedPrograms > 0) {
                            if (chromeMode != ReplicaOverlay.CHROME_MODE_TEXTURE) {
                                updateDynamicKeys()
                            }
                            android.widget.Toast.makeText(
                                this,
                                "Loaded $loadedPrograms sample programs (testPgms)",
                                android.widget.Toast.LENGTH_LONG,
                            ).show()
                        } else {
                            android.widget.Toast.makeText(
                                this,
                                "Failed to load sample programs (testPgms)",
                                android.widget.Toast.LENGTH_LONG,
                            ).show()
                        }
                    }
                }
            }
            WorkDirectory.PendingInitAction.NONE -> Unit
        }
    }


    override fun onPause() {
        super.onPause()
        val isEnteringPiP = isMovingToPiP || (if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.N) isInPictureInPictureMode else false)
        Log.i(TAG, "onPause: isEnteringPiP=$isEnteringPiP isMovingToPiP=$isMovingToPiP")
        
        if (!isEnteringPiP && appPreferences.getBoolean("auto_save_minimize", true)) {
            Log.i(TAG, "Auto-saving state on pause (synchronous via core thread)...")
            coreRuntime.saveStateOnPause(autoSaveEnabled = true)
        }
    }


    private val slotCreateLauncher = registerForActivityResult(ActivityResultContracts.StartActivityForResult()) { result ->
        if (result.resultCode == Activity.RESULT_OK) {
            result.data?.data?.let { uri ->
                applySelectedSlotUri(uri, loadState = false)
            }
        }
    }

    private val slotLoadLauncher = registerForActivityResult(ActivityResultContracts.StartActivityForResult()) { result ->
        if (result.resultCode == Activity.RESULT_OK) {
            result.data?.data?.let { uri ->
                applySelectedSlotUri(uri, loadState = true)
            }
        }
    }

    private fun switchSlot(id: Int) {
        if (id !in slotsList.indices || id == currentSlotId) return
        
        val targetName = slotsList[id].name
        offerCoreTask {
            try {
                saveStateNative()
                currentSlotId = id
                setSlotNative(id)
                loadStateNative()
                mainHandler.post {
                    slotStore.writeCurrentSlotId(id)
                    android.widget.Toast.makeText(this, "Switched to $targetName", android.widget.Toast.LENGTH_SHORT).show()
                }
            } catch (e: Exception) {
                Log.e(TAG, "Slot switch failed", e)
            }
        }
    }

    @Keep
    fun requestFile(isSave: Boolean, defaultName: String, fileType: Int) {
        mainHandler.post {
            storageAccessCoordinator.requestNativeFile(isSave, defaultName, fileType)
        }
    }

    @Keep
    fun quitApp() {
        Log.i(TAG, "quitApp called from native")
        mainHandler.post { 
            val forceClose = appPreferences.getBoolean("force_close_on_exit", false)
            if (forceClose) {
                finishAndRemoveTask()
            } else {
                moveTaskToBack(true)
            }
        }
    }

    @Keep
    fun openDirectDocumentFd(fileType: Int, fileName: String, mode: String): Int {
        if (fileType == 4 && (fileName.endsWith(".tsv", ignoreCase = true) || fileName.endsWith(".csv", ignoreCase = true))) {
            val tsvEnabled = appPreferences.getBoolean("export_tsv_data", false)
            Log.i(TAG, "openDirectDocumentFd: TSV export check for $fileName: enabled=$tsvEnabled")
            if (!tsvEnabled) {
                return -1
            }
        }
        val treeUriString = WorkDirectory.readTreeUriString(this)
        val fd = WorkDirectory.openDirectDocumentFd(
            contentResolver = contentResolver,
            treeUriString = treeUriString,
            fileType = fileType,
            fileName = fileName,
            mode = mode,
        )
        Log.i(TAG, "openDirectDocumentFd: fileType=$fileType, fileName=$fileName, mode=$mode -> fd=$fd")
        return fd
    }

    @Keep
    fun deleteDirectDocument(fileType: Int, fileName: String): Boolean {
        val treeUriString = WorkDirectory.readTreeUriString(this)
        return WorkDirectory.deleteDirectDocument(
            contentResolver = contentResolver,
            treeUriString = treeUriString,
            fileType = fileType,
            fileName = fileName,
        )
    }

    @Keep
    fun processCoreTasks() {
        coreRuntime.processCoreTasks()
    }

    private fun enterPiP() {
        if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.O) {
            isMovingToPiP = true
            val params = PictureInPictureParams.Builder()
                .setAspectRatio(Rational(4860, 2667)) 
                .build()
            enterPictureInPictureMode(params)
        }
    }

    override fun onPictureInPictureModeChanged(isInPictureInPictureMode: Boolean, newConfig: Configuration) {
        super.onPictureInPictureModeChanged(isInPictureInPictureMode, newConfig)
        Log.i(TAG, "onPictureInPictureModeChanged: isInPictureInPictureMode=$isInPictureInPictureMode")
        isMovingToPiP = false
        mainHandler.post {
            Log.i(TAG, "Updating overlay for pipMode=$isInPictureInPictureMode")
            replicaOverlay.setPiPMode(isInPictureInPictureMode)
        }
    }

    private fun setupInteractiveZones() {
        ReplicaKeypadLayout.rebuild(
            activity = this,
            overlay = replicaOverlay,
            chromeMode = chromeMode,
            performHapticClick = ::performHapticClick,
            dispatchKey = { keyCode -> offerCoreTask { sendKey(keyCode) } },
        )
    }

    private external fun nativePreInit(storagePath: String)
    private external fun initNative(storagePath: String, slotId: Int)
    private external fun tick()
    private external fun requestNativeShutdown()
    private external fun releaseNativeRuntime()
    private external fun sendKey(keyCode: Int)
    private external fun sendSimKeyNative(keyId: String, isFn: Boolean, isRelease: Boolean)
    private external fun sendSimMenuNative(menuId: Int)
    private external fun sendSimFuncNative(funcId: Int)
    private external fun executeCommandByNameNative(commandName: String): Boolean
    private external fun saveStateNative()
    private external fun loadStateNative()
    private external fun loadAutoSaveNative(): Boolean
    private external fun loadTestProgramsNative(): Int
    private external fun forceRefreshNative()
    private external fun setSlotNative(slot: Int)
    private external fun getXRegisterNative(): String
    private external fun getAllRegistersNative(): String
    private external fun pasteTextNative(text: String)
    private external fun isProgramModeNative(): Boolean
    private external fun copyProgramNative(): String
    private external fun pasteProgramNative(codeText: String): String?
    private external fun getDisplayPixels(pixels: IntArray)
    private external fun setLcdColors(text: Int, bg: Int)
    
    // Legacy keypad getters kept for bridge compatibility.
    private external fun getButtonLabelNative(keyCode: Int, type: Int, isDynamic: Boolean): String
    private external fun getSoftkeyLabelNative(fnKeyIndex: Int): String
    private external fun getKeyboardStateNative(): IntArray? // returns [shiftF, shiftG, calcMode, userMode, alphaFlag]

    // Snapshot keypad APIs used by the default Android-native keypad.
    private external fun getKeypadMetaNative(isDynamicShift: Boolean, isDynamicUser: Boolean): IntArray?
    private external fun getKeypadLabelsNative(isDynamicShift: Boolean, isDynamicUser: Boolean): Array<String>?

    @Keep fun onFileSelected(fd: Int) { onFileSelectedNative(fd) }
    @Keep fun onFileCancelled() { onFileCancelledNative() }
    private external fun onFileSelectedNative(fd: Int)
    private external fun onFileCancelledNative()

    @VisibleForTesting
    internal fun executeCommandByNameAsyncForTest(commandName: String, onCompleted: ((Boolean) -> Unit)? = null) {
        offerCoreTask {
            val ok = executeCommandByNameNative(commandName)
            onCompleted?.invoke(ok)
        }
    }

    @VisibleForTesting
    internal fun getXRegisterForTest(): String = getXRegisterNative()

    @VisibleForTesting
    internal fun getAllRegistersForTest(): String = getAllRegistersNative()

    @VisibleForTesting
    internal fun isProgramModeForTest(): Boolean = isProgramModeNative()

    @VisibleForTesting
    internal fun getLcdCenterOnScreenForTest(): IntArray? =
        if (::replicaOverlay.isInitialized) replicaOverlay.getLcdCenterOnScreen() else null

    @VisibleForTesting
    internal fun isPiPModeForTest(): Boolean =
        if (::replicaOverlay.isInitialized) replicaOverlay.isPiPModeForTest() else false

    @VisibleForTesting
    internal fun getLcdPixelChecksumForTest(): Long =
        if (::replicaOverlay.isInitialized) replicaOverlay.getLcdPixelChecksumForTest() else 0L

    @VisibleForTesting
    internal fun sendKeyForTest(keyCode: Int) {
        offerCoreTask { sendKey(keyCode) }
    }
}