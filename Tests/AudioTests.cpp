#include "../Source/PluginEditor.h"
#include <iostream>
#include <limits>
#include <random>
#include <stdexcept>

namespace
{
void require(bool condition, const char* message)
{
    if (!condition)
        throw std::runtime_error(message);
}

void setParameter(OrbitalPanAudioProcessor& processor, const char* id, float value)
{
    auto* parameter = processor.apvts.getParameter(id);
    parameter->setValueNotifyingHost(parameter->convertTo0to1(value));
}

void testWidener()
{
    for (const double rate : { 44100.0, 48000.0, 96000.0, 192000.0 })
    {
        StereoWidener widener;
        widener.prepare(rate);
        std::mt19937 random(42);
        std::uniform_real_distribution<float> noise(-0.8f, 0.8f);
        for (int i = 0; i < 50000; ++i)
        {
            const float originalL = noise(random), originalR = noise(random);
            float l = originalL, r = originalR;
            const float width = static_cast<float>(i % 201) * 0.01f;
            widener.process(l, r, width);
            require(std::isfinite(l) && std::isfinite(r), "Widener produced non-finite samples");
            require(std::abs((l + r) - (originalL + originalR)) < 0.000001f, "Width changed mono sum");
            if (juce::exactlyEqual(width, 0.0f))
                require(juce::exactlyEqual(l, originalL) && juce::exactlyEqual(r, originalR), "Zero width is not transparent");
        }

        auto sideEnergy = [rate](double frequency)
        {
            StereoWidener w;
            w.prepare(rate);
            double energy = 0;
            for (int i = 0; i < static_cast<int>(rate); ++i)
            {
                const float mono = 0.5f * static_cast<float>(std::sin(juce::MathConstants<double>::twoPi * frequency * i / rate));
                float l = mono, r = mono;
                w.process(l, r, 2.0f);
                if (i > static_cast<int>(rate * 0.1))
                    energy += (l - r) * (l - r);
            }
            return energy;
        };
        const double midEnergy = sideEnergy(1000);
        require(midEnergy > 1.0, "Mono input did not gain stereo width");
        require(sideEnergy(40) < midEnergy * 0.01, "Deep bass widening is not sufficiently attenuated");
    }
    std::cout << "PASS width transparency, mono sum, mono widening and bass protection at four sample rates\n";
}

void testProcessor()
{
    juce::MidiBuffer midi;
    for (const double rate : { 44100.0, 48000.0, 96000.0, 192000.0 })
    {
        OrbitalPanAudioProcessor processor;
        processor.prepareToPlay(rate, 64);
        processor.getScopeBuffer().setSource(ScopeBuffer::Source::output);
        for (const int size : { 0, 1, 17, 64, 511, 4096 })
        {
            juce::AudioBuffer<float> buffer(2, size);
            for (int i = 0; i < size; ++i)
            {
                buffer.setSample(0, i, 0.23f * std::sin(static_cast<float>(i) * 0.13f));
                buffer.setSample(1, i, 0.31f * std::cos(static_cast<float>(i) * 0.17f));
            }
            juce::AudioBuffer<float> original;
            original.makeCopyOf(buffer);
            processor.processBlock(buffer, midi);
            for (int channel = 0; channel < 2; ++channel)
                for (int i = 0; i < size; ++i)
                    require(juce::exactlyEqual(buffer.getSample(channel, i), original.getSample(channel, i)),
                            "Neutral processor changed audio");
        }

        // Reproduce the residue from a fused centre calculation even on
        // hosts where the compiler rounds the multiply and add separately.
        const float centre = std::fma(1000.0f, 0.001f, -1.0f);
        processor.apvts.getRawParameterValue("PosX")->store(centre);
        processor.apvts.getRawParameterValue("PosY")->store(centre);
        processor.prepareToPlay(rate, 64);
        juce::AudioBuffer<float> impulse(2, 512);
        impulse.clear();
        impulse.setSample(0, 0, 0.3f);
        processor.processBlock(impulse, midi);
        require(juce::exactlyEqual(impulse.getSample(0, 0), 0.3f)
                && juce::exactlyEqual(impulse.getMagnitude(1, 511), 0.0f),
                "Rounded centre changed an impulse or left a filter tail");

        setParameter(processor, "Mix", 0);
        setParameter(processor, "Width", 200);
        setParameter(processor, "PosY", -0.8f);
        setParameter(processor, "PosX", 0.6f);
        processor.prepareToPlay(rate, 32);
        juce::AudioBuffer<float> dry(2, 8192);
        for (int i = 0; i < dry.getNumSamples(); ++i)
        {
            dry.setSample(0, i, 0.2f);
            dry.setSample(1, i, -0.3f);
        }
        processor.processBlock(dry, midi);
        for (int i = 0; i < dry.getNumSamples(); ++i)
            require(juce::exactlyEqual(dry.getSample(0, i), 0.2f)
                    && juce::exactlyEqual(dry.getSample(1, i), -0.3f), "Mix=0 is not bit-transparent");
    }
    std::cout << "PASS neutral unity, dry bypass, empty/variable/oversized host blocks\n";

    // Width's mono preservation must also hold AFTER pan/depth/reverb and mixing.
    OrbitalPanAudioProcessor narrow, wide;
    for (auto* processor : { &narrow, &wide })
    {
        setParameter(*processor, "PosX", -0.7f);
        setParameter(*processor, "PosY", -0.6f);
        setParameter(*processor, "Depth", 0.9f);
        setParameter(*processor, "Mix", 0.63f);
        processor->prepareToPlay(48000, 127);
    }
    setParameter(wide, "Width", 200);
    juce::AudioBuffer<float> a(2, 127), b(2, 127);
    for (int block = 0; block < 500; ++block)
    {
        if (block % 37 == 0)
            setParameter(wide, "Width", static_cast<float>(block % 201));
        for (int i = 0; i < 127; ++i)
        {
            a.setSample(0, i, 0.2f * std::sin(static_cast<float>(block * 127 + i) * 0.17f));
            a.setSample(1, i, 0.3f * std::cos(static_cast<float>(block * 127 + i) * 0.11f));
        }
        b.makeCopyOf(a, true);
        narrow.processBlock(a, midi);
        wide.processBlock(b, midi);
        for (int i = 0; i < 127; ++i)
            require(std::abs(a.getSample(0, i) + a.getSample(1, i)
                             - b.getSample(0, i) - b.getSample(1, i)) < 0.000002f,
                    "Automated width changed full processor mono sum");
    }
    std::cout << "PASS full-chain mono preservation with width automation, pan, depth and mix\n";
}

void testResetAndRecovery()
{
    juce::MidiBuffer midi;
    OrbitalPanAudioProcessor processor;
    setParameter(processor, "PosY", -1);
    setParameter(processor, "Depth", 1);
    setParameter(processor, "Width", 170);
    processor.prepareToPlay(48000, 64);
    juce::AudioBuffer<float> signal(2, 4096);
    signal.clear();
    signal.setSample(0, 0, 0.5f);
    processor.processBlock(signal, midi);
    require(signal.getMagnitude(2000, 2000) > 0.0001f, "Missing reverb tail");
    processor.reset();
    signal.clear();
    processor.processBlock(signal, midi);
    require(signal.getMagnitude(0, 4096) <= 1.0e-10f, "Host reset leaked previous audio");

    // A broken upstream processor should not permanently poison recursive filters.
    signal.clear();
    signal.setSample(0, 0, std::numeric_limits<float>::quiet_NaN());
    signal.setSample(1, 1, std::numeric_limits<float>::infinity());
    signal.setSample(0, 16, 0.25f);
    processor.processBlock(signal, midi);
    for (int ch = 0; ch < 2; ++ch)
        for (int i = 0; i < 4096; ++i)
            require(std::isfinite(signal.getSample(ch, i)), "Invalid upstream sample poisoned the processor");
    require(std::abs(signal.getSample(0, 16)) > 0.01f, "Valid signal did not recover");
    std::cout << "PASS reverb tail, host reset and non-finite input recovery\n";
}

void testGainAndBass()
{
    juce::MidiBuffer midi;
    for (const double rate : { 44100.0, 48000.0, 96000.0, 192000.0 })
    {
        StereoWidener width;
        width.prepare(rate);
        for (int i = 0; i < static_cast<int>(rate * 0.25); ++i)
        {
            float l = 0.4f, r = -0.4f;
            width.process(l, r, 2.0f);
            if (i > rate * 0.2)
                require(std::abs(l - 0.4f) < 1.0e-7f, "Width high-pass left a DC residual");
        }
        OrbitalPanAudioProcessor processor;
        juce::AudioBuffer<float> signal(2, 257);
        for (const float pan : { -1.0f, -0.5f, 0.0f, 0.5f, 1.0f })
        {
            setParameter(processor, "PosX", pan);
            processor.prepareToPlay(rate, 32);
            for (int i = 0; i < signal.getNumSamples(); ++i)
            {
                signal.setSample(0, i, 0.25f);
                signal.setSample(1, i, -0.25f);
            }
            processor.processBlock(signal, midi);
            for (int i = 0; i < signal.getNumSamples(); ++i)
            {
                const auto l = signal.getSample(0, i), r = signal.getSample(1, i);
                require(std::abs(l*l + r*r - 0.125f) < 1.0e-6f, "Balance changed equal-input power");
                if (pan <= -1) require(juce::exactlyEqual(r, 0.0f), "Hard left leaked right");
                if (pan >= 1) require(juce::exactlyEqual(l, 0.0f), "Hard right leaked left");
                if (juce::exactlyEqual(pan, 0.0f))
                    require(juce::exactlyEqual(l, 0.25f) && juce::exactlyEqual(r, -0.25f),
                            "Centre gain is not exact");
            }
        }
    }
    std::cout << "PASS DC rejection, equal-power balance, exact centre and hard pans\n";
}

void testToneAndAutomation()
{
    juce::MidiBuffer midi;
    for (const double rate : { 44100.0, 48000.0, 96000.0, 192000.0 })
    {
        // Opposite-polarity channels cancel the reverb send, isolating tone/level.
        OrbitalPanAudioProcessor processor;
        setParameter(processor, "Depth", 1);
        const int period = static_cast<int>(rate / 10);
        juce::AudioBuffer<float> signal(2, 2 * period);
        // A constant signal isolates control-rate jumps from the waveform.
        processor.prepareToPlay(rate, 64);
        setParameter(processor, "PosY", 1);
        for (int i = 0; i < signal.getNumSamples(); ++i)
        {
            signal.setSample(0, i, 0.25f);
            signal.setSample(1, i, -0.25f);
        }
        processor.processBlock(signal, midi);
        for (int i = 1; i < period; ++i)
            require(std::abs(signal.getSample(0, i) - signal.getSample(0, i - 1)) < 0.0002f,
                    "Tone automation produced a control-rate step");

        for (const float position : { -1.0f, 1.0f })
            for (const int hz : { 80, 2500, 12000 })
            {
                setParameter(processor, "PosY", position);
                processor.prepareToPlay(rate, 256);
                for (int i = 0; i < signal.getNumSamples(); ++i)
                {
                    const auto x = static_cast<float>(0.1 * std::sin(juce::MathConstants<double>::twoPi * hz * i / rate));
                    signal.setSample(0, i, x);
                    signal.setSample(1, i, -x);
                }
                const auto reference = signal.getRMSLevel(0, period, period);
                processor.processBlock(signal, midi);
                const auto db = juce::Decibels::gainToDecibels(signal.getRMSLevel(0, period, period) / reference);
                const auto expected = position * (hz == 80 ? 3.0f : hz == 2500 ? 5.0f : 7.0f);
                require(std::abs(db - expected) < 0.1f, "Front/back frequency response outside tolerance");
            }

        // Identical control events at identical sample positions must produce
        // the same audio across host buffer sizes, with or without a scope.
        auto render = [rate, &midi](bool split)
        {
            OrbitalPanAudioProcessor p;
            p.prepareToPlay(rate, 128);
            if (split)
                p.getScopeBuffer().setSource(ScopeBuffer::Source::output);
            constexpr int span = 3001;
            juce::AudioBuffer<float> result(2, 8 * span);
            for (int i = 0; i < result.getNumSamples(); ++i)
            {
                result.setSample(0, i, 0.2f * std::sin(0.1f * static_cast<float>(i)));
                result.setSample(1, i, 0.1f * std::cos(0.33f * static_cast<float>(i)));
            }
            for (int event = 0; event < 8; ++event)
            {
                setParameter(p, "PosX", event % 2 ? -0.8f : 0.7f);
                setParameter(p, "PosY", event % 2 ? 0.6f : -0.7f);
                setParameter(p, "Depth", event % 3 ? 1.0f : 0.25f);
                setParameter(p, "Width", event % 2 ? 0.0f : 200.0f);
                setParameter(p, "Mix", event % 3 ? 0.75f : 1.0f);
                for (int offset = 0; offset < span;)
                {
                    const int size = split ? std::min(span - offset, 1 + offset % 127) : span;
                    juce::AudioBuffer<float> part(result.getArrayOfWritePointers(), 2, event * span + offset, size);
                    p.processBlock(part, midi);
                    offset += size;
                }
            }
            return result;
        };
        const auto reference = render(false), split = render(true);
        for (int ch = 0; ch < 2; ++ch)
            for (int i = 0; i < split.getNumSamples(); ++i)
                require(std::abs(reference.getSample(ch, i) - split.getSample(ch, i)) < 1.0e-6f,
                        "Block size or scope changed automation");
    }
    std::cout << "PASS front/back response and block-independent automation at four sample rates\n";
}

void testState()
{
    OrbitalPanAudioProcessor source, restored;
    setParameter(source, "Width", 137.5f);
    setParameter(source, "Depth", 0.8f);
    setParameter(source, "PosX", -0.4f);
    setParameter(source, "PosY", 0.65f);
    setParameter(source, "Mix", 0.75f);
    juce::MemoryBlock state;
    source.getStateInformation(state);
    restored.setStateInformation(state.getData(), static_cast<int>(state.getSize()));
    for (auto id : { "PosX", "PosY", "Depth", "Mix", "Width" })
        require(std::abs(restored.apvts.getRawParameterValue(id)->load()
                         - source.apvts.getRawParameterValue(id)->load()) < 0.0001f, "State did not round-trip");

    auto legacy = source.apvts.copyState();
    legacy.removeChild(legacy.getChildWithProperty("id", "Width"), nullptr);
    const auto xml = legacy.createXml();
    juce::AudioProcessor::copyXmlToBinary(*xml, state);
    restored.setStateInformation(state.getData(), static_cast<int>(state.getSize()));
    require(juce::exactlyEqual(restored.apvts.getRawParameterValue("Width")->load(), 0.0f), "Legacy state did not reset Width");
    require(std::abs(restored.apvts.getRawParameterValue("Depth")->load() - 0.8f) < 0.001f, "Legacy Depth was lost");
    std::cout << "PASS state round-trip and old-session Width migration\n";
}

void testScope()
{
    for (const double rate : { 44100.0, 48000.0, 96000.0, 192000.0 })
    {
        for (size_t expectedBand = 0; expectedBand < 3; ++expectedBand)
        {
            const std::array<double, 3> frequencies { 80, 1000, 10000 };
            ScopeBuffer scope;
            scope.prepare(rate, 512);
            scope.setSource(ScopeBuffer::Source::input);
            std::array<float, 512> left {}, right {};
            std::array<ScopeFrame, ScopeConstants::bufferSize> frames;
            std::array<double, 3> energy {};
            for (int block = 0; block < 100; ++block)
            {
                for (size_t i = 0; i < left.size(); ++i)
                {
                    left[i] = static_cast<float>(std::sin(juce::MathConstants<double>::twoPi
                        * frequencies[expectedBand] * (block * 512 + static_cast<int>(i)) / rate)) * 0.5f;
                    right[i] = left[i] * 0.5f;
                }
                scope.push(ScopeBuffer::Source::input, left.data(), right.data(), static_cast<int>(left.size()));
                const int count = scope.pull(frames.data(), static_cast<int>(frames.size()));
                if (block < 10)
                    continue;
                for (int i = 0; i < count; ++i)
                    for (size_t band = 0; band < 3; ++band)
                    {
                        const auto& frame = frames[static_cast<size_t>(i)];
                        energy[band] += frame.left[band] * frame.left[band];
                        require(std::abs(frame.right[band] - 0.5f * frame.left[band]) < 0.00001f,
                                "Scope lost the simultaneous stereo pair");
                    }
            }
            for (size_t band = 0; band < 3; ++band)
                if (band != expectedBand)
                    require(energy[expectedBand] > energy[band] * 100.0, "Frequency colour assigned to wrong band");
            require(energy[expectedBand] > 1.0, "Scope missed a tone");
            // At 192 kHz the display emits one frame per 48 audio samples.
            // Supply enough audio to fill the FIFO even at that sample rate.
            for (int i = 0; i < 300; ++i)
                scope.push(ScopeBuffer::Source::input, left.data(), right.data(), 512);
            require(scope.pull(frames.data(), static_cast<int>(frames.size())) == ScopeConstants::bufferSize - 1,
                    "Scope overflow corrupted the queue");
            scope.discard();
            require(scope.pull(frames.data(), 10) == 0, "Scope discard left stale samples");
        }
    }
    std::cout << "PASS three-band frequency separation, stereo pairing, FIFO wrap/overflow/discard at four sample rates\n";
}
void testScopeSwitching()
{
    using Source = ScopeBuffer::Source;
    OrbitalPanAudioProcessor processor;
    setParameter(processor, "PosX", -1);
    processor.prepareToPlay(48000, 64);
    juce::MidiBuffer midi;
    auto& scope = processor.getScopeBuffer();
    std::array<ScopeFrame, ScopeConstants::bufferSize> frames;
    const auto pull = [&]() { return scope.pull(frames.data(), static_cast<int>(frames.size())); };
    juce::AudioBuffer<float> block(2, 6001);
    const auto tone = [&]()
    {
        for (int i = 0; i < block.getNumSamples(); ++i)
        {
            const auto sample = static_cast<float>(0.5 * std::sin(juce::MathConstants<double>::twoPi * 10000 * i / 48000));
            block.setSample(0, i, sample);
            block.setSample(1, i, -sample);
        }
        processor.processBlock(block, midi);
    };
    tone();
    require(pull() == 0, "Scope active without an editor");
    scope.setSource(Source::input);
    tone();
    const int count = pull();
    require(count == 500, "Scope selected the wrong number of frames");
    int intermediate = 0;
    for (int i = 50; i < count; ++i)
    {
        const auto& frame = frames[static_cast<size_t>(i)];
        require(std::abs(frame.left[2] + frame.right[2]) < 1.0e-6f, "Input scope lost anti-phase relationship");
        if (std::abs(frame.left[2]) > 0.15f && std::abs(frame.left[2]) < 0.4f)
            ++intermediate;
    }
    require(intermediate > 50, "Treble trace collapsed to peaks");
    tone();
    scope.setSource(Source::output);
    tone();
    require(pull() == count, "Source switch leaked queued frames");
    for (int i = 0; i < count; ++i)
        require(std::abs(frames[static_cast<size_t>(i)].right[2]) < 1.0e-7f, "Output scope showed muted channel");
    tone();
    processor.reset();
    require(pull() == 0, "Reset retained old scope frames");
    block.clear();
    processor.processBlock(block, midi);
    require(pull() == count, "Reset retained a partial display window");
    for (int i = 0; i < count; ++i)
        for (float x : frames[static_cast<size_t>(i)].left)
            require(std::abs(x) < 1.0e-8f, "Scope rang after reset");
    scope.setSource(Source::off);
    tone();
    require(pull() == 0, "Disabled scope still collected audio");
    std::cout << "PASS scope phase coverage, IN/OUT switching, disable and reset\n";
}

void testEditorControls()
{
    OrbitalPanAudioProcessor processor;
    processor.prepareToPlay(48000, 512);
    std::unique_ptr<juce::AudioProcessorEditor> editor(processor.createEditor());
    editor->setVisible(true);
    auto buttonAt = [&](int x, int y) -> juce::TextButton&
    {
        auto* button = dynamic_cast<juce::TextButton*>(editor->getComponentAt(x, y));
        require(button != nullptr, "Scope button hidden or unreachable");
        return *button;
    };
    auto& scope = buttonAt(482, 104);
    auto& source = buttonAt(482, 138);
    auto& scopeInfo = buttonAt(531, 104);
    auto& sourceInfo = buttonAt(531, 138);
    auto& buffer = processor.getScopeBuffer();
    const auto stream = buffer.currentStream();
    scopeInfo.onClick();
    auto* help = dynamic_cast<juce::Label*>(editor->getComponentAt(300, 104));
    require(help != nullptr && help->getText().contains("stereo"), "Missing scope help");
    sourceInfo.onClick();
    require(help->isVisible() && help->getText().contains("OUT"), "Missing source help");
    sourceInfo.onClick();
    require(!help->isVisible() && buffer.currentStream() == stream, "Help changed scope capture");
    require(scope.getToggleState() && source.getButtonText() == "OUT", "Wrong initial scope controls");
    source.setToggleState(true, juce::sendNotificationSync);
    require(source.getButtonText() == "IN" && buffer.currentStream() != stream, "IN switch failed");
    scope.setToggleState(false, juce::sendNotificationSync);
    juce::AudioBuffer<float> audio(2, 512);
    juce::MidiBuffer midi;
    audio.clear();
    processor.processBlock(audio, midi);
    ScopeFrame frame;
    require(buffer.pull(&frame, 1) == 0, "Scope did not stop");
    scope.setToggleState(true, juce::sendNotificationSync);
    processor.processBlock(audio, midi);
    require(buffer.pull(&frame, 1) == 1, "Scope did not resume");

    auto checkDial = [&](int x, const char* id, double value, double reset)
    {
        auto* dial = dynamic_cast<juce::Slider*>(editor->getComponentAt(x, 575));
        require(dial != nullptr && dial->isTextBoxEditable(), "Dial or editable value missing");
        require(std::abs(dial->getDoubleClickReturnValue() - reset) < 0.001, "Dial reset changed");
        dial->setValue(value, juce::sendNotificationSync);
        require(std::abs(processor.apvts.getRawParameterValue(id)->load() - value) < 0.001,
                "Wrong parameter attached to dial");
        setParameter(processor, id, (float) reset);
        require(std::abs(dial->getValue() - reset) < 0.001, "Dial missed parameter update");
    };
    checkDial(124, "Depth", 0.25, 0.5);
    checkDial(271, "Width", 135.5, 0);
    checkDial(418, "Mix", 0.8, 1);
    auto* pad = dynamic_cast<XYPad*>(editor->getComponentAt(267, 274));
    require(pad != nullptr, "XY pad unreachable");
    const auto centre = pad->getLocalBounds().toFloat().getCentre();
    const juce::MouseEvent click(juce::Desktop::getInstance().getMainMouseSource(), centre,
        juce::ModifierKeys::leftButtonModifier, 1, 0, 0, 0, 0, pad, pad, {}, centre, {}, 1, false);
    pad->mouseDown(click);
    const auto drag = click.withNewPosition(centre.translated(300, -400));
    pad->mouseDrag(drag);
    pad->mouseUp(drag);
    require(std::abs(processor.apvts.getRawParameterValue("PosX")->load() - 0.6f) < 0.001f
         && std::abs(processor.apvts.getRawParameterValue("PosY")->load() - 0.8f) < 0.001f,
            "XY drag lost orientation or circle constraint");

    // Zoom is display only: saved settings must not change, the ends must stop,
    // and the choice must survive closing and reopening the editor.
    juce::MemoryBlock before, after;
    processor.getStateInformation(before);
    auto zoomText = [&]
    {
        auto* label = dynamic_cast<juce::Label*>(editor->getComponentAt(482, 169));
        require(label != nullptr, "Zoom readout missing");
        return label->getText();
    };
    const auto times = juce::String::fromUTF8("\xc3\x97");
    auto* out = &buttonAt(454, 169);
    auto* in = &buttonAt(510, 169);
    require(zoomText() == "1.75" + times && processor.scopeZoomStep == 1, "Wrong default zoom");
    out->onClick();
    require(zoomText() == "1" + times && !out->isEnabled() && in->isEnabled(), "Zoom out failed");
    out->onClick();
    require(zoomText() == "1" + times, "Zoom passed its minimum");
    for (int i = 0; i < 5; ++i)
        in->onClick();
    require(zoomText() == "3.5" + times && !in->isEnabled() && out->isEnabled(), "Zoom in failed");
    processor.getStateInformation(after);
    require(before == after, "Zoom changed the saved state");
    editor.reset();
    editor.reset(processor.createEditor());
    editor->setVisible(true);
    require(zoomText() == "3.5" + times, "Zoom forgotten after reopening the editor");
    std::cout << "PASS editor hit targets, help, scope toggles, parameter bindings and XY drag\n";
    std::cout << "PASS scope zoom default, limits, reopen memory and unchanged saved state\n";
}

void renderPreview(const juce::File& destination)
{
    OrbitalPanAudioProcessor processor;
    processor.prepareToPlay(48000, 512);
    std::unique_ptr<juce::AudioProcessorEditor> editor(processor.createEditor());
    juce::AudioBuffer<float> audio(2, 512);
    juce::MidiBuffer midi;
    for (int block = 0; block < 24; ++block)
    {
        for (int i = 0; i < audio.getNumSamples(); ++i)
        {
            const double time = (block * 512 + i) / 48000.0;
            const auto tone = [time](double hz, double phase)
            { return static_cast<float>(std::sin(juce::MathConstants<double>::twoPi * hz * time + phase)); };
            // Multiple partials per band exercise the cloud at default settings.
            const float bass = 0.35f * tone(83, 0) + 0.16f * tone(137, 0);
            audio.setSample(0, i, bass + 0.25f * tone(991, 0) + 0.13f * tone(1747, 0)
                                  + 0.18f * tone(9781, 0) + 0.12f * tone(7103, 0));
            audio.setSample(1, i, bass + 0.31f * tone(991, 0.7) + 0.17f * tone(1439, 0)
                                  + 0.24f * tone(9781, 1.7) + 0.14f * tone(8669, 0));
        }
        processor.processBlock(audio, midi);
    }
    std::array<ScopeFrame, ScopeConstants::bufferSize> frames;
    const int count = processor.getScopeBuffer().pull(frames.data(), static_cast<int>(frames.size()));
    require(count > 0, "Editor did not enable scope capture");
    // Use software rendering for a deterministic offscreen export, and prime
    // font resources before starting the short-lived trail.
    juce::Image snapshot(juce::Image::ARGB, editor->getWidth() * 2, editor->getHeight() * 2,
                         true, juce::SoftwareImageType());
    juce::Graphics graphics(snapshot);
    graphics.addTransform(juce::AffineTransform::scale(2.0f));
    editor->paintEntireComponent(graphics, true);
    bool foundPad = false;
    for (auto* child : editor->getChildren())
        if (auto* pad = dynamic_cast<XYPad*>(child))
        {
            foundPad = true;
            pad->pushScopeSamples(frames.data(), count);
        }
    require(foundPad, "Editor preview could not find the scope");
    editor->paintEntireComponent(graphics, true);
    auto stream = destination.createOutputStream();
    require(stream != nullptr, "Could not open UI preview file");
    stream->setPosition(0);
    stream->truncate();
    require(juce::PNGImageFormat().writeImageToStream(snapshot, *stream), "Could not save UI preview");
    std::cout << "Saved UI preview: " << destination.getFullPathName() << '\n';
}

}

int main(int argc, char** argv)
{
    juce::ScopedJuceInitialiser_GUI init;
    try
    {
        testWidener();
        testProcessor();
        testState();
        testScope();
        testResetAndRecovery();
        testGainAndBass();
        testToneAndAutomation();
        testScopeSwitching();
        testEditorControls();
        if (argc > 1)
            renderPreview(juce::File(juce::String::fromUTF8(argv[1])));
        std::cout << "All audio regression tests passed.\n";
        return 0;
    }
    catch (const std::exception& error)
    {
        std::cerr << "FAIL: " << error.what() << '\n';
        return 1;
    }
}
