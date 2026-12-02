#include "PluginEditor.h"

namespace
{
    void drawSectionTitle (juce::Graphics& g, const juce::String& t, int x, int y, int w, juce::Justification j = juce::Justification::centredLeft)
    {
        g.setFont (VegaFonts::ui (9.5f, true));
        g.setColour (VegaColours::textDim.withAlpha (0.8f));
        g.drawText (t, x, y, w, 14, j);
    }

    void drawPanel (juce::Graphics& g, juce::Rectangle<int> r)
    {
        g.setGradientFill (juce::ColourGradient (VegaColours::panelLight, 0, (float) r.getY(),
                                                 VegaColours::panel, 0, (float) r.getBottom(), false));
        g.fillRoundedRectangle (r.toFloat(), 4.0f);
        g.setColour (VegaColours::line);
        g.drawRoundedRectangle (r.toFloat().reduced (0.5f), 4.0f, 1.0f);
    }
}

// =====================================================================
//  Layer panel
// =====================================================================
LayerPanel::LayerPanel (VegaSphereProcessor& p, int l)
    : proc (p), state (p.apvts), layer (l),
      onBtn (state, ID::L (l, "on"), "ON"),
      srcBox (state, ID::L (l, "src"), Choices::source),
      waveBox (state, ID::L (l, "wave"), Choices::wave),
      bankBox (state, ID::L (l, "bank"), Choices::bank),
      loopBtn (state, ID::L (l, "loop"), "LOOP"),
      display (p),
      pw (state, ID::L (l, "pw"), "Pulse W"), pos (state, ID::L (l, "pos"), "Position"), start (state, ID::L (l, "start"), "Start"),
      root (state, ID::L (l, "root"), "Root"), oct (state, ID::L (l, "oct"), "Octave"), semi (state, ID::L (l, "semi"), "Semi"),
      fine (state, ID::L (l, "fine"), "Fine"), level (state, ID::L (l, "level"), "Level"), pan (state, ID::L (l, "pan"), "Pan"),
      uni (state, ID::L (l, "uni"), "Voices"), det (state, ID::L (l, "det"), "Detune"), spread (state, ID::L (l, "spread"), "Spread"),
      ftype (state, ID::L (l, "ftype"), Choices::filter),
      cut (state, ID::L (l, "cut"), "Cutoff"), res (state, ID::L (l, "res"), "Reso"), fenv (state, ID::L (l, "fenv"), "Env Amt"),
      key (state, ID::L (l, "key"), "Key Trk"), drive (state, ID::L (l, "drive"), "Drive"),
      aa (state, ID::L (l, "aa"), "Attack"), ad (state, ID::L (l, "ad"), "Decay"), as (state, ID::L (l, "as"), "Sustain"),
      ar (state, ID::L (l, "ar"), "Release"), vel (state, ID::L (l, "vel"), "Velocity"),
      fa (state, ID::L (l, "fa"), "Attack"), fd (state, ID::L (l, "fd"), "Decay"), fs (state, ID::L (l, "fs"), "Sustain"),
      fr (state, ID::L (l, "fr"), "Release")
{
    const auto ink = layer == 0 ? VegaColours::accent : VegaColours::gold;
    onBtn.setColour (juce::TextButton::buttonOnColourId, ink);
    loopBtn.setColour (juce::TextButton::buttonOnColourId, ink);
    for (juce::Component* c : { (juce::Component*) &onBtn, (juce::Component*) &srcBox, (juce::Component*) &display,
                                (juce::Component*) &oct, (juce::Component*) &semi, (juce::Component*) &fine,
                                (juce::Component*) &level, (juce::Component*) &pan, (juce::Component*) &uni,
                                (juce::Component*) &det, (juce::Component*) &spread, (juce::Component*) &ftype,
                                (juce::Component*) &cut, (juce::Component*) &res, (juce::Component*) &fenv,
                                (juce::Component*) &key, (juce::Component*) &drive, (juce::Component*) &aa,
                                (juce::Component*) &ad, (juce::Component*) &as, (juce::Component*) &ar,
                                (juce::Component*) &vel, (juce::Component*) &fa, (juce::Component*) &fd,
                                (juce::Component*) &fs, (juce::Component*) &fr })
        addAndMakeVisible (c);
    for (juce::Component* c : { (juce::Component*) &waveBox, (juce::Component*) &bankBox, (juce::Component*) &loadBtn,
                                (juce::Component*) &clearBtn, (juce::Component*) &loopBtn, (juce::Component*) &pw,
                                (juce::Component*) &pos, (juce::Component*) &start, (juce::Component*) &root })
        addChildComponent (c);

    display.setLayer (layer);
    display.onFileDropped = [this] (const juce::File& f)
    {
        if (proc.loadSample (layer, f))
            if (auto* sp = state.getParameter (ID::L (layer, "src"))) sp->setValueNotifyingHost (sp->convertTo0to1 (2.0f));
    };
    loadBtn.onClick = [this] { chooseSample(); };
    clearBtn.onClick = [this] { proc.clearSample (layer); };
    srcBox.setTooltip ("Analog oscillator, band-limited wavetable, or your own sample");
    refresh();
}

