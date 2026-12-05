#include "PluginEditor.h"

HarmonicSeriesSynthesiserAudioProcessorEditor::HarmonicSeriesSynthesiserAudioProcessorEditor(
    HarmonicSeriesSynthesiserAudioProcessor& p)
    : AudioProcessorEditor(&p), audioProcessor(p)
{
    setSize(940, 560);

    titleLabel.setText("HARMONIC SERIES SYNTHESISER", juce::dontSendNotification);
    titleLabel.setFont(juce::FontOptions(20.0f, juce::Font::bold));
    titleLabel.setColour(juce::Label::textColourId, juce::Colour(0xffedf2f7));
    addAndMakeVisible(titleLabel);

    // Knobs 0..3: Harmonic Mapping (4 knobs)
    addKnob("rootNote", "Root MIDI");
    addKnob("belowMode", "Below (0/1)");
    addKnob("harmonicTilt", "Harmonic Tilt");
    addKnob("glideTime", "Glide (s)");

    // Dropdowns: Oscillators
    addChoice("osc1Wave", "Osc 1", osc1WaveCtrl);
    addChoice("osc2Wave", "Osc 2", osc2WaveCtrl);

    // Knobs 4..9: Oscillators (6 knobs)
    addKnob("osc2HarmonicMult", "Osc 2 Harm");
    addKnob("osc2FineCents", "Osc 2 Cents");
    addKnob("oscMix", "Osc Mix");
    addKnob("pulseWidth", "Pulse Width");
    addKnob("subLevel", "Sub Level");
    addKnob("driftAmount", "Drift");

    // Dropdowns: Filter
    addChoice("filterType", "Filter", filterTypeCtrl);
    addChoice("filterSlope", "Slope", filterSlopeCtrl);

    // Knobs 10..13: Filter (4 knobs)
    addKnob("cutoffHz", "Cutoff Hz");
    addKnob("resonance", "Resonance");
    addKnob("filterEnvAmt", "Env Depth");
    addKnob("keyTrack", "Key Track");

    // LFO Sync button & dropdowns
    lfoSyncAttachment = std::make_unique<ButtonAttachment>(
        audioProcessor.apvts, "lfoSync", lfoSyncButton);
    lfoSyncButton.setColour(juce::ToggleButton::textColourId, juce::Colour(0xffe2e8f0));
    addAndMakeVisible(lfoSyncButton);

    addChoice("lfoSyncDiv", "Sync Div", lfoSyncDivCtrl);
    addChoice("lfoDest", "LFO Dest", lfoDestCtrl);

    // Knobs 14..19: LFO & Stereo Delay (6 knobs)
    addKnob("lfoRateHz", "LFO Hz");
    addKnob("lfoDepth", "LFO Depth");
    addKnob("stereoWidth", "Width");
    addKnob("delayMix", "Delay Mix");
    addKnob("delayFeedback", "Feedback");
    addKnob("masterGain", "Output dB");

    // Knobs 20..27: Amp & Filter Envelopes (8 knobs)
    addKnob("ampAttack", "Amp A");
    addKnob("ampDecay", "Amp D");
    addKnob("ampSustain", "Amp S");
    addKnob("ampRelease", "Amp R");
    addKnob("fltAttack", "Flt A");
    addKnob("fltDecay", "Flt D");
    addKnob("fltSustain", "Flt S");
    addKnob("fltRelease", "Flt R");
}

void HarmonicSeriesSynthesiserAudioProcessorEditor::addKnob(const juce::String& paramID, const juce::String& text)
{
    auto k = std::make_unique<RotaryKnob>();
    k->slider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    k->slider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 64, 18);
    k->slider.setColour(juce::Slider::rotarySliderFillColourId, juce::Colour(0xff38bdf8));
    k->slider.setColour(juce::Slider::thumbColourId, juce::Colour(0xfff8fafc));
    k->slider.setColour(juce::Slider::textBoxTextColourId, juce::Colour(0xffe2e8f0));
    k->slider.setColour(juce::Slider::textBoxOutlineColourId, juce::Colours::transparentBlack);

    k->label.setText(text, juce::dontSendNotification);
    k->label.setJustificationType(juce::Justification::centred);
    k->label.setFont(juce::FontOptions(11.5f));
    k->label.setColour(juce::Label::textColourId, juce::Colour(0xffcbd5e1));

    k->attachment = std::make_unique<SliderAttachment>(audioProcessor.apvts, paramID, k->slider);

    addAndMakeVisible(k->slider);
    addAndMakeVisible(k->label);
    knobs.push_back(std::move(k));
}

