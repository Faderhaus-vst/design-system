#include "DesignSystem.h"
#include <juce_gui_extra/juce_gui_extra.h>

using namespace juce;

inline String de (const char* s) { return String::fromUTF8 (s); }

class Gallery : public Component
{
public:
    Gallery()
    {
        for (auto* b : { &primary, &secondary, &quiet, &danger })
            addAndMakeVisible (b);

        primary.setButtonText ("Speichern");    ds::makePrimary (primary);
        secondary.setButtonText ("Bearbeiten"); ds::makeSecondary (secondary);
        quiet.setButtonText ("Abbrechen");      ds::makeQuiet (quiet);
        danger.setButtonText ("Entfernen");     ds::makeNegative (danger);

        addAndMakeVisible (toggleA); toggleA.setButtonText ("Mit Windows starten"); toggleA.setToggleState (true, dontSendNotification);
        addAndMakeVisible (toggleB); toggleB.setButtonText ("Im Hintergrund weiterlaufen");

        addAndMakeVisible (combo);
        combo.addItemList ({ "Hi-Fi Cable Output (VB-Audio Hi-Fi Cable)", "CABLE Output", "Line (AG06/AG03)" }, 1);
        combo.setSelectedId (1);

        addAndMakeVisible (slider);
        slider.setSliderStyle (Slider::LinearHorizontal);
        slider.setTextBoxStyle (Slider::TextBoxRight, false, 64, 22);
        slider.setRange (-60, 6, 0.5); slider.setValue (-6); slider.setTextValueSuffix (" dB");

        addAndMakeVisible (fader);
        fader.setSliderStyle (Slider::LinearVertical);
        fader.setTextBoxStyle (Slider::NoTextBox, false, 0, 0);
        fader.setRange (-60, 6); fader.setValue (0);

        addAndMakeVisible (knob);
        knob.setSliderStyle (Slider::RotaryVerticalDrag);
        knob.setTextBoxStyle (Slider::TextBoxBelow, false, 70, 20);
        knob.setRange (0, 100, 1); knob.setValue (65); knob.setTextValueSuffix (" %");

        addAndMakeVisible (editor);
        editor.setText ("github_pat_...");
        ds::styleTextEditor (editor);

        addAndMakeVisible (progress);

        int i = 0;
        for (auto icon : { ds::Icon::plus, ds::Icon::close, ds::Icon::check, ds::Icon::chevronDown, ds::Icon::chevronRight,
                           ds::Icon::power, ds::Icon::save, ds::Icon::settings, ds::Icon::headphones, ds::Icon::window,
                           ds::Icon::refresh, ds::Icon::download, ds::Icon::folder, ds::Icon::play, ds::Icon::trash,
                           ds::Icon::info, ds::Icon::alert, ds::Icon::speaker, ds::Icon::speakerMute, ds::Icon::menu,
                           ds::Icon::more, ds::Icon::external, ds::Icon::learn, ds::Icon::search, ds::Icon::bell, ds::Icon::help, ds::Icon::home, ds::Icon::grid, ds::Icon::layers, ds::Icon::music, ds::Icon::star, ds::Icon::filter, ds::Icon::link })
        {
            auto* b = icons.add (new ds::IconButton ("Icon " + String (i++), icon));
            addAndMakeVisible (b);
        }

        icons[5]->setToggleState (true, dontSendNotification);
        setSize (920, 640);
    }

