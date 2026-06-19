#pragma once

#include <juce_audio_basics/juce_audio_basics.h>
#include <vector>

//==============================================================================
// Bitcrusher
//
// Deterministic bit-depth reducer plus sample-and-hold downsampler.
// Per-channel sample-and-hold state is sized lazily to match the buffer.
//==============================================================================
class Bitcrusher
{
public:
    explicit Bitcrusher (double sample_rate);
    ~Bitcrusher() = default;

    void set_bit_depth (int bits) noexcept;
    void set_downsample (int factor) noexcept;

    void processBlock (juce::AudioBuffer<float>& buffer) noexcept;

    double getSampleRate() const noexcept { return sampleRate; }
    int    getBitDepth() const noexcept   { return bitDepth; }
    int    getDownsample() const noexcept { return downsample; }

private:
    struct ChannelState
    {
        float held   { 0.0f };
        int   counter{ 0 };
    };

    void ensureChannelState (int numChannels) noexcept;

    double sampleRate;
    int    bitDepth;
    int    downsample;
    std::vector<ChannelState> perChannel;
};
