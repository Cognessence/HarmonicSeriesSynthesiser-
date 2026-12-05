#pragma once

#include <JuceHeader.h>
#include "PluginProcessor.h"
#include <memory>
#include <vector>

class HarmonicSeriesSynthesiserAudioProcessorEditor : public juce::AudioProcessorEditor
{
public:
    explicit HarmonicSeriesSynthesiserAudioProcessorEditor(HarmonicSeriesSynthesiserAudioProcessor&);
    ~HarmonicSeriesSynthesiserAudioProcessorEditor() override = default;

    void paint(juce::Graphics&) override;
    void resized() override;

private:
    using SliderAttachment = juce::AudioProcessorValueTreeState::SliderAttachment;
    using ComboAttachment = juce::AudioProcessorValueTreeState::ComboBoxAttachment;
    using ButtonAttachment = juce::AudioProcessorValueTreeState::ButtonAttachment;

    struct RotaryKnob
    {
        juce::Slider slider;
        juce::Label label;
        std::unique_ptr<SliderAttachment> attachment;
    };

    struct ChoiceControl
    {
        juce::ComboBox box;
        juce::Label label;
        std::unique_ptr<ComboAttachment> attachment;
    };

    void addKnob(const juce::String& paramID, const juce::String& text);
    void addChoice(const juce::String& paramID, const juce::String& text, ChoiceControl& control);
    void layoutKnob(RotaryKnob& k, juce::Rectangle<int> cell);
    void layoutChoice(ChoiceControl& c, juce::Rectangle<int> bounds);

    HarmonicSeriesSynthesiserAudioProcessor& audioProcessor;

    juce::Label titleLabel;
    std::vector<std::unique_ptr<RotaryKnob>> knobs;

    ChoiceControl osc1WaveCtrl;
    ChoiceControl osc2WaveCtrl;
    ChoiceControl filterTypeCtrl;
    ChoiceControl filterSlopeCtrl;
    ChoiceControl lfoSyncDivCtrl;
    ChoiceControl lfoDestCtrl;

    juce::ToggleButton lfoSyncButton { "Sync" };
    std::unique_ptr<ButtonAttachment> lfoSyncAttachment;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(HarmonicSeriesSynthesiserAudioProcessorEditor)
};