    void paint (Graphics& g) override
    {
        const auto& p = ds::palette();
        g.fillAll (p.backgroundBase);

        g.setColour (p.neutralContentDefault);
        g.setFont (ds::font (ds::size::s700, ds::Weight::extraBold));
        g.drawText ("Designsystem", 32, 24, 600, 36, Justification::centredLeft);

        g.setColour (p.neutralContentSubdued);
        g.setFont (ds::font (ds::size::s100));
        g.drawText (de ("Source Sans 3 · große Sekunde · Indigo-Akzent · ") + (ds::isDark() ? "Dunkel" : "Hell"), 32, 62, 600, 20, Justification::centredLeft);

        auto card = Rectangle<float> (24, 96, 430, 520);
        ds::fillPanel (g, card, p.backgroundLayer1, ds::radius::large, p.borderSubtle);
        ds::fillPanel (g, Rectangle<float> (470, 96, 426, 520), p.backgroundLayer1, ds::radius::large, p.borderSubtle);

        g.setColour (p.neutralContentDefault);
        g.setFont (ds::font (ds::size::s300, ds::Weight::extraBold));
        g.drawText ("Bedienelemente", 44, 108, 300, 26, Justification::centredLeft);
        g.drawText ("Icons, Typografie, Farben", 490, 108, 380, 26, Justification::centredLeft);

        // Schriftstufen
        int y = 318;
        for (auto [label, w] : { std::pair<const char*, ds::Weight> { "ExtraBold - Überschriften", ds::Weight::extraBold },
                                 { "Bold - primäre Buttons", ds::Weight::bold },
                                 { "Medium - Icons + Text", ds::Weight::medium },
                                 { "Regular - Fließtext und Eingaben", ds::Weight::regular } })
        {
            g.setFont (ds::font (ds::size::s200, w));
            g.setColour (p.neutralContentDefault);
            g.drawText (de (label), 490, y, 380, 22, Justification::centredLeft);
            y += 26;
        }

        // semantische Farben
        y = 440;
        for (auto [name, c] : { std::pair<const char*, Colour> { "accent", p.accentContentDefault }, { "positive", p.positiveContent },
                                { "notice", p.noticeContent }, { "negative", p.negativeContent }, { "subdued", p.neutralContentSubdued } })
        {
            g.setColour (c);
            g.fillRoundedRectangle (490.0f, (float) y + 3.0f, 16.0f, 16.0f, ds::radius::small);
            g.setFont (ds::font (ds::size::s100, ds::Weight::medium));
            g.drawText (name, 514, y, 200, 22, Justification::centredLeft);
            y += 26;
        }

        int cx = 700;
        for (int token : { 100, 200, 400 })
        {
            g.setColour (ds::categorical (token));
            g.fillRoundedRectangle ((float) cx, 444.0f, 52.0f, 52.0f, ds::radius::medium);
            g.setColour (p.neutralContentSubdued);
            g.setFont (ds::font (ds::size::s50));
            g.drawText ("cat-" + String (token), cx, 500, 52, 14, Justification::centred);
            cx += 62;
        }
    }

    void resized() override
    {
        int x = 44, y = 146;
        primary.setBounds (x, y, 110, 32);
        secondary.setBounds (x + 120, y, 110, 32);
        quiet.setBounds (x + 240, y, 100, 32);
        danger.setBounds (x, y + 44, 110, 32);
        toggleA.setBounds (x, y + 90, 300, 24);
        toggleB.setBounds (x, y + 118, 300, 24);
        combo.setBounds (x, y + 156, 380, 32);
        slider.setBounds (x, y + 202, 300, 28);
        editor.setBounds (x, y + 244, 300, 32);
        progress.setBounds (x, y + 292, 300, 10);
        knob.setBounds (x + 20, y + 320, 100, 120);
        fader.setBounds (x + 170, y + 320, 40, 140);

        for (int i = 0; i < icons.size(); ++i)
            icons[i]->setBounds (490 + (i % 10) * 38, 146 + (i / 10) * 40, 34, 34);
    }

    TextButton primary, secondary, quiet, danger;
    ToggleButton toggleA, toggleB;
    ComboBox combo;
    Slider slider, fader, knob;
    TextEditor editor;
    double progressValue = 0.6;
    ProgressBar progress { progressValue };
    OwnedArray<ds::IconButton> icons;
};

class DemoApp : public JUCEApplication
{
public:
    const String getApplicationName() override    { return "Design Demo"; }
    const String getApplicationVersion() override { return "1.0.0"; }

