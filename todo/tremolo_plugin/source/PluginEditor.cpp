namespace tremolo {
PluginEditor::PluginEditor(PluginProcessor& p)
    : AudioProcessorEditor(&p),
      waveformAttachment{p.getParameterRefs().waveform, waveformComboBox},
      rateAttachment{p.getParameterRefs().rate, rateSlider},
      bypassAttachment{p.getParameterRefs().bypassed, bypassButton},
      lfoVisualizer(p.lfoPhaseForUI) {
  background.setImage(juce::ImageCache::getFromMemory(
      assets::Background_png, assets::Background_pngSize));

  logo.setImage(
      juce::ImageCache::getFromMemory(assets::Logo_png, assets::Logo_pngSize));

  addAndMakeVisible(background);
  addAndMakeVisible(logo);

  addAndMakeVisible(waveformLabel);
  waveformLabel.setFont(juce::Font(juce::FontOptions(12.0f)));
  waveformComboBox.addItemList(p.getParameterRefs().waveform.choices, 1);
  waveformComboBox.onChange = [this]() {
    lfoVisualizer.setLfoWaveform(static_cast<Tremolo::LfoWaveform>(
        waveformComboBox.getSelectedItemIndex()));  // gli id partono da 1,
                                                    // l'indice da 0
  };
  waveformAttachment.sendInitialUpdate();
  addAndMakeVisible(waveformComboBox);

  rateLabel.setInterceptsMouseClicks(false, false);
  rateLabel.setFont(juce::Font(juce::FontOptions(16.0f)));

  addAndMakeVisible(lfoVisualizer);
  setLookAndFeel(&lookAndFeel);
  rateSlider.setSliderStyle(juce::Slider::SliderStyle::Rotary);
  rateSlider.setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0);
  rateSlider.setPopupDisplayEnabled(true, true, this);

  rateSlider.setTextValueSuffix(" Hz");
  addAndMakeVisible(rateSlider);
  rateLabel.setColour(
      juce::Label::textColourId,
      CustomLookAndFeel::getColor(CustomLookAndFeel::Colors::paleBlue));
  addAndMakeVisible(rateLabel);

  bypassLabel.setInterceptsMouseClicks(false, false);
  bypassButton.onClick = [this]() {
    bypassButton.setButtonText(bypassButton.getToggleState() ? "Bypassed"
                                                             : "OFF");
  };
  bypassButton.onClick();
  addAndMakeVisible(bypassButton);
  addAndMakeVisible(bypassLabel);
  bypassLabel.setFont(juce::Font(juce::FontOptions(12.0f)));

  waveformComboBox.onChange();  // allinea il visualizzatore subito all'avvio

  // Make sure that before the constructor has finished, you've set the
  // editor's size to whatever you need it to be.
  setSize(540, 270);
}

PluginEditor::~PluginEditor() {
  setLookAndFeel(nullptr);
}

void PluginEditor::resized() {
  const auto bounds = getLocalBounds();

  background.setBounds(bounds);

  const int logoWidth = 105;
  const int logoHeight = 24;
  const int margin = 16;

  logo.setBounds({margin, 16, logoWidth, logoHeight});

  // speculare al bypassButton: stesso y e altezza, ma a sinistra
  waveformComboBox.setBounds(16, 66, 132, 28);

  auto rateSliderBounds = bounds;
  rateSliderBounds.removeFromLeft(230);
  rateSliderBounds.removeFromRight(230);
  rateSliderBounds.removeFromTop(40);
  rateSliderBounds.removeFromBottom(150);
  rateSlider.setBounds(rateSliderBounds);
  rateLabel.setJustificationType(juce::Justification::centred);
  rateLabel.setBounds(rateSliderBounds);

  auto buttonBounds = bounds;
  buttonBounds.removeFromTop(66);
  buttonBounds.removeFromRight(16);
  buttonBounds.removeFromBottom(176);
  buttonBounds.removeFromLeft(392);
  bypassButton.setBounds(buttonBounds);
  const auto bypassLabelBounds =
      buttonBounds.translated(0, -buttonBounds.getHeight());
  bypassLabel.setBounds(bypassLabelBounds);  // <-- era buttonBounds

  auto waveformComboBoxBounds = bounds;
  waveformComboBoxBounds.removeFromTop(66);
  waveformComboBoxBounds.removeFromRight(392);
  waveformComboBoxBounds.removeFromBottom(176);
  waveformComboBoxBounds.removeFromLeft(16);
  waveformComboBox.setBounds(waveformComboBoxBounds);

  const auto waveformLabelBounds =
      waveformComboBoxBounds.translated(0, -waveformComboBoxBounds.getHeight());
  waveformLabel.setBounds(waveformLabelBounds);
  lfoVisualizer.setBounds({18, 149, 504, 92});
}
}  // namespace tremolo
