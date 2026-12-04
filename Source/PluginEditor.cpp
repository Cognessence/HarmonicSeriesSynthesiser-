#include "PluginEditor.h"

HarmonicSeriesSynthesiserAudioProcessorEditor::HarmonicSeriesSynthesiserAudioProcessorEditor(
    HarmonicSeriesSynthesiserAudioProcessor& p)
    : AudioProcessorEditor(&p), audioProcessor(p)
{
    setSize(920, 560);

    titleLabel.setText("HARMONIC SERIES SYNTHESISER", juce::dontSendNotification);
    titleLabel.setFont(juce::FontOptions(20.0f, juce::Font::bold));
    titleLabel.setColour(juce::Label::textColourId, juce::Colour(0xffedf2f7));
    addAndMakeVisible(titleLabel);

    addKnob("rootNote", "Root MIDI");
    addKnob("belowMode", "Below (0/1)");
    addKnob("harmonicTilt", "Harmonic Tilt");
    addKnob("glideTime", "Glide (s)");

    addChoice("osc1Wave", "Osc 1", osc1WaveBox);
    addChoice("osc2Wave", "Osc 2", osc2WaveBox);
    addKnob("osc2HarmonicMult", "Osc 2 Harm");
    addKnob("osc2FineCents", "Osc 2 Cents");
    addKnob("oscMix", "Osc Mix");
    addKnob("pulseWidth", "Pulse Width");
    addKnob("subLevel", "Sub Level");
    addKnob("driftAmount", "Drift");

    addChoice("filterType", "Filter", filterTypeBox);
    addChoice("filterSlope", "Slope", filterSlopeBox);
    addKnob("cutoffHz", "Cutoff Hz");
    addKnob("resonance", "Resonance");
    addKnob("filterEnvAmt", "Env Depth");
    addKnob("keyTrack", "Key Track");

    addKnob("ampAttack", "Amp A");
    addKnob("ampDecay", "Amp D");
    addKnob("ampSustain", "Amp S");
    addKnob("ampRelease", "Amp R");
    addKnob("fltAttack", "Flt A");
    addKnob("fltDecay", "Flt D");
    addKnob("fltSustain", "Flt S");
    addKnob("fltRelease", "Flt R");

    lfoSyncAttachment = std::make_unique<ButtonAttachment>(
        audioProcessor.apvts, "lfoSync", lfoSyncButton);
    lfoSyncButton.setColour(juce::ToggleButton::textColourId, juce::Colour(0xffe2e8f0));
    addAndMakeVisible(lfoSyncButton);

    addChoice("lfoSyncDiv", "Sync Div", lfoSyncDivBox);
    addChoice("lfoDest", "LFO Dest", lfoDestBox);
    addKnob("lfoRateHz", "LFO Hz");
    addKnob("lfoDepth", "LFO Depth");

    addKnob("stereoWidth", "Width");
    addKnob("delayMix", "Delay Mix");
    addKnob("delayFeedback", "Feedback");
    addKnob("masterGain", "Output dB");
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
    const juce::String& paramID, const juce::String& text, juce::ComboBox& box)
{
    auto* param = dynamic_cast<juce::AudioParameterChoice*>(audioProcessor.apvts.getParameter(paramID));
    if (param != nullptr)
    {
        box.clear();
        box.addItemList(param->choices, 1);
    }
    box.setColour(juce::ComboBox::backgroundColourId, juce::Colour(0xff1e293b));
    box.setColour(juce::ComboBox::textColourId, juce::Colour(0xfff1f5f9));
    box.setColour(juce::ComboBox::outlineColourId, juce::Colour(0xff475569));
    addAndMakeVisible(box);

    auto lbl = std::make_unique<juce::Label>();
    lbl->setText(text, juce::dontSendNotification);
    lbl->setJustificationType(juce::Justification::centredLeft);
    lbl->setFont(juce::FontOptions(11.5f));
    lbl->setColour(juce::Label::textColourId, juce::Colour(0xffcbd5e1));
    addAndMakeVisible(*lbl);

    comboAttachments.push_back(std::make_unique<ComboAttachment>(audioProcessor.apvts, paramID, box));

    // Store label inside a dummy knob entry or manage via separate vector
    auto holder = std::make_unique<RotaryKnob>();
    holder->label.setText(text, juce::dontSendNotification);
    holder->label.setJustificationType(juce::Justification::centred);
    holder->label.setFont(juce::FontOptions(11.5f));
    holder->label.setColour(juce::Label::textColourId, juce::Colour(0xffcbd5e1));
    addAndMakeVisible(holder->label);
    knobs.push_back(std::move(holder));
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

    drawPanel({ 16, 48, 280, 175 }, "HARMONIC MAPPING");
    drawPanel({ 308, 48, 596, 175 }, "OSCILLATORS");
    drawPanel({ 16, 235, 430, 165 }, "FILTER");
    drawPanel({ 458, 235, 446, 165 }, "LFO & STEREO DELAY");
    drawPanel({ 16, 412, 888, 132 }, "AMP & FILTER ENVELOPES");
}

