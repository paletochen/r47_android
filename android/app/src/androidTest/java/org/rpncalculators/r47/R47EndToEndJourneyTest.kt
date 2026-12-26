package org.rpncalculators.r47

import android.content.ClipData
import android.content.ClipboardManager
import android.content.Context
import android.content.Intent
import android.os.Build
import android.os.ParcelFileDescriptor
import android.os.SystemClock
import android.view.InputDevice
import android.view.MotionEvent
import androidx.test.ext.junit.runners.AndroidJUnit4
import androidx.test.platform.app.InstrumentationRegistry
import androidx.test.runner.lifecycle.ActivityLifecycleMonitorRegistry
import androidx.test.runner.lifecycle.Stage
import androidx.test.uiautomator.By
import androidx.test.uiautomator.BySelector
import androidx.test.uiautomator.Configurator
import androidx.test.uiautomator.UiDevice
import androidx.test.uiautomator.UiObject2
import androidx.test.uiautomator.UiScrollable
import androidx.test.uiautomator.UiSelector
import org.junit.Assert.assertEquals
import org.junit.Assert.assertNotNull
import org.junit.Assert.assertNull
import org.junit.Assert.assertTrue
import org.junit.Before
import org.junit.FixMethodOrder
import org.junit.Rule
import org.junit.Test
import org.junit.rules.Timeout
import org.junit.runner.RunWith
import org.junit.runners.MethodSorters
import java.io.BufferedReader
import java.io.File
import java.io.InputStreamReader
import java.util.concurrent.CountDownLatch
import java.util.concurrent.TimeUnit
import java.util.concurrent.atomic.AtomicReference
import java.util.regex.Pattern
import kotlin.math.abs

/**
 * End-to-end Android instrumentation journeys exercising the real APK, JNI core,
 * Android ClipboardManager, and real system DocumentsUI (SAF) pickers.
 *
 * Designed for Android 15/16 emulators (API 35/36) and physical devices to catch
 * OS-level SAF / DocumentsUI regressions (such as EXTRA_MIME_TYPES greying out
 * .sav or .p47 files) that JVM unit tests cannot observe.
 */
@RunWith(AndroidJUnit4::class)
@FixMethodOrder(MethodSorters.NAME_ASCENDING)
class R47EndToEndJourneyTest {

    companion object {
        private const val WORK_DIR_NAME = "R47E2ETest"
        private const val WORK_DIR_SHELL_PATH = "/sdcard/Documents/$WORK_DIR_NAME"
        private const val UI_TIMEOUT_MS = 10_000L
        private const val CORE_TIMEOUT_MS = 10_000L

        // Valid 136-byte upstream C47/R47 binary program (res/PROGRAMS/POL.p47).
        private val SAMPLE_POL_P47 = """
            PROGRAM_FILE_FORMAT
            0
            C47_program_file_version
            1
            PROGRAM
            21
            1
            253
            3
            80
            79
            76
            133
            30
            1
            254
            133
            236
            114
            9
            2
            48
            46
            134
            107
            133
            178
            255
            255
        """.trimIndent() + "\n"

        private val SAMPLE_E2E_P47U = """
            0001: LBL 'E2E'
            0002: 7
            0003: 6
            0004: ×
            0005: RTN
            0006: END
        """.trimIndent()

        // Standalone PLAY runner for a 2-column frequency/duration score matrix in X.
        private val SAMPLE_MARIO_PLAY_P47U = """
            0001: LBL 'MARIO'
            0002: PLAY X
            0003: RTN
            0004: END
        """.trimIndent()

        // Super Mario Bros opening motif: E5, E5, rest, E5, rest, C5, E5, G5, rest, G4 (Hz, ms).
        // Header line must end with newline so tryPasteMatrix() parses a 10x2 dtReal34Matrix.
        private val MARIO_SCORE_MATRIX = """
            10x2
            659 90
            659 90
            0 80
            659 90
            0 80
            523 90
            659 90
            784 160
            0 120
            392 160
        """.trimIndent()

        // Upstream res/PROGRAMS/SPIRALk.p47u logarithmic spiral graphics program.
        private val SAMPLE_SPIRALK_P47U = """
            LBL ‘SPIRALk’
              ENTER
              RCL I
              𝑥=? 0.
                0.35
              STO I
              RCL J
              𝑥=? 0.
                0.1
              |𝑥|
              STO J
              LocR 02
              1
              STO R.00
              0
              ENTER
              CLLCDxy
              LBL :LOOP1:
                RCL R.00
                500.
                ÷
                ENTER
                ⇒RAD
                ENTER
                cos(𝑥)
                𝑥⇄𝑦
                sin(𝑥)
                COMPLEX
                𝑥⇄𝑦
                RCL× J
                𝑒ˣ
                RCL× I
                150
                𝑥≤? Y
                  GTO :EXIT:
                DROP𝑥
                STO R.01
                ×
                200.+120.𝒾
                +
                COMPLEX
                𝑥≤-0?
                  GTO :BYPASS:
                𝑥⇄𝑦
                𝑥≤-0?
                  GTO :BYPASS:
                SF ‘IGN1ER’
                POINT
                CF ‘IGN1ER’
                PAUSE 00
                LBL :BYPASS:
                  RCL R.01
                  1/𝑥
                  SDL 03
                  IP
                  INCR X
                  STO+ R.00
                  GTO :LOOP1:
                LBL :EXIT:
                  PAUSE 99
              END
        """.trimIndent()

        private var coldBootDialogsChecked = false

        private const val DMCP_KEY_ENTER = 13
        private const val DMCP_KEY_EXIT = 33
        private val DMCP_DIGIT_KEYS = mapOf(
            '0' to 34,
            '1' to 29,
            '2' to 30,
            '3' to 31,
            '4' to 24,
            '5' to 25,
            '6' to 26,
            '7' to 19,
            '8' to 20,
            '9' to 21,
        )
    }

    @get:Rule
    val testTimeout: Timeout = Timeout.seconds(90)

    private lateinit var device: UiDevice
    private lateinit var targetContext: Context

