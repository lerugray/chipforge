#include <Effects/Bitcrusher.h>

#include <gtest/gtest.h>

#include <cmath>
#include <juce_core/juce_core.h>
#include <set>

namespace
{
    constexpr int    kSampleRate = 44100;
    constexpr int    kNumSamples = 88200;  // 2.0s
    constexpr int    kWarmup     = 20000;  // let any transients settle
    constexpr double kAmplitude  = 0.3;

    void fillSine (juce::AudioBuffer<float>& b, int numCh, int numSamples, double frequencyHz, double sampleRate)
    {
        b.setSize (numCh, numSamples, false, false, true);
        b.clear();
        if (numSamples <= 0)
            return;

        const double w = 2.0 * juce::MathConstants<double>::pi * (frequencyHz / sampleRate);
        for (int i = 0; i < numSamples; ++i)
        {
            const float s = (float) (kAmplitude * std::sin (w * (double) i));
            for (int ch = 0; ch < numCh; ++ch)
                b.setSample (ch, i, s);
        }
    }
} // namespace

TEST (Bitcrusher, BitDepth16Downsample1IsNearTransparent)
{
    juce::AudioBuffer<float> a (1, kNumSamples);
    juce::AudioBuffer<float> b (1, kNumSamples);

    Bitcrusher bc { (double) kSampleRate };
    bc.set_bit_depth (16);
    bc.set_downsample (1);

    fillSine (a, 1, kNumSamples, 440.0, (double) kSampleRate);
    b.makeCopyOf (a);
    bc.processBlock (b);

    double maxDiff = 0.0;
    const float* in  = a.getReadPointer (0);
    const float* out = b.getReadPointer (0);
    for (int i = kWarmup; i < kNumSamples; ++i)
        maxDiff = std::max (maxDiff, std::abs ((double) (out[i] - in[i])));

    EXPECT_LT (maxDiff, 1e-4) << "16-bit depth with no downsampling should be near-transparent";
}

TEST (Bitcrusher, LowBitDepthProducesFewDistinctLevels)
{
    juce::AudioBuffer<float> a (1, kNumSamples);
    juce::AudioBuffer<float> b (1, kNumSamples);

    Bitcrusher bc { (double) kSampleRate };
    bc.set_bit_depth (3);
    bc.set_downsample (1);

    fillSine (a, 1, kNumSamples, 440.0, (double) kSampleRate);
    b.makeCopyOf (a);
    bc.processBlock (b);

    std::set<float> distinct;
    const float* out = b.getReadPointer (0);
    for (int i = kWarmup; i < kNumSamples; ++i)
        distinct.insert (out[i]);

    EXPECT_LE (distinct.size(), 8u) << "3-bit depth should produce only a few distinct output levels";
    EXPECT_LT (distinct.size(), static_cast<size_t> (kNumSamples - kWarmup))
        << "quantized output should have far fewer distinct values than the input block";
}

TEST (Bitcrusher, DownsampleHoldsValueForFactorSamples)
{
    juce::AudioBuffer<float> a (1, kNumSamples);
    juce::AudioBuffer<float> b (1, kNumSamples);

    constexpr int kFactor = 4;

    Bitcrusher bc { (double) kSampleRate };
    bc.set_bit_depth (16);
    bc.set_downsample (kFactor);

    fillSine (a, 1, kNumSamples, 440.0, (double) kSampleRate);
    b.makeCopyOf (a);
    bc.processBlock (b);

    const float* out = b.getReadPointer (0);
    for (int i = 0; i < kNumSamples; ++i)
    {
        const int groupStart = i - (i % kFactor);
        EXPECT_FLOAT_EQ (out[i], out[groupStart])
            << "downsample factor " << kFactor << " should hold value at index " << i;
    }
}
