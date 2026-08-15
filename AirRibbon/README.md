AirRibbon

AirRibbon is an experimental remote MIDI controller and VST3
MIDI-effect plugin that uses an Ultraleap / Leap Motion controller to
translate hand position and gestures into MIDI note and pitch-control
data.

The project is built with JUCE and communicates directly with the
Ultraleap Gemini / LeapC API.

IMPORTANT: AirRibbon does not generate audio by itself. It is intended
to control another software instrument / VST instrument. In Cubase,
AirRibbon must be loaded as an effect/MIDI-processing plugin in the
channel insert path, and its generated MIDI data must be used to drive
the instrument whose sound you want to play.

------------------------------------------------------------------------

Features

-   Contactless MIDI performance using Leap Motion / Ultraleap
-   Real-time hand tracking through the LeapC API
-   Virtual piano keyboard interface
-   Adjustable Base Note
-   Adjustable visible keyboard range
-   1–4 octave display
-   Hand-position cursor
-   Gesture-based Note On / Note Off
-   Fist trigger mode
-   Open-hand release
-   Chromatic note mode
-   Glide mode
-   Continuous MIDI Pitch Bend
-   Adjustable Pitch Bend range
-   Designed for low-latency live performance
-   VST3 integration for compatible DAWs

------------------------------------------------------------------------

Hardware Requirements

-   Leap Motion Controller LM-010 or compatible Ultraleap tracking
    hardware
-   Windows PC
-   Suitable USB connection for Leap Motion tracking

A physical MIDI keyboard is not required.

------------------------------------------------------------------------

Software Requirements

For development/building:

-   JUCE
-   Visual Studio
-   C++17 or later
-   Ultraleap Gemini
-   LeapC API
-   LeapC headers and runtime library

For normal plugin use:

-   Ultraleap Gemini / compatible tracking software
-   LeapC runtime
-   LeapC.dll
-   VST3-compatible DAW
-   A software instrument / VST instrument to generate the actual sound

AirRibbon has primarily been tested with Cubase Pro.

------------------------------------------------------------------------

How It Works

The Leap Motion controller continuously tracks the user’s hand.

Horizontal hand position is mapped to the virtual keyboard.

Open Hand

When the hand is open:

-   The cursor follows the tracked hand position.
-   The corresponding virtual key is highlighted.
-   No MIDI Note On message is generated.

Fist

When a fist is detected:

-   The key underneath the current hand position becomes active.
-   A MIDI Note On message is generated.
-   Opening the hand releases the note.

The hand may enter the tracking area already closed; an open-hand
initialization gesture is not required.

------------------------------------------------------------------------

Pitch Modes

Glide OFF

AirRibbon behaves as a chromatic keyboard.

When the hand crosses a note boundary:

1.  Previous note -> Note Off
2.  New note -> Note On

Only chromatic MIDI note values are produced.

Glide ON

The initial note is triggered normally.

Subsequent horizontal movement is translated into MIDI Pitch Bend,
allowing continuous microtonal movement between notes.

This creates ribbon-controller-style pitch movement instead of
retriggering a new MIDI note at every keyboard boundary.

The receiving instrument should use the same Pitch Bend range configured
in AirRibbon.

------------------------------------------------------------------------

Windows Installation

1. Install Ultraleap Tracking Software

Install the compatible Ultraleap Gemini tracking software.

Connect the Leap Motion Controller and verify that hand tracking works
correctly in the Ultraleap Visualizer before starting the DAW.

2. IMPORTANT: Install LeapC.dll

AirRibbon communicates with the Ultraleap tracking service through
LeapC.dll.

For the current Windows/Cubase configuration, the required LeapC.dll
must be copied to:

C:

This step is important.

If the required LeapC.dll is not available to Cubase when the plugin is
scanned, AirRibbon may fail to initialize and Cubase may place the VST3
plugin in its blocklist.

Therefore, before scanning AirRibbon in Cubase:

1.  Install the compatible Ultraleap Gemini software.
2.  Locate the compatible LeapC.dll.
3.  Copy LeapC.dll to C:
4.  Restart Cubase if it was running.
5.  Scan the AirRibbon VST3 plugin.

Use the LeapC.dll version compatible with the Ultraleap/LeapC
environment used by the AirRibbon build.

3. Install the VST3

Copy the AirRibbon VST3 plugin to the standard Windows VST3 directory:

C:FilesFiles

Restart Cubase or perform a VST plugin rescan.

------------------------------------------------------------------------

IMPORTANT: AirRibbon Does Not Produce Sound

AirRibbon is a MIDI controller / MIDI-processing plugin.

It does not contain a synthesizer or sound engine.

Another software instrument or VST instrument must be used to generate
sound.

Examples include synthesizers, samplers, pianos, orchestral instruments,
or any other instrument capable of receiving the MIDI data generated by
AirRibbon.

------------------------------------------------------------------------

Cubase Setup and Usage

AirRibbon must be used as an effect/MIDI-processing plugin in the
channel insert path.

The sound itself must come from another instrument plugin.

Typical signal/control concept:

