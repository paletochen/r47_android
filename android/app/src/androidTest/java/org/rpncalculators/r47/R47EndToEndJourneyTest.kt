package org.rpncalculators.r47

import android.content.ClipData
import android.content.ClipboardManager
import android.content.Context
import android.content.Intent
import android.os.Build
import android.os.ParcelFileDescriptor
import android.os.SystemClock
import androidx.test.core.app.ActivityScenario
import androidx.test.ext.junit.runners.AndroidJUnit4
import androidx.test.platform.app.InstrumentationRegistry
import androidx.test.uiautomator.By
import androidx.test.uiautomator.BySelector
import androidx.test.uiautomator.UiDevice
import androidx.test.uiautomator.UiObject2
import androidx.test.uiautomator.UiScrollable
import androidx.test.uiautomator.UiSelector
import androidx.test.uiautomator.Until
import org.junit.Assert.assertEquals
import org.junit.Assert.assertNotNull
import org.junit.Assert.assertNull
import org.junit.Assert.assertTrue
import org.junit.Before
import org.junit.FixMethodOrder
import org.junit.Test
import org.junit.runner.RunWith
import org.junit.runners.MethodSorters
import java.io.BufferedReader
import java.io.File
import java.io.InputStreamReader
import java.util.concurrent.CountDownLatch
import java.util.concurrent.TimeUnit
import java.util.regex.Pattern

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
        private const val MARIO_SCORE_MATRIX =
            "10x2 659 90 659 90 0 80 659 90 0 80 523 90 659 90 784 160 0 120 392 160"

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

    private lateinit var device: UiDevice
    private lateinit var targetContext: Context

    @Before
    fun setUp() {
        val instrumentation = InstrumentationRegistry.getInstrumentation()
        device = UiDevice.getInstance(instrumentation)
        targetContext = instrumentation.targetContext
        // Ensure device screen is awake, unlocked, and clear of cold-boot ANR/system overlays.
        device.wakeUp()
        runShell("wm dismiss-keyguard")
        device.registerWatcher("system_anr_and_overlays") {
            dismissSystemDialogsIfPresent()
        }
        dismissSystemDialogsIfPresent()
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

        ActivityScenario.launch(MainActivity::class.java).use {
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
        }
    }

    @Test
    fun test02_clipboardPasteAndCopyRegistersViaRealLcdLongPress() {
        requireWorkDirectoryConfigured()

        ActivityScenario.launch(MainActivity::class.java).use { scenario ->
            waitForCoreReady(scenario)
            dismissFirstRunDialogIfPresent()

            // 1. Put "123.75" on Android's real system clipboard, then long-press LCD -> Paste to X.
            setClipboardText(scenario, "123.75")
            longPressLcdAndSelectMenuItem(scenario, "Paste to X Register")

            waitUntil(CORE_TIMEOUT_MS, "X register must update to 123.75 after Paste to X") {
                normalizeNumber(readXRegister(scenario)) == "123.75"
            }

            // 2. Clear clipboard, long-press LCD -> Copy X Register, verify clipboard text.
            setClipboardText(scenario, "")
            longPressLcdAndSelectMenuItem(scenario, "Copy X Register")

            waitUntil(UI_TIMEOUT_MS, "Clipboard must receive copied X register value 123.75") {
                normalizeNumber(getClipboardText(scenario)) == "123.75"
            }

            // 3. Long-press LCD -> Copy All Registers, verify snapshot contains X register value.
            setClipboardText(scenario, "")
            longPressLcdAndSelectMenuItem(scenario, "Copy All Registers")

            waitUntil(UI_TIMEOUT_MS, "Clipboard must receive All Registers snapshot containing 123.75") {
                val clip = getClipboardText(scenario)
                clip.contains("X =") && clip.contains("123.75")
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

        ActivityScenario.launch(MainActivity::class.java).use { scenario ->
            waitForCoreReady(scenario)
            dismissFirstRunDialogIfPresent()

            // 1. Put distinctive sentinel value 9876.5 into X register.
            setClipboardText(scenario, "9876.5")
            longPressLcdAndSelectMenuItem(scenario, "Paste to X Register")
            waitUntil(CORE_TIMEOUT_MS, "X register must contain 9876.5 before SAVE") {
                normalizeNumber(readXRegister(scenario)) == "9876.5"
            }

            // 2. Trigger real SAVE -> DocumentsUI ACTION_CREATE_DOCUMENT -> tap SAVE button.
            triggerCommandAsync(scenario, "SAVE")
            confirmDocumentsUiSaveButton()

            waitUntil(UI_TIMEOUT_MS, "R47.sav must be written into SAVFILES via SAF") {
                shellFileSize("$WORK_DIR_SHELL_PATH/SAVFILES/R47.sav") > 100L
            }

            // 3. Clear X to 0 so LOAD restoration is unambiguously verified.
            executeCommandAndWait(scenario, "CLX")
            waitUntil(CORE_TIMEOUT_MS, "X register must be 0 after CLX") {
                normalizeNumber(readXRegister(scenario)) == "0"
            }

            // 4. Trigger real LOAD -> DocumentsUI ACTION_OPEN_DOCUMENT -> verify R47.sav is ENABLED and select it.
            triggerCommandAsync(scenario, "LOAD")
            selectFileInDocumentsUiAndAssertEnabled("R47.sav")

            // 5. Verify calculator state restored X register back to 9876.5.
            waitUntil(CORE_TIMEOUT_MS, "X register must restore to 9876.5 after loading R47.sav via DocumentsUI") {
                normalizeNumber(readXRegister(scenario)) == "9876.5"
            }
        }
    }

    @Test
    fun test04_pasteCopyP47uProgramAndLoadP47ViaRealDocumentsUi() {
        requireWorkDirectoryConfigured()

        // Seed a real 136-byte .p47 binary program in PROGRAMS/ so READP exercises DocumentsUI selection.
        writeShellFile("$WORK_DIR_SHELL_PATH/PROGRAMS/POL.p47", SAMPLE_POL_P47)

        ActivityScenario.launch(MainActivity::class.java).use { scenario ->
            waitForCoreReady(scenario)
            dismissFirstRunDialogIfPresent()

            // Part A: Enter Program Entry Mode (PRGM), paste .p47u from real clipboard, copy back and verify.
            if (!isProgramMode(scenario)) {
                executeCommandAndWait(scenario, "PRGM")
            }
            waitUntil(CORE_TIMEOUT_MS, "Calculator must enter Program Entry Mode (CM_PEM)") {
                isProgramMode(scenario)
            }

            setClipboardText(scenario, SAMPLE_E2E_P47U)
            longPressLcdAndSelectMenuItem(scenario, "Paste & replace existing program")

            // Confirm no Paste Program Error dialog appeared.
            SystemClock.sleep(800)
            val errDialog = device.findObject(By.text("Paste Program Error"))
            assertNull("Pasting valid .p47u program must not show Paste Program Error dialog", errDialog)

            setClipboardText(scenario, "")
            longPressLcdAndSelectMenuItem(scenario, "Copy full program")
            waitUntil(UI_TIMEOUT_MS, "Copied program text must contain LBL 'E2E' and multiplication glyph") {
                val clip = getClipboardText(scenario)
                clip.contains("E2E") && clip.contains("×")
            }

            // Exit PRGM before triggering READP.
            executeCommandAndWait(scenario, "PRGM")
            waitUntil(CORE_TIMEOUT_MS, "Calculator must exit Program Entry Mode") {
                !isProgramMode(scenario)
            }

            // Part B: Trigger real READP -> DocumentsUI ACTION_OPEN_DOCUMENT -> verify POL.p47 is ENABLED and select it.
            triggerCommandAsync(scenario, "READP")
            selectFileInDocumentsUiAndAssertEnabled("POL.p47")

            // Enter PRGM and copy program to verify POL.p47 loaded into calculator program memory.
            SystemClock.sleep(800)
            if (!isProgramMode(scenario)) {
                executeCommandAndWait(scenario, "PRGM")
            }
            waitUntil(CORE_TIMEOUT_MS, "Calculator must enter PRGM after READP") {
                isProgramMode(scenario)
            }

            setClipboardText(scenario, "")
            longPressLcdAndSelectMenuItem(scenario, "Copy full program")
            waitUntil(UI_TIMEOUT_MS, "Loaded POL.p47 program must appear in copied program listing") {
                getClipboardText(scenario).contains("POL")
            }

            // Leave calculator back in normal mode.
            executeCommandAndWait(scenario, "PRGM")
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

        ActivityScenario.launch(MainActivity::class.java).use { scenario ->
            waitForCoreReady(scenario)
            dismissFirstRunDialogIfPresent()

            // Trigger real SNAP -> DocumentsUI ACTION_CREATE_DOCUMENT -> tap SAVE.
            triggerCommandAsync(scenario, "SNAP")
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

            // Verify BMP magic ("BM") and exact monochrome 400x240 file size (12542 bytes).
            assertEquals("400x240 1-bit SNAP BMP must be 12542 bytes", 12542L, shellFileSize(bmpPath))
            val magic = runShell("head -c 2 $bmpPath")
            assertEquals("SNAP BMP must begin with 'BM'", "BM", magic)
        }
    }

    @Test
    fun test06_pictureInPictureModeEnterAndReturn() {
        requireWorkDirectoryConfigured()

        ActivityScenario.launch(MainActivity::class.java).use { scenario ->
            waitForCoreReady(scenario)
            dismissFirstRunDialogIfPresent()

            if (Build.VERSION.SDK_INT < Build.VERSION_CODES.O) {
                return
            }

            // 1. Long-press real LCD -> tap "Enter PiP Mode".
            longPressLcdAndSelectMenuItem(scenario, "Enter PiP Mode")

            // 2. Verify MainActivity & ReplicaOverlay actually transitioned into Picture-in-Picture mode.
            waitUntil(UI_TIMEOUT_MS, "MainActivity must enter Picture-in-Picture mode") {
                var inPip = false
                scenario.onActivity { activity ->
                    inPip = activity.isInPictureInPictureMode && activity.isPiPModeForTest()
                }
                inPip
            }

            // Confirm live rendering stays alive in PiP without crashing.
            SystemClock.sleep(600)
            var checksumInPip = 0L
            scenario.onActivity { activity ->
                checksumInPip = activity.getLcdPixelChecksumForTest()
            }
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
                var inPip = true
                scenario.onActivity { activity ->
                    inPip = activity.isInPictureInPictureMode || activity.isPiPModeForTest()
                }
                !inPip
            }
        }
    }

    @Test
    fun test07_audioVolumeAdjustAndBuzzSound() {
        requireWorkDirectoryConfigured()

        ActivityScenario.launch(MainActivity::class.java).use { scenario ->
            waitForCoreReady(scenario)
            dismissFirstRunDialogIfPresent()

            // Ensure beeper is enabled at a mid-range volume so both VOL+ and VOL- move cleanly.
            val prefs = targetContext.getSharedPreferences(SlotStore.APP_PREFS_NAME, Context.MODE_PRIVATE)
            prefs.edit()
                .putBoolean("beeper_enabled", true)
                .putInt("beeper_volume", 45)
                .commit()
            AudioEngine.updateSettings(enabled = true, volume = 45)
            AudioEngine.resetToneTelemetryForTest()

            // 1. Read initial step with VOL#, increase with VOL+, verify volume + persisted pref + feedback tone.
            executeCommandAndWait(scenario, "VOL#")
            val initialStep = normalizeNumber(readXRegister(scenario)).toInt()
            val initialPct = AudioEngine.getBeeperVolume()

            executeCommandAndWait(scenario, "VOL+")
            executeCommandAndWait(scenario, "VOL#")
            val upStep = normalizeNumber(readXRegister(scenario)).toInt()
            assertEquals("VOL+ must increment volume step by 1", initialStep + 1, upStep)
            assertTrue("VOL+ must increase AudioEngine volume percent", AudioEngine.getBeeperVolume() > initialPct)
            assertEquals(
                "VOL+ must persist updated volume in SharedPreferences",
                AudioEngine.getBeeperVolume(),
                prefs.getInt("beeper_volume", -1),
            )
            assertTrue("VOL+ must emit audible feedback tone", AudioEngine.getTonesQueuedCountForTest() >= 1)

            // 2. Decrease back with VOL-, verify step returns to initialStep.
            executeCommandAndWait(scenario, "VOL-")
            executeCommandAndWait(scenario, "VOL#")
            val downStep = normalizeNumber(readXRegister(scenario)).toInt()
            assertEquals("VOL- must decrement volume step back to initial value", initialStep, downStep)

            // 3. Play a specific tone with BUZZ (Y = 880 Hz, X = 120 ms) and verify AudioEngine renders it.
            AudioEngine.resetToneTelemetryForTest()
            setClipboardText(scenario, "880")
            longPressLcdAndSelectMenuItem(scenario, "Paste to X Register")
            waitUntil(CORE_TIMEOUT_MS, "X must hold 880 before ENTER") {
                normalizeNumber(readXRegister(scenario)) == "880"
            }
            executeCommandAndWait(scenario, "ENTER")
            setClipboardText(scenario, "120")
            longPressLcdAndSelectMenuItem(scenario, "Paste to X Register")
            waitUntil(CORE_TIMEOUT_MS, "X must hold 120 ms duration before BUZZ") {
                normalizeNumber(readXRegister(scenario)) == "120"
            }

            executeCommandAndWait(scenario, "BUZZ")
            waitUntil(UI_TIMEOUT_MS, "AudioEngine must render BUZZ tone to AudioTrack") {
                AudioEngine.getTonesQueuedCountForTest() >= 1 && AudioEngine.getTonesRenderedCountForTest() >= 1
            }
            assertEquals("BUZZ must dispatch 880 Hz tone to AudioEngine", 880, AudioEngine.getLastFrequencyHzForTest())
        }
    }

    @Test
    fun test08_playMarioSongScoreMatrix() {
        requireWorkDirectoryConfigured()

        ActivityScenario.launch(MainActivity::class.java).use { scenario ->
            waitForCoreReady(scenario)
            dismissFirstRunDialogIfPresent()

            AudioEngine.updateSettings(enabled = true, volume = 50)
            AudioEngine.resetToneTelemetryForTest()

            // 1. Load standalone PLAY X runner into program memory via CM_PEM clipboard paste.
            if (!isProgramMode(scenario)) {
                executeCommandAndWait(scenario, "PRGM")
            }
            waitUntil(CORE_TIMEOUT_MS, "Must enter PRGM to paste Mario PLAY runner") {
                isProgramMode(scenario)
            }
            setClipboardText(scenario, SAMPLE_MARIO_PLAY_P47U)
            longPressLcdAndSelectMenuItem(scenario, "Paste & replace existing program")
            SystemClock.sleep(500)
            assertNull("Mario PLAY runner must paste cleanly", device.findObject(By.text("Paste Program Error")))

            executeCommandAndWait(scenario, "PRGM")
            waitUntil(CORE_TIMEOUT_MS, "Must exit PRGM before pasting Mario score matrix") {
                !isProgramMode(scenario)
            }

            // 2. Paste the 10x2 Super Mario Bros score matrix into Register X via real LCD long-press.
            setClipboardText(scenario, MARIO_SCORE_MATRIX)
            longPressLcdAndSelectMenuItem(scenario, "Paste to X Register")
            waitUntil(CORE_TIMEOUT_MS, "X register must contain the pasted 10x2 Mario score matrix") {
                readXRegister(scenario).contains("659")
            }

            // 3. Execute R/S (runs PLAY X across all 10 rows of the Mario motif) and verify multi-note audio playback.
            AudioEngine.resetToneTelemetryForTest()
            executeCommandAndWait(scenario, "R/S")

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

        ActivityScenario.launch(MainActivity::class.java).use { scenario ->
            waitForCoreReady(scenario)
            dismissFirstRunDialogIfPresent()

            // 1. Paste upstream SPIRALk.p47u graphics app via real CM_PEM clipboard paste.
            if (!isProgramMode(scenario)) {
                executeCommandAndWait(scenario, "PRGM")
            }
            waitUntil(CORE_TIMEOUT_MS, "Must enter PRGM to paste SPIRALk") {
                isProgramMode(scenario)
            }
            setClipboardText(scenario, SAMPLE_SPIRALK_P47U)
            longPressLcdAndSelectMenuItem(scenario, "Paste & replace existing program")
            SystemClock.sleep(600)
            assertNull("SPIRALk.p47u must compile without Paste Program Error", device.findObject(By.text("Paste Program Error")))

            executeCommandAndWait(scenario, "PRGM")
            waitUntil(CORE_TIMEOUT_MS, "Must exit PRGM before launching SPIRALk") {
                !isProgramMode(scenario)
            }

            // 2. Capture baseline LCD checksum, then run SPIRALk asynchronously (R/S).
            val observedChecksums = LinkedHashSet<Long>()
            observedChecksums.add(readLcdChecksum(scenario))
            triggerCommandAsync(scenario, "R/S")

            // Sample live LCD updates for 4 seconds as SPIRALk clears LCD and plots spiral points.
            val sampleEnd = SystemClock.uptimeMillis() + 4_000L
            while (SystemClock.uptimeMillis() < sampleEnd) {
                observedChecksums.add(readLcdChecksum(scenario))
                SystemClock.sleep(250)
            }

            assertTrue(
                "SPIRALk must actively redraw the LCD with spiral graphics (observed ${observedChecksums.size} distinct frames)",
                observedChecksums.size >= 3,
            )

            // 3. Press EXIT to terminate SPIRALk / PAUSE 99 and verify calculator remains responsive.
            pressKey(scenario, DMCP_KEY_EXIT)
            SystemClock.sleep(400)
            pressKey(scenario, DMCP_KEY_EXIT)
            SystemClock.sleep(400)

            executeCommandAndWait(scenario, "CLX")
            waitUntil(CORE_TIMEOUT_MS, "Calculator must remain responsive to CLX after exiting SPIRALk") {
                normalizeNumber(readXRegister(scenario)) == "0"
            }
        }
    }

    @Test
    fun test10_continuousScreenRefreshFactorsStressAndExit() {
        requireWorkDirectoryConfigured()

        ActivityScenario.launch(MainActivity::class.java).use { scenario ->
            waitForCoreReady(scenario)
            dismissFirstRunDialogIfPresent()

            // 1. Type 2 ENTER 325 y^x 1 - via real keypad keys so operands stay exact LongIntegers
            // (= 2^325 - 1, a 98-digit integer required by FACTORS).
            executeCommandAndWait(scenario, "CLX")

            typeIntegerViaKeys(scenario, "2")
            pressKey(scenario, DMCP_KEY_ENTER)
            waitUntil(CORE_TIMEOUT_MS, "X must equal 2") { normalizeNumber(readXRegister(scenario)) == "2" }

            typeIntegerViaKeys(scenario, "325")
            executeCommandAndWait(scenario, "y^x")

            typeIntegerViaKeys(scenario, "1")
            executeCommandAndWait(scenario, "-")
            waitUntil(CORE_TIMEOUT_MS, "X must equal 2^325 - 1 (starts with 68351585149469)") {
                val x = readXRegister(scenario).replace(" ", "")
                x.startsWith("68351585149469") && x.endsWith("6781970431")
            }

            // 2. Launch FACTORS asynchronously and let it hammer the core for 10 seconds while
            // verifying the UI thread stays responsive and live LCD frames keep updating.
            val factorsFinished = CountDownLatch(1)
            val observedChecksums = LinkedHashSet<Long>()
            observedChecksums.add(readLcdChecksum(scenario))

            scenario.onActivity { activity ->
                activity.executeCommandByNameAsyncForTest("FACTORS") {
                    factorsFinished.countDown()
                }
            }

            val stressDeadline = SystemClock.uptimeMillis() + 10_000L
            var responsivePolls = 0
            while (SystemClock.uptimeMillis() < stressDeadline) {
                observedChecksums.add(readLcdChecksum(scenario))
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

            // 3. Press EXIT to abort FACTORS cleanly and verify zero deadlock.
            pressKey(scenario, DMCP_KEY_EXIT)
            assertTrue(
                "FACTORS must abort promptly when EXIT is pressed",
                factorsFinished.await(CORE_TIMEOUT_MS, TimeUnit.MILLISECONDS),
            )

            // Verify calculator immediately processes new commands after aborting FACTORS.
            executeCommandAndWait(scenario, "CLX")
            waitUntil(CORE_TIMEOUT_MS, "Calculator must respond cleanly to CLX after exiting FACTORS") {
                normalizeNumber(readXRegister(scenario)) == "0"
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
        var dismissed = false
        // 1. System ANR / crash dialogs (e.g. "Pixel Launcher isn't responding" on cold emulator boot).
        val anrOrCrash = device.findObject(By.textContains("isn't responding"))
            ?: device.findObject(By.textContains("keeps stopping"))
            ?: device.findObject(By.res("android:id/aerr_close"))
        if (anrOrCrash != null) {
            val closeBtn = device.findObject(By.res("android:id/aerr_close"))
                ?: device.findObject(By.text(Pattern.compile("^Close app$", Pattern.CASE_INSENSITIVE)))
                ?: device.findObject(By.res("android:id/aerr_wait"))
                ?: device.findObject(By.text(Pattern.compile("^Wait$", Pattern.CASE_INSENSITIVE)))
            if (closeBtn != null) {
                closeBtn.click()
                device.waitForIdle()
                dismissed = true
            }
        }
        // 2. Immersive fullscreen confirmation ("Viewing full screen" -> "Got it").
        val gotItBtn = device.findObject(By.text(Pattern.compile("^Got it$", Pattern.CASE_INSENSITIVE)))
        if (gotItBtn != null) {
            gotItBtn.click()
            device.waitForIdle()
            dismissed = true
        }
        return dismissed
    }

    private fun waitForObject(selector: BySelector, timeoutMs: Long = UI_TIMEOUT_MS): UiObject2? {
        val deadline = SystemClock.uptimeMillis() + timeoutMs
        while (SystemClock.uptimeMillis() < deadline) {
            val found = device.findObject(selector)
            if (found != null) {
                return found
            }
            if (dismissSystemDialogsIfPresent()) {
                val afterDismiss = device.findObject(selector)
                if (afterDismiss != null) {
                    return afterDismiss
                }
            }
            SystemClock.sleep(200)
        }
        return device.findObject(selector)
    }

    private fun dismissFirstRunDialogIfPresent() {
        dismissSystemDialogsIfPresent()
        val laterBtn = device.findObject(By.text(Pattern.compile("^Later$", Pattern.CASE_INSENSITIVE)))
        if (laterBtn != null) {
            laterBtn.click()
            device.waitForIdle()
        }
    }

    private fun waitForCoreReady(scenario: ActivityScenario<MainActivity>) {
        waitUntil(CORE_TIMEOUT_MS, "ReplicaOverlay LCD must finish layout before interactions") {
            var ready = false
            scenario.onActivity { activity ->
                ready = activity.getLcdCenterOnScreenForTest() != null
            }
            ready
        }
        // Give the native core thread a brief moment to complete initial render and dismiss
        // any first-boot "Press a key to continue." disclaimer banner.
        SystemClock.sleep(600)
        pressKey(scenario, DMCP_KEY_EXIT)
        SystemClock.sleep(300)
    }

    private fun triggerCommandAsync(scenario: ActivityScenario<MainActivity>, commandName: String) {
        scenario.onActivity { activity ->
            activity.executeCommandByNameAsyncForTest(commandName)
        }
    }

    private fun executeCommandAndWait(scenario: ActivityScenario<MainActivity>, commandName: String) {
        val latch = CountDownLatch(1)
        var succeeded = false
        scenario.onActivity { activity ->
            activity.executeCommandByNameAsyncForTest(commandName) { ok ->
                succeeded = ok
                latch.countDown()
            }
        }
        assertTrue("Timed out waiting for native command '$commandName'", latch.await(CORE_TIMEOUT_MS, TimeUnit.MILLISECONDS))
        assertTrue("Native command '$commandName' was not found in indexOfItems", succeeded)
    }

    private fun readXRegister(scenario: ActivityScenario<MainActivity>): String {
        var value = ""
        scenario.onActivity { activity ->
            value = activity.getXRegisterForTest()
        }
        return value
    }

    private fun isProgramMode(scenario: ActivityScenario<MainActivity>): Boolean {
        var pem = false
        scenario.onActivity { activity ->
            pem = activity.isProgramModeForTest()
        }
        return pem
    }

    private fun readLcdChecksum(scenario: ActivityScenario<MainActivity>): Long {
        var checksum = 0L
        scenario.onActivity { activity ->
            checksum = activity.getLcdPixelChecksumForTest()
        }
        return checksum
    }

    private fun typeIntegerViaKeys(scenario: ActivityScenario<MainActivity>, digits: String) {
        for (ch in digits) {
            val keyCode = checkNotNull(DMCP_DIGIT_KEYS[ch]) { "Unsupported digit '$ch'" }
            pressKey(scenario, keyCode)
        }
    }

    private fun pressKey(scenario: ActivityScenario<MainActivity>, keyCode: Int) {
        scenario.onActivity { activity ->
            activity.sendKeyForTest(keyCode)
        }
        SystemClock.sleep(80)
        scenario.onActivity { activity ->
            activity.sendKeyForTest(0)
        }
    }

    private fun setClipboardText(scenario: ActivityScenario<MainActivity>, text: String) {
        scenario.onActivity { activity ->
            val clipboard = activity.getSystemService(Context.CLIPBOARD_SERVICE) as ClipboardManager
            clipboard.setPrimaryClip(ClipData.newPlainText("R47Test", text))
        }
    }

    private fun getClipboardText(scenario: ActivityScenario<MainActivity>): String {
        var text = ""
        scenario.onActivity { activity ->
            val clipboard = activity.getSystemService(Context.CLIPBOARD_SERVICE) as ClipboardManager
            text = clipboard.primaryClip?.getItemAt(0)?.text?.toString() ?: ""
        }
        return text
    }

    private fun longPressLcdAndSelectMenuItem(scenario: ActivityScenario<MainActivity>, menuItemText: String) {
        var center: IntArray? = null
        scenario.onActivity { activity ->
            center = activity.getLcdCenterOnScreenForTest()
        }
        val coords = checkNotNull(center) { "LCD screen coordinates unavailable" }
        // Real touch long-press (> 600ms) at LCD center to trigger DisplayActionController dialog.
        dismissSystemDialogsIfPresent()
        device.swipe(coords[0], coords[1], coords[0], coords[1], 140)

        val item = waitForObject(By.text(menuItemText), UI_TIMEOUT_MS)
        assertNotNull("Expected dialog menu item '$menuItemText' after LCD long-press", item)
        item!!.click()
        device.waitForIdle()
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
            device.waitForIdle()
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
        device.waitForIdle()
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

    private fun normalizeNumber(raw: String): String {
        return raw.trim().removeSuffix(".")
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
