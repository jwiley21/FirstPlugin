#include "PluginEditor.h"
#include "OrbitalPanBuildInfo.h"

namespace
{
const std::array<juce::Colour, 3> bandColours {
    juce::Colour(0xff39a9ff), juce::Colour(0xff43df88), juce::Colour(0xffff5b65)
};
}

XYPad::XYPad(juce::AudioProcessorValueTreeState& state)
    : apvts(state)
{
    posXParam = apvts.getParameter("PosX");
    posYParam = apvts.getParameter("PosY");

    posXAttachment = std::make_unique<juce::ParameterAttachment>(
        *posXParam,
        [this](float newValue)
        {
            currentX = newValue;
            repaint();
        },
        nullptr);

    posYAttachment = std::make_unique<juce::ParameterAttachment>(
        *posYParam,
        [this](float newValue)
        {
            currentY = newValue;
            repaint();
        },
        nullptr);

    posXAttachment->sendInitialUpdate();
    posYAttachment->sendInitialUpdate();

    scopePoints.resize(static_cast<size_t>(ScopeConstants::bufferSize * 3));
}

XYPad::~XYPad() = default;

void XYPad::paint(juce::Graphics& g)
{
    auto bounds = getLocalBounds().toFloat().reduced(10.0f);
    const float diameter = juce::jmin(bounds.getWidth(), bounds.getHeight());
    const auto centre = bounds.getCentre();
    const float radius = diameter * 0.5f;

    juce::Rectangle<float> circleBounds(
        centre.x - radius, centre.y - radius, diameter, diameter);

    drawScope(g, circleBounds, radius);

    auto dot = juce::Point<float>(currentX, currentY);
    if (dot.getDistanceFromOrigin() > 1.0f)
        dot /= dot.getDistanceFromOrigin();
    const float dotX = centre.x + dot.x * radius;
    const float dotY = centre.y - dot.y * radius;

    g.setColour(juce::Colour(0xff0b0524));
    g.fillEllipse(dotX - 7.0f, dotY - 7.0f, 14.0f, 14.0f);
    g.setColour(juce::Colour(0xffffc839));
    g.fillEllipse(dotX - 6.0f, dotY - 6.0f, 12.0f, 12.0f);
}

void XYPad::resized()
{
}

void XYPad::mouseDown(const juce::MouseEvent& event)
{
    if (posXParam != nullptr && posYParam != nullptr)
    {
        posXParam->beginChangeGesture();
        posYParam->beginChangeGesture();
    }
    setFromMouse(event.position);
}

void XYPad::mouseDrag(const juce::MouseEvent& event)
{
    setFromMouse(event.position);
}

void XYPad::mouseUp(const juce::MouseEvent& event)
{
    juce::ignoreUnused(event);
    if (posXParam != nullptr && posYParam != nullptr)
    {
        posXParam->endChangeGesture();
        posYParam->endChangeGesture();
    }
}

void XYPad::setScopeEnabled(bool enabled)
{
    if (scopeEnabled == enabled)
        return;

    scopeEnabled = enabled;
    clearScope();
}

void XYPad::setZoom(float newZoom)
{
    zoom = newZoom;
    repaint(getScopeRepaintArea());
}

void XYPad::clearScope()
{
    scopeWriteIndex = 0;
    scopePointCount = 0;
    repaint(getScopeRepaintArea());
}

void XYPad::pushScopeSamples(const ScopeFrame* frames, int numFrames)
{
    if (!scopeEnabled || frames == nullptr || numFrames <= 0)
        return;

    const int capacity = static_cast<int>(scopePoints.size());
    const double now = juce::Time::getMillisecondCounterHiRes() * 0.001;
    for (int i = 0; i < numFrames; ++i)
    {
        const auto age = (numFrames - 1 - i) / ScopeConstants::targetRateHz;
        if (age >= ScopeConstants::persistenceSeconds)
            continue;
        for (size_t band = 0; band < 3; ++band)
        {
            if (frames[i].power(band) < 0.000001f)
                continue;
            const float l = frames[i].left[band];
            const float r = frames[i].right[band];

            // Conventional vectorscope: mono is vertical, stereo differences
            // spread horizontally. Colour describes frequency, not position.
            const juce::Point<float> point { (r - l) * 0.5f, (l + r) * 0.5f };
            scopePoints[static_cast<size_t>(scopeWriteIndex)] = { point, now - age, band };
            scopeWriteIndex = (scopeWriteIndex + 1) % capacity;
            scopePointCount = juce::jmin(scopePointCount + 1, capacity);
        }
    }
}