Leap Motion | v AirRibbon | v MIDI Note / Pitch Bend data | v Software
Instrument / VST Instrument | v Audio Output

Cubase Setup

1.  Install and verify Ultraleap Gemini.
2.  Make sure LeapC.dll has been copied to C: before Cubase scans
    AirRibbon.
3.  Copy the AirRibbon VST3 to C:FilesFiles
4.  Start Cubase.
5.  Rescan VST3 plugins if necessary.
6.  Create or select the channel used for the instrument you want to
    control.
7.  Load the desired software instrument / VST instrument that will
    generate the sound.
8.  Add AirRibbon as an effect plugin in the channel insert section.
9.  Open the AirRibbon interface.
10. Verify that the Leap Motion controller is detected.
11. Move your hand above the controller.
12. Confirm that the AirRibbon cursor follows your hand.
13. Close your hand / make a fist to trigger a MIDI note.
14. Open your hand to release the note.
15. When using Glide, configure the receiving instrument’s Pitch Bend
    range to match AirRibbon.

If AirRibbon appears in the Cubase blocklist, first verify the
compatible LeapC.dll installation and confirm that LeapC.dll is
available in C:.

------------------------------------------------------------------------

Source Structure

AirRibbon/ └── LeapRibbonMidiFx/ ├── Source/ │ ├── LeapInputManager.cpp
│ ├── LeapInputManager.h │ ├── PluginEditor.cpp │ ├── PluginEditor.h │
├── PluginProcessor.cpp │ └── PluginProcessor.h ├── JuceLibraryCode/ ├──
Builds/ ├── CMakeLists.txt └── LeapRibbonMidiFx.jucer

------------------------------------------------------------------------

Status

AirRibbon is currently under active development and should be considered
experimental software.

------------------------------------------------------------------------

TÜRKÇE

AirRibbon Nedir?

AirRibbon, Leap Motion / Ultraleap kullanarak el konumu ve hareketlerini
MIDI nota ve Pitch Bend verisine dönüştüren temassız bir MIDI controller
ve VST3 MIDI-effect projesidir.

Yazılım JUCE ile geliştirilmiştir ve Ultraleap Gemini / LeapC API ile
doğrudan haberleşir.

ÖNEMLİ: AirRibbon kendi başına ses üretmez. Başka bir software
instrument / VST instrument’ın sesini sürmek için kullanılır. Cubase
içerisinde AirRibbon kanalın insert bölümüne effect/MIDI-processing
plugin olarak eklenmeli, gerçek ses ise kontrol edilen başka bir
enstrüman plugininden üretilmelidir.

------------------------------------------------------------------------

Özellikler

-   Leap Motion ile temassız MIDI kontrolü
-   LeapC üzerinden gerçek zamanlı el takibi
-   Sanal piyano klavyesi
-   Değiştirilebilir Base Note
-   1–4 oktav görünür klavye
-   El konumunu gösteren hareketli imleç
-   Gesture tabanlı Note On / Note Off
-   Yumruk ile nota tetikleme
-   Açık el ile nota bırakma
-   Kromatik çalışma modu
-   Glide modu
-   Sürekli MIDI Pitch Bend
-   Ayarlanabilir Pitch Bend aralığı
-   Düşük gecikmeli canlı kullanım hedefi
-   VST3 DAW entegrasyonu

------------------------------------------------------------------------

Donanım Gereksinimleri

-   Leap Motion Controller LM-010 veya uyumlu Ultraleap tracking
    donanımı
-   Windows PC
-   Leap Motion tracking için uygun USB bağlantısı

Fiziksel MIDI klavye gerekli değildir.

------------------------------------------------------------------------

Yazılım Gereksinimleri

Geliştirme için:

-   JUCE
-   Visual Studio
-   C++17 veya üzeri
-   Ultraleap Gemini
-   LeapC API
-   LeapC header ve runtime dosyaları

Normal kullanım için:

-   Ultraleap Gemini / uyumlu tracking yazılımı
-   LeapC runtime
-   LeapC.dll
-   VST3 uyumlu DAW
-   Sesi üretecek ayrı bir software instrument / VST instrument

AirRibbon ağırlıklı olarak Cubase Pro ile test edilmiştir.

------------------------------------------------------------------------

Çalışma Mantığı

Leap Motion kullanıcının elini sürekli takip eder.

Elin yatay konumu sanal klavyedeki nota konumuna dönüştürülür.

Açık El

El açıkken:

-   İmleç elin konumunu takip eder.
-   İlgili piyano tuşu vurgulanır.
-   MIDI Note On gönderilmez.

Yumruk

Yumruk algılandığında:

-   İmlecin bulunduğu tuş aktif hale gelir.
-   MIDI Note On gönderilir.
-   El tekrar açıldığında Note Off gönderilir.

El takip alanına doğrudan yumruk şeklinde girebilir. Önceden açık el
algılanması gerekmez.

------------------------------------------------------------------------

Glide Kapalı

Sistem kromatik MIDI klavyesi gibi davranır.

El bir nota bölgesinden diğerine geçtiğinde:

1.  Eski nota -> Note Off
2.  Yeni nota -> Note On

gönderilir.

------------------------------------------------------------------------

Glide Açık

İlk nota normal şekilde tetiklenir.

Bundan sonraki yatay el hareketleri MIDI Pitch Bend’e dönüştürülür.

Böylece nota bölgeleri arasında kesintisiz ve mikrotonal perde değişimi
yapılabilir.

Kullanılan sanal enstrümanın Pitch Bend Range ayarı AirRibbon ile aynı
olmalıdır.

------------------------------------------------------------------------

Windows Kurulumu

1. Ultraleap Gemini Kurulumu

Uyumlu Ultraleap Gemini tracking yazılımını kurun.

Leap Motion Controller’ı bağlayın ve DAW’ı açmadan önce Ultraleap
Visualizer içerisinde el takibinin düzgün çalıştığını doğrulayın.

2. ÖNEMLİ: LeapC.dll Kurulumu

AirRibbon, Ultraleap tracking servisiyle LeapC.dll üzerinden haberleşir.

Mevcut Windows/Cubase yapılandırmasında gerekli LeapC.dll dosyasının şu
klasöre kopyalanması gerekir:

C:

Bu adım önemlidir.

Gerekli LeapC.dll Cubase tarafından plugin taraması sırasında
erişilebilir değilse AirRibbon başlatılamayabilir ve Cubase VST3
pluginini blocklist’e alabilir.

Bu nedenle AirRibbon’u Cubase’de taratmadan önce:

1.  Uyumlu Ultraleap Gemini yazılımını kurun.
2.  Uyumlu LeapC.dll dosyasını bulun.
3.  LeapC.dll dosyasını C: klasörüne kopyalayın.
4.  Cubase açıksa kapatıp yeniden başlatın.
5.  AirRibbon VST3 pluginini taratın.

AirRibbon build’inin kullandığı Ultraleap/LeapC ortamıyla uyumlu
LeapC.dll sürümünü kullanın.

3. VST3 Kurulumu

AirRibbon VST3 dosyasını Windows’un standart VST3 dizinine kopyalayın:

C:FilesFiles

Ardından Cubase’i yeniden başlatın veya plugin taraması yaptırın.

------------------------------------------------------------------------

ÖNEMLİ: AirRibbon Kendi Başına Ses Üretmez

AirRibbon bir MIDI controller / MIDI-processing plugindir.

İçerisinde synthesizer veya ses motoru bulunmaz.

Ses üretebilmek için ayrıca bir software instrument / VST instrument
kullanılması gerekir.

Bu enstrüman synthesizer, sampler, piyano, orkestra plugin’i veya
AirRibbon tarafından üretilen MIDI verilerini kullanabilen başka bir
sanal enstrüman olabilir.

------------------------------------------------------------------------

Cubase Kurulumu ve Kullanımı

AirRibbon, Cubase içerisinde kanalın insert bölümüne
effect/MIDI-processing plugin olarak eklenmelidir.

Gerçek sesi başka bir instrument plugin üretir.

Tipik kontrol zinciri:

Leap Motion | v AirRibbon | v MIDI Note / Pitch Bend | v Software
Instrument / VST Instrument | v Ses Çıkışı

Cubase Adımları

1.  Ultraleap Gemini’yi kurun ve çalıştığını doğrulayın.
2.  Cubase AirRibbon’u taramadan önce LeapC.dll dosyasının C: klasörüne
    kopyalandığından emin olun.
3.  AirRibbon VST3 dosyasını C:FilesFiles klasörüne kopyalayın.
4.  Cubase’i başlatın.
5.  Gerekirse VST3 plugin taraması yaptırın.
6.  Kontrol etmek istediğiniz enstrüman için kullanılacak kanalı
    oluşturun veya seçin.
7.  Gerçek sesi üretecek software instrument / VST instrument’ı
    yükleyin.
8.  AirRibbon’u kanalın INSERT bölümüne EFFECT plugin olarak ekleyin.
9.  AirRibbon arayüzünü açın.
10. Leap Motion Controller’ın algılandığını doğrulayın.
11. Elinizi Leap Motion üzerinde hareket ettirin.
12. AirRibbon ekranındaki imlecin elinizi takip ettiğini kontrol edin.
13. Yumruk yaparak MIDI notasını tetikleyin.
14. Elinizi açarak notayı bırakın.
15. Glide kullanıyorsanız kontrol edilen instrument’ın Pitch Bend Range
    değerini AirRibbon ile aynı ayarlayın.

AirRibbon Cubase blocklist’e düşerse ilk olarak uyumlu LeapC.dll
dosyasını kontrol edin ve dosyanın C: içerisinde bulunduğunu doğrulayın.

------------------------------------------------------------------------

Geliştirme Durumu

AirRibbon halen aktif geliştirme aşamasındadır.

Yeni gesture yöntemleri, tracking seçenekleri, MIDI kontrol özellikleri
ve performans optimizasyonları üzerinde çalışmalar devam etmektedir.

------------------------------------------------------------------------

License

Bu projeye henüz bir lisans atanmadı.