    @Before
    fun setUp() {
        val instrumentation = InstrumentationRegistry.getInstrumentation()
        // NativeDisplayRefreshLoop refreshes dynamic keypad labels every 500ms, which resets
        // UiAutomation's default 500ms/10s idle detector on every findObject() call. Setting
        // waitForIdleTimeout = 0L snapshots the live accessibility tree immediately while
        // waitForObject() still polls up to UI_TIMEOUT_MS for target UI elements.
        Configurator.getInstance().apply {
            waitForIdleTimeout = 0L
            waitForSelectorTimeout = 200L
            actionAcknowledgmentTimeout = 200L
            scrollAcknowledgmentTimeout = 200L
        }
        device = UiDevice.getInstance(instrumentation)
        targetContext = instrumentation.targetContext
        // Ensure device screen is awake, unlocked, and clear of cold-boot ANR/system overlays.
        device.wakeUp()
        runShell("wm dismiss-keyguard")
        if (!coldBootDialogsChecked) {
            coldBootDialogsChecked = true
            dismissSystemDialogsIfPresent()
        }
    }

    @Test
    fun test01_workDirectorySetupViaRealDocumentsUi() {
        // Reset Work Directory preferences and recreate a clean target folder under Documents.
        runShell("rm -rf $WORK_DIR_SHELL_PATH")
        runShell("mkdir -p $WORK_DIR_SHELL_PATH")
        assertTrue(
            "Shell must create $WORK_DIR_SHELL_PATH before opening DocumentsUI",
            shellDirExists(WORK_DIR_SHELL_PATH),
        )
        val prefs = targetContext.getSharedPreferences(SlotStore.APP_PREFS_NAME, Context.MODE_PRIVATE)
        prefs.edit()
            .putBoolean("first_setup", true)
            .remove(WorkDirectory.KEY_TREE_URI)
            .commit()

        withMainActivity {
            // 1. First-run welcome dialog -> "Select Folder" -> SettingsActivity auto-launches OpenDocumentTree.
            val selectFolderBtn = waitForObject(
                By.text(Pattern.compile("Select Folder", Pattern.CASE_INSENSITIVE)),
                UI_TIMEOUT_MS,
            )
            assertNotNull("Expected Welcome dialog with 'Select Folder' button", selectFolderBtn)
            selectFolderBtn!!.click()

            // 2. SettingsActivity opens DocumentsUI directly on first-run; fall back to tapping
            // "Work Directory" only if SettingsActivity stayed in foreground.
            val openedDocumentsUiDirectly = waitUntilOrFalse(5_000L) {
                dismissSystemDialogsIfPresent()
                isDocumentsUiForeground()
            }
            if (!openedDocumentsUiDirectly) {
                scrollTextIntoViewIfNeeded("Work Directory")
                val workDirPref = waitForObject(
                    By.text(Pattern.compile("Work Directory", Pattern.CASE_INSENSITIVE)),
                    UI_TIMEOUT_MS,
                )
                assertNotNull("Expected 'Work Directory' preference in SettingsActivity", workDirPref)
                workDirPref!!.click()
            }

            // 3. Navigate real DocumentsUI to Documents / R47E2ETest and grant folder permission.
            selectFolderInDocumentsUi("Documents", WORK_DIR_NAME)

            // 4. Confirm R47's "Work Directory Set" dialog and dismiss it.
            val okBtn = waitForObject(
                By.text(Pattern.compile("^OK$", Pattern.CASE_INSENSITIVE)),
                UI_TIMEOUT_MS,
            )
            assertNotNull("Expected 'Work Directory Set' confirmation dialog", okBtn)
            okBtn!!.click()

            // 5. Verify persisted SAF tree URI and all 6 subfolders created on external storage.
            waitUntil(UI_TIMEOUT_MS, "WorkDirectory tree URI must be persisted") {
                WorkDirectory.readTreeUriString(targetContext) != null
            }

            val expectedSubfolders = listOf("STATE", "PROGRAMS", "SAVFILES", "SCREENS", "DATA", "PRINT")
            for (sub in expectedSubfolders) {
                waitUntil(UI_TIMEOUT_MS, "Subfolder $sub must be created inside $WORK_DIR_SHELL_PATH") {
                    shellDirExists("$WORK_DIR_SHELL_PATH/$sub")
                }
            }
            // Return from SettingsActivity cleanly.
            device.pressBack()
            SystemClock.sleep(300)
        }
    }

    @Test
    fun test02_clipboardPasteAndCopyRegistersViaRealLcdLongPress() {
        requireWorkDirectoryConfigured()

        withMainActivity { activity ->
            waitForCoreReady(activity)

            // 1. Put "123.75" on Android's real system clipboard, then long-press LCD -> Paste to X.
            setClipboardText(activity, "123.75")
            longPressLcdAndSelectMenuItem(activity, "Paste to X Register")

            waitUntil(CORE_TIMEOUT_MS, "X register must update to 123.75 after Paste to X") {
                matchesNumber(readXRegister(activity), 123.75)
            }

            // 2. Clear clipboard, long-press LCD -> Copy X Register, verify clipboard text.
            setClipboardText(activity, "")
            longPressLcdAndSelectMenuItem(activity, "Copy X Register")

            waitUntil(UI_TIMEOUT_MS, "Clipboard must receive copied X register value 123.75") {
                matchesNumber(getClipboardText(activity), 123.75)
            }

            // 3. Long-press LCD -> Copy All Registers, verify snapshot contains X register value.
            setClipboardText(activity, "")
            longPressLcdAndSelectMenuItem(activity, "Copy All Registers")

            waitUntil(UI_TIMEOUT_MS, "Clipboard must receive All Registers snapshot containing 123.75") {
                val clip = getClipboardText(activity)
                clip.contains("X =") && (clip.contains("123.75") || clip.contains("1.2375E+2"))
            }
        }
    }