void LayerPanel::chooseSample()
{
    chooser = std::make_unique<juce::FileChooser> ("Load a sample into Layer " + juce::String (layer == 0 ? "A" : "B"),
                                                   juce::File::getSpecialLocation (juce::File::userMusicDirectory),
                                                   "*.wav;*.aif;*.aiff;*.flac;*.mp3;*.ogg");
    chooser->launchAsync (juce::FileBrowserComponent::openMode | juce::FileBrowserComponent::canSelectFiles,
                          [this] (const juce::FileChooser& fc)
                          {
                              const auto f = fc.getResult();
                              if (f.existsAsFile() && proc.loadSample (layer, f))
                                  if (auto* p = state.getParameter (ID::L (layer, "src")))
                                      p->setValueNotifyingHost (p->convertTo0to1 (2.0f));
                          });
}

void LayerPanel::refresh()
{
    display.tick();
    const int src = (int) state.getRawParameterValue (ID::L (layer, "src"))->load();
    if (src == lastSrc) return;
    lastSrc = src;
    waveBox.setVisible (src == 0);
    bankBox.setVisible (src == 1);
    loadBtn.setVisible (src == 2); clearBtn.setVisible (src == 2); loopBtn.setVisible (src == 2);
    pw.setVisible (src == 0); pos.setVisible (src == 1); start.setVisible (src == 2); root.setVisible (src == 2);
    repaint();
}

void LayerPanel::resized()
{
    onBtn.setBounds (10, 2, 42, 20);
    srcBox.setBounds (60, 2, 110, 20);
    waveBox.setBounds (178, 2, 120, 20);
    bankBox.setBounds (178, 2, 120, 20);
    loadBtn.setBounds (178, 2, 54, 20);
    clearBtn.setBounds (236, 2, 54, 20);
    loopBtn.setBounds (294, 2, 54, 20);

    display.setBounds (10, 32, 200, 100);
    pw.setBounds (220, 32, 60, 100); pos.setBounds (220, 32, 60, 100); start.setBounds (220, 32, 60, 100);
    root.setBounds (280, 32, 60, 100);
    int x = 340;
    for (auto* k : { &oct, &semi, &fine, &level, &pan }) { k->setBounds (x, 32, 60, 100); x += 60; }

    x = 10;
    for (auto* k : { &uni, &det, &spread }) { k->setBounds (x, 160, 60, 88); x += 62; }
    ftype.setBounds (270, 138, 84, 18);
    x = 214;
    for (auto* k : { &cut, &res, &fenv, &key, &drive }) { k->setBounds (x, 160, 62, 88); x += 64; }

    x = 10;
    for (auto* k : { &aa, &ad, &as, &ar, &vel }) { k->setBounds (x, 272, 60, 84); x += 62; }
    x = 340;
    for (auto* k : { &fa, &fd, &fs, &fr }) { k->setBounds (x, 272, 60, 84); x += 62; }
}

