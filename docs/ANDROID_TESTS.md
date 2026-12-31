# R47 Android Automated Test Suite & Invariants Catalog

This document catalogs all automated regression and invariant tests implemented for the Android port of R47/C47. Run these tests before any commit, push, or upstream merge to verify that all Android-specific enhancements, hardware bridges, and UI integrations function as intended.

---

## 1. Quick Start: Running Tests

To run the complete verification suite (both Native C Invariants and Kotlin Unit Tests):

```bash
./test_android.sh
```

To run individual suites:

- **Native C Invariants:**
  ```bash
  make -C tests/android clean && make -C tests/android
  ```

- **Android Kotlin Unit Tests:**
  ```bash
  cd android && ./gradlew testDebugUnitTest
  ```

---

## 2. Test Catalog for Inspiration

### Part A: Native C Invariant Tests (`tests/android/test_android_invariants.c`)

| # | Test Name | Target Features / Invariants Tested | Purpose / Regression Guard |
|---|---|---|---|
| **1** | `test_menu_item_availability_android` | `ITM_VOL`, `ITM_VOLPLUS`, `ITM_VOLMINUS`, `ITM_VOLQ`, `ITM_BATT`, `ITM_DISK`, `ITM_BUZZ`, `ITM_PLAY`, `ITM_SAVEAUT`, `ITM_ACTUSB` | Verifies that Android-enabled hardware functions are not struck out or blocked by upstream `PC_BUILD` checks in `items.c` (`itemNotAvail` / `itemERRTIVal`). |
| **2** | `test_saf_default_filenames_and_categories` | `EXPreg`, `IMPORTr`, `EXPstk`, `EXPltr`, `EXPnrg`, `EXPxfnx`, `SAVE`, `LOAD`, `READP`, `WRITEP` | Verifies that file operations default to clean names (`data.d47`, `state.s47`) without scratchpad contamination from `_decodeNumeral`, and route to correct SAF subfolder categories (`4` for DATA, `0` for STATE). |
| **3** | `test_snap_screenshot_bmp_format` | `SNAP`, monochrome 1-bit BMP generation | Verifies SNAP timestamp filename format (`SNAP_YYYYMMDD_HHMMSS.bmp`), correct 24-character length, BMP file size header calculations, and 400x240 screen dimensions. |
| **4** | `test_copy_x_register_conversions` | Copy X / All Registers, `ascii_clean`, `trimTrailingRadix`, `androidRegisterClipboardBytes`, `getXRegisterString`, `getAllRegistersString`, `dtUnitReal34` | Verifies translation of calculator UTF-8 glyphs into standard ASCII, trailing radix stripping, null RAM safety, polar complex copy, `dtUnitReal34` `<real>_<unit>` formatting, all 28 statistical sums (`SR00`..`SR27`), dynamic `androidRegisterClipboardBytes` sizing for `50x50` real and `40x40` complex matrices, and untruncated `>70 KB` heap-allocated clipboard output in both `getXRegisterString` and `getAllRegistersString`. |
| **5** | `test_printer_ir_virtual_output` | Virtual Thermal IR Printer, `sendByteIR`, `PRN_XFN` | Verifies line buffering in `hal/print_ir.c` (output dispatched upon `\n`), and checks that the extended register printing constant `PRN_XFN` (item 2694) is defined. |
| **6** | `test_audio_and_volume_bridge` | Beeper volume keys, `_Buzz`, `audioTone`, `FLAG_QUIET` | Verifies volume boundary clamping (0..11), step increments/decrements, frequency bounds (<=20 kHz), duration clamping (<=2000 ms), and silence under `FLAG_QUIET`. |
| **7** | `test_matrix_show_10x10_screen_fit` | Matrix `f-SHOW`, `OPTION_MX_SHOW`, dynamic font scaling | Verifies that `OPTION_MX_SHOW` is enabled, user display format stashing variables exist, and 10 rows fit completely within the 240px LCD canvas using the reduced 19px font height. |
| **8** | `test_softmenu_rendering_bitblt24` | Softmenu grid rendering, `bitblt24`, `BLT_OR`, `BLT_SET` | Verifies bitblt raster logic: ensures border bitmasks are preserved under `BLT_OR` even when `fill == BLT_SET`, preventing disappearance of softkey outlines. |
| **9** | `test_state_save_and_restore_commands` | `SAVEAUT`, `LOAD`, `SAVE`, `LOADST`, `SAVEST`, `READP`, `WRITEP`, `XPORTP` | Verifies that all state save/load and program transfer commands are active and mapped to valid execution functions. |
| **10** | `test_execution_yielding_hooks` | Program execution (`Spiralk`, `FACTORs`), `yieldToAndroid` | Verifies that non-blocking execution yield hooks execute cleanly and recursive `screenMutex` unlocks permit the Android UI thread to acquire the lock and refresh the screen during long computations. |
| **11** | `test_dmcp_key_queue_invariants` | `hal/keys.c` DMCP key FIFO queue, `wait_for_key_release`, `sys_sleep`, `sys_delay`, `sys_timer_start`, shutdown wakeup | Directly links and verifies production `hal/keys.c` key-ID parsing/formatting, 63-press + 1-release FIFO capacity, `keyPopForMainLoop` vs `key_pop` isolation (including during shutdown), `wait_for_key_release`, `sys_sleep` timer clamping, `sys_delay` slicing, recursive `screenMutex` unwinding, and post-drain `key_empty` shutdown termination. |
| **12** | `test_power_off_and_system_exit_invariants` | `fnOff` (`f-shift EXIT` / `OFF`), `backToSystem` (`SYSTEM`), `handlePendingPowerOffLocked`, `keyDispatchNow`, `dispatchTouchKeyGesture` / `dispatchSimKeyGesture` | Compiles upstream `fnOff` (`src/c47/calcMode.c`) and `backToSystem` (`src/c47/config.c`) against production `hal/keys.c` and `hal/lcd.c`, verifying flag clearing (`STAT_PGM_END`, `STAT_SUSPENDED`, `STAT_OFF`, `backToDMCP`), `keyDispatchNow` immediate stop and FIFO/ring-buffer flush on `OFF`, cross-source gesture rollover and invalid-keycode release, state persistence via `saveCalc`, single-shot `triggerQuit` idempotency, and external `notifyCoreShutdownRequested` isolation. |
| **13** | `test_lcd_pixel_mutex_concurrency_under_locked_screen_mutex` | `hal/lcd.c` `lcdPixelMutex`, `copyDirtyDisplayPixels`, `setLcdColors`, `lcd_refresh_lines`, UI-thread `screenMutex` trylock | Links production `hal/lcd.c` against a multi-threaded `pthread` harness owning `screenMutex` continuously for ~80 ms (simulating `FACTORS`), verifying `<5 ms` `EBUSY` trylock latency, live tear-free 96,000-pixel frame delivery via `copyDirtyDisplayPixels`, race-free `setLcdColors` palette remapping (including `LCD_write_line` overlays), and `lcd_refresh_lines` row bounds clamping. |
| **14** | `test_battery_and_disk_info` | `BATT`, `BATT#`, `DISK`, `TI_DISK_INFO`, `TI_AER`, `TI_USB_MODE_ONLY`, `TI_DAY_OF_WEEK_42`, `EXTRA_FILE_CHECKS` | Verifies that battery voltage and disk storage temporary info screens execute without crashing or null pointer dereferences, `TI_DISK_INFO` (`254`) is assigned consistently across core and HAL units, `TI_DISK_INFO` stays above upstream `TI_AER`, `TI_USB_MODE_ONLY`, and `TI_DAY_OF_WEEK_42`, and `EXTRA_FILE_CHECKS` stays enabled (`1`) on Android builds. |
| **15** | `test_pip_mode_invariants` | Picture-in-Picture (PiP) window geometry | Verifies that the PiP aspect ratio in `MainActivity.kt` (`Rational(4860, 2667)` ~1.82) precisely matches the R47 hardware bezel ratio. |
| **16** | `test_r47_last_key_code_mapping` | `lastKeyCode`, `KEY?`, R47 layout keycode parity | Verifies that `setLastKeyCode` maps R47 key layout indices (UP=23, DOWN=28, SHIFT=11, COS=18, +/-=16, E=15) to standard HP-42S/DM42 keycodes (UP=51, DOWN=61), ensuring HP-42S programs (e.g. Almanac) correctly navigate views without premature termination. |
| **17** | `test_program_copy_and_line_stripping` | `CM_PEM` program copy/paste, `stripProgramLinePrefix`, `parseAndPasteProgram` | Verifies stripping of numbered step prefixes and two-pass compilation of RPN program text into bytecode. |
| **18** | `test_c47_character_set_conversion_and_math_ops` | C47 UTF-8 glyphs, RTF unwrapping, 105 `.p47u`/`.txt` + 84 `.rtf` programs | Verifies byte-level round-trip compilation and glyph parity across the repository's RPN program corpus (`res/PROGRAMS`, `res/PROGRAMS/ALMA47`, `res/PROGRAMS/tvm`, and `PROGRAMS`). |
| **19** | `test_rejig_aliases_and_insertion_shift` | `rejig` aliases (`TICKS`, `CLV`, `DIE`, `⎙`), `PTP_DISABLED` rejection, `parseAndPasteProgram` insertion shift | Verifies exact bytecode compilation of `rejig` aliases, rejection of non-programmable printer prefixes, and `PROT_NONE` guard-page bounds safety during mid-memory program insertion. |
| **20** | `test_matrix_paste_block_bounds` | `isMatrixBlockCountValid`, `tryPasteMatrix`, `ERROR_NOT_ENOUGH_MEMORY_FOR_NEW_MATRIX` | Verifies rejection of zero dimensions, dimensions outside the 12-bit `1..4095` bound (including `4096x1`, `1x4096`, and `1UL << 32` 64-bit wraparound inputs), real matrix bounds (`4095x4` valid vs `4095x5` and `200x200` invalid), complex matrix bounds (`4095x2` valid vs `4095x3` and `91x91` invalid), signed non-matrix text (`-2x3`), and `FLAG_ASLIFT` / `mtag` handling. |
| **21** | `test_program_long_literals_and_glyph_clamping` | `parseAndPasteProgram`, `normalizeProgramText`, `STRING_LONG_INTEGER`, `STRING_REAL34`, `STRING_LABEL_VARIABLE` | Verifies compilation of 255-digit `STRING_LONG_INTEGER` literals (including `>2000`-byte RTF `\u8200?` lines), 255-character `STRING_REAL34` scientific literals (`1e555...`, decoded `1.e555...`, and `>5000`-byte RTF `\super` lines), and C47 1-or-2-byte glyph-boundary clamping up to 255 bytes without splitting a 2-byte glyph. |
| **22** | `test_program_short_integer_base_validation` | `tryParseShortIntegerLiteral`, `parseHashShortIntBase`, `stripProgramComment`, `STRING_SHORT_INTEGER` | Verifies short-integer base `2..16` validation across numeric `#base`, single-token and multi-token `#b/#B/#o/#O/#d/#D/#h/#H`, UTF-8/C47 subscript bases (including hex-leading `FF₁₆`), and RTF circled bases, per-base digit checking (`FF#2`, `89#8`), uppercase hex storage for `decodeLiteral`, UTF-8-safe error truncation, `>127`-digit and `2^32 + 16` wraparound refusal (including `000₀` and `#16`), and command-collision guards (`#B`, `DF#`, `c₁`, `c₂`, `3STOZ₉₆`). |
| **23** | `test_programmable_readp_importr_and_path_bounds` | `hal/io.c`, `ioFileOpen`, `openProgramDrivenReadFile`, `isSafeProgramFileStem`, `formatProgramDefaultName`, `copyBoundedC47GlyphPrefix`, `create_dir`, `set_android_base_path` | Verifies programmable `READP` (`ioPathLoadProgram`) and `IMPORTr` (`ioPathRegImport`) during `PGM_RUNNING`: direct SAF fd resolution (`ANDROID_DIR_PROGRAMS`/`ANDROID_DIR_DATA`), relative subfolder stems (`ALMA47/ALMA47` via both SAF and local storage fallback), internal storage fallback, `fdopen` failure cleanup (`EBADF`, no fallback), `FILE_ERROR` without launching SAF when missing, C47 glyph-to-UTF-8 conversion (`TRI` + `STD_MEASURED_ANGLE` -> `TRI∡.p47`/`TRI∡.d47`), refusal of non-string/NULL `REGISTER_X`, lone trailing high-bit bytes, crafted 2-byte unsafe separators/control bytes, traversal/absolute/double-slash/trailing-slash/over-deep/backslash/control stems, guard-page-backed `>= MAX_STRING_BYTE_LENGTH` stems, and `>251`-byte stems, interactive `PGM_STOPPED` SAF picker routing, UTF-8-valid glyph-bounded `defaultName` truncation (including `STD_ELLIPSIS` across byte 240) without stack overflow, and falsifiable 1024-byte `create_dir` and 512-byte `set_android_base_path` bounds. |
| **24** | `test_program_compilation_readp_delp_importr_xsd` | `parseAndPasteProgram`, `ITM_DELP`, `ITM_READP`, `ITM_IMPREGS`, `ITM_XSDIGS`, `ITM_GETXSDIGS`, `ITM_PCHPR`, `ITM_PCMG`, `ITM_PCAER`, `ITM_USBSND`, `ITM_USBRCV`, `ITM_SET_USBMOD`, `ITM_GET_USBMOD`, `ITM_VERS`, `ITM_42HMSPLUS`, `ITM_42HMSSUB`, `ITM_42DATEPLUS`, `ITM_42DDAYS`, `ITM_42DOW`, `ITM_UNIT`, `ITM_PLTFCNS`, `ITM_STRINGQ`, `ITM_LASTT`, `ITM_XCIRC`, `ITM_INC`, `ITM_UBASE`, `ITM_UBASE_FROM`, `ITM_UVAL`, `ITM_UNITCONV`, `ITM_TOUNIT`, `ITM_UFACT`, `ITM_UNITOP`, `ITM_UNITPFX`, `ITM_CSOLVE`, `ITM_DELPALL`, `ITM_SERCON`, `ITM_GRFRHS`, `ITM_UCOMB`, `ITM_UCNST`, `ITM_UENTRY` | Verifies item programmability and exact PRGM bytecode emission for `DELP 'MYLBL'`, `DELP 01`, `DELP A`, `DELP ->02`, `READP`, `IMPORTr`, big-endian `XSD 50`/`XSD 1000`, `XSD ->01`, `XSD#`, `%HPR`, `%MG`, `%AER`, `S.SEND 02`, `S.RCV 03`, `S.MOD`, `S.MOD#`, `VERS`, `42HMS+`, `42HMS-`, `42DATE+`, `42DDAYS`, `42DOW`, symbolic renamed/legacy aliases (`UNIT`/`PFX`, `PLTFCNS`/`PLFUNC`, `STRING?`, `LASTT?`, `xhat`, `INC`), Unit Algebra commands (`UVAL`, `CONVERT`, `UFACT`, `UNIT.OP`, `UNIT.PFX`), and `CSOLVE 01`/`CSOLVE 'Z'`, plus refusal of missing operands and non-programmable `DELPALL`, `S.CON`, `GRFRHS`, `UCOMB`, `UCNST`, and `UENTRY`. |
| **25** | `test_alpha_keyboard_active_mode_parity` | `isAndroidAlphaKeyboardActive`, `CATALOG_MVAR`, `CM_EIM`, `CM_AIM`, `CM_NIM`, `CM_PEM`, `CM_ASSIGN`, `tam.alpha`, `inNimUnitPart` | Verifies Android keypad alpha-keycap mode parity against core key dispatch (`keyboard.c`) and simulator GUI transitions (`calcMode.c`): normal keycaps in `CM_NORMAL`/`CM_NIM` with `CATALOG_MVAR` (EQN subfunctions `fsolve`/Solver, Grapher, `∫f`, 1st/2nd derivatives, `MVAR`) and numeric TAM, and alpha keycaps in `CM_AIM`, `CM_EIM`, `inNimUnitPart()` (typing a unit onto a number in `CM_NIM`/`CM_PEM`), searchable catalogs outside `CM_NIM`, `tam.alpha`, `CM_PEM` with `FLAG_ALPHA`, and `CM_ASSIGN` from `CM_AIM`/`CM_EIM`. |