    @Test
    fun test03_saveAndLoadSavFileViaRealDocumentsUi() {
        requireWorkDirectoryConfigured()
        for (existing in listShellFiles("$WORK_DIR_SHELL_PATH/SAVFILES")) {
            if (existing.endsWith(".sav", ignoreCase = true)) {
                runShell("rm -f $WORK_DIR_SHELL_PATH/SAVFILES/$existing")
            }
        }

        withMainActivity { activity ->
            waitForCoreReady(activity)

            // 1. Put distinctive sentinel value 9876.5 into X register.
            setClipboardText(activity, "9876.5")
            longPressLcdAndSelectMenuItem(activity, "Paste to X Register")
            waitUntil(CORE_TIMEOUT_MS, "X register must contain 9876.5 before SAVE") {
                matchesNumber(readXRegister(activity), 9876.5)
            }

            // 2. Trigger real SAVE -> DocumentsUI ACTION_CREATE_DOCUMENT -> tap SAVE button.
            triggerCommandAsync(activity, "SAVE")
            confirmDocumentsUiSaveButton()

            waitUntil(UI_TIMEOUT_MS, "R47.sav must be written into SAVFILES via SAF") {
                shellFileSize("$WORK_DIR_SHELL_PATH/SAVFILES/R47.sav") > 100L
            }

            // 3. Clear X to 0 so LOAD restoration is unambiguously verified.
            executeCommandAndWait(activity, "CLX")
            waitUntil(CORE_TIMEOUT_MS, "X register must be 0 after CLX") {
                matchesNumber(readXRegister(activity), 0.0)
            }

            // 4. Trigger real LOAD -> DocumentsUI ACTION_OPEN_DOCUMENT -> verify R47.sav is ENABLED and select it.
            triggerCommandAsync(activity, "LOAD")
            selectFileInDocumentsUiAndAssertEnabled("R47.sav")

            // 5. Verify calculator state restored X register back to 9876.5.
            waitUntil(CORE_TIMEOUT_MS, "X register must restore to 9876.5 after loading R47.sav via DocumentsUI") {
                matchesNumber(readXRegister(activity), 9876.5)
            }
        }
    }

    @Test
    fun test04_pasteCopyP47uProgramAndLoadP47ViaRealDocumentsUi() {
        requireWorkDirectoryConfigured()

        // Seed a real 136-byte .p47 binary program in PROGRAMS/ so READP exercises DocumentsUI selection.
        writeShellFile("$WORK_DIR_SHELL_PATH/PROGRAMS/POL.p47", SAMPLE_POL_P47)

        withMainActivity { activity ->
            waitForCoreReady(activity)

            // Part A: Enter Program Entry Mode (PRGM), paste .p47u from real clipboard, copy back and verify.
            if (!isProgramMode(activity)) {
                executeCommandAndWait(activity, "PRGM")
            }
            waitUntil(CORE_TIMEOUT_MS, "Calculator must enter Program Entry Mode (CM_PEM)") {
                isProgramMode(activity)
            }

            setClipboardText(activity, SAMPLE_E2E_P47U)
            longPressLcdAndSelectMenuItem(activity, "Paste & replace existing program")

            // Confirm no Paste Program Error dialog appeared.
            SystemClock.sleep(500)
            val errDialog = device.findObject(By.text("Paste Program Error"))
            assertNull("Pasting valid .p47u program must not show Paste Program Error dialog", errDialog)

            setClipboardText(activity, "")
            longPressLcdAndSelectMenuItem(activity, "Copy full program")
            waitUntil(UI_TIMEOUT_MS, "Copied program text must contain LBL 'E2E' and multiplication glyph") {
                val clip = getClipboardText(activity)
                clip.contains("E2E") && clip.contains("×")
            }

            // Exit PRGM before triggering READP.
            executeCommandAndWait(activity, "PRGM")
            waitUntil(CORE_TIMEOUT_MS, "Calculator must exit Program Entry Mode") {
                !isProgramMode(activity)
            }

            // Part B: Trigger real READP -> DocumentsUI ACTION_OPEN_DOCUMENT -> verify POL.p47 is ENABLED and select it.
            triggerCommandAsync(activity, "READP")
            selectFileInDocumentsUiAndAssertEnabled("POL.p47")

            // Enter PRGM and copy program to verify POL.p47 loaded into calculator program memory.
            SystemClock.sleep(500)
            if (!isProgramMode(activity)) {
                executeCommandAndWait(activity, "PRGM")
            }
            waitUntil(CORE_TIMEOUT_MS, "Calculator must enter PRGM after READP") {
                isProgramMode(activity)
            }

            setClipboardText(activity, "")
            longPressLcdAndSelectMenuItem(activity, "Copy full program")
            waitUntil(UI_TIMEOUT_MS, "Loaded POL.p47 program must appear in copied program listing") {
                getClipboardText(activity).contains("POL")
            }

            // Leave calculator back in normal mode.
            executeCommandAndWait(activity, "PRGM")
        }
    }

    @Test
    fun test05_snapScreenshotCreatesValidBmpViaRealDocumentsUi() {
        requireWorkDirectoryConfigured()
        for (existing in listShellFiles("$WORK_DIR_SHELL_PATH/SCREENS")) {
            if (existing.endsWith(".bmp", ignoreCase = true)) {
                runShell("rm -f $WORK_DIR_SHELL_PATH/SCREENS/$existing")
            }
        }

        withMainActivity { activity ->
            waitForCoreReady(activity)

            // Trigger real SNAP -> DocumentsUI ACTION_CREATE_DOCUMENT -> tap SAVE.
            triggerCommandAsync(activity, "SNAP")
            confirmDocumentsUiSaveButton()

            var bmpPath = ""
            waitUntil(UI_TIMEOUT_MS, "SNAP must create a .bmp file in SCREENS via SAF") {
                val found = listShellFiles("$WORK_DIR_SHELL_PATH/SCREENS")
                    .firstOrNull { it.startsWith("SNAP_") && it.endsWith(".bmp", ignoreCase = true) }
                if (found != null) {
                    bmpPath = "$WORK_DIR_SHELL_PATH/SCREENS/$found"
                    true
                } else {
                    false
                }
            }

            // Verify BMP magic ("BM") and exact monochrome 400x240 file size:
            // ((400/8 + 2) * 240) + 0x82 (130-byte BITMAPV4 header + palette) = 12610 bytes (screen.c).
            assertEquals("400x240 1-bit SNAP BMP must be 12610 bytes", 12610L, shellFileSize(bmpPath))
            val magic = runShell("head -c 2 $bmpPath")
            assertEquals("SNAP BMP must begin with 'BM'", "BM", magic)
        }
    }

