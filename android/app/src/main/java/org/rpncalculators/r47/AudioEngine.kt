package org.rpncalculators.r47

import android.media.AudioAttributes
import android.media.AudioFormat
import android.media.AudioTrack
import android.util.Log
import androidx.annotation.VisibleForTesting
import java.util.concurrent.CopyOnWriteArraySet
import java.util.concurrent.LinkedBlockingQueue
import java.util.concurrent.atomic.AtomicInteger

object AudioEngine {
    private const val TAG = "R47Audio"

    private val audioQueue = LinkedBlockingQueue<Long>()

    @Volatile
    private var audioThread: Thread? = null

    @Volatile
    private var isBeeperEnabled = true

    @Volatile
    private var beeperVolume = 20

    @Volatile
    private var runningCheck: () -> Boolean = { false }

    private val tonesQueuedCount = AtomicInteger(0)
    private val tonesRenderedCount = AtomicInteger(0)
    private val lastFrequencyHz = AtomicInteger(0)
    private val distinctFrequenciesHz = CopyOnWriteArraySet<Int>()

    @VisibleForTesting
    internal fun resetToneTelemetryForTest() {
        tonesQueuedCount.set(0)
        tonesRenderedCount.set(0)
        lastFrequencyHz.set(0)
        distinctFrequenciesHz.clear()
    }

    @VisibleForTesting
    internal fun getTonesQueuedCountForTest(): Int = tonesQueuedCount.get()

    @VisibleForTesting
    internal fun getTonesRenderedCountForTest(): Int = tonesRenderedCount.get()

    @VisibleForTesting
    internal fun getLastFrequencyHzForTest(): Int = lastFrequencyHz.get()

    @VisibleForTesting
    internal fun getDistinctFrequenciesCountForTest(): Int = distinctFrequenciesHz.size

    fun updateSettings(enabled: Boolean, volume: Int) {
        isBeeperEnabled = enabled
        beeperVolume = volume.coerceIn(0, 100)
    }

    fun getBeeperVolume(): Int = beeperVolume

    fun setBeeperVolume(volume: Int) {
        beeperVolume = volume.coerceIn(0, 100)
    }

    @Synchronized
    fun start(shouldKeepRunning: () -> Boolean) {
        runningCheck = shouldKeepRunning
        if (audioThread?.isAlive == true) {
            return
        }

        audioThread = Thread {
            Log.i(TAG, "Starting Audio Thread (Zero-GC)...")
            val sampleRate = 44100
            val minBufSize = AudioTrack.getMinBufferSize(
                sampleRate,
                AudioFormat.CHANNEL_OUT_MONO,
                AudioFormat.ENCODING_PCM_16BIT
            )
            val audioTrack = AudioTrack.Builder()
                .setAudioAttributes(
                    AudioAttributes.Builder()
                        .setUsage(AudioAttributes.USAGE_ASSISTANCE_SONIFICATION)
                        .setContentType(AudioAttributes.CONTENT_TYPE_SONIFICATION)
                        .build()
                )
                .setAudioFormat(
                    AudioFormat.Builder()
                        .setEncoding(AudioFormat.ENCODING_PCM_16BIT)
                        .setSampleRate(sampleRate)
                        .setChannelMask(AudioFormat.CHANNEL_OUT_MONO)
                        .build()
                )
                .setBufferSizeInBytes(maxOf(minBufSize, 4096))
                .setPerformanceMode(AudioTrack.PERFORMANCE_MODE_LOW_LATENCY)
                .setTransferMode(AudioTrack.MODE_STREAM)
                .build()

            if (android.os.Build.VERSION.SDK_INT >= android.os.Build.VERSION_CODES.S) {
                audioTrack.startThresholdInFrames = 1
            }

            val bufferSize = 48000
            val buffer = ShortArray(bufferSize)

            audioTrack.play()
            try {
                while (runningCheck()) {
                    val packed = audioQueue.take()
                    if (!runningCheck()) {
                        break
                    }

                    val frequency = (packed shr 32).toInt()
                    val durationMs = (packed and 0xFFFFFFFF).toInt()
                    val amplitude: Short = (beeperVolume * 163.84).toInt().toShort()
                    val totalSamples = (durationMs + 20) * sampleRate / 1000
                    val noteSamples = durationMs * sampleRate / 1000
                    val period = if (frequency > 0) sampleRate / frequency else 0

                    // Ensure write buffer always satisfies the hardware burst / startThreshold
                    // so AudioFlinger never waits for a second write to begin outputting sound.
                    val minSamples = maxOf(minBufSize / 2, 2048)
                    val writeSize = minOf(maxOf(totalSamples, minSamples), bufferSize)

                    if (period > 0 && amplitude > 0) {
                        for (index in 0 until writeSize) {
                            if (index >= noteSamples) {
                                buffer[index] = 0
                            } else {
                                var sample = if ((index % period) < (period / 2)) {
                                    amplitude
                                } else {
                                    (-amplitude).toShort()
                                }

                                val rampSamples = 88
                                if (index < rampSamples) {
                                    sample = (sample * index / rampSamples).toShort()
                                } else if (index > noteSamples - rampSamples) {
                                    sample = (sample * (noteSamples - index) / rampSamples).toShort()
                                }
                                buffer[index] = sample
                            }
                        }
                    } else {
                        for (index in 0 until writeSize) {
                            buffer[index] = 0
                        }
                    }

                    audioTrack.write(buffer, 0, writeSize)
                    tonesRenderedCount.incrementAndGet()
                }
            } catch (_: InterruptedException) {
            } catch (error: Exception) {
                Log.e(TAG, "Audio thread error", error)
            } finally {
                try {
                    audioTrack.stop()
                    audioTrack.release()
                } catch (_: Exception) {
                }
                Log.i(TAG, "Audio Thread stopped.")
                synchronized(this) {
                    if (audioThread === Thread.currentThread()) {
                        audioThread = null
                    }
                }
            }
        }.apply {
            priority = Thread.MAX_PRIORITY
            start()
        }
    }

    @Synchronized
    fun stop() {
        audioQueue.clear()
        audioThread?.interrupt()
    }

    fun playTone(milliHz: Int, durationMs: Int) {
        if (!isBeeperEnabled || milliHz <= 0) {
            return
        }

        val frequency = maxOf(1, milliHz / 1000)
        val packed = (frequency.toLong() shl 32) or (durationMs.toLong() and 0xFFFFFFFF)
        if (audioQueue.offer(packed)) {
            tonesQueuedCount.incrementAndGet()
            lastFrequencyHz.set(frequency)
            distinctFrequenciesHz.add(frequency)
        }
    }
}