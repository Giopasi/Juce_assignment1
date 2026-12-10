namespace tremolo {
    juce::Colour CustomLookAndFeel::getColor(Colors colorName) {
        static const std::array colors {
            juce::Colour{0xFFDDECFF},
        };
        return colors.at(juce::toUnderlyingType(colorName));
    }

    CustomLookAndFeel::CustomLookAndFeel() {
        setColour(juce::PopupMenu::backgroundColourId, juce::Colour{0xFF153245});
        setColour(juce::PopupMenu::textColourId, getColor(Colors::paleBlue));
        setColour(juce::ComboBox::textColourId, getColor(Colors::paleBlue));
        setColour(juce::Label::textColourId, juce::Colour{0xFF6EA0C7});
    }

    void CustomLookAndFeel::drawToggleButton(juce::Graphics& g,
                                             juce::ToggleButton& button,
                                             bool shouldDrawButtonAsHighlighted,
                                             bool shouldDrawButtonAsDown) {
        const auto bounds = button.getLocalBounds().toFloat().reduced(2.f);
        const bool bypassed = button.getToggleState();   // true = bypass attivo

        // Colori: bordo del gradiente, centro del gradiente, testo
        juce::Colour outer = bypassed ? juce::Colour{0xFFFF8C1A}   // arancione
        : juce::Colour{0xFF2F6FB5};  // blu
        juce::Colour inner = bypassed ? juce::Colour{0xFF000000}   // nero
        : juce::Colour{0xFFFFFFFF};  // bianco
        juce::Colour text  = bypassed ? juce::Colour{0xFFFFB347}
        : juce::Colour{0xFF1B2B3A};

        // Feedback su hover / click
        if (shouldDrawButtonAsDown)             { outer = outer.darker(0.3f); inner = inner.darker(0.2f); }
        else if (shouldDrawButtonAsHighlighted) { outer = outer.brighter(0.15f); }

        // Gradiente radiale: dal centro (inner) agli angoli (outer)
        juce::ColourGradient gradient(inner, bounds.getCentre(),
                                      outer, bounds.getTopLeft(),
                                      true);                        // true = radiale
        gradient.addColour(0.25, inner);  // mantiene il centro "pieno" prima di sfumare
        g.setGradientFill(gradient);
        g.fillRoundedRectangle(bounds, 4.f);

        // Bordo
        g.setColour(outer.darker(0.5f));
        g.drawRoundedRectangle(bounds, 4.f, 1.5f);

        // Testo
        g.setColour(text);
        g.setFont(juce::FontOptions{}.withName("Arial Black"));
        g.drawText(button.getButtonText(), bounds.toNearestInt(),
                   juce::Justification::centred, false);

    }

    void CustomLookAndFeel::drawRotarySlider(juce::Graphics& g,
                                         int x,
                                         int y,
                                         int width,
                                         int height,
                                         float sliderPos,
                                         const float rotaryStartAngle,
                                         const float rotaryEndAngle,
                                         juce::Slider&) {
  const auto bounds = juce::Rectangle{x, y, width, height};
  const auto knobCanalBounds = bounds.toFloat().reduced(3.75f);

  g.setColour(juce::Colour{0xFF2A3A3B});
  g.fillEllipse(knobCanalBounds);

  const auto valueArcBounds = knobCanalBounds.reduced(0.25f);

  juce::Path arc;
  const auto toAngle =
      rotaryStartAngle + sliderPos * (rotaryEndAngle - rotaryStartAngle);
  arc.addPieSegment(valueArcBounds, rotaryStartAngle, toAngle, 0.f);
  g.setColour(juce::Colours::orange);
  g.fillPath(arc);

  const auto knobBounds = knobCanalBounds.reduced(4.f);

  auto knobFill = juce::ColourGradient::vertical(
      juce::Colour{0xFF4A7090}, juce::Colour{0xFF060F1C}, knobBounds);
  knobFill.addColour(0.29, juce::Colour{0xFF396086});
  knobFill.addColour(0.75, juce::Colour{0xFF2C3648});
  g.setGradientFill(knobFill);
  g.fillEllipse(knobBounds);

  // Knob stroke
  g.setColour(juce::Colour{0x400B1E3A});
  constexpr auto knobStrokeThickness = 1.33f;
  g.drawEllipse(knobBounds.reduced(knobStrokeThickness / 2.f),
                knobStrokeThickness);

  // Knob top
  const auto knobTopBounds = knobBounds.reduced(7.f);
  auto knobTopFill = juce::ColourGradient{juce::Colour{0xFF6697CB},
                                          knobTopBounds.getCentreX(),
                                          knobTopBounds.getY() - 7.f,
                                          juce::Colour{0xFF1B1E48},
                                          knobTopBounds.getCentreX(),
                                          knobTopBounds.getBottom() + 41.f,
                                          true};
  knobTopFill.addColour(0.66, juce::Colour{0xFF0C2338});
  g.setGradientFill(knobTopFill);
  g.fillEllipse(knobTopBounds);

  // Knob top edge
  auto knobTopEdgeFill = juce::ColourGradient{juce::Colour{0xFF8FFFFF},
                                              knobTopBounds.getCentreX(),
                                              knobTopBounds.getY(),
                                              juce::Colour{0xFF1A0F4E},
                                              knobTopBounds.getCentreX(),
                                              knobTopBounds.getBottom() + 6.f,
                                              true};
  knobTopEdgeFill.addColour(0.55, juce::Colour{0xFF8078F4});
  g.setGradientFill(knobTopEdgeFill);
  g.setOpacity(0.1f);
  g.drawEllipse(knobTopBounds, 1.f);
}

} // namespace tremolo // namespace tremolo