    @Test
    fun test06_pictureInPictureModeEnterAndReturn() {
        requireWorkDirectoryConfigured()

        withMainActivity { activity ->
            waitForCoreReady(activity)

            if (Build.VERSION.SDK_INT < Build.VERSION_CODES.O) {
                return@withMainActivity
            }

            // 1. Long-press real LCD -> tap "Enter PiP Mode".
            longPressLcdAndSelectMenuItem(activity, "Enter PiP Mode")

            // 2. Verify MainActivity & ReplicaOverlay actually transitioned into Picture-in-Picture mode.
            waitUntil(UI_TIMEOUT_MS, "MainActivity must enter Picture-in-Picture mode") {
                runOnMain(activity) { it.isInPictureInPictureMode && it.isPiPModeForTest() }
            }

            // Confirm live rendering stays alive in PiP without crashing.
            SystemClock.sleep(600)
            val checksumInPip = runOnMain(activity) { it.getLcdPixelChecksumForTest() }
            assertTrue("LCD checksum must be populated while in PiP mode", checksumInPip != 0L)

            // 3. Bring MainActivity back to full-screen mode and verify PiP exited cleanly.
            val bringToFront = Intent(targetContext, MainActivity::class.java).apply {
                addFlags(
                    Intent.FLAG_ACTIVITY_NEW_TASK or
                        Intent.FLAG_ACTIVITY_REORDER_TO_FRONT or
                        Intent.FLAG_ACTIVITY_SINGLE_TOP
                )
            }
            targetContext.startActivity(bringToFront)

            waitUntil(UI_TIMEOUT_MS, "MainActivity must exit PiP back to full-screen") {
                runOnMain(activity) { !it.isInPictureInPictureMode && !it.isPiPModeForTest() }
            }
        }
    }

    @Test
    fun test07_audioVolumeAdjustAndBuzzSound() {
        requireWorkDirectoryConfigured()

        withMainActivity { activity ->
            waitForCoreReady(activity)

            // Ensure beeper is enabled at a mid-range volume so both VOL+ and VOL- move cleanly.
            val prefs = targetContext.getSharedPreferences(SlotStore.APP_PREFS_NAME, Context.MODE_PRIVATE)
            prefs.edit()
                .putBoolean("beeper_enabled", true)
                .putInt("beeper_volume", 45)
                .commit()
            AudioEngine.updateSettings(enabled = true, volume = 45)
            AudioEngine.resetToneTelemetryForTest()

            // 1. Read initial step with VOL#, increase with VOL+, verify volume + persisted pref + feedback tone.
            executeCommandAndWait(activity, "VOL#")
            val initialStep = parseDouble(readXRegister(activity)).toInt()
            val initialPct = AudioEngine.getBeeperVolume()

            executeCommandAndWait(activity, "VOL+")
            executeCommandAndWait(activity, "VOL#")
            val upStep = parseDouble(readXRegister(activity)).toInt()
            assertEquals("VOL+ must increment volume step by 1", initialStep + 1, upStep)
            assertTrue("VOL+ must increase AudioEngine volume percent", AudioEngine.getBeeperVolume() > initialPct)
            assertEquals(
                "VOL+ must persist updated volume in SharedPreferences",
                AudioEngine.getBeeperVolume(),
                prefs.getInt("beeper_volume", -1),
            )
            assertTrue("VOL+ must emit audible feedback tone", AudioEngine.getTonesQueuedCountForTest() >= 1)

            // 2. Decrease back with VOL-, verify step returns to initialStep.
            executeCommandAndWait(activity, "VOL-")
            executeCommandAndWait(activity, "VOL#")
            val downStep = parseDouble(readXRegister(activity)).toInt()
            assertEquals("VOL- must decrement volume step back to initial value", initialStep, downStep)

            // 3. Play a specific tone with BUZZ (Y = 880 Hz, X = 120 ms) and verify AudioEngine renders it.
            AudioEngine.resetToneTelemetryForTest()
            setClipboardText(activity, "880")
            longPressLcdAndSelectMenuItem(activity, "Paste to X Register")
            waitUntil(CORE_TIMEOUT_MS, "X must hold 880 before ENTER") {
                matchesNumber(readXRegister(activity), 880.0)
            }
            executeCommandAndWait(activity, "ENTER")
            setClipboardText(activity, "120")
            longPressLcdAndSelectMenuItem(activity, "Paste to X Register")
            waitUntil(CORE_TIMEOUT_MS, "X must hold 120 ms duration before BUZZ") {
                matchesNumber(readXRegister(activity), 120.0)
            }

            executeCommandAndWait(activity, "BUZZ")
            waitUntil(UI_TIMEOUT_MS, "AudioEngine must render BUZZ tone to AudioTrack") {
                AudioEngine.getTonesQueuedCountForTest() >= 1 && AudioEngine.getTonesRenderedCountForTest() >= 1
            }
            assertEquals("BUZZ must dispatch 880 Hz tone to AudioEngine", 880, AudioEngine.getLastFrequencyHzForTest())
        }
    }

