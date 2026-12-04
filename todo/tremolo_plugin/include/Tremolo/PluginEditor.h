#pragma once

namespace tremolo {
class PluginEditor : public juce::AudioProcessorEditor {
public:
  explicit PluginEditor(PluginProcessor&);
  void resized() override;

private:

  juce::ImageComponent background;
  juce::ImageComponent logo;
  juce::ToggleButton waveformToggle{"Triangle"};

  RateSlider rateSlider;
  juce::SliderParameterAttachment rateAttachment;
  juce::ToggleButton bypassButton{"Bypass"};
  juce::ButtonParameterAttachment bypassAttachment;
  LfoVisualizer lfoVisualizer;

  JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(PluginEditor)
};
}  // namespace tremolo
