#include <juce_audio_utils/juce_audio_utils.h>
#include <juce_gui_extra/juce_gui_extra.h>
#include "BinaryData.h"

// Barra nativa: permite arrastrar el MIDI generado directo a FL Studio.
class MidiDragBar : public juce::Component
{
public:
    void setFile (const juce::File& f) { file = f; repaint(); }

    void paint (juce::Graphics& g) override
    {
        g.fillAll (juce::Colour (file.existsAsFile() ? 0xffff4f8b : 0xff3a2431));
        g.setColour (file.existsAsFile() ? juce::Colour (0xff1b0b12) : juce::Colour (0xfff3d9e6));
        g.drawText (file.existsAsFile() ? "ARRASTRAR  >  " + file.getFileName()
                                        : juce::String ("Prepara un MIDI para arrastrarlo desde aca"),
                    getLocalBounds(), juce::Justification::centred);
    }
    void mouseDown (const juce::MouseEvent&) override { dragging = false; }
    void mouseDrag (const juce::MouseEvent&) override
    {
        if (dragging || ! file.existsAsFile()) return;
        dragging = true;
        juce::DragAndDropContainer::performExternalDragDropOfFiles ({ file.getFullPathName() }, false, this);
    }
private:
    juce::File file;
    bool dragging = false;
};

class Processor : public juce::AudioProcessor
{
public:
    Processor() : AudioProcessor (BusesProperties().withInput ("Input", juce::AudioChannelSet::stereo(), true)
                                                   .withOutput ("Output", juce::AudioChannelSet::stereo(), true)) {}
    const juce::String getName() const override { return "MoodPrint"; }
    void prepareToPlay (double, int) override {}
    void releaseResources() override {}
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override {}  // el audio pasa sin cambios
    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    double getTailLengthSeconds() const override { return 0.0; }
    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram (int) override {}
    const juce::String getProgramName (int) override { return {}; }
    void changeProgramName (int, const juce::String&) override {}
    void getStateInformation (juce::MemoryBlock&) override {}
    void setStateInformation (const void*, int) override {}
    bool hasEditor() const override { return true; }
    juce::AudioProcessorEditor* createEditor() override;
};

class Editor : public juce::AudioProcessorEditor
{
public:
    explicit Editor (Processor& p) : AudioProcessorEditor (p), web (options())
    {
        addAndMakeVisible (web);
        addAndMakeVisible (bar);
        setResizable (true, true);
        setResizeLimits (640, 480, 1200, 1000);
        setSize (780, 720);
        web.goToURL (juce::WebBrowserComponent::getResourceProviderRoot());
    }
    void resized() override
    {
        auto r = getLocalBounds();
        bar.setBounds (r.removeFromBottom (40));
        web.setBounds (r);
    }
private:
    juce::WebBrowserComponent::Options options()
    {
        auto data = juce::File::getSpecialLocation (juce::File::userApplicationDataDirectory)
                        .getChildFile ("Elaven").getChildFile ("MoodPrint");
        return juce::WebBrowserComponent::Options{}
            .withBackend (juce::WebBrowserComponent::Options::Backend::webview2)
            .withWinWebView2Options (juce::WebBrowserComponent::Options::WinWebView2{}.withUserDataFolder (data))
            .withKeepPageLoadedWhenBrowserIsHidden()
            .withNativeIntegrationEnabled()
            .withEventListener ("midi", [this] (const juce::var& v) { saveMidi (v); })
            .withResourceProvider ([] (const juce::String& path) -> std::optional<juce::WebBrowserComponent::Resource>
            {
                if (path != "/" && path != "/index.html") return std::nullopt;
                auto* start = reinterpret_cast<const std::byte*> (BinaryData::MoodPrint_html);
                return juce::WebBrowserComponent::Resource { { start, start + BinaryData::MoodPrint_htmlSize },
                                                             "text/html" };
            });
    }
    void saveMidi (const juce::var& v)
    {
        juce::MemoryOutputStream bytes;
        if (! juce::Base64::convertFromBase64 (bytes, v["data"].toString())) return;
        auto dir = juce::File::getSpecialLocation (juce::File::userDocumentsDirectory).getChildFile ("MoodPrint");
        dir.createDirectory();
        auto file = dir.getNonexistentChildFile (
            juce::File::createLegalFileName (v["name"].toString()).upToLastOccurrenceOf (".mid", false, true), ".mid");
        if (file.replaceWithData (bytes.getData(), bytes.getDataSize()))
            bar.setFile (file);
    }
    MidiDragBar bar;
    juce::WebBrowserComponent web;
};

juce::AudioProcessorEditor* Processor::createEditor() { return new Editor (*this); }
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new Processor(); }
