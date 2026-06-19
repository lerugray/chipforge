#include "Effects/Bitcrusher.h"

#include <juce_core/juce_core.h>

#include <algorithm>
#include <cmath>

static int clampBitDepth (int v) noexcept
{
    if (v < 1)  return 1;
    if (v > 16) return 16;
    return v;
}

static int clampDownsample (int v) noexcept
{
    if (v < 1)  return 1;
    if (v > 64) return 64;
    return v;
}

static float quantize (float x, int bits) noexcept
{
    const int levels = (1 << bits) - 1;
    const float norm = (x + 1.0f) * 0.5f;
    float idx = std::round (norm * static_cast<float> (levels));
    idx = std::clamp (idx, 0.0f, static_cast<float> (levels));
    return (idx / static_cast<float> (levels)) * 2.0f - 1.0f;
}

Bitcrusher::Bitcrusher (double sample_rate)
    : sampleRate (juce::jmax (1.0, sample_rate))
    , bitDepth (16)
    , downsample (1)
{
    jassert (juce::isfinite (sampleRate) && sampleRate > 0.0);
}

void Bitcrusher::set_bit_depth (int bits) noexcept
{
    bitDepth = clampBitDepth (bits);
}

void Bitcrusher::set_downsample (int factor) noexcept
{
    downsample = clampDownsample (factor);
}

void Bitcrusher::ensureChannelState (int numChannels) noexcept
{
    if (numChannels <= 0)
        return;

    const size_t n = static_cast<size_t> (numChannels);
    if (perChannel.size() == n)
        return;

    perChannel.resize (n, ChannelState());
}

void Bitcrusher::processBlock (juce::AudioBuffer<float>& buffer) noexcept
{
    if (buffer.getNumSamples() <= 0)
        return;

    const int numCh = buffer.getNumChannels();
    ensureChannelState (numCh);

    const int n = buffer.getNumSamples();
    for (int ch = 0; ch < numCh; ++ch)
    {
        float* w = buffer.getWritePointer (ch);
        auto& state = perChannel[static_cast<size_t> (ch)];

        for (int i = 0; i < n; ++i)
        {
            if (state.counter == 0)
                state.held = w[i];

            w[i] = quantize (state.held, bitDepth);

            state.counter = (state.counter + 1) % downsample;
        }
    }
}
