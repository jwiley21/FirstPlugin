#include "CosmicLookAndFeel.h"
#include <OrbitalPanArtwork.h>

namespace
{
using namespace juce;
const Colour ink(0xff090822), cream(0xffffefcc), lilac(0xffd68af5);
constexpr float sweep = MathConstants<float>::pi * 0.78f;
constexpr float dialRadius = 52.0f;

void drawSmoke(Graphics& g)
{
    // Coordinates in the original double-resolution illustration.
    Path smoke;
    smoke.startNewSubPath(65, 269);
    smoke.cubicTo(48, 254, 89, 247, 59, 224);
    smoke.cubicTo(35, 206, 88, 202, 62, 176);
    smoke.cubicTo(102, 202, 46, 207, 67, 223);
    smoke.cubicTo(97, 247, 55, 257, 65, 269);
    g.setGradientFill(ColourGradient(cream, 65, 268, lilac.withAlpha(0.15f), 61, 177, false));
    g.fillPath(smoke);
    g.setColour(ink);
    g.drawLine(98, 276, 64, 269, 10);
    g.setColour(cream);
    g.drawLine(97, 276, 64, 269, 5);
    g.setColour(Colour(0xffff693d));
    g.fillEllipse(60, 265, 8, 8);
    g.setColour(Colour(0xffffd15a));
    g.fillEllipse(61, 266, 4, 4);
}

void drawTrack(Graphics& g, float x, float y)
{
    const Point<float> centre(x, y);
    g.setColour(Colour(0xff985dbd));
    for (int tick = -14; tick <= 14; ++tick)
    {
        const auto angle = sweep * (float) tick / 14.0f;
        g.drawLine({ centre.getPointOnCircumference(56, angle),
                     centre.getPointOnCircumference(62, angle) }, 1.0f);
    }
    Path arc;
    arc.addCentredArc(x, y, dialRadius, dialRadius, 0, -sweep, sweep, true);
    g.setColour(lilac);
    g.strokePath(arc, PathStrokeType(3.2f));
    g.drawLine(x, y - dialRadius, x, y - dialRadius + 9, 1.5f);
    g.drawRoundedRectangle(x - 45, 637, 90, 26, 6, 1.3f);
}

void drawPlanet(Graphics& g, Point<float> centre, Colour colour, float tilt)
{
    Graphics::ScopedSaveState save(g);
    g.addTransform(AffineTransform::rotation(tilt).translated(centre.x, centre.y));
    const Rectangle<float> rings(-18.5f, -5, 37, 10);
    const Rectangle<float> planet(-11.5f, -11.5f, 23, 23);
    const auto drawRings = [&]
    {
        g.setColour(ink);
        g.drawEllipse(rings, 5);
        g.setColour(cream);
        g.drawEllipse(rings, 2.5f);
    };
    drawRings();
    g.setGradientFill(ColourGradient(colour.brighter(0.15f), -5, -8,
                                     colour.darker(0.35f), 6, 11, false));
    g.fillEllipse(planet);
    {
        Graphics::ScopedSaveState clip(g);
        Path disc;
        disc.addEllipse(planet);
        g.reduceClipRegion(disc);
        for (float top : { -17.0f, -12.0f, 0.0f })
        {
            g.setColour(ink.withAlpha(0.8f));
            g.drawEllipse(-14, top, 28, 10, 1.2f);
            g.setColour(cream.withAlpha(0.65f));
            g.drawEllipse(-14, top + 1, 28, 10, 1);
        }
    }
    g.setColour(ink);
    g.drawEllipse(planet, 2);
    g.setColour(cream);
    g.drawEllipse(planet.reduced(0.7f), 0.8f);
    g.reduceClipRegion(Rectangle<int>(-24, 0, 48, 12));
    drawRings();
}
}

