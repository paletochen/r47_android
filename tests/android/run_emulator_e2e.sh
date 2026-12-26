#!/usr/bin/env bash
set -u

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_ROOT="$(cd "$SCRIPT_DIR/../.." && pwd)"
VIDEO_DIR="$PROJECT_ROOT/ci-artifacts/emulator-videos"
mkdir -p "$VIDEO_DIR"

adb shell "rm -f /sdcard/r47_e2e_part*.mp4" || true

# Record segmented 180s MP4 clips while the E2E journeys execute.
STOP_FLAG="$VIDEO_DIR/.stop_recording"
rm -f "$STOP_FLAG"
(
  part=1
  while [ ! -f "$STOP_FLAG" ]; do
    adb shell screenrecord --bit-rate 4000000 --time-limit 180 "/sdcard/r47_e2e_part${part}.mp4" || break
    part=$((part + 1))
  done
) &
REC_LOOP_PID=$!

GRADLE_ARGS=(
  connectedDebugAndroidTest
  -Pr47.abiFilters=x86_64
  --no-daemon
  --stacktrace
  --console=plain
)
if [ -n "${R47_NDK_VERSION:-}" ]; then
  GRADLE_ARGS+=("-Pr47.ndkVersion=${R47_NDK_VERSION}")
fi

test_rc=0
(
  cd "$PROJECT_ROOT/android" && ./gradlew "${GRADLE_ARGS[@]}"
) || test_rc=$?

# Send SIGINT inside the emulator so screenrecord flushes the MP4 moov atom cleanly.
touch "$STOP_FLAG"
adb shell "pkill -INT screenrecord || killall -INT screenrecord" 2>/dev/null || true
sleep 2
wait "$REC_LOOP_PID" 2>/dev/null || true
rm -f "$STOP_FLAG"

for remote_mp4 in $(adb shell "ls -1 /sdcard/r47_e2e_part*.mp4 2>/dev/null" | tr -d '\r'); do
  adb pull "$remote_mp4" "$VIDEO_DIR/" || true
done
adb logcat -d > "$VIDEO_DIR/logcat.txt" || true
ls -lh "$VIDEO_DIR" || true

exit "$test_rc"
