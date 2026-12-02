#include "PluginProcessor.h"
#include "PluginEditor.h"

VegaSphereProcessor::VegaSphereProcessor()
    : AudioProcessor (BusesProperties().withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      apvts (*this, nullptr, "VegaSphere", vega::createLayout())
{
    formats.registerBasicFormats();
    shared.init (apvts);
    shared.wavetables = &wavetables.get();
    for (int i = 0; i < 16; ++i) synth.addVoice (new SphereVoice (shared));
    synth.addSound (new SphereSound());
    synth.setNoteStealingEnabled (true);
    startTimer (1000);
}

VegaSphereProcessor::~VegaSphereProcessor() { stopTimer(); }

bool VegaSphereProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    const auto& out = layouts.getMainOutputChannelSet();
    return out == juce::AudioChannelSet::stereo() || out == juce::AudioChannelSet::mono();
}

void VegaSphereProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    synth.setCurrentPlaybackSampleRate (sampleRate);
    fx.prepare (sampleRate, samplesPerBlock);
    volume.reset (sampleRate, 0.05);
    volume.setCurrentAndTargetValue (juce::Decibels::decibelsToGain (apvts.getRawParameterValue ("vol")->load()));
    keyboardState.reset();
}

FxRack::Params VegaSphereProcessor::readFxParams()
{
    auto v = [this] (const char* id) { return apvts.getRawParameterValue (id)->load(); };
    FxRack::Params p;
    p.drvOn = v ("drv_on") > 0.5f; p.drvAmt = v ("drv_amt");
    p.choOn = v ("cho_on") > 0.5f; p.choRate = v ("cho_rate"); p.choDepth = v ("cho_depth"); p.choMix = v ("cho_mix");
    p.dlyOn = v ("dly_on") > 0.5f; p.dlyDiv = (int) v ("dly_div"); p.dlyFb = v ("dly_fb"); p.dlyMix = v ("dly_mix");
    p.dlyPing = v ("dly_ping") > 0.5f;
    p.revOn = v ("rev_on") > 0.5f; p.revSize = v ("rev_size"); p.revDamp = v ("rev_damp"); p.revMix = v ("rev_mix");
    p.eqLow = v ("eq_low"); p.eqHigh = v ("eq_high");
    if (auto* ph = getPlayHead())
        if (auto pos = ph->getPosition())
            if (auto bpm = pos->getBpm()) p.bpm = *bpm;
    return p;
}

void VegaSphereProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midi)
{
    juce::ScopedNoDenormals noDenormals;
    const int n = buffer.getNumSamples();
    buffer.clear();

    keyboardState.processNextMidiBuffer (midi, 0, n, true);

    {
        const juce::SpinLock::ScopedTryLockType lock (sampleLock);
        if (lock.isLocked())
            for (int l = 0; l < 2; ++l)
                if (shared.samples[l] != pendingSamples[l]) shared.samples[l] = pendingSamples[l];
    }

    synth.renderNextBlock (buffer, midi, 0, n);

    const double sr = getSampleRate();
    for (int i = 0; i < 2; ++i)
    {
        shared.freeLfoPhase[i] += shared.lfoRate[i]->load() * n / sr;
        shared.freeLfoPhase[i] -= std::floor (shared.freeLfoPhase[i]);
    }

    fx.process (buffer, readFxParams());

    volume.setTargetValue (juce::Decibels::decibelsToGain (apvts.getRawParameterValue ("vol")->load(), -47.9f));
    auto* L = buffer.getWritePointer (0);
    auto* R = buffer.getNumChannels() > 1 ? buffer.getWritePointer (1) : nullptr;
    float peak = 0;
    int sp = scopePos.load();
    for (int i = 0; i < n; ++i)
    {
        const float g = volume.getNextValue();
        L[i] *= g; if (R) R[i] *= g;
        const float m = R ? 0.5f * (L[i] + R[i]) : L[i];
        peak = std::max (peak, std::abs (m));
        scope[sp] = m; sp = (sp + 1) % scopeSize;
    }
    scopePos.store (sp);
    outPeak.store (std::max (peak, outPeak.load() * 0.9f));
}

// =====================================================================
//  Samples
// =====================================================================
bool VegaSphereProcessor::loadSample (int layer, const juce::File& file)
{
    std::unique_ptr<juce::AudioFormatReader> reader (formats.createReaderFor (file));
    if (reader == nullptr) return false;
    const auto maxLen = (juce::int64) (reader->sampleRate * 60.0);
    const int len = (int) std::min (reader->lengthInSamples, maxLen);
    if (len < 16) return false;

    const int chans = (int) std::max (1u, reader->numChannels);
    juce::AudioBuffer<float> tmp (chans, len);
    reader->read (&tmp, 0, len, 0, true, true);

    SampleData::Ptr data = new SampleData();
    data->buffer.setSize (1, len + 1);
    data->buffer.clear();
    for (int c = 0; c < chans; ++c) data->buffer.addFrom (0, 0, tmp, c, 0, len, 1.0f / (float) chans);
    data->sampleRate = reader->sampleRate;
    data->path = file.getFullPathName();
    data->name = file.getFileNameWithoutExtension();

    const juce::SpinLock::ScopedLockType lock (sampleLock);
    if (pendingSamples[layer] != nullptr) graveyard.add (pendingSamples[layer]);
    pendingSamples[layer] = data;
    return true;
}