    @Test
    fun test08_playMarioSongScoreMatrix() {
        requireWorkDirectoryConfigured()

        withMainActivity { activity ->
            waitForCoreReady(activity)

            AudioEngine.updateSettings(enabled = true, volume = 50)
            AudioEngine.resetToneTelemetryForTest()

            // 1. Load standalone PLAY X runner into program memory via CM_PEM clipboard paste.
            if (!isProgramMode(activity)) {
                executeCommandAndWait(activity, "PRGM")
            }
            waitUntil(CORE_TIMEOUT_MS, "Must enter PRGM to paste Mario PLAY runner") {
                isProgramMode(activity)
            }
            setClipboardText(activity, SAMPLE_MARIO_PLAY_P47U)
            longPressLcdAndSelectMenuItem(activity, "Paste & replace existing program")
            SystemClock.sleep(500)
            assertNull("Mario PLAY runner must paste cleanly", device.findObject(By.text("Paste Program Error")))

            executeCommandAndWait(activity, "PRGM")
            waitUntil(CORE_TIMEOUT_MS, "Must exit PRGM before pasting Mario score matrix") {
                !isProgramMode(activity)
            }

            // 2. Paste the 10x2 Super Mario Bros score matrix into Register X via real LCD long-press.
            setClipboardText(activity, MARIO_SCORE_MATRIX)
            longPressLcdAndSelectMenuItem(activity, "Paste to X Register")
            waitUntil(CORE_TIMEOUT_MS, "X register must contain the pasted 10x2 Mario score matrix") {
                val x = readXRegister(activity)
                x.contains("659") || x.contains("6.59E+2")
            }

            // 3. Execute R/S (runs PLAY X across all 10 rows of the Mario motif) and verify multi-note audio playback.
            AudioEngine.resetToneTelemetryForTest()
            executeCommandAndWait(activity, "R/S")

            waitUntil(UI_TIMEOUT_MS, "Mario song PLAY must queue and render at least 7 notes") {
                AudioEngine.getTonesQueuedCountForTest() >= 7 && AudioEngine.getTonesRenderedCountForTest() >= 7
            }
            assertTrue(
                "Mario song must play all 4 distinct pitches (659, 523, 784, 392 Hz), got ${AudioEngine.getDistinctFrequenciesCountForTest()}",
                AudioEngine.getDistinctFrequenciesCountForTest() >= 4,
            )
            assertEquals("Last Mario motif note must be G4 (392 Hz)", 392, AudioEngine.getLastFrequencyHzForTest())
        }
    }

    @Test
    fun test09_runSpiralkGraphicsAppAndExit() {
        requireWorkDirectoryConfigured()

        withMainActivity { activity ->
            waitForCoreReady(activity)

            // 1. Paste upstream SPIRALk.p47u graphics app via real CM_PEM clipboard paste.
            if (!isProgramMode(activity)) {
                executeCommandAndWait(activity, "PRGM")
            }
            waitUntil(CORE_TIMEOUT_MS, "Must enter PRGM to paste SPIRALk") {
                isProgramMode(activity)
            }
            setClipboardText(activity, SAMPLE_SPIRALK_P47U)
            longPressLcdAndSelectMenuItem(activity, "Paste & replace existing program")
            SystemClock.sleep(500)
            assertNull("SPIRALk.p47u must compile without Paste Program Error", device.findObject(By.text("Paste Program Error")))

            executeCommandAndWait(activity, "PRGM")
            waitUntil(CORE_TIMEOUT_MS, "Must exit PRGM before launching SPIRALk") {
                !isProgramMode(activity)
            }

            // 2. Capture baseline LCD checksum, then run SPIRALk asynchronously (R/S).
            val spiralkFinished = CountDownLatch(1)
            val observedChecksums = LinkedHashSet<Long>()
            observedChecksums.add(readLcdChecksum(activity))
            runOnMain(activity) {
                it.executeCommandByNameAsyncForTest("R/S") {
                    spiralkFinished.countDown()
                }
            }

            // Sample live LCD updates for 4 seconds as SPIRALk clears LCD and plots spiral points.
            val sampleEnd = SystemClock.uptimeMillis() + 4_000L
            while (SystemClock.uptimeMillis() < sampleEnd) {
                observedChecksums.add(readLcdChecksum(activity))
                SystemClock.sleep(250)
            }

            assertTrue(
                "SPIRALk must actively redraw the LCD with spiral graphics (observed ${observedChecksums.size} distinct frames)",
                observedChecksums.size >= 3,
            )

            // 3. Press EXIT until SPIRALk / PAUSE 99 exits completely, then verify CLX responsiveness.
            val exitDeadline = SystemClock.uptimeMillis() + CORE_TIMEOUT_MS
            while (spiralkFinished.count > 0 && SystemClock.uptimeMillis() < exitDeadline) {
                pressKey(activity, DMCP_KEY_EXIT)
                spiralkFinished.await(400, TimeUnit.MILLISECONDS)
            }
            assertEquals("SPIRALk must exit promptly when EXIT is pressed", 0L, spiralkFinished.count)

            executeCommandAndWait(activity, "CLX")
            waitUntil(CORE_TIMEOUT_MS, "Calculator must remain responsive to CLX after exiting SPIRALk") {
                matchesNumber(readXRegister(activity), 0.0)
            }
        }
    }