void LayerPanel::paint (juce::Graphics& g)
{
    g.setColour (VegaColours::line);
    g.drawHorizontalLine (140 - 4, 8.0f, (float) getWidth() - 8);
    g.drawHorizontalLine (256, 8.0f, (float) getWidth() - 8);
    g.drawVerticalLine (204, 140.0f, 252.0f);
    g.drawVerticalLine (330, 260.0f, (float) getHeight() - 4);
    drawSectionTitle (g, "UNISON", 10, 140, 120);
    drawSectionTitle (g, "FILTER", 214, 140, 60);
    drawSectionTitle (g, "AMP ENVELOPE", 10, 258, 160);
    drawSectionTitle (g, "FILTER ENVELOPE", 340, 258, 160);
}

// =====================================================================
//  Main panel
// =====================================================================
MainPanel::MainPanel (VegaSphereProcessor& p) : proc (p), state (p.apvts)
{
    // ---- top bar
    presetName.setJustificationType (juce::Justification::centredLeft);
    presetName.setFont (VegaFonts::ui (11.5f));
    presetName.setColour (juce::Label::textColourId, VegaColours::text);
    presetName.setColour (juce::Label::backgroundColourId, juce::Colour (0xff3a3a3a));
    presetName.setColour (juce::Label::outlineColourId, juce::Colours::black.withAlpha (0.4f));
    presetName.setMouseCursor (juce::MouseCursor::PointingHandCursor);
    presetName.addMouseListener (this, false);
    presetName.setTooltip ("Click to browse patches");
    addAndMakeVisible (presetName);
    for (auto* b : { (juce::Component*) &presetUp, (juce::Component*) &presetDown, (juce::Component*) &loadBtn,
                     (juce::Component*) &saveBtn, (juce::Component*) &infoBtn })
        addAndMakeVisible (b);
    presetUp.onClick = [this] { stepPreset (-1); };
    presetDown.onClick = [this] { stepPreset (+1); };
    loadBtn.onClick = [this] { loadPresetFromFile(); };
    saveBtn.onClick = [this] { savePresetAs(); };
    infoBtn.onClick = []
    {
        juce::AlertWindow::showMessageBoxAsync (juce::MessageBoxIconType::NoIcon, "Vega Productions — Sphere",
            "Two-layer hybrid synth: analog, band-limited wavetable or your own samples per layer.\n"
            "Unison, multimode filter, amp + filter envelopes, 2 LFOs, mod envelope, 6-slot mod matrix,\n"
            "the Orb (XY morph pad) and an FX rack: Drive, Chorus, Delay, Reverb, EQ.\n\n"
            "Tips:\n"
            "• Drag a WAV onto the layer display to load it.\n"
            "• Route Orb X / Orb Y in the mod matrix, then drag the Orb (double-click to re-centre).\n"
            "• Your presets are saved to Documents\\Vega Productions\\Sphere Presets.");
    };
    const juce::StringArray zooms { "75%", "85%", "100%", "115%", "125%", "150%" };
    zoomBox.addItemList (zooms, 1);
    const float scales[] { 0.75f, 0.85f, 1.0f, 1.15f, 1.25f, 1.5f };
    int zi = 2;
    for (int i = 0; i < 6; ++i) if (std::abs (scales[i] - proc.uiScale.load()) < 0.01f) zi = i;
    zoomBox.setSelectedItemIndex (zi, juce::dontSendNotification);
    zoomBox.onChange = [this]
    {
        const float sc[] { 0.75f, 0.85f, 1.0f, 1.15f, 1.25f, 1.5f };
        proc.uiScale.store (sc[juce::jlimit (0, 5, zoomBox.getSelectedItemIndex())]);
        juce::Component::SafePointer<MainPanel> sp (this);
        juce::MessageManager::callAsync ([sp] { if (sp != nullptr && sp->onScaleChanged) sp->onScaleChanged(); });
    };
    addAndMakeVisible (zoomBox);

    // ---- layers
    for (auto* b : { &aBtn, &bBtn })
    {
        b->setClickingTogglesState (true);
        b->setRadioGroupId (201);
        addAndMakeVisible (b);
    }
    aBtn.setColour (juce::TextButton::buttonOnColourId, VegaColours::accent);
    bBtn.setColour (juce::TextButton::buttonOnColourId, VegaColours::gold);
    aBtn.onClick = [this] { showLayer (0); };
    bBtn.onClick = [this] { showLayer (1); };
    addAndMakeVisible (layerA);
    addChildComponent (layerB);
    showLayer (0);

    // ---- orb + master
    addAndMakeVisible (orb);
    for (auto* c : { &glide, &bend, &vol }) addAndMakeVisible (c);

    // ---- modulation
    for (juce::Component* c : { (juce::Component*) &l1rate, (juce::Component*) &l2rate, (juce::Component*) &l1shape,
                                (juce::Component*) &l2shape, (juce::Component*) &l1retrig, (juce::Component*) &l2retrig,
                                (juce::Component*) &ma, (juce::Component*) &md, (juce::Component*) &ms, (juce::Component*) &mr })
        addAndMakeVisible (c);
    for (int i = 0; i < ID::numModSlots; ++i)
    {
        modSrc.push_back (std::make_unique<ChoiceBox> (state, ID::modSrc (i), Choices::modSrc));
        modDst.push_back (std::make_unique<ChoiceBox> (state, ID::modDst (i), Choices::modDst));
        modAmt.push_back (std::make_unique<AmountSlider> (state, ID::modAmt (i)));
        addAndMakeVisible (*modSrc.back()); addAndMakeVisible (*modDst.back()); addAndMakeVisible (*modAmt.back());
    }

    // ---- fx
    for (juce::Component* c : { (juce::Component*) &drvOn, (juce::Component*) &choOn, (juce::Component*) &dlyOn,
                                (juce::Component*) &revOn, (juce::Component*) &drvAmt, (juce::Component*) &choRate,
                                (juce::Component*) &choDepth, (juce::Component*) &choMix, (juce::Component*) &dlyFb,
                                (juce::Component*) &dlyMix, (juce::Component*) &revSize, (juce::Component*) &revDamp,
                                (juce::Component*) &revMix, (juce::Component*) &eqLow, (juce::Component*) &eqHigh,
                                (juce::Component*) &dlyDiv, (juce::Component*) &dlyPing, (juce::Component*) &scope })
        addAndMakeVisible (c);

    // ---- keyboard
    keyboard.setColour (juce::MidiKeyboardComponent::whiteNoteColourId, juce::Colour (0xffd6d6d6));
    keyboard.setColour (juce::MidiKeyboardComponent::blackNoteColourId, juce::Colour (0xff161616));
    keyboard.setColour (juce::MidiKeyboardComponent::keySeparatorLineColourId, juce::Colour (0xff555555));
    keyboard.setColour (juce::MidiKeyboardComponent::keyDownOverlayColourId, VegaColours::accent.withAlpha (0.75f));
    keyboard.setColour (juce::MidiKeyboardComponent::mouseOverKeyOverlayColourId, VegaColours::accent.withAlpha (0.25f));
    keyboard.setColour (juce::MidiKeyboardComponent::shadowColourId, juce::Colours::black.withAlpha (0.5f));
    keyboard.setColour (juce::MidiKeyboardComponent::upDownButtonBackgroundColourId, VegaColours::panel);
    keyboard.setColour (juce::MidiKeyboardComponent::upDownButtonArrowColourId, VegaColours::text);
    keyboard.setAvailableRange (24, 108);
    keyboard.setOctaveForMiddleC (4);
    keyboard.setWantsKeyboardFocus (false);
    addAndMakeVisible (keyboard);

    setSize (W, H);
    refresh();
}

