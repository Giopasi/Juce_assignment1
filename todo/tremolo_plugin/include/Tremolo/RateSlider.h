#pragma once

namespace tremolo {
    class RateSlider : public juce::Slider {
    public:
        void paint(juce::Graphics& g) override {
            auto bounds = getLocalBounds().toFloat().reduced(4.0f);

            auto rotaryParams = getRotaryParameters();

            auto startAngle = rotaryParams.startAngleRadians;
            auto endAngle = rotaryParams.endAngleRadians;

            auto sliderPos = (float)valueToProportionOfLength(getValue());

            auto currentAngle = startAngle
                              + sliderPos * (endAngle - startAngle);

            juce::Path arc;

            arc.addArc(
                bounds.getX(),
                bounds.getY(),
                bounds.getWidth(),
                bounds.getHeight(),
                startAngle,
                currentAngle,
                true
            );

            g.setColour(juce::Colours::orange);

            g.strokePath(
                arc,
                juce::PathStrokeType(4.0f)
            );
        }
    };
}