---

### Part B: Kotlin Unit Tests (`android/app/src/test/java/org/rpncalculators/r47/`)

| Test Class | Test Method | Target Features / Invariants Tested |
|---|---|---|
| `DisplayActionControllerTest` | `testEnterPiPCallback` | Verifies that clicking the PiP button triggers the `onEnterPipRequested` callback. |
| `DisplayActionControllerTest` | `testCopyXRegisterAction` | Verifies that Copy X queues the native action, retrieves the formatted register string, and copies to clipboard. |
| `DisplayActionControllerTest` | `testCopyAllRegistersAction` | Verifies that Copy All Registers queues the native action and retrieves the multi-register text snapshot. |
| `DisplayActionControllerTest` | `testPasteNumberMapping` | Verifies that pasted text with complex components ('i', 'j', decimal points, signs) is translated into calculator keypad strokes. |
| `WorkDirectoryCategoryTest` | `testSubfolderCategories` | Verifies SAF subfolder category integer-to-path mapping: `0: STATE`, `1: PROGRAMS`, `2: SAVFILES`, `3: SCREENS`, `4: DATA`, `5: PRINT`. |
| `WorkDirectoryCategoryTest` | `testAutoSaveFilePriorities` | Verifies that `R47auto.sav` takes precedence over legacy `C47auto.sav` when auto-loading state from `SAVFILES/`. |
| `WorkDirectoryCategoryTest` | `testFormatDisplayPath` | Verifies that display paths are formatted cleanly for user presentation without trailing slashes. |
| `WorkDirectoryCategoryTest` | `testParseSafeRelativeSegments` | Verifies safe relative subfolder path parsing (`ALMA47/ALMA47.p47`) and refusal of dot-traversal, absolute, trailing/double-slash, over-deep, backslash, and control-byte paths. |
| `BundledProgramsManagerTest` | `testParseMetadataValidAndInvalid` / `testReadBundleMetadataFromZipStream` / `testParseEntryTargetRoutesAndBlocksZipSlip` / `testMimeTypesAvoidAppendingTxtToP47u` / `testResolveStatusAndSummaries` | Verifies offline `upstream_programs_bundle.zip` metadata parsing, Zip Slip refusal, `PROGRAMS/` and `DATA/` target routing, MIME types (avoiding SAF `.txt` suffix corruption on `.p47u`), and Settings install/update status resolution. |
| `StorageAccessCoordinatorTest` | `testBuildLoadIntentAllowsAllOpenableFilesWithoutExtraMimeFilter` / `testBuildLoadIntentOmitsInitialUriWhenNull` / `testBuildSaveIntentSetsExpectedMimeTypesAndTitle` | Verifies that `ACTION_OPEN_DOCUMENT` sets `type = "*/*"` without `Intent.EXTRA_MIME_TYPES` (so modern Android DocumentsUI never greys out `.sav`, `.s47`, `.p47`, `.p47u`, `.d47`, `.rtf`, `.tsv`, or `.csv` files), attaches `EXTRA_INITIAL_URI` when present, and sets expected `ACTION_CREATE_DOCUMENT` save MIME types and titles. |
| `AudioEngineTest` | `testVolumeClampingAndSettings` / `testBidirectionalVolumeMappingSteps0To11` | Verifies 0..100% clamping, 0..11 C47 volume step round-trip mapping, and mute behavior at step 0. |
| `NativeCoreRuntimeTest` | `testDisposeStopAppWakesBlockedCoreThreadAndUpdatesRotatedOwnerCallbacks` | Verifies rotated Activity callback delegation across configuration changes and bounded core-thread shutdown wakeup via `requestNativeShutdown`. |
| `NativeCoreRuntimeTest` | `testSameProcessRelaunchAfterDisposeStopAppReattachesCleanly` | Verifies that warm-process relaunch invokes `updateNativeActivityRef` to clear the prior shutdown latch without re-running `initNative`. |
| `NativeCoreRuntimeTest` | `testShutdownTimeoutDefersCleanupUntilSlowTaskFinishes` | Verifies that when a slow step outlasts the shutdown wait budget, `onActualStop` (`releaseNativeRuntime`) is deferred until the core thread exits. |
| `NativeDisplayRefreshLoopTest` | `testBusyCoreNullMetadataSkipsKeypadRefreshWhileDeliveringLcdPixelsAndRecoversImmediately` | Verifies that when `getKeypadMetaNative` returns `null` during busy core operations (`screenMutex` locked, even past 500 ms), `NativeDisplayRefreshLoop` continues 60 fps LCD pixel delivery without blocking and refreshes dynamic keypad labels on the first unlocked frame. |
| `NativeDisplayRefreshLoopTest` | `testNullSnapshotDuringTransientContentionDoesNotAdvanceLastKeypadMeta` | Verifies that when `getKeypadSnapshot` returns `null` due to transient `getKeypadLabelsNative` contention, `lastKeypadMeta` is preserved so the next frame retries immediately. |
| `NativeDisplayRefreshLoopTest` | `testStopRemovesCallbackAndIgnoresLateFrame` | Verifies that `stop()` removes the scheduled `FrameCallback` and ignores late frame callbacks. |
| `NativeDisplayRefreshLoopTest` | `testInvalidateKeypadCacheForcesImmediateRefreshOnNextFrameEvenWhenMetaUnchanged` | Verifies that `invalidateKeypadCache()` resets `lastKeypadMeta` so dynamic keypad rebuilds or preference changes during `screenMutex` contention refresh immediately on the first unlocked frame without waiting 500 ms. |

