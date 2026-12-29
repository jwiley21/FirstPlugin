#pragma once

#include <algorithm>
#include <array>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <juce_dsp/juce_dsp.h>

namespace ScopeConstants
{
constexpr int bufferSize = 2048;
constexpr double targetRateHz = 4000.0;
constexpr float lowCrossoverHz = 250.0f;
constexpr float highCrossoverHz = 4000.0f;
constexpr double persistenceSeconds = 0.35;
}

struct ScopeFrame
{
    std::array<float, 3> left {}, right {};

    float power(size_t band) const noexcept
    {
        return left[band] * left[band] + right[band] * right[band];
    }
};

class ScopeBuffer
{
public:
    enum class Source : uint32_t { off, input, output };

    // Low two bits select the source. The remaining bits identify a capture
    // generation. The editor owns selection. A new generation invalidates
    // samples from an audio callback still running when the switch happened.
    void setSource(Source source) noexcept
    {
        auto old = stream.load();
        uint32_t next;
        do
        {
            next = ((old + generationStep) & ~sourceMask) | static_cast<uint32_t>(source);
        }
        while (!stream.compare_exchange_weak(old, next));
        discard();
    }

    uint32_t currentStream() const noexcept { return stream.load(std::memory_order_acquire); }

    // Audio thread only. Leave both FIFO indices alone during a host reset.
    void reset() noexcept { stream.fetch_add(generationStep, std::memory_order_release); }

    // Only the producer's DSP state is reset here. Fixed FIFO storage and indices
    // remain valid if the host prepares audio while the editor is reading.
    void prepare(double sampleRate, int maximumBlockSize)
    {
        juce::dsp::ProcessSpec spec { sampleRate,
            static_cast<juce::uint32>(std::max(1, maximumBlockSize)), 2 };
        lowSplit.prepare(spec);
        highSplit.prepare(spec);
        lowSplit.setCutoffFrequency(std::min(ScopeConstants::lowCrossoverHz, static_cast<float>(sampleRate * 0.2)));
        highSplit.setCutoffFrequency(std::min(ScopeConstants::highCrossoverHz, static_cast<float>(sampleRate * 0.45)));
        downsampleFactor = std::max(1, static_cast<int>(std::round(sampleRate / ScopeConstants::targetRateHz)));
        reset();
    }

    void push(Source source, const float* left, const float* right, int numSamples) noexcept
    {
        const auto requested = currentStream();
        if ((requested & sourceMask) != static_cast<uint32_t>(source))
            return;
        if (producerStream != requested)
        {
            lowSplit.reset();
            highSplit.reset();
            downsampleCounter = sampleOffset = 0;
            seed = 1;
            peakFrame = {};
            producerStream = requested;
        }

        int localWrite = writeIndex.load(std::memory_order_relaxed);
        const int localRead = readIndex.load(std::memory_order_acquire);

        for (int i = 0; i < numSamples; ++i)
        {
            ScopeFrame frame;
            split(0, left[i], frame.left);
            split(1, right[i], frame.right);
            // Analyse at the full audio rate BEFORE reducing display traffic.
            // Peak-only selection can collapse sustained tones to two dots.
            // Vary the sample phase, preserving simultaneous L/R pairs.
            if (downsampleCounter == sampleOffset)
                sampleFrame = frame;
            for (size_t band = 0; band < 3; ++band)
                if (frame.power(band) >= peakFrame.power(band))
                {
                    peakFrame.left[band] = frame.left[band];
                    peakFrame.right[band] = frame.right[band];
                }

            if (++downsampleCounter >= downsampleFactor)
            {
                const int nextWrite = (localWrite + 1) % ScopeConstants::bufferSize;
                if (nextWrite != localRead)
                {
                    // Preserve brief transients that fall between display samples.
                    for (size_t band = 0; band < 3; ++band)
                    {
                        if (peakFrame.power(band) > 16.0f * sampleFrame.power(band))
                        {
                            sampleFrame.left[band] = peakFrame.left[band];
                            sampleFrame.right[band] = peakFrame.right[band];
                        }
                    }
                    frames[static_cast<size_t>(localWrite)] = { sampleFrame, requested };
                    localWrite = nextWrite;
                }
                // Deterministic jitter for display sampling only. Never touch
                // the host's random generator or audio samples.
                seed = seed * 1664525u + 1013904223u;
                sampleOffset = static_cast<int>((static_cast<uint64_t>(seed) * static_cast<uint32_t>(downsampleFactor)) >> 32);
                peakFrame = {};
                downsampleCounter = 0;
            }
        }
        writeIndex.store(localWrite, std::memory_order_release);
    }

    int pull(ScopeFrame* destination, int maximumFrames) noexcept
    {
        int localRead = readIndex.load(std::memory_order_relaxed);
        const int localWrite = writeIndex.load(std::memory_order_acquire);
        const auto requested = currentStream();
        int count = 0;
        while (localRead != localWrite && count < maximumFrames)
        {
            const auto& queued = frames[static_cast<size_t>(localRead)];
            if (queued.stream == requested)
                destination[count++] = queued.frame;
            localRead = (localRead + 1) % ScopeConstants::bufferSize;
        }
        readIndex.store(localRead, std::memory_order_release);
        return count;
    }

    // Consumer thread only; never move the read index from the audio thread.
    void discard() noexcept
    {
        readIndex.store(writeIndex.load(std::memory_order_acquire), std::memory_order_release);
    }

private:
    static constexpr uint32_t sourceMask = 3u, generationStep = sourceMask + 1u;

    void split(int channel, float input, std::array<float, 3>& bands) noexcept
    {
        float upper;
        lowSplit.processSample(channel, input, bands[0], upper);
        highSplit.processSample(channel, upper, bands[1], bands[2]);
    }

    struct QueuedFrame { ScopeFrame frame; uint32_t stream; };
    std::array<QueuedFrame, ScopeConstants::bufferSize> frames {};
    std::atomic<uint32_t> stream { 0 };
    uint32_t producerStream = 0, seed = 1;
    std::atomic<int> writeIndex { 0 }, readIndex { 0 };
    juce::dsp::LinkwitzRileyFilter<float> lowSplit, highSplit;
    ScopeFrame peakFrame, sampleFrame;
    int downsampleFactor = 1, downsampleCounter = 0, sampleOffset = 0;
};