void HarmonicSeriesSynthesiserAudioProcessorEditor::addChoice(
    const juce::String& paramID, const juce::String& text, ChoiceControl& control)
{
    auto* param = dynamic_cast<juce::AudioParameterChoice*>(audioProcessor.apvts.getParameter(paramID));
    if (param != nullptr)
    {
        control.box.clear();
        control.box.addItemList(param->choices, 1);
    }
    control.box.setColour(juce::ComboBox::backgroundColourId, juce::Colour(0xff1e293b));
    control.box.setColour(juce::ComboBox::textColourId, juce::Colour(0xfff1f5f9));
    control.box.setColour(juce::ComboBox::outlineColourId, juce::Colour(0xff475569));
    addAndMakeVisible(control.box);

    control.label.setText(text, juce::dontSendNotification);
    control.label.setJustificationType(juce::Justification::centredLeft);
    control.label.setFont(juce::FontOptions(11.0f));
    control.label.setColour(juce::Label::textColourId, juce::Colour(0xffcbd5e1));
    addAndMakeVisible(control.label);

    control.attachment = std::make_unique<ComboAttachment>(audioProcessor.apvts, paramID, control.box);
}

void HarmonicSeriesSynthesiserAudioProcessorEditor::layoutKnob(RotaryKnob& k, juce::Rectangle<int> cell)
{
    k.label.setBounds(cell.getX(), cell.getY(), cell.getWidth(), 16);
    k.slider.setBounds(cell.withTrimmedTop(16));
}

void HarmonicSeriesSynthesiserAudioProcessorEditor::layoutChoice(ChoiceControl& c, juce::Rectangle<int> bounds)
{
    c.label.setBounds(bounds.getX(), bounds.getY(), bounds.getWidth(), 14);
    c.box.setBounds(bounds.withTrimmedTop(14));
}

void HarmonicSeriesSynthesiserAudioProcessorEditor::paint(juce::Graphics& g)
{
    g.fillAll(juce::Colour(0xff0f172a));

    auto drawPanel = [&](juce::Rectangle<int> area, const juce::String& heading)
    {
        g.setColour(juce::Colour(0xff1e293b).withAlpha(0.65f));
        g.fillRoundedRectangle(area.toFloat(), 8.0f);
        g.setColour(juce::Colour(0xff334155));
        g.drawRoundedRectangle(area.toFloat(), 8.0f, 1.0f);

        g.setColour(juce::Colour(0xff38bdf8));
        g.setFont(juce::FontOptions(12.5f, juce::Font::bold));
        g.drawText(heading, area.getX() + 12, area.getY() + 8, area.getWidth() - 24, 18,
                   juce::Justification::centredLeft);
    };

    drawPanel({ 16, 48, 286, 175 }, "HARMONIC MAPPING");
    drawPanel({ 314, 48, 610, 175 }, "OSCILLATORS");
    drawPanel({ 16, 235, 436, 165 }, "FILTER");
    drawPanel({ 464, 235, 460, 165 }, "LFO & STEREO DELAY");
    drawPanel({ 16, 412, 908, 132 }, "AMP & FILTER ENVELOPES");
}

void HarmonicSeriesSynthesiserAudioProcessorEditor::resized()
{
    titleLabel.setBounds(18, 12, 500, 28);

    // Harmonic mapping row (knobs 0..3)
    for (int i = 0; i < 4 && i < static_cast<int>(knobs.size()); ++i)
        layoutKnob(*knobs[static_cast<size_t>(i)], { 26 + i * 68, 76, 65, 136 });

    // Oscillator controls (2 dropdowns + knobs 4..9)
    layoutChoice(osc1WaveCtrl, { 326, 78, 88, 38 });
    layoutChoice(osc2WaveCtrl, { 420, 78, 88, 38 });
    for (int i = 0; i < 6; ++i)
    {
        const int idx = 4 + i;
        if (idx < static_cast<int>(knobs.size()))
            layoutKnob(*knobs[static_cast<size_t>(idx)], { 514 + i * 66, 76, 63, 136 });
    }

    // Filter controls (2 dropdowns + knobs 10..13)
    layoutChoice(filterTypeCtrl, { 28, 266, 98, 38 });
    layoutChoice(filterSlopeCtrl, { 28, 312, 98, 38 });
    for (int i = 0; i < 4; ++i)
    {
        const int idx = 10 + i;
        if (idx < static_cast<int>(knobs.size()))
            layoutKnob(*knobs[static_cast<size_t>(idx)], { 136 + i * 76, 262, 73, 128 });
    }

    // LFO & Delay controls (Sync toggle + 2 dropdowns + knobs 14..19)
    lfoSyncButton.setBounds(476, 264, 76, 22);
    layoutChoice(lfoSyncDivCtrl, { 476, 290, 76, 36 });
    layoutChoice(lfoDestCtrl, { 476, 330, 76, 36 });

    for (int i = 0; i < 6; ++i)
    {
        const int idx = 14 + i;
        if (idx < static_cast<int>(knobs.size()))
            layoutKnob(*knobs[static_cast<size_t>(idx)], { 558 + i * 59, 262, 56, 128 });
    }

    // Envelopes (knobs 20..27)
    for (int i = 0; i < 8; ++i)
    {
        const int idx = 20 + i;
        if (idx < static_cast<int>(knobs.size()))
            layoutKnob(*knobs[static_cast<size_t>(idx)], { 28 + i * 111, 436, 105, 100 });
    }
}
