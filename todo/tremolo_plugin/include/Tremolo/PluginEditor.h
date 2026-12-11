#pragma once

namespace tremolo {
    class PluginEditor : public juce::AudioProcessorEditor {
    public:
        explicit PluginEditor(PluginProcessor&);
        ~PluginEditor() override;
        void resized() override;

    private:
        // dichiarato per primo: costruito prima e distrutto dopo i componenti
        // che lo usano
        CustomLookAndFeel lookAndFeel;

        juce::ImageComponent background;
        juce::ImageComponent logo;

        juce::Label waveformLabel{"waveform laberl", "WAVEFORM"};
        juce::ComboBox waveformComboBox;
        juce::ComboBoxParameterAttachment waveformAttachment;

        juce::Label rateLabel{"rate label", "RATE"};
        juce::Slider rateSlider;
        juce::SliderParameterAttachment rateAttachment;

        juce::Label bypassLabel{"bypass label", "BYPASS"};
        juce::ToggleButton bypassButton{"Bypass"};
        juce::ButtonParameterAttachment bypassAttachment;

        LfoVisualizer lfoVisualizer;

        JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(PluginEditor)
      };
}  // namespace tremolo
