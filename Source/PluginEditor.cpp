#include "PluginEditor.h"

KreoTimeShiftAudioProcessorEditor::KreoTimeShiftAudioProcessorEditor(KreoTimeShiftAudioProcessor& p)
    : AudioProcessorEditor(&p), processor(p)
{
    setSize(420, 260);
    titleLabel.setText("KREO TIME SHIFT", juce::dontSendNotification);
    titleLabel.setFont(juce::Font(juce::FontOptions(25.0f, juce::Font::bold)));
    titleLabel.setColour(juce::Label::textColourId, juce::Colour(0xfff2f4f8));
    titleLabel.setJustificationType(juce::Justification::centred);
    addAndMakeVisible(titleLabel);

    offsetSlider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    offsetSlider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 150, 34);
    offsetSlider.setRange(-1000.0, 1000.0, 0.01);
    offsetSlider.setTextValueSuffix(" ms");
    offsetSlider.setColour(juce::Slider::rotarySliderFillColourId, juce::Colour(0xff35c98a));
    offsetSlider.setColour(juce::Slider::thumbColourId, juce::Colour(0xfff2f4f8));
    offsetSlider.setColour(juce::Slider::textBoxTextColourId, juce::Colour(0xfff2f4f8));
    offsetSlider.setColour(juce::Slider::textBoxBackgroundColourId, juce::Colour(0xff30343d));
    offsetSlider.setColour(juce::Slider::textBoxOutlineColourId, juce::Colours::transparentBlack);
    addAndMakeVisible(offsetSlider);
    offsetAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(processor.parameters, "offsetMs", offsetSlider);

    rangeLabel.setText("ADVANCE  |  -1000 ms                         +1000 ms  |  DELAY", juce::dontSendNotification);
    rangeLabel.setJustificationType(juce::Justification::centred);
    rangeLabel.setColour(juce::Label::textColourId, juce::Colour(0xffaeb5c2));
    rangeLabel.setFont(juce::Font(juce::FontOptions(11.0f)));
    addAndMakeVisible(rangeLabel);

    resetButton.setColour(juce::TextButton::buttonColourId, juce::Colour(0xff30343d));
    resetButton.setColour(juce::TextButton::textColourOffId, juce::Colour(0xfff2f4f8));
    resetButton.onClick = [this] { offsetSlider.setValue(0.0, juce::sendNotification); };
    addAndMakeVisible(resetButton);
}

void KreoTimeShiftAudioProcessorEditor::paint(juce::Graphics& g)
{
    g.fillAll(juce::Colour(0xff17191f));
    g.setColour(juce::Colour(0xff30343d));
    g.drawRoundedRectangle(getLocalBounds().toFloat().reduced(8.0f), 12.0f, 1.0f);
}

void KreoTimeShiftAudioProcessorEditor::resized()
{
    auto area = getLocalBounds().reduced(18);
    titleLabel.setBounds(area.removeFromTop(42));
    rangeLabel.setBounds(area.removeFromBottom(22));
    resetButton.setBounds(area.removeFromBottom(34).withSizeKeepingCentre(150, 30));
    offsetSlider.setBounds(area.withSizeKeepingCentre(190, 150));
}