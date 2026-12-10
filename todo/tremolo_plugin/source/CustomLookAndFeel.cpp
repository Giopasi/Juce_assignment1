namespace tremolo {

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

} // namespace tremolo // namespace tremolo
