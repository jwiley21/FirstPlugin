#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_dsp/juce_dsp.h>
#include "ScopeBuffer.h"
#include "StereoWidener.h"

class OrbitalPanAudioProcessor : public juce::AudioProcessor
{
public:
    OrbitalPanAudioProcessor();
    ~OrbitalPanAudioProcessor() override;

    void prepareToPlay(double sampleRate, int samplesPerBlock) override;
    void reset() override;
    void releaseResources() override;

    bool isBusesLayoutSupported(const BusesLayout& layouts) const override;

    using juce::AudioProcessor::processBlock;
    void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override;

    const juce::String getName() const override;

    bool acceptsMidi() const override;
    bool producesMidi() const override;
    bool isMidiEffect() const override;
    double getTailLengthSeconds() const override;

    int getNumPrograms() override;
    int getCurrentProgram() override;
    void setCurrentProgram(int index) override;
    const juce::String getProgramName(int index) override;
    void changeProgramName(int index, const juce::String& newName) override;

    void getStateInformation(juce::MemoryBlock& destData) override;
    void setStateInformation(const void* data, int sizeInBytes) override;

    juce::AudioProcessorValueTreeState apvts;

    static juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();

    ScopeBuffer& getScopeBuffer() noexcept { return scope; }

    // Scope zoom chosen in the editor, kept while this instance is loaded.
    // Display only: not a parameter and not part of the saved state.
    int scopeZoomStep = 1;

private:
    void updateFiltersAndReverb(float distance, int rampSamples);

    juce::SmoothedValue<float, juce::ValueSmoothingTypes::Linear> posXSmoothed;
    juce::SmoothedValue<float, juce::ValueSmoothingTypes::Linear> posYSmoothed;
    juce::SmoothedValue<float, juce::ValueSmoothingTypes::Linear> depthSmoothed;
    juce::SmoothedValue<float, juce::ValueSmoothingTypes::Linear> mixSmoothed;
    juce::SmoothedValue<float, juce::ValueSmoothingTypes::Linear> widthSmoothed;

    // JUCE IIR filters used for a simple high-shelf tone change (front = brighter, back = darker).
    Biquad highShelfL, highShelfR;
    StereoWidener widener;
    int controlSamplesRemaining = 0;
    float lastDistance = 0, lastPan = 0, lastLevelDistance = 0;
    float leftGain = 1, rightGain = 1, level = 1;

    std::atomic<float>* posXParameter = nullptr;
    std::atomic<float>* posYParameter = nullptr;
    std::atomic<float>* depthParameter = nullptr;
    std::atomic<float>* mixParameter = nullptr;
    std::atomic<float>* widthParameter = nullptr;

    // JUCE's lightweight algorithmic reverb for the "behind" effect.
    juce::Reverb reverb;
    juce::Reverb::Parameters reverbParams;

    double currentSampleRate = 44100.0;

    ScopeBuffer scope;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(OrbitalPanAudioProcessor)
};