    @Test
    fun test10_continuousScreenRefreshFactorsStressAndExit() {
        requireWorkDirectoryConfigured()

        withMainActivity { activity ->
            waitForCoreReady(activity)

            // 1. Type 2 ENTER 325 y^x 1 - via real keypad keys so operands stay exact LongIntegers
            // (= 2^325 - 1, a 98-digit integer required by FACTORS).
            executeCommandAndWait(activity, "CLX")

            typeIntegerViaKeys(activity, "2")
            pressKey(activity, DMCP_KEY_ENTER)
            waitUntil(CORE_TIMEOUT_MS, "X must equal 2") { matchesNumber(readXRegister(activity), 2.0) }

            typeIntegerViaKeys(activity, "325")
            executeCommandAndWait(activity, "y^x")

            typeIntegerViaKeys(activity, "1")
            executeCommandAndWait(activity, "-")
            // getXRegisterString() formats dtLongInteger with maxDigits=50; verify the exact
            // leading 47 digits of 2^325 - 1 (68351585149469122636640694597425667667286544715...).
            waitUntil(CORE_TIMEOUT_MS, "X must equal 2^325 - 1 (starts with 68351585149469122636640694597425667667)") {
                val digits = readXRegister(activity).filter { it.isDigit() }
                digits.startsWith("68351585149469122636640694597425667667")
            }

            // 2. Launch FACTORS asynchronously and let it hammer the core for 10 seconds while
            // verifying the UI thread stays responsive and live LCD frames keep updating.
            val factorsFinished = CountDownLatch(1)
            val observedChecksums = LinkedHashSet<Long>()
            observedChecksums.add(readLcdChecksum(activity))

            runOnMain(activity) {
                it.executeCommandByNameAsyncForTest("FACTORS") {
                    factorsFinished.countDown()
                }
            }

            val stressDeadline = SystemClock.uptimeMillis() + 10_000L
            var responsivePolls = 0
            while (SystemClock.uptimeMillis() < stressDeadline) {
                observedChecksums.add(readLcdChecksum(activity))
                responsivePolls++
                SystemClock.sleep(500)
            }

            assertTrue(
                "UI thread must remain responsive throughout 10s FACTORS run (polls=$responsivePolls)",
                responsivePolls >= 10,
            )
            assertTrue(
                "LCD must update live during FACTORS computation (distinct frames=${observedChecksums.size})",
                observedChecksums.size >= 2,
            )

            // 3. Press EXIT until FACTORS aborts cleanly and verify zero deadlock.
            val exitDeadline = SystemClock.uptimeMillis() + CORE_TIMEOUT_MS
            while (factorsFinished.count > 0 && SystemClock.uptimeMillis() < exitDeadline) {
                pressKey(activity, DMCP_KEY_EXIT)
                factorsFinished.await(400, TimeUnit.MILLISECONDS)
            }
            assertEquals("FACTORS must abort promptly when EXIT is pressed", 0L, factorsFinished.count)

            // Verify calculator immediately processes new commands after aborting FACTORS.
            executeCommandAndWait(activity, "CLX")
            waitUntil(CORE_TIMEOUT_MS, "Calculator must respond cleanly to CLX after exiting FACTORS") {
                matchesNumber(readXRegister(activity), 0.0)
            }
        }
    }

    // -------------------------------------------------------------------------
    // Helpers
    // -------------------------------------------------------------------------

    private fun requireWorkDirectoryConfigured() {
        if (WorkDirectory.readTreeUriString(targetContext) == null) {
            test01_workDirectorySetupViaRealDocumentsUi()
        }
        assertNotNull(
            "Work Directory SAF tree URI must be configured before running file/SAF journeys",
            WorkDirectory.readTreeUriString(targetContext),
        )
    }

    private fun dismissSystemDialogsIfPresent(): Boolean {
        // Single combined accessibility scan so checking for cold-boot ANR/crash/immersive dialogs
        // does not pay multiple tree-traversal penalties.
        val overlay = device.findObject(
            By.text(Pattern.compile("isn't responding|keeps stopping|^Got it$", Pattern.CASE_INSENSITIVE))
        ) ?: return false

        val text = overlay.text ?: ""
        if (text.equals("Got it", ignoreCase = true)) {
            overlay.click()
            SystemClock.sleep(200)
            return true
        }
        val closeBtn = device.findObject(By.res("android:id/aerr_close"))
            ?: device.findObject(By.text(Pattern.compile("^Close app$", Pattern.CASE_INSENSITIVE)))
            ?: device.findObject(By.res("android:id/aerr_wait"))
            ?: device.findObject(By.text(Pattern.compile("^Wait$", Pattern.CASE_INSENSITIVE)))
        if (closeBtn != null) {
            closeBtn.click()
            SystemClock.sleep(200)
            return true
        }
        return false
    }

    private fun waitForObject(selector: BySelector, timeoutMs: Long = UI_TIMEOUT_MS): UiObject2? {
        val start = SystemClock.uptimeMillis()
        val deadline = start + timeoutMs
        var checkedOverlay = false
        while (SystemClock.uptimeMillis() < deadline) {
            val found = device.findObject(selector)
            if (found != null) {
                return found
            }
            if (!checkedOverlay && SystemClock.uptimeMillis() - start >= 2_000L) {
                checkedOverlay = true
                if (dismissSystemDialogsIfPresent()) {
                    val afterDismiss = device.findObject(selector)
                    if (afterDismiss != null) {
                        return afterDismiss
                    }
                }
            }
            SystemClock.sleep(150)
        }
        return device.findObject(selector)
    }

    /**
     * Launches MainActivity directly without ActivityScenario.onActivity() / waitForIdleSync(),
     * which would otherwise hang indefinitely on API 35 because NativeDisplayRefreshLoop posts a
     * Choreographer FrameCallback on every vsync.
     */
    private fun withMainActivity(block: (MainActivity) -> Unit) {
        val intent = Intent(targetContext, MainActivity::class.java).apply {
            addFlags(Intent.FLAG_ACTIVITY_NEW_TASK or Intent.FLAG_ACTIVITY_CLEAR_TASK)
        }
        targetContext.startActivity(intent)

        var resumedActivity: MainActivity? = null
        waitUntil(UI_TIMEOUT_MS, "MainActivity must reach RESUMED state") {
            resumedActivity = findResumedMainActivity()
            resumedActivity != null
        }
        val activity = checkNotNull(resumedActivity)
        try {
            block(activity)
        } finally {
            runOnMain(activity) {
                if (!it.isFinishing && !it.isDestroyed) {
                    it.finish()
                }
            }
            waitUntilOrFalse(3_000L) {
                runOnMain(activity) { it.isDestroyed }
            }
        }
    }

    private fun findResumedMainActivity(): MainActivity? {
        val ref = AtomicReference<MainActivity?>(null)
        InstrumentationRegistry.getInstrumentation().runOnMainSync {
            val found = ActivityLifecycleMonitorRegistry.getInstance()
                .getActivitiesInStage(Stage.RESUMED)
                .filterIsInstance<MainActivity>()
                .firstOrNull { !it.isFinishing && !it.isDestroyed }
            ref.set(found)
        }
        return ref.get()
    }

    private fun <T> runOnMain(activity: MainActivity, block: (MainActivity) -> T): T {
        val ref = AtomicReference<T>()
        val err = AtomicReference<Throwable>()
        InstrumentationRegistry.getInstrumentation().runOnMainSync {
            try {
                ref.set(block(activity))
            } catch (t: Throwable) {
                err.set(t)
            }
        }
        err.get()?.let { throw it }
        return ref.get()
    }