void XYPad::refreshScope()
{
    if (scopePointCount == 0)
        return;

    const auto now = juce::Time::getMillisecondCounterHiRes() * 0.001;
    const int capacity = static_cast<int>(scopePoints.size());
    while (scopePointCount > 0)
    {
        const int oldest = (scopeWriteIndex + capacity - scopePointCount) % capacity;
        if (now - scopePoints[static_cast<size_t>(oldest)].timestamp < ScopeConstants::persistenceSeconds)
            break;
        --scopePointCount;
    }
    // One final repaint clears the last dot. Idle transports need no more.
    repaint(getScopeRepaintArea());
}

juce::Rectangle<int> XYPad::getScopeRepaintArea() const
{
    auto bounds = getLocalBounds().reduced(10);
    const int diameter = juce::jmin(bounds.getWidth(), bounds.getHeight());
    const auto centre = bounds.getCentre();
    juce::Rectangle<int> circleBounds(
        centre.x - diameter / 2, centre.y - diameter / 2, diameter, diameter);
    return circleBounds.expanded(2);
}

void XYPad::setFromMouse(const juce::Point<float>& position)
{
    if (posXParam == nullptr || posYParam == nullptr)
        return;

    const auto clamped = clampToCircle(position);
    const auto bounds = getLocalBounds().toFloat().reduced(10.0f);
    const float diameter = juce::jmin(bounds.getWidth(), bounds.getHeight());
    const float radius = diameter * 0.5f;
    const auto centre = bounds.getCentre();

    const float normX = (clamped.x - centre.x) / radius;
    const float normY = (centre.y - clamped.y) / radius;

    currentX = juce::jlimit(-1.0f, 1.0f, normX);
    currentY = juce::jlimit(-1.0f, 1.0f, normY);

    posXParam->setValueNotifyingHost(posXParam->convertTo0to1(currentX));
    posYParam->setValueNotifyingHost(posYParam->convertTo0to1(currentY));

    repaint();
}

juce::Point<float> XYPad::clampToCircle(const juce::Point<float>& position) const
{
    const auto bounds = getLocalBounds().toFloat().reduced(10.0f);
    const float diameter = juce::jmin(bounds.getWidth(), bounds.getHeight());
    const float radius = diameter * 0.5f;
    const auto centre = bounds.getCentre();

    auto offset = position - centre;
    const float distance = offset.getDistanceFromOrigin();

    if (distance > radius)
    {
        offset = offset / distance * radius;
        return centre + offset;
    }

    return position;
}

void XYPad::drawScope(juce::Graphics& g, const juce::Rectangle<float>& circleBounds, float radius)
{
    if (!scopeEnabled || scopePointCount == 0 || scopePoints.empty())
        return;

    juce::Graphics::ScopedSaveState state(g);
    juce::Path clip;
    clip.addEllipse(circleBounds);
    g.reduceClipRegion(clip);

    // Keep the original stereo projection. Independent, fading points only.
    const float scopeRadius = radius * 0.92f;
    const auto centre = circleBounds.getCentre();
    const int capacity = static_cast<int>(scopePoints.size());
    const int startIndex = (scopeWriteIndex + capacity - scopePointCount) % capacity;
    const int count = scopePointCount;

    const double now = juce::Time::getMillisecondCounterHiRes() * 0.001;

    for (int i = 0; i < count; ++i)
    {
        const int index = (startIndex + i >= capacity) ? (startIndex + i - capacity) : (startIndex + i);
        const auto& point = scopePoints[static_cast<size_t>(index)];

        const auto age = now - point.timestamp;
        if (age >= ScopeConstants::persistenceSeconds)
            continue;
        const float life = static_cast<float>(1.0 - age / ScopeConstants::persistenceSeconds);
        const float size = 0.9f + 2.3f * life;
        g.setColour(bandColours[point.band].withAlpha(0.72f * life));

        // Linear magnification. Louder points stop at the rim in the same direction.
        auto position = point.position * zoom;
        const auto length = position.getDistanceFromOrigin();
        if (length > 1.0f)
            position /= length;
        const float x = centre.x + position.x * scopeRadius;
        const float y = centre.y - position.y * scopeRadius;
        g.fillEllipse(x - size * 0.5f, y - size * 0.5f, size, size);
    }
}