---

### Part C: End-to-End Android Emulator Journeys (`android/app/src/androidTest/java/org/rpncalculators/r47/R47EndToEndJourneyTest.kt`)

Runs on a real KVM-accelerated Android 15 (API 35 `google_apis`, `x86_64`) emulator in GitHub Actions (`android-emulator-tests` job in `.github/workflows/android-ci.yml`) or on a connected physical device via `cd android && ./gradlew connectedDebugAndroidTest`:

| Test Method | Real User Journey Verified |
|---|---|
| `test01_workDirectorySetupViaRealDocumentsUi` | First-run Welcome dialog -> Settings -> Work Directory -> real system `DocumentsUI` (`OpenDocumentTree`) folder selection -> `"Work Directory Set"` confirmation -> all 6 subfolders (`STATE`, `PROGRAMS`, `SAVFILES`, `SCREENS`, `DATA`, `PRINT`) created on storage. |
| `test02_clipboardPasteAndCopyRegistersViaRealLcdLongPress` | Real touch long-press on `ReplicaOverlay` LCD -> `"Paste to X Register"` / `"Copy X Register"` / `"Copy All Registers"` through Android's real `ClipboardManager` and native JNI core. |
| `test03_saveAndLoadSavFileViaRealDocumentsUi` | `SAVE` via real `DocumentsUI` (`ACTION_CREATE_DOCUMENT`) -> `CLX` -> `LOAD` via real `DocumentsUI` (`ACTION_OPEN_DOCUMENT`) -> asserts `R47.sav` is **enabled (not greyed out)** -> taps it -> asserts X register restores to `9876.5`. |
| `test04_pasteCopyP47uProgramAndLoadP47ViaRealDocumentsUi` | `PRGM` (`CM_PEM`) real LCD long-press paste/copy of `.p47u` via real clipboard -> `READP` via real `DocumentsUI` (`ACTION_OPEN_DOCUMENT`) -> asserts `POL.p47` is **enabled (not greyed out)** -> loads program into calculator memory. |
| `test05_snapScreenshotCreatesValidBmpViaRealDocumentsUi` | `SNAP` via real `DocumentsUI` (`ACTION_CREATE_DOCUMENT`) -> verifies `SNAP_*.bmp` in `SCREENS/` starts with `"BM"` magic and has exact 400x240 1-bit size (`12610` bytes). |
| `test06_pictureInPictureModeEnterAndReturn` | Real LCD long-press -> `"Enter PiP Mode"` -> verifies `MainActivity.isInPictureInPictureMode` & `ReplicaOverlay.isPiPMode` with live LCD rendering -> returns to full screen cleanly. |
| `test07_audioVolumeAdjustAndBuzzSound` | `VOL#` / `VOL+` / `VOL-` volume step & `SharedPreferences` persistence + `BUZZ` (`880 Hz`, `120 ms`) end-to-end through `MainActivity.playTone` and `AudioEngine`'s `AudioTrack` worker. |
| `test08_playMarioSongScoreMatrix` | Pastes standalone `PLAY X` runner via `CM_PEM` and 10×2 Super Mario Bros score matrix via real LCD clipboard paste -> runs `R/S` -> verifies all 7+ notes across 4 distinct pitches (`659`, `523`, `784`, `392 Hz`) render through `AudioEngine`. |
| `test09_runSpiralkGraphicsAppAndExit` | Pastes upstream `SPIRALk.p47u` via real `CM_PEM` clipboard -> executes `R/S` -> verifies live multi-frame LCD spiral redraws (`CLLCDxy`/`POINT`/`PAUSE 00`) -> presses `EXIT` and confirms calculator responsiveness. |
| `test10_continuousScreenRefreshFactorsStressAndExit` | Computes `2 ENTER 325 y^x 1 -` (`2^325 - 1`, 98 digits) -> runs `FACTORS` continuously for 10 seconds while confirming UI thread responsiveness and live LCD frame updates -> presses `EXIT` and confirms clean abort with zero deadlock. |