    private fun waitForCoreReady(activity: MainActivity) {
        waitUntil(CORE_TIMEOUT_MS, "ReplicaOverlay LCD must finish layout before interactions") {
            runOnMain(activity) { it.getLcdCenterOnScreenForTest() != null }
        }
        // Give the native core thread a brief moment to complete initial render and dismiss
        // any first-boot "Press a key to continue." disclaimer banner.
        SystemClock.sleep(600)
        pressKey(activity, DMCP_KEY_EXIT)
        SystemClock.sleep(300)
    }

    private fun triggerCommandAsync(activity: MainActivity, commandName: String) {
        runOnMain(activity) { it.executeCommandByNameAsyncForTest(commandName) }
    }

    private fun executeCommandAndWait(activity: MainActivity, commandName: String) {
        val latch = CountDownLatch(1)
        var succeeded = false
        runOnMain(activity) {
            it.executeCommandByNameAsyncForTest(commandName) { ok ->
                succeeded = ok
                latch.countDown()
            }
        }
        assertTrue("Timed out waiting for native command '$commandName'", latch.await(CORE_TIMEOUT_MS, TimeUnit.MILLISECONDS))
        assertTrue("Native command '$commandName' was not found in indexOfItems", succeeded)
    }

    private fun readXRegister(activity: MainActivity): String {
        return runOnMain(activity) { it.getXRegisterForTest() }
    }

    private fun isProgramMode(activity: MainActivity): Boolean {
        return runOnMain(activity) { it.isProgramModeForTest() }
    }

    private fun readLcdChecksum(activity: MainActivity): Long {
        return runOnMain(activity) { it.getLcdPixelChecksumForTest() }
    }

    private fun typeIntegerViaKeys(activity: MainActivity, digits: String) {
        for (ch in digits) {
            val keyCode = checkNotNull(DMCP_DIGIT_KEYS[ch]) { "Unsupported digit '$ch'" }
            pressKey(activity, keyCode)
        }
    }

    private fun pressKey(activity: MainActivity, keyCode: Int) {
        runOnMain(activity) { it.sendKeyForTest(keyCode) }
        SystemClock.sleep(80)
        runOnMain(activity) { it.sendKeyForTest(0) }
    }

    private fun setClipboardText(activity: MainActivity, text: String) {
        runOnMain(activity) {
            val clipboard = it.getSystemService(Context.CLIPBOARD_SERVICE) as ClipboardManager
            clipboard.setPrimaryClip(ClipData.newPlainText("R47Test", text))
        }
    }

    private fun getClipboardText(activity: MainActivity): String {
        return runOnMain(activity) {
            val clipboard = it.getSystemService(Context.CLIPBOARD_SERVICE) as ClipboardManager
            clipboard.primaryClip?.getItemAt(0)?.text?.toString() ?: ""
        }
    }

    private fun injectRealLongPress(x: Float, y: Float, holdMs: Long = 650L) {
        val uiAutomation = InstrumentationRegistry.getInstrumentation().uiAutomation
        val downTime = SystemClock.uptimeMillis()
        val down = MotionEvent.obtain(downTime, downTime, MotionEvent.ACTION_DOWN, x, y, 0).apply {
            source = InputDevice.SOURCE_TOUCHSCREEN
        }
        uiAutomation.injectInputEvent(down, true)
        down.recycle()

        SystemClock.sleep(holdMs)

        val upTime = SystemClock.uptimeMillis()
        val up = MotionEvent.obtain(downTime, upTime, MotionEvent.ACTION_UP, x, y, 0).apply {
            source = InputDevice.SOURCE_TOUCHSCREEN
        }
        uiAutomation.injectInputEvent(up, true)
        up.recycle()
    }

    private fun longPressLcdAndSelectMenuItem(activity: MainActivity, menuItemText: String) {
        val coords = checkNotNull(runOnMain(activity) { it.getLcdCenterOnScreenForTest() }) {
            "LCD screen coordinates unavailable"
        }
        // Real 650ms touch long-press at LCD center (2 IPC events vs 140-step swipe).
        injectRealLongPress(coords[0].toFloat(), coords[1].toFloat(), 650L)

        val item = waitForObject(By.text(menuItemText), UI_TIMEOUT_MS)
        assertNotNull("Expected dialog menu item '$menuItemText' after LCD long-press", item)
        item!!.click()
        SystemClock.sleep(250)
    }

    private fun selectFolderInDocumentsUi(vararg pathSegments: String) {
        waitForDocumentsUiForeground()
        SystemClock.sleep(500)

        // If the first path segment isn't visible yet (e.g. picker opened on Recent), open roots drawer
        // and switch to the primary device storage root.
        if (waitForObject(By.text(pathSegments.first()), 2_500L) == null) {
            val drawerBtn = device.findObject(By.desc(Pattern.compile("Show roots|Open navigation drawer", Pattern.CASE_INSENSITIVE)))
            if (drawerBtn != null) {
                drawerBtn.click()
                val storageRoot = waitForObject(
                    By.text(Pattern.compile("sdk_gphone|Android SDK|Emulator|Internal|AOSP|Pixel", Pattern.CASE_INSENSITIVE)),
                    UI_TIMEOUT_MS,
                )
                assertNotNull("Expected primary storage root in DocumentsUI drawer", storageRoot)
                storageRoot!!.click()
            }
        }

        for (segment in pathSegments) {
            scrollTextIntoViewIfNeeded(segment)
            val folderItem = waitForObject(By.text(segment), UI_TIMEOUT_MS)
            assertNotNull("Expected folder '$segment' in DocumentsUI", folderItem)
            val target = findClickableAncestor(folderItem!!) ?: folderItem
            val bounds = target.visibleBounds
            // Tap the folder card center; retry once if DocumentsUI was still settling.
            device.click(bounds.centerX(), bounds.centerY())
            SystemClock.sleep(700)
            val stillSameCard = device.findObject(By.text(segment))?.visibleBounds
            if (stillSameCard != null && stillSameCard.centerY() == bounds.centerY()) {
                device.click(bounds.centerX(), bounds.centerY())
                SystemClock.sleep(700)
            }
            device.waitForIdle(1_500L)
        }

        val useFolderBtn = waitForObject(
            By.text(Pattern.compile("USE THIS FOLDER", Pattern.CASE_INSENSITIVE)),
            UI_TIMEOUT_MS,
        )
        assertNotNull("Expected 'USE THIS FOLDER' button in DocumentsUI", useFolderBtn)
        useFolderBtn!!.click()

        val allowBtn = waitForObject(
            By.text(Pattern.compile("^ALLOW$", Pattern.CASE_INSENSITIVE)),
            UI_TIMEOUT_MS,
        )
        assertNotNull("Expected 'ALLOW' permission button in DocumentsUI", allowBtn)
        allowBtn!!.click()
        device.waitForIdle(1_500L)
    }