namespace
{
constexpr std::array<float, 4> zoomSteps { 1.0f, 1.75f, 2.5f, 3.5f };
constexpr std::array<const char*, 4> zoomNames { "1", "1.75", "2.5", "3.5" };
}

OrbitalPanAudioProcessorEditor::OrbitalPanAudioProcessorEditor(OrbitalPanAudioProcessor& p)
    : AudioProcessorEditor(&p), audioProcessor(p), xyPad(p.apvts)
{
    setOpaque(true);
    setLookAndFeel(&theme);
    addAndMakeVisible(xyPad);

    versionLabel.setText(juce::String("v") + OrbitalPanBuildInfo::version, juce::dontSendNotification);
    versionLabel.setName("Plugin version");
    buildLabel.setText(OrbitalPanBuildInfo::buildId, juce::dontSendNotification);
    buildLabel.setName("Plugin build");
    for (auto* label : { &versionLabel, &buildLabel })
    {
        label->setFont(juce::FontOptions(10.5f));
        label->setColour(juce::Label::textColourId, juce::Colour(0xffdba6f7));
        label->setJustificationType(juce::Justification::centred);
        label->setBorderSize(juce::BorderSize<int>(0));
        addAndMakeVisible(label);
    }
    const auto buildDetails = juce::String("Version: ") + OrbitalPanBuildInfo::version
        + "\nBuild: " + OrbitalPanBuildInfo::buildId
        + "\nSource: " + OrbitalPanBuildInfo::sourceCommit
        + "\nUncommitted changes: " + OrbitalPanBuildInfo::sourceModified;
    versionLabel.setTooltip(buildDetails);
    buildLabel.setTooltip(buildDetails);

    for (auto* slider : { &depthSlider, &widthSlider, &mixSlider })
    {
        slider->setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
        slider->setTextBoxStyle(juce::Slider::TextBoxBelow, false, 90, 26);
        addAndMakeVisible(slider);
    }
    depthSlider.setName("Depth");
    mixSlider.setName("Mix");
    depthSlider.setColour(juce::Slider::thumbColourId, juce::Colour(0xffb671df));
    widthSlider.setColour(juce::Slider::thumbColourId, juce::Colour(0xffff926d));
    mixSlider.setColour(juce::Slider::thumbColourId, juce::Colour(0xff35bbce));
    widthSlider.setTextValueSuffix(" %");
    widthSlider.setNumDecimalPlacesToDisplay(1);
    widthSlider.setDoubleClickReturnValue(true, 0.0);
    widthSlider.setTooltip("Added stereo width: 0% is unchanged, 200% is maximum. Preserves the mono sum; protects deep bass.");
    widthSlider.setName("Stereo width");

    // The legend is printed on the panel. Retain its tooltips and accessible names.
    const std::array<juce::String, 3> bandNames { "LOW < 250 Hz", "MID 250 Hz - 4 kHz", "HIGH > 4 kHz" };
    for (size_t i = 0; i < bandLabels.size(); ++i)
    {
        bandLabels[i].setName(bandNames[i]);
        bandLabels[i].setTitle(bandNames[i]);
        bandLabels[i].setTooltip("Frequency bands overlap smoothly at the crossover frequencies. The cloud shows stereo shape, not physical front/back location.");
        addAndMakeVisible(bandLabels[i]);
    }

    depthSlider.setDoubleClickReturnValue(true, 0.5);
    mixSlider.setDoubleClickReturnValue(true, 1.0);
    depthSlider.setTooltip("Strength of the front/back tone, level and reverb effect.");
    mixSlider.setTooltip("Blend between the original signal and all effects, including Width.");

    for (auto* button : { &scopeToggle, &scopeSourceToggle, &scopeInfo, &sourceInfo, &zoomOut, &zoomIn })
    {
        button->setColour(juce::TextButton::buttonColourId, juce::Colour(0xff0c0924));
        button->setColour(juce::TextButton::buttonOnColourId, juce::Colour(0xff743da2));
        button->setColour(juce::TextButton::textColourOffId, juce::Colour(0xffffefcc));
        button->setColour(juce::TextButton::textColourOnId, juce::Colour(0xffffefcc));
        button->setMouseCursor(juce::MouseCursor::PointingHandCursor);
        addAndMakeVisible(button);
    }
    scopeToggle.setColour(juce::TextButton::buttonOnColourId, juce::Colour(0xff0c0924));
    scopeToggle.setColour(juce::TextButton::textColourOffId, juce::Colour(0xff877b9d));
    scopeSourceToggle.setColour(juce::TextButton::buttonColourId, juce::Colour(0xff743da2));
    scopeSourceToggle.setColour(juce::TextButton::buttonOnColourId, juce::Colour(0xff315b83));
    scopeToggle.setButtonText("Scope");
    scopeToggle.setClickingTogglesState(true);
    scopeToggle.setToggleState(true, juce::dontSendNotification);

    scopeSourceToggle.setClickingTogglesState(true);
    scopeSourceToggle.setToggleState(false, juce::dontSendNotification);
    scopeSourceToggle.setButtonText("OUT");

    zoomOut.setTitle("Zoom out");
    zoomIn.setTitle("Zoom in");
    zoomOut.setTooltip("Zoom the scope out. Changes the picture only, not the sound.");
    zoomIn.setTooltip("Zoom the scope in. Changes the picture only, not the sound.");
    zoomOut.onClick = [this] { setZoomStep(audioProcessor.scopeZoomStep - 1); };
    zoomIn.onClick = [this] { setZoomStep(audioProcessor.scopeZoomStep + 1); };
    zoomLabel.setName("Scope zoom");
    zoomLabel.setFont(juce::FontOptions(11.5f, juce::Font::bold));
    zoomLabel.setColour(juce::Label::textColourId, juce::Colour(0xffffefcc));
    zoomLabel.setJustificationType(juce::Justification::centred);
    zoomLabel.setBorderSize(juce::BorderSize<int>(0));
    addAndMakeVisible(zoomLabel);
    setZoomStep(audioProcessor.scopeZoomStep);

    websiteLabel.setName("Website");
    websiteLabel.setText("www.terrestrialaudio.com", juce::dontSendNotification);
    websiteLabel.setFont(juce::FontOptions(10.0f));
    websiteLabel.setColour(juce::Label::textColourId, juce::Colour(0xffdba6f7));
    websiteLabel.setJustificationType(juce::Justification::centred);
    websiteLabel.setBorderSize(juce::BorderSize<int>(0));
    addAndMakeVisible(websiteLabel);

    scopeInfo.setTitle("About Scope");
    sourceInfo.setTitle("About IN and OUT");
    help.setName("Scope help");
    help.setJustificationType(juce::Justification::centred);
    help.setColour(juce::Label::backgroundColourId, juce::Colour(0xff21143c));
    help.setColour(juce::Label::textColourId, juce::Colour(0xffffefcc));
    help.setColour(juce::Label::outlineColourId, juce::Colour(0xffd68af5));
    help.setFont(juce::FontOptions(14.0f));
    addChildComponent(help);
    addMouseListener(this, true);

    scopeInfo.onClick = [this] { showHelp(scopeInfo, "Show or hide the stereo cloud."); };
    sourceInfo.onClick = [this] { showHelp(sourceInfo, "IN is before effects. OUT is after."); };

    scopeToggle.onClick = [this]()
    {
        xyPad.setScopeEnabled(scopeToggle.getToggleState());
        updateScopeSource();
    };

    scopeSourceToggle.onClick = [this]()
    {
        scopeSourceToggle.setButtonText(scopeSourceToggle.getToggleState() ? "IN" : "OUT");
        updateScopeSource();
    };

    depthAttachment = std::make_unique<SliderAttachment>(audioProcessor.apvts, "Depth", depthSlider);
    mixAttachment = std::make_unique<SliderAttachment>(audioProcessor.apvts, "Mix", mixSlider);

    widthAttachment = std::make_unique<SliderAttachment>(audioProcessor.apvts, "Width", widthSlider);
    updateScopeSource();

    setSize(CosmicLookAndFeel::width, CosmicLookAndFeel::height);
}

