#include <juce_audio_processors/juce_audio_processors.h>
#include <cmath>
#include <iostream>
#include <stdexcept>

static void require(bool condition, const char* message)
{
    if (!condition)
        throw std::runtime_error(message);
}

static juce::AudioProcessorParameter& findWidth(juce::AudioPluginInstance& instance)
{
    for (auto* parameter : instance.getParameters())
        if (parameter->getName(64) == "Width")
            return *parameter;
    throw std::runtime_error("Host cannot find Width");
}

static void checkAudio(juce::AudioPluginInstance& instance, int blockSize, bool widened)
{
    juce::AudioBuffer<float> buffer(2, blockSize);
    juce::MidiBuffer midi;
    double sideEnergy = 0.0;
    for (int offset = 0; offset < 8192; offset += blockSize)
    {
        const auto tone = [offset](int i) { return 0.1f * std::sin(static_cast<float>(offset + i) * 0.05f); };
        for (int i = 0; i < blockSize; ++i)
            for (int channel = 0; channel < 2; ++channel)
                buffer.setSample(channel, i, tone(i));
        instance.processBlock(buffer, midi);
        for (int i = 0; i < blockSize; ++i)
        {
            const auto left = buffer.getSample(0, i);
            const auto right = buffer.getSample(1, i);
            require(std::isfinite(left) && std::isfinite(right), "Non-finite plugin output");
            require(std::abs((left + right) * 0.5f - tone(i)) < 0.00001f, "Unexpected mono sum");
            sideEnergy += static_cast<double>(left - right) * (left - right);
        }
    }
    require(widened ? sideEnergy > 0.001 : sideEnergy < 0.000001,
            "Unexpected stereo output for hosted Width setting");
}

int main(int argc, char** argv)
{
    juce::ScopedJuceInitialiser_GUI initialise;
    try
    {
        require(argc == 3, "Usage: OrbitalPanPluginLoadTests <absolute bundle path> <version>");
        juce::AudioPluginFormatManager manager;
        auto* format = new juce::VST3PluginFormat();
        manager.addFormat(format);
        const juce::File bundle(juce::String::fromUTF8(argv[1]));
        juce::FileSearchPath folders;
        folders.add(bundle.getParentDirectory());
        const auto candidates = format->searchPathsForPlugins(folders, false, false);
        require(candidates.contains(bundle.getFullPathName()), "VST3 folder scan missed OrbitalPan");
        juce::OwnedArray<juce::PluginDescription> descriptions;
        format->findAllTypesForFile(descriptions, bundle.getFullPathName());
        require(descriptions.size() == 1, "Expected exactly one loadable VST3 effect");
        const auto& description = *descriptions[0];
        require(description.name == "OrbitalPan", "Unexpected plugin identity");
        require(description.version == juce::String::fromUTF8(argv[2]), "Plugin version mismatch");
        juce::String error;
        auto instance = manager.createPluginInstance(description, 48000.0, 512, error);
        if (!instance)
            throw std::runtime_error(error.toStdString());
        instance->setPlayConfigDetails(2, 2, 48000.0, 512);
        instance->prepareToPlay(48000.0, 512);
        require(instance->getTotalNumInputChannels() == 2
                    && instance->getTotalNumOutputChannels() == 2, "Expected stereo IO");
        checkAudio(*instance, 512, false);
        findWidth(*instance).setValueNotifyingHost(0.75f);
        checkAudio(*instance, 512, true);
        juce::MemoryBlock state;
        instance->getStateInformation(state);
        require(state.getSize() > 0, "Plugin returned empty state");
        instance->releaseResources();
        instance.reset();
        instance = manager.createPluginInstance(description, 44100.0, 64, error);
        if (!instance)
            throw std::runtime_error(error.toStdString());
        instance->setPlayConfigDetails(2, 2, 44100.0, 64);
        instance->setStateInformation(state.getData(), static_cast<int>(state.getSize()));
        instance->prepareToPlay(44100.0, 64);
        require(std::abs(findWidth(*instance).getValue() - 0.75f) < 0.001f, "Width recall failed");
        checkAudio(*instance, 64, true);
        std::unique_ptr<juce::AudioProcessorEditor> editor(instance->createEditor());
        require(editor != nullptr, "Plugin editor could not be created");
        editor.reset();
        instance->releaseResources();
        std::cout << "PASS VST3 folder scan, version, neutral and widened audio at 48 kHz, "
                     "state and widened audio after reopening at 44.1 kHz, editor: "
                  << argv[1] << '\n';
        return 0;
    }
    catch (const std::exception& error)
    {
        std::cerr << "FAIL: " << error.what() << '\n';
        return 1;
    }
}