void MainPanel::showLayer (int l)
{
    shownLayer = l;
    (l == 0 ? aBtn : bBtn).setToggleState (true, juce::dontSendNotification);
    layerA.setVisible (l == 0);
    layerB.setVisible (l == 1);
    repaint();
}

void MainPanel::refresh()
{
    orb.tick();
    (shownLayer == 0 ? layerA : layerB).refresh();
    scope.repaint();
    if (presetName.getText() != "  " + proc.getPresetName())
        presetName.setText ("  " + proc.getPresetName(), juce::dontSendNotification);

    juce::StringArray xs, ys;
    for (int i = 0; i < ID::numModSlots; ++i)
    {
        const int s = (int) state.getRawParameterValue (ID::modSrc (i))->load();
        const int d = (int) state.getRawParameterValue (ID::modDst (i))->load();
        const float a = state.getRawParameterValue (ID::modAmt (i))->load();
        if (d <= 0 || std::abs (a) < 0.001f) continue;
        if (s == ModSrc::orbX) xs.addIfNotAlreadyThere (Choices::modDst[d]);
        if (s == ModSrc::orbY) ys.addIfNotAlreadyThere (Choices::modDst[d]);
    }
    const auto nx = "X  >  " + (xs.isEmpty() ? juce::String ("(unassigned)") : xs.joinIntoString (", "));
    const auto ny = "Y  >  " + (ys.isEmpty() ? juce::String ("(unassigned)") : ys.joinIntoString (", "));
    if (nx != orbXText || ny != orbYText) { orbXText = nx; orbYText = ny; repaint (664, 320, 280, 34); }
}