OrbitalPanAudioProcessorEditor::~OrbitalPanAudioProcessorEditor()
{
    stopTimer();
    removeMouseListener(this);
    setLookAndFeel(nullptr);
    audioProcessor.getScopeBuffer().setSource(ScopeBuffer::Source::off);
}

void OrbitalPanAudioProcessorEditor::paint(juce::Graphics& g)
{
    g.drawImage(panel->image, getLocalBounds().toFloat());
}

void OrbitalPanAudioProcessorEditor::resized()
{
    using Layout = CosmicLookAndFeel;
    zoomOut.setBounds(443, 158, 22, 22);
    zoomLabel.setBounds(465, 158, 34, 22);
    zoomIn.setBounds(499, 158, 22, 22);
    websiteLabel.setBounds(171, 682, 201, 14);
    buildLabel.setBounds(86, 61, 70, 16);
    versionLabel.setBounds(375, 61, 40, 16);
    xyPad.setBounds(Layout::padX, Layout::padY, Layout::padSize, Layout::padSize);
    for (size_t i = 0; i < bandLabels.size(); ++i)
        bandLabels[i].setBounds(15, 410 + (int) i * 19, i == 1 ? 129 : 97, 19);

    scopeToggle.setBounds(443, 90, 78, 28);
    scopeSourceToggle.setBounds(443, 124, 78, 28);
    scopeInfo.setBounds(521, 94, 20, 20);
    sourceInfo.setBounds(521, 128, 20, 20);

    const std::array<juce::Slider*, 3> sliders { &depthSlider, &widthSlider, &mixSlider };
    for (size_t i = 0; i < sliders.size(); ++i)
        sliders[i]->setBounds(Layout::dialCentres[i] - 73, Layout::dialY - 68, 146, 130 + 26);
}

