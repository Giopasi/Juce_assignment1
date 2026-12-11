#pragma once


namespace tremolo {

class LfoVisualizer : public juce::Component, private juce::Timer {
public:
  explicit LfoVisualizer(std::atomic<float>& phaseRef) : lfoPhase(phaseRef) {
    startTimerHz(60);  // ~60 fps
  }

  ~LfoVisualizer() override { stopTimer(); }

  void setLfoWaveform(Tremolo::LfoWaveform waveform) {
    if (currentWaveform != waveform) {
      currentWaveform = waveform;
      repaint();
    }
  }

  void paint(juce::Graphics& g) override {
    juce::Path waveform;

    const auto strokeWidth = 4.0f;
    const auto halfHeight = getHeight() / 2.0f;
    const auto amplitude = halfHeight - strokeWidth / 2.0f;

    const auto frequency = 0.05f;  // radianti per pixel

    // fase corrente dell'LFO: 0..1 -> radianti
    const auto phase = lfoPhase.load() * juce::MathConstants<float>::twoPi;

    auto getWaveformValue = [this](float angle) {
      switch (currentWaveform) {
        case Tremolo::LfoWaveform::sine:
          return std::sin(angle);

        case Tremolo::LfoWaveform::triangle:
          return (2.0f / juce::MathConstants<float>::pi) *
                 std::asin(std::sin(angle));
      }

      return 0.0f;
    };

    // il segno meno fa andare i picchi positivi verso l'alto
    waveform.startNewSubPath(
        0.0f, halfHeight - amplitude * getWaveformValue(phase));

    for (const auto x : std::views::iota(1, getWidth())) {
      const auto angle = phase + frequency * static_cast<float>(x);

      waveform.lineTo(static_cast<float>(x),
                      halfHeight - amplitude * getWaveformValue(angle));
    }

    g.setColour(juce::Colours::orange);

    g.strokePath(waveform,
                 juce::PathStrokeType{strokeWidth, juce::PathStrokeType::mitered,
                                      juce::PathStrokeType::rounded});
  }

private:
  void timerCallback() override { repaint(); }

  std::atomic<float>& lfoPhase;

  Tremolo::LfoWaveform currentWaveform = Tremolo::LfoWaveform::sine;
};

}  // namespace tremolo