    private fun confirmDocumentsUiSaveButton() {
        waitForDocumentsUiForeground()
        val saveBtn = waitForObject(
            By.text(Pattern.compile("^SAVE$", Pattern.CASE_INSENSITIVE)),
            UI_TIMEOUT_MS,
        )
        assertNotNull("Expected 'SAVE' button in DocumentsUI ACTION_CREATE_DOCUMENT picker", saveBtn)
        saveBtn!!.click()
        waitUntil(UI_TIMEOUT_MS, "DocumentsUI must close after tapping SAVE") {
            !isDocumentsUiForeground()
        }
    }

    private fun selectFileInDocumentsUiAndAssertEnabled(fileName: String) {
        waitForDocumentsUiForeground()

        scrollTextIntoViewIfNeeded(fileName)
        val fileTitle = waitForObject(By.text(fileName), UI_TIMEOUT_MS)
        assertNotNull("Expected '$fileName' to be visible in DocumentsUI picker", fileTitle)

        // Check both the title view and its clickable ancestor row: when DocumentsUI greys out a file
        // due to a MIME filter mismatch (e.g. EXTRA_MIME_TYPES), the row/title is disabled and clicks do nothing.
        val clickableRow = findClickableAncestor(fileTitle!!) ?: fileTitle
        assertTrue(
            "File '$fileName' must be enabled (not greyed out) in DocumentsUI",
            fileTitle.isEnabled && clickableRow.isEnabled,
        )

        clickableRow.click()
        waitUntil(UI_TIMEOUT_MS, "DocumentsUI must close after tapping selectable file '$fileName' (greyed-out files ignore clicks)") {
            !isDocumentsUiForeground()
        }
    }

    private fun scrollTextIntoViewIfNeeded(text: String) {
        if (device.findObject(By.text(text)) != null) {
            return
        }
        try {
            val scrollable = UiScrollable(UiSelector().scrollable(true))
            scrollable.scrollTextIntoView(text)
        } catch (_: Exception) {
            // Best-effort scroll; subsequent wait/assert reports missing element cleanly.
        }
    }

    private fun findClickableAncestor(node: UiObject2): UiObject2? {
        var cur: UiObject2? = node
        var depth = 0
        while (cur != null && depth < 6) {
            if (cur.isClickable) {
                return cur
            }
            cur = cur.parent
            depth++
        }
        return null
    }

    private fun waitForDocumentsUiForeground() {
        waitUntil(UI_TIMEOUT_MS, "Expected system DocumentsUI file picker to open") {
            isDocumentsUiForeground()
        }
    }

    private fun isDocumentsUiForeground(): Boolean {
        val pkg = device.currentPackageName ?: return false
        return pkg.contains("documentsui", ignoreCase = true)
    }

    private fun parseDouble(raw: String): Double {
        return raw.trim().replace(" ", "").removeSuffix(".").toDouble()
    }

    private fun matchesNumber(raw: String, expected: Double, tol: Double = 1e-6): Boolean {
        val parsed = raw.trim().replace(" ", "").removeSuffix(".").toDoubleOrNull() ?: return false
        return abs(parsed - expected) <= tol
    }

    private fun waitUntilOrFalse(timeoutMs: Long, predicate: () -> Boolean): Boolean {
        val deadline = SystemClock.uptimeMillis() + timeoutMs
        while (SystemClock.uptimeMillis() < deadline) {
            if (predicate()) {
                return true
            }
            SystemClock.sleep(200)
        }
        return predicate()
    }

    private fun waitUntil(timeoutMs: Long, message: String, predicate: () -> Boolean) {
        val deadline = SystemClock.uptimeMillis() + timeoutMs
        while (SystemClock.uptimeMillis() < deadline) {
            if (predicate()) {
                return
            }
            SystemClock.sleep(200)
        }
        assertTrue(message, predicate())
    }

    private fun runShell(command: String): String {
        val pfd: ParcelFileDescriptor = InstrumentationRegistry.getInstrumentation()
            .uiAutomation
            .executeShellCommand(command)
        ParcelFileDescriptor.AutoCloseInputStream(pfd).use { input ->
            BufferedReader(InputStreamReader(input)).use { reader ->
                return reader.readText()
            }
        }
    }

    private fun shellDirExists(path: String): Boolean {
        val out = runShell("ls -d $path").trim()
        return out == path
    }

    private fun listShellFiles(dirPath: String): List<String> {
        val out = runShell("ls -1 $dirPath")
        if (out.contains("No such file")) {
            return emptyList()
        }
        return out.lines().map { it.trim() }.filter { it.isNotEmpty() }
    }

    private fun shellFileSize(path: String): Long {
        val out = runShell("stat -c %s $path").trim()
        return out.toLongOrNull() ?: 0L
    }

    private fun writeShellFile(path: String, content: String) {
        // Use externalCacheDir (readable by shell uid 2000; app-private cacheDir is blocked by SELinux).
        val cacheDir = checkNotNull(targetContext.externalCacheDir) { "externalCacheDir unavailable" }
        val tmpFile = File(cacheDir, "e2e_seed_tmp")
        tmpFile.writeText(content, Charsets.UTF_8)
        val cpOut = runShell("cp ${tmpFile.absolutePath} $path").trim()
        tmpFile.delete()
        assertTrue(
            "Failed to seed $path from externalCacheDir (size=${shellFileSize(path)}, cpOut='$cpOut')",
            shellFileSize(path) > 0L,
        )
    }
}