void OrbitalPanAudioProcessorEditor::showHelp(juce::TextButton& button, const juce::String& message)
{
    const bool open = ! button.getToggleState();
    scopeInfo.setToggleState(open && &button == &scopeInfo, juce::dontSendNotification);
    sourceInfo.setToggleState(open && &button == &sourceInfo, juce::dontSendNotification);
    help.setText(message, juce::dontSendNotification);
    help.setBounds(219, button.getY() - 4, 216, 28);
    help.setVisible(open);
    help.toFront(false);
}

void OrbitalPanAudioProcessorEditor::mouseDown(const juce::MouseEvent& event)
{
    if (help.isVisible() && event.eventComponent != &scopeInfo && event.eventComponent != &sourceInfo)
    {
        help.setVisible(false);
        scopeInfo.setToggleState(false, juce::dontSendNotification);
        sourceInfo.setToggleState(false, juce::dontSendNotification);
    }
}

void OrbitalPanAudioProcessorEditor::setZoomStep(int step)
{
    step = juce::jlimit(0, static_cast<int>(zoomSteps.size()) - 1, step);
    audioProcessor.scopeZoomStep = step;
    const auto index = static_cast<size_t>(step);
    xyPad.setZoom(zoomSteps[index]);
    zoomLabel.setText(juce::String(zoomNames[index]) + juce::String::fromUTF8("\xc3\x97"),
                      juce::dontSendNotification);
    zoomOut.setEnabled(step > 0);
    zoomIn.setEnabled(index + 1 < zoomSteps.size());
}

void OrbitalPanAudioProcessorEditor::updateScopeSource()
{
    using Source = ScopeBuffer::Source;
    auto& scope = audioProcessor.getScopeBuffer();
    const auto enabled = scopeToggle.getToggleState();
    const auto selected = scopeSourceToggle.getToggleState() ? Source::input : Source::output;
    scope.setSource(enabled ? selected : Source::off);
    displayedStream = scope.currentStream();
    xyPad.clearScope();
    if (enabled)
        startTimerHz(30);
    else
        stopTimer();
}

void OrbitalPanAudioProcessorEditor::timerCallback()
{
    auto& scope = audioProcessor.getScopeBuffer();
    const auto stream = scope.currentStream();
    if (displayedStream != stream)
    {
        xyPad.clearScope();
        displayedStream = stream;
    }
    const int pulled = scope.pull(scopeReadBuffer.data(), static_cast<int>(scopeReadBuffer.size()));
    xyPad.pushScopeSamples(scopeReadBuffer.data(), pulled);
    xyPad.refreshScope();
}