---

## 3. How to Add a New Test

### Adding a Native C Test (`tests/android/test_android_invariants.c`):
1. Open `tests/android/test_android_invariants.c`.
2. Define your test function:
   ```c
   void test_my_new_feature(void) {
       // Perform checks using TEST_ASSERT(condition, failure_message);
       TEST_ASSERT(my_condition == true, "Feature must satisfy invariant");
   }
   ```
3. Register your test in `main()`:
   ```c
   RUN_TEST(test_my_new_feature);
   ```
4. Run `./test_android.sh` to verify.

### Adding an Android Kotlin Unit Test:
1. Create or open a test file under `android/app/src/test/java/org/rpncalculators/r47/`.
2. Add a `@Test` method using standard JUnit 4:
   ```kotlin
   @Test
   fun testMyAndroidFeature() {
       assertEquals(expected, actual)
   }
   ```
3. Run `./test_android.sh` to verify.

### Adding an End-to-End Android UI Journey Test (`R47EndToEndJourneyTest.kt`):
1. Open `android/app/src/androidTest/java/org/rpncalculators/r47/R47EndToEndJourneyTest.kt`.
2. Add the next sequentially named `@Test` method (`test11_<descriptiveName>()`). The suite uses `@FixMethodOrder(MethodSorters.NAME_ASCENDING)` so `test01` always initializes the SAF Work Directory first, and enforces a 90-second `@Rule Timeout` per test (480-second total runner timeout in `tests/android/run_emulator_e2e.sh`).
3. Follow the required API 35 / R47 runtime helpers already built into the suite:
   - Always launch with `withMainActivity { activity -> waitForCoreReady(activity); ... }` instead of `ActivityScenario.onActivity()` (`NativeDisplayRefreshLoop` schedules a vsync `Choreographer.FrameCallback` and 500ms keypad refreshes that cause `waitForIdleSync()` to hang).
   - Keep `Configurator.getInstance().waitForIdleTimeout = 0L` in `@Before setUp()` and use `waitForObject(...)` / `waitUntil(...)` for polling.
   - Use `longPressLcdAndSelectMenuItem(activity, "...")` / `injectRealLongPress(x, y, 650L)` (2 `MotionEvent` IPC calls) rather than `UiDevice.swipe()`.
   - Never register a `UiWatcher` (calling `findObject()` inside a watcher throws recursive `IllegalStateException`); rely on `dismissSystemDialogsIfPresent()`.
   - Stage any shell-seeded files via `writeShellFile(path, content)` (`externalCacheDir` is readable by shell UID `2000`; app-private `cacheDir` is blocked by SELinux).
   - Use `executeCommandAndWait(activity, "...")` for synchronous catalog commands and `triggerCommandAsync(activity, "...")` for SAF pickers (`SAVE`/`LOAD`/`READP`/`SNAP`) or long-running loops (`R/S`/`FACTORS`).