void MainPanel::resized()
{
    // top bar
    presetName.setBounds (W / 2 - 130, 7, 220, 20);
    presetUp.setBounds (W / 2 + 92, 7, 16, 10);
    presetDown.setBounds (W / 2 + 92, 17, 16, 10);
    loadBtn.setBounds (W / 2 + 112, 7, 20, 20);
    saveBtn.setBounds (W / 2 + 136, 7, 20, 20);
    infoBtn.setBounds (W - 30, 7, 20, 20);
    zoomBox.setBounds (W - 104, 7, 66, 20);

    // layers
    aBtn.setBounds (84, 45, 26, 18);
    bBtn.setBounds (114, 45, 26, 18);
    layerA.setBounds (8, 70, 648, 360);
    layerB.setBounds (8, 70, 648, 360);

    // orb
    orb.setBounds (674, 62, 260, 260);
    glide.setBounds (674, 352, 80, 78);
    bend.setBounds (764, 352, 80, 78);
    vol.setBounds (854, 352, 80, 78);

    // modulation
    l1rate.setBounds (958, 60, 62, 82);
    l1shape.setBounds (1026, 72, 78, 20);
    l1retrig.setBounds (1026, 100, 78, 18);
    l2rate.setBounds (1118, 60, 62, 82);
    l2shape.setBounds (1186, 72, 78, 20);
    l2retrig.setBounds (1186, 100, 78, 18);
    int x = 960;
    for (auto* k : { &ma, &md, &ms, &mr }) { k->setBounds (x, 162, 70, 82); x += 78; }
    for (int i = 0; i < ID::numModSlots; ++i)
    {
        const int y = 270 + i * 26;
        modSrc[(size_t) i]->setBounds (958, y, 98, 22);
        modDst[(size_t) i]->setBounds (1060, y, 106, 22);
        modAmt[(size_t) i]->setBounds (1170, y, 96, 22);
    }

    // fx rack
    const int fy = 462;
    drvOn.setBounds (16, fy, 56, 80);
    drvAmt.setBounds (76, fy, 66, 92);
    choOn.setBounds (158, fy, 56, 80);
    x = 218; for (auto* k : { &choRate, &choDepth, &choMix }) { k->setBounds (x, fy, 64, 92); x += 66; }
    dlyOn.setBounds (428, fy, 56, 80);
    dlyDiv.setBounds (490, fy + 30, 80, 20);
    x = 578; for (auto* k : { &dlyFb, &dlyMix }) { k->setBounds (x, fy, 64, 92); x += 66; }
    dlyPing.setBounds (712, fy + 30, 50, 20);
    revOn.setBounds (778, fy, 56, 80);
    x = 838; for (auto* k : { &revSize, &revDamp, &revMix }) { k->setBounds (x, fy, 62, 92); x += 64; }
    eqLow.setBounds (1040, fy, 54, 92);
    eqHigh.setBounds (1094, fy, 54, 92);
    scope.setBounds (1158, fy + 2, 106, 88);

    keyboard.setBounds (8, 610, W - 16, 118);
    keyboard.setKeyWidth ((float) keyboard.getWidth() / 50.0f);
}

