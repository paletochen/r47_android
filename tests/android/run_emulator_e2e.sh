#!/usr/bin/env bash
set -u

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_ROOT="$(cd "$SCRIPT_DIR/../.." && pwd)"
VIDEO_DIR="$PROJECT_ROOT/ci-artifacts/emulator-videos"
mkdir -p "$VIDEO_DIR"

COMMON_GRADLE_ARGS=(
  -Pr47.abiFilters=x86_64
  --no-daemon
  --stacktrace
  --console=plain
)
if [ -n "${R47_NDK_VERSION:-}" ]; then
  COMMON_GRADLE_ARGS+=("-Pr47.ndkVersion=${R47_NDK_VERSION}")
fi

# Compile the instrumentation test APK before starting screenrecord so the recording
# starts right when the UI journeys begin instead of capturing Gradle build time.
# Retry transiently on Maven Central rate limits (HTTP 429) on shared CI runners.
assemble_ok=0
for attempt in 1 2 3; do
  if (cd "$PROJECT_ROOT/android" && ./gradlew assembleDebugAndroidTest "${COMMON_GRADLE_ARGS[@]}"); then
    assemble_ok=1
    break
  fi
  echo "assembleDebugAndroidTest attempt $attempt failed; retrying after 10s..."
  sleep 10
done
if [ "$assemble_ok" -ne 1 ]; then
  exit 1
fi

adb shell "settings put secure immersive_mode_confirmations confirmed" || true
adb shell "settings put global hide_error_dialogs 1" || true
adb shell "settings put secure anr_show_background 0" || true
adb shell "am broadcast -a android.intent.action.CLOSE_SYSTEM_DIALOGS" || true
adb shell "rm -f /data/local/tmp/r47_e2e_part*.mp4" || true

# Record segmented 180s MP4 clips while the E2E journeys execute.
STOP_FLAG="$VIDEO_DIR/.stop_recording"
rm -f "$STOP_FLAG"
(
  part=1
  while [ ! -f "$STOP_FLAG" ]; do
    adb shell screenrecord --bit-rate 4000000 --time-limit 180 "/data/local/tmp/r47_e2e_part${part}.mp4" || break
    part=$((part + 1))
  done
) &
REC_LOOP_PID=$!

test_rc=0
(
  cd "$PROJECT_ROOT/android" && timeout --foreground 480 ./gradlew connectedDebugAndroidTest "${COMMON_GRADLE_ARGS[@]}"
) || test_rc=$?

# Send SIGINT inside the emulator so screenrecord flushes the MP4 moov atom cleanly.
touch "$STOP_FLAG"
adb shell "pkill -INT screenrecord || killall -INT screenrecord" 2>/dev/null || true
for _ in 1 2 3 4 5; do
  if ! kill -0 "$REC_LOOP_PID" 2>/dev/null; then
    break
  fi
  sleep 1
done
kill "$REC_LOOP_PID" 2>/dev/null || true
wait "$REC_LOOP_PID" 2>/dev/null || true
rm -f "$STOP_FLAG"

for remote_mp4 in $(adb shell "ls -1 /data/local/tmp/r47_e2e_part*.mp4 2>/dev/null" | tr -d '\r'); do
  adb pull "$remote_mp4" "$VIDEO_DIR/" || true
done
adb logcat -d > "$VIDEO_DIR/logcat.txt" || true
ls -lh "$VIDEO_DIR" || true

exit "$test_rc"