    void initialise (const String&) override
    {
        const auto args = getCommandLineParameterArray();
        const int t = args.indexOf ("--theme");
        if (t >= 0)
            ds::Theme::get().setMode (ds::Theme::modeFromString (args[t + 1]));

        lnf = std::make_unique<ds::LookAndFeel>();
        LookAndFeel::setDefaultLookAndFeel (lnf.get());

        gallery = std::make_unique<Gallery>();
        window = std::make_unique<DocumentWindow> ("Design Demo", ds::palette().backgroundBase, DocumentWindow::closeButton);
        window->setUsingNativeTitleBar (true);
        window->setContentNonOwned (gallery.get(), true);
        window->centreWithSize (gallery->getWidth(), gallery->getHeight());
        window->setVisible (true);
        ds::updateTitleBar (*window);

        // "--alertsnapshot bild.png": Rückfragen mit und ohne Symbol untereinander (Layout von drawAlertBox prüfen)
        if (const int a = args.indexOf ("--alertsnapshot"); a >= 0)
        {
            const File target (args[a + 1]);
            Timer::callAfterDelay (300, [this, target]
            {
                struct Case { MessageBoxIconType type; const char* title; const char* message; };
                const Case cases[] = {
                    { MessageBoxIconType::WarningIcon, "Ordner \xe2\x80\x9eVocals\xe2\x80\x9c l\xc3\xb6schen?",
                      "Der Ordner ist leer. Alles kommt in den Papierkorb \xe2\x80\x93 von dort kannst du es wiederherstellen." },
                    { MessageBoxIconType::InfoIcon, "Leere Ordner in \xe2\x80\x9eTrap\xe2\x80\x9c entfernen?",
                      "Misc\n\nIn diesen Ordnern liegt keine einzige Datei. Sie kommen in den Papierkorb und entstehen wieder von selbst, sobald du passende Sounds hinzuf\xc3\xbcgst." },
                    { MessageBoxIconType::NoIcon, "Ohne Symbol", "Kurzer Text ohne Symbol." },
                };

                std::vector<Image> shots;
                int w = 0, h = 0;
                for (auto& c : cases)
                {
                    AlertWindow aw (String::fromUTF8 (c.title), String::fromUTF8 (c.message), c.type);
                    aw.addButton ("OK", 1);
                    aw.addButton ("Abbrechen", 0);
                    shots.push_back (aw.createComponentSnapshot (aw.getLocalBounds(), true, 1.5f));
                    w = jmax (w, shots.back().getWidth());
                    h += shots.back().getHeight() + 30;
                }

                Image sheet (Image::ARGB, w + 60, h + 30, true, SoftwareImageType());
                {
                    Graphics g (sheet);
                    g.fillAll (ds::palette().backgroundBase);
                    int y = 30;
                    for (auto& shot : shots) { g.drawImageAt (shot, 30, y); y += shot.getHeight() + 30; }
                }
                target.deleteFile();
                FileOutputStream out (target);
                PNGImageFormat().writeImageToStream (sheet, out);
                quit();
            });
            return;
        }

        const int s = args.indexOf ("--snapshot");
        if (s >= 0)
        {
            const File target (args[s + 1]);
            Timer::callAfterDelay (800, [this, target]
            {
                auto img = gallery->createComponentSnapshot (gallery->getLocalBounds(), true, 1.5f);
                target.deleteFile();
                FileOutputStream out (target);
                PNGImageFormat().writeImageToStream (img, out);
                quit();
            });
        }
    }

    void shutdown() override
    {
        window = nullptr;
        gallery = nullptr;
        LookAndFeel::setDefaultLookAndFeel (nullptr);
        lnf = nullptr;
    }

private:
    std::unique_ptr<ds::LookAndFeel> lnf;
    std::unique_ptr<Gallery> gallery;
    std::unique_ptr<DocumentWindow> window;
};

START_JUCE_APPLICATION (DemoApp)