void MainPanel::paint (juce::Graphics& g)
{
    using namespace VegaColours;
    g.fillAll (background);

    // top bar
    g.setColour (bar);
    g.fillRect (0, 0, W, 34);
    g.setColour (line);
    g.drawHorizontalLine (34, 0, (float) W);
    {
        const juce::Point<float> c (22.0f, 17.0f);
        g.setColour (juce::Colours::white.withAlpha (0.9f));
        g.drawEllipse (c.x - 9, c.y - 9, 18, 18, 1.4f);
        juce::Path v;
        v.startNewSubPath (c.x - 4.5f, c.y - 4); v.lineTo (c.x, c.y + 4.5f); v.lineTo (c.x + 4.5f, c.y - 4);
        g.strokePath (v, juce::PathStrokeType (1.6f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
        g.setFont (VegaFonts::ui (14.5f, true));
        g.drawText ("Vega Productions", 38, 0, 160, 34, juce::Justification::centredLeft);
        g.setFont (VegaFonts::ui (10.0f));
        g.setColour (textDim);
        g.drawText ("SPHERE  HYBRID SYNTH  VP-S1", 182, 0, 220, 34, juce::Justification::centredLeft);
    }

    // panels
    drawPanel (g, { 8, 40, 648, 392 });
    drawPanel (g, { 664, 40, 280, 392 });
    drawPanel (g, { 952, 40, 320, 392 });
    drawPanel (g, { 8, 440, W - 16, 162 });

    drawSectionTitle (g, "LAYER", 18, 47, 60);
    drawSectionTitle (g, shownLayer == 0 ? "Layer A" : "Layer B", 150, 47, 100);
    drawSectionTitle (g, "THE ORB", 664, 44, 280, juce::Justification::centred);
    g.setFont (VegaFonts::ui (10.0f));
    g.setColour (accent.withAlpha (0.85f));
    g.drawText (orbXText, 670, 322, 268, 14, juce::Justification::centred);
    g.setColour (gold.withAlpha (0.85f));
    g.drawText (orbYText, 670, 336, 268, 14, juce::Justification::centred);

    drawSectionTitle (g, "LFO 1", 958, 44, 140);
    drawSectionTitle (g, "LFO 2", 1118, 44, 140);
    g.setColour (line);
    g.drawVerticalLine (1112, 48.0f, 140.0f);
    g.drawHorizontalLine (146, 960.0f, 1264.0f);
    drawSectionTitle (g, "MOD ENVELOPE", 958, 148, 200);
    g.drawHorizontalLine (250, 960.0f, 1264.0f);
    g.setColour (line);
    drawSectionTitle (g, "MOD MATRIX", 958, 252, 100);
    g.setFont (VegaFonts::ui (9.0f));
    g.setColour (textDim.withAlpha (0.6f));
    g.drawText ("SOURCE", 958, 254, 98, 14, juce::Justification::centredRight);
    g.drawText ("DESTINATION", 1060, 254, 106, 14, juce::Justification::centredRight);
    g.drawText ("AMOUNT", 1170, 254, 96, 14, juce::Justification::centredRight);

    // fx rack
    const int sx[] { 8, 150, 420, 770, 1032, 1152, W - 8 };
    const char* titles[] { "DRIVE", "CHORUS", "DELAY", "REVERB", "EQ", "OUTPUT" };
    for (int i = 0; i < 6; ++i)
    {
        if (i > 0) { g.setColour (line); g.drawVerticalLine (sx[i], 446.0f, 596.0f); }
        drawSectionTitle (g, titles[i], sx[i], 444, sx[i + 1] - sx[i], juce::Justification::centred);
    }
    g.setFont (VegaFonts::ui (11.0f));
    g.setColour (text);
    g.drawText ("Time", 490, 462, 80, 15, juce::Justification::centred);

}

// ---------------------------------------------------------------------
//  Presets
// ---------------------------------------------------------------------
void MainPanel::mouseUp (const juce::MouseEvent& e)
{
    if (e.eventComponent == &presetName) showPresetMenu();
}

void MainPanel::showPresetMenu()
{
    juce::PopupMenu menu;
    juce::StringArray cats;
    for (int i = 0; i < numFactoryPresets; ++i) cats.addIfNotAlreadyThere (factoryPresets[i].category);
    for (auto& c : cats)
    {
        juce::PopupMenu sub;
        for (int i = 0; i < numFactoryPresets; ++i)
            if (c == factoryPresets[i].category)
                sub.addItem (i + 1, factoryPresets[i].name, true, proc.getPresetName() == factoryPresets[i].name);
        menu.addSubMenu (c, sub);
    }
    menu.addSeparator();
    auto userFiles = VegaSphereProcessor::userPresetFolder().findChildFiles (juce::File::findFiles, false, "*.vsph");
    userFiles.sort();
    juce::PopupMenu user;
    for (int i = 0; i < userFiles.size(); ++i) user.addItem (1000 + i, userFiles[i].getFileNameWithoutExtension());
    menu.addSubMenu ("User", user, userFiles.size() > 0);
    menu.addItem (999, "Open presets folder...");

    menu.showMenuAsync (juce::PopupMenu::Options().withTargetComponent (presetName),
                        [this, userFiles] (int r)
                        {
                            if (r >= 1 && r <= numFactoryPresets) proc.applyFactoryPreset (r - 1);
                            else if (r == 999) VegaSphereProcessor::userPresetFolder().startAsProcess();
                            else if (r >= 1000 && r - 1000 < userFiles.size()) proc.loadPreset (userFiles[r - 1000]);
                        });
}

void MainPanel::stepPreset (int delta)
{
    int idx = -1;
    for (int i = 0; i < numFactoryPresets; ++i)
        if (proc.getPresetName() == factoryPresets[i].name) idx = i;
    idx = idx < 0 ? 0 : (idx + delta + numFactoryPresets) % numFactoryPresets;
    proc.applyFactoryPreset (idx);
}

void MainPanel::savePresetAs()
{
    chooser = std::make_unique<juce::FileChooser> ("Save Sphere preset",
                                                   VegaSphereProcessor::userPresetFolder().getChildFile (proc.getPresetName() + ".vsph"),
                                                   "*.vsph");
    chooser->launchAsync (juce::FileBrowserComponent::saveMode | juce::FileBrowserComponent::warnAboutOverwriting,
                          [this] (const juce::FileChooser& fc)
                          {
                              auto f = fc.getResult();
                              if (f == juce::File()) return;
                              proc.savePreset (f.withFileExtension ("vsph"));
                          });
}

void MainPanel::loadPresetFromFile()
{
    chooser = std::make_unique<juce::FileChooser> ("Load Sphere preset", VegaSphereProcessor::userPresetFolder(), "*.vsph");
    chooser->launchAsync (juce::FileBrowserComponent::openMode | juce::FileBrowserComponent::canSelectFiles,
                          [this] (const juce::FileChooser& fc)
                          {
                              if (fc.getResult().existsAsFile()) proc.loadPreset (fc.getResult());
                          });
}

// =====================================================================
//  Editor
// =====================================================================
VegaSphereEditor::VegaSphereEditor (VegaSphereProcessor& p)
    : AudioProcessorEditor (&p), proc (p), panel (p)
{
    setLookAndFeel (&lnf);
    addAndMakeVisible (panel);
    panel.onScaleChanged = [this] { applyScale(); };
    setResizable (false, false);
    applyScale();
    startTimerHz (30);
}

VegaSphereEditor::~VegaSphereEditor()
{
    stopTimer();
    setLookAndFeel (nullptr);
}

void VegaSphereEditor::applyScale()
{
    const float s = juce::jlimit (0.5f, 2.0f, proc.uiScale.load());
    panel.setTransform (juce::AffineTransform::scale (s));
    setSize (juce::roundToInt (MainPanel::W * s), juce::roundToInt (MainPanel::H * s));
}

void VegaSphereEditor::resized() { panel.setBounds (0, 0, MainPanel::W, MainPanel::H); }

juce::AudioProcessorEditor* VegaSphereProcessor::createEditor() { return new VegaSphereEditor (*this); }