CosmicLookAndFeel::Panel::Panel()
{
    // Compose once per group of open editors. Keep the lettering, border,
    // saucer and suns, replacing every example reading with a live control.
    const auto art = ImageFileFormat::loadFrom(OrbitalPanArtwork::Retro_cosmic_OrbitalPan_stereo_scope_png,
                                               OrbitalPanArtwork::Retro_cosmic_OrbitalPan_stereo_scope_pngSize);
    jassert(art.getWidth() == width * 2 && art.getHeight() == height * 2);
    image = art.createCopy();
    Graphics g(image);
    drawSmoke(g);
    const float cx = 2 * padX + padSize, cy = 2 * padY + padSize;
    g.setGradientFill(ColourGradient(Colour(0xff04041b), cx, cy, Colour(0xff07051e), cx, cy + 370, true));
    g.fillEllipse(cx - 374, cy - 374, 748, 748);
    g.setColour(Colour(0xff693e90));
    g.drawLine(cx - 341, cy, cx + 341, cy, 2);
    g.drawLine(cx, cy - 340, cx, cy + 340, 2);
    g.setColour(lilac);
    g.drawEllipse(cx - 375, cy - 375, 750, 750, 4);
    for (int sign : { -1, 1 })
    {
        g.drawLine(cx + sign * 347, cy, cx + sign * 370, cy, 4);
        g.drawLine(cx, cy + sign * 346, cx, cy + sign * 370, 4);
    }

    g.setColour(Colour(0xff0b0922));
    g.fillRoundedRectangle(887, 179, 161, 128, 10);
    g.fillRoundedRectangle(930, 320, 68, 44, 18); // behind the zoom readout
    g.setGradientFill(ColourGradient(Colour(0xff080720), 545, 1014,
                                     Colour(0xff090822), 545, 1334, false));
    g.fillRoundedRectangle(112, 1014, 858, 320, 45);
    g.addTransform(AffineTransform::scale(2));
    for (auto x : dialCentres)
    {
        drawTrack(g, (float) x, dialY);
        g.drawImage(art, x - 19, dialY - 19, 38, 38, 505, 1112, 76, 76);
    }
}

juce::Label* CosmicLookAndFeel::createSliderTextBox(juce::Slider& slider)
{
    auto* box = LookAndFeel_V4::createSliderTextBox(slider);
    box->setFont(FontOptions(19.0f, Font::bold));
    box->setBorderSize(BorderSize<int>(0));
    box->setColour(Label::textColourId, cream);
    box->setColour(Label::backgroundColourId, Colours::transparentBlack);
    box->setColour(Label::outlineColourId, Colours::transparentBlack);
    box->setColour(TextEditor::backgroundColourId, ink);
    box->setColour(TextEditor::textColourId, cream);
    box->setColour(TextEditor::highlightColourId, Colour(0xff713493));
    box->setColour(TextEditor::focusedOutlineColourId, lilac);
    return box;
}

void CosmicLookAndFeel::drawRotarySlider(Graphics& g, int x, int y, int w, int h, float value,
                                         float, float, Slider& slider)
{
    // Extra room above the dial lets the planet clear the track at noon.
    const Point<float> centre((float) x + 0.5f * (float) w, (float) (y + h - 62));
    const auto position = centre.getPointOnCircumference(dialRadius, (2 * value - 1) * sweep);
    drawPlanet(g, position, slider.findColour(Slider::thumbColourId),
               slider.getName() == "Depth" ? -0.16f : -0.40f);
}

void CosmicLookAndFeel::drawButtonBackground(Graphics& g, Button& button, const Colour& fill,
                                             bool over, bool down)
{
    const auto bounds = button.getLocalBounds().toFloat().reduced(1);
    const auto highlight = over || button.hasKeyboardFocus(false);
    g.setColour(fill.brighter(down ? 0.6f : highlight ? 0.22f : 0.0f));
    const auto text = button.getButtonText();
    if (text == "i" || text == "+" || text == "-")
    {
        const auto disc = bounds.reduced(text == "i" ? 2.0f : 0.5f);
        const float fade = button.isEnabled() ? 1.0f : 0.35f;
        g.fillEllipse(disc);
        g.setColour((highlight && button.isEnabled() ? cream : lilac).withMultipliedAlpha(fade));
        g.drawEllipse(disc, text == "i" ? 1.1f : 1.4f);
        return;
    }
    g.fillRoundedRectangle(bounds, 6);
    g.setColour(highlight ? cream : lilac);
    g.drawRoundedRectangle(bounds, 6, 1.5f);
}

void CosmicLookAndFeel::drawButtonText(Graphics& g, TextButton& button, bool, bool)
{
    const bool info = button.getButtonText() == "i";
    const auto text = button.getButtonText();
    if (text == "+" || text == "-")
    {
        // Drawn as bars so both signs sit exactly in the centre of the disc.
        const auto centre = button.getLocalBounds().toFloat().getCentre();
        const auto bar = Rectangle<float>(10.0f, 2.2f).withCentre(centre);
        g.setColour(cream.withAlpha(button.isEnabled() ? 1.0f : 0.35f));
        g.fillRoundedRectangle(bar, 1.0f);
        if (text == "+")
            g.fillRoundedRectangle(Rectangle<float>(2.2f, 10.0f).withCentre(centre), 1.0f);
        return;
    }
    g.setColour(button.findColour(button.getToggleState() ? TextButton::textColourOnId
                                                         : TextButton::textColourOffId));
    g.setFont(FontOptions(info ? 12.5f : 17.5f, Font::bold));
    g.drawText(button.getButtonText(), button.getLocalBounds(), Justification::centred);
}