void VegaSphereProcessor::clearSample (int layer)
{
    const juce::SpinLock::ScopedLockType lock (sampleLock);
    if (pendingSamples[layer] != nullptr) graveyard.add (pendingSamples[layer]);
    pendingSamples[layer] = nullptr;
}

SampleData::Ptr VegaSphereProcessor::getSample (int layer) const
{
    const juce::SpinLock::ScopedLockType lock (sampleLock);
    return pendingSamples[layer];
}

void VegaSphereProcessor::timerCallback()
{
    for (int i = graveyard.size(); --i >= 0;)
        if (graveyard.getObjectPointerUnchecked (i)->getReferenceCount() == 1)
            graveyard.remove (i);
}

// =====================================================================
//  Presets
// =====================================================================
void VegaSphereProcessor::applyFactoryPreset (int index)
{
    index = juce::jlimit (0, numFactoryPresets - 1, index);
    for (auto* p : getParameters())
        if (auto* rp = dynamic_cast<juce::RangedAudioParameter*> (p))
            rp->setValueNotifyingHost (rp->getDefaultValue());

    auto tokens = juce::StringArray::fromTokens (factoryPresets[index].settings, " ", "");
    for (auto& t : tokens)
    {
        const auto key = t.upToFirstOccurrenceOf ("=", false, false);
        const auto val = t.fromFirstOccurrenceOf ("=", false, false);
        if (auto* p = apvts.getParameter (key))
            p->setValueNotifyingHost (p->convertTo0to1 (val.getFloatValue()));
        else
            jassertfalse; // typo in a factory preset
    }
    currentProgram = index;
    presetName = factoryPresets[index].name;
}

void VegaSphereProcessor::setCurrentProgram (int index) { applyFactoryPreset (index); }

const juce::String VegaSphereProcessor::getProgramName (int index)
{
    return juce::isPositiveAndBelow (index, numFactoryPresets) ? juce::String (factoryPresets[index].name) : juce::String();
}

juce::File VegaSphereProcessor::userPresetFolder()
{
    auto f = juce::File::getSpecialLocation (juce::File::userDocumentsDirectory)
                 .getChildFile ("Vega Productions").getChildFile ("Sphere Presets");
    f.createDirectory();
    return f;
}

void VegaSphereProcessor::getStateInformation (juce::MemoryBlock& dest)
{
    auto state = apvts.copyState();
    std::unique_ptr<juce::XmlElement> xml (state.createXml());
    xml->setAttribute ("presetName", presetName);
    auto* s = xml->createNewChildElement ("Samples");
    for (int l = 0; l < 2; ++l)
        if (auto sd = getSample (l)) s->setAttribute ("layer" + juce::String (l), sd->path);
    copyXmlToBinary (*xml, dest);
}

void VegaSphereProcessor::setStateInformation (const void* data, int size)
{
    std::unique_ptr<juce::XmlElement> xml (getXmlFromBinary (data, size));
    if (xml == nullptr || ! xml->hasTagName (apvts.state.getType())) return;
    presetName = xml->getStringAttribute ("presetName", "Init Sphere");
    if (auto* s = xml->getChildByName ("Samples"))
    {
        for (int l = 0; l < 2; ++l)
        {
            const auto path = s->getStringAttribute ("layer" + juce::String (l));
            if (path.isNotEmpty() && juce::File (path).existsAsFile()) loadSample (l, juce::File (path));
            else clearSample (l);
        }
        xml->removeChildElement (s, true);
    }
    apvts.replaceState (juce::ValueTree::fromXml (*xml));
}

bool VegaSphereProcessor::savePreset (const juce::File& file)
{
    juce::MemoryBlock mb;
    getStateInformation (mb);
    std::unique_ptr<juce::XmlElement> xml (getXmlFromBinary (mb.getData(), (int) mb.getSize()));
    if (xml == nullptr) return false;
    presetName = file.getFileNameWithoutExtension();
    xml->setAttribute ("presetName", presetName);
    return xml->writeTo (file);
}

bool VegaSphereProcessor::loadPreset (const juce::File& file)
{
    auto xml = juce::XmlDocument::parse (file);
    if (xml == nullptr) return false;
    juce::MemoryBlock mb;
    copyXmlToBinary (*xml, mb);
    setStateInformation (mb.getData(), (int) mb.getSize());
    presetName = file.getFileNameWithoutExtension();
    return true;
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new VegaSphereProcessor(); }