4. Update **Part C** above with the new journey.
5. Verify compilation and run:
   ```bash
   # Compile instrumentation APK locally (works without KVM/emulator)
   ./build_android.sh
   cd android && ./gradlew assembleDebugAndroidTest --no-daemon

   # Run full E2E suite on a USB-connected Android device
   cd android && ./gradlew connectedDebugAndroidTest

   # Or run a single journey while iterating
   cd android && ./gradlew connectedDebugAndroidTest \
     -Pandroid.testInstrumentationRunnerArguments.class=org.rpncalculators.r47.R47EndToEndJourneyTest#test10_continuousScreenRefreshFactorsStressAndExit
   ```

---

## 4. Viewing CI Emulator Test Reports & Video Recordings

Every GitHub Actions **Android CI** run (`.github/workflows/android-ci.yml`) executes `android-emulator-tests` on a KVM-accelerated Android 15 (API 35) `x86_64` emulator via `tests/android/run_emulator_e2e.sh` and uploads an artifact named **`r47-android-emulator-report-<8-char-upstream-tag>`** (retained for 14 days, uploaded on both pass and fail).

- **GitHub Web UI**: Open **Actions -> Android CI -> [select run] -> Artifacts** at the bottom of the run summary page and download `r47-android-emulator-report-<tag>`.
- **Archive Contents**:
  - `ci-artifacts/emulator-videos/r47_e2e_part1.mp4` (plus `part2.mp4` if the run exceeds 180 seconds) — H.264 screen recording of all UI journeys.
  - `ci-artifacts/emulator-videos/logcat.txt` — full Android `logcat` capture from the emulator run.
  - `android/app/build/reports/androidTests/connected/debug/index.html` — Gradle HTML test report with per-test results, timings, and stack traces.
- **CLI Download & Lossless Video Stitching (`gh` + `ffmpeg`)**:
  ```bash
  gh run list -R paletochen/r47_android --workflow android-ci.yml -L 5
  gh run download <RUN_ID> -R paletochen/r47_android -p 'r47-android-emulator-report-*' -D /tmp/r47_e2e_report
  # If multiple 180s parts exist, stitch them cleanly:
  ls -1 /tmp/r47_e2e_report/*/ci-artifacts/emulator-videos/r47_e2e_part*.mp4 \
    | sort -V | sed "s/^/file '/;s/$/'/" > /tmp/r47_e2e_report/concat.txt
  ffmpeg -y -f concat -safe 0 -i /tmp/r47_e2e_report/concat.txt -c copy /tmp/r47_e2e_<RUN_ID>.mp4
  ```
