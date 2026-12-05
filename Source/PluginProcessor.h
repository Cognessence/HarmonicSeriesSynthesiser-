#pragma once

#include <JuceHeader.h>
#include <vector>

class HarmonicSeriesSynthesiserAudioProcessor : public juce::AudioProcessor
{
public:
    HarmonicSeriesSynthesiserAudioProcessor();
    ~HarmonicSeriesSynthesiserAudioProcessor() override = default;

    void prepareToPlay(double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;

    bool isBusesLayoutSupported(const BusesLayout& layouts) const override;

    void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return JucePlugin_Name; }

    bool acceptsMidi() const override { return true; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 0.5; }

    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram(int) override {}
    const juce::String getProgramName(int) override { return {}; }
    void changeProgramName(int, const juce::String&) override {}

    void getStateInformation(juce::MemoryBlock& destData) override;
    void setStateInformation(const void* data, int sizeInBytes) override;

    juce::AudioProcessorValueTreeState apvts;

private:
    static juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();

    double renderPolyBlep(double t, double dt) const noexcept;
    double renderWave(double phase, double phaseInc, int waveType, double pw) const noexcept;
    void updateFilterCoefficients(double cutoffHz, double resonance, int filterType, int slopeIndex);

    double currentSampleRate = 44100.0;
    double hostBpm = 120.0;

    int activeNote = -1;
    float noteVelocity = 0.0f;

    double currentHarmonicIndex = 1.0;
    double targetHarmonicIndex = 1.0;
    double currentTiltGain = 1.0;
    double targetTiltGain = 1.0;

    double osc1Phase = 0.0;
    double osc2Phase = 0.0;
    double subPhase = 0.0;
    double lfoPhase = 0.0;
    double driftPhase = 0.0;

    juce::ADSR ampEnv;
    juce::ADSR filterEnv;

    juce::dsp::StateVariableTPTFilter<float> filterStage1;
    juce::dsp::StateVariableTPTFilter<float> filterStage2;

    juce::SmoothedValue<float, juce::ValueSmoothingTypes::Linear> smoothedCutoff;
    juce::SmoothedValue<float, juce::ValueSmoothingTypes::Linear> smoothedResonance;
    juce::SmoothedValue<float, juce::ValueSmoothingTypes::Linear> smoothedMasterGain;

    std::vector<float> delayBufferL;
    std::vector<float> delayBufferR;
    int delayWriteIndex = 0;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(HarmonicSeriesSynthesiserAudioProcessor)
};