void HarmonicSeriesSynthesiserAudioProcessorEditor::resized()
{
    titleLabel.setBounds(18, 12, 500, 28);

    auto layoutKnobInCell = [](RotaryKnob* k, juce::Rectangle<int> cell)
    {
        if (k == nullptr)
            return;
        k->label.setBounds(cell.getX(), cell.getY(), cell.getWidth(), 16);
        auto sliderArea = cell.withTrimmedTop(16);
        if (k->slider.getParentComponent() != nullptr)
        {
            k->slider.setVisible(true);
            k->slider.setBounds(sliderArea);
        }
    };

    // Harmonic mapping row (4 items)
    const int hmW = 64;
    for (int i = 0; i < 4 && i < static_cast<int>(knobs.size()); ++i)
        layoutKnobInCell(knobs[static_cast<size_t>(i)].get(), { 26 + i * (hmW + 4), 76, hmW, 136 });

    // Oscillator controls
    osc1WaveBox.setBounds(320, 82, 86, 24);
    osc2WaveBox.setBounds(414, 82, 86, 24);
    const int oscKnobStart = 4;
    for (int i = 0; i < 6; ++i)
    {
        const int idx = oscKnobStart + i;
        if (idx < static_cast<int>(knobs.size()))
            layoutKnobInCell(knobs[static_cast<size_t>(idx)].get(), { 508 + i * 64, 76, 62, 136 });
    }

    // Filter controls
    filterTypeBox.setBounds(28, 270, 96, 24);
    filterSlopeBox.setBounds(28, 314, 96, 24);
    const int fltKnobStart = 10;
    for (int i = 0; i < 4; ++i)
    {
        const int idx = fltKnobStart + i;
        if (idx < static_cast<int>(knobs.size()))
            layoutKnobInCell(knobs[static_cast<size_t>(idx)].get(), { 134 + i * 76, 262, 72, 128 });
    }

    // LFO & Delay controls
    lfoSyncButton.setBounds(470, 266, 74, 24);
    lfoSyncDivBox.setBounds(470, 296, 74, 24);
    lfoDestBox.setBounds(470, 326, 74, 24);

    const int lfoKnobStart = 14;
    for (int i = 0; i < 6; ++i)
    {
        const int idx = lfoKnobStart + i;
        if (idx < static_cast<int>(knobs.size()))
            layoutKnobInCell(knobs[static_cast<size_t>(idx)].get(), { 552 + i * 57, 262, 55, 128 });
    }

    // Envelopes (8 ADSR knobs)
    const int envKnobStart = 20;
    for (int i = 0; i < 8; ++i)
    {
        const int idx = envKnobStart + i;
        if (idx < static_cast<int>(knobs.size()))
            layoutKnobInCell(knobs[static_cast<size_t>(idx)].get(), { 28 + i * 108, 436, 102, 100 });
    }
}
