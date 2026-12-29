#pragma once

#include <juce_gui_basics/juce_gui_basics.h>

class CosmicLookAndFeel final : public juce::LookAndFeel_V4
{
public:
    // The supplied artwork is at 2x. All editor coordinates are logical pixels.
    static constexpr int width = 543, height = 724;
    static constexpr int padSize = 395;
    static constexpr int padX = 70, padY = 77;
    static constexpr int dialCentres[] = { 124, 271, 418 };
    static constexpr int dialY = 575;

    struct Panel
    {
        Panel();
        juce::Image image;
    };

    juce::Label* createSliderTextBox(juce::Slider&) override;
    void drawRotarySlider(juce::Graphics&, int, int, int, int, float, float, float, juce::Slider&) override;
    void drawButtonBackground(juce::Graphics&, juce::Button&, const juce::Colour&, bool, bool) override;
    void drawButtonText(juce::Graphics&, juce::TextButton&, bool, bool) override;
};
