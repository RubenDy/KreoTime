#pragma once
#include <JuceHeader.h>
#include "PluginProcessor.h"

class KreoTimeShiftAudioProcessorEditor : public juce::AudioProcessorEditor
{
public:
    explicit KreoTimeShiftAudioProcessorEditor(KreoTimeShiftAudioProcessor&);
    ~KreoTimeShiftAudioProcessorEditor() override = default;
    void paint(juce::Graphics&) override;
    void resized() override;
private:
    KreoTimeShiftAudioProcessor& processor;
    juce::Slider offsetSlider;
    juce::Label titleLabel, valueLabel, rangeLabel;
    juce::TextButton resetButton { "RESET TO ZERO" };
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> offsetAttachment;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(KreoTimeShiftAudioProcessorEditor)
};