# WhiteKeyMapper

WhiteKeyMapper is a lightweight standalone MIDI processing tool that remaps the white keys of a MIDI keyboard into a continuous chromatic layout.

It is designed for musicians who want to perform chromatic melodies using only the white keys while keeping extremely low latency.

---

# Features

- White keys mapped to consecutive chromatic notes
- Black keys can be ignored
- Configurable Base Note
- Transpose (-48 to +48 semitones)
- Works with any MIDI keyboard
- Windows Standalone
- macOS Standalone
- Windows VST3
- macOS VST3
- macOS Audio Unit (AU)
- Universal Binary (Intel + Apple Silicon)

---

# How it Works

WhiteKeyMapper is a standalone MIDI processor.

It receives MIDI input from your keyboard, remaps the notes, then sends the processed MIDI to your DAW through a virtual MIDI port.

```
MIDI Keyboard
      │
      ▼
WhiteKeyMapper
      │
      ▼
Virtual MIDI Port
      │
      ▼
Cubase / Logic / Any DAW
      │
      ▼
Virtual Instrument
```

---

# Windows Setup

## Requirements

- WhiteKeyMapper
- loopMIDI
- Any DAW (Cubase, Studio One, Reaper, etc.)

## Installation

1. Install loopMIDI.
2. Create a new virtual MIDI port (for example "WhiteKeyMapper").
3. Launch WhiteKeyMapper.
4. Select your MIDI keyboard as the MIDI Input.
5. Select the loopMIDI port as the MIDI Output.
6. Open your DAW.
7. Select the loopMIDI port as the MIDI Input for your instrument track.
8. Disable the physical keyboard input in the DAW if necessary to avoid double notes.

The signal flow will be:

```
Keyboard
    │
    ▼
WhiteKeyMapper
    │
    ▼
loopMIDI
    │
    ▼
Cubase
    │
    ▼
Kontakt / HALion / Omnisphere / etc.
```

---

# macOS Setup

macOS already includes a built-in virtual MIDI driver called **IAC Driver**.

No third-party virtual MIDI software is required.

## Enable IAC Driver

Open:

Applications

↓

Utilities

↓

Audio MIDI Setup

↓

Window

↓

Show MIDI Studio

Double-click **IAC Driver**

Enable:

✔ Device is online

Create a new Bus if desired.

## WhiteKeyMapper Setup

1. Launch WhiteKeyMapper.
2. Select your MIDI keyboard as the MIDI Input.
3. Select the IAC Driver Bus as the MIDI Output.
4. Open your DAW.
5. Select the IAC Driver Bus as the MIDI Input.

Signal flow:

```
Keyboard
    │
    ▼
WhiteKeyMapper
    │
    ▼
IAC Driver
    │
    ▼
Logic Pro / Cubase / etc.
```

---

# Base Note

The Base Note determines which chromatic note the first white key of the keyboard represents.

Example:

Base Note = C2

```
Physical

C D E F G A B

↓

Output

C C# D D# E F F#
```

Changing the Base Note shifts the entire chromatic layout.

---

# Transpose

Transpose shifts every mapped note.

Example:

+12

↓

One octave higher

-12

↓

One octave lower

---

# Notes

Windows requires a virtual MIDI driver.

Recommended:

- loopMIDI

macOS uses:

- IAC Driver

No additional software is required on macOS.

---

# Roadmap

Future planned features:

- Preset Manager
- Velocity Curves
- MIDI Monitor
- Panic Button
- Scale Mapper
- Custom Scales
- Microtonal Mode
- Chord Mode
- Split Keyboard
- Visual Keyboard

---

# License

See LICENSE for details.

---

# Türkçe

## WhiteKeyMapper Nedir?

WhiteKeyMapper, MIDI klavyenizin beyaz tuşlarını ardışık kromatik notalara dönüştüren hafif ve düşük gecikmeli bir MIDI dönüştürücüsüdür.

Bu sayede yalnızca beyaz tuşları kullanarak kromatik melodiler çalabilirsiniz.

---

## Windows Kurulumu

Gerekenler

- WhiteKeyMapper
- loopMIDI
- Cubase veya başka bir DAW

Kurulum

1. loopMIDI'yi kurun.
2. Yeni bir MIDI Port oluşturun.
3. WhiteKeyMapper'ı açın.
4. MIDI Input olarak klavyenizi seçin.
5. MIDI Output olarak oluşturduğunuz loopMIDI portunu seçin.
6. Cubase içinde MIDI Input olarak aynı loopMIDI portunu seçin.
7. Gerekirse fiziksel MIDI girişini kapatarak çift nota oluşmasını engelleyin.

Akış

```
MIDI Klavye

↓

WhiteKeyMapper

↓

loopMIDI

↓

Cubase

↓

VST Enstrümanı
```

---

## macOS Kurulumu

macOS içerisinde sanal MIDI bağlantısı için hazır gelen **IAC Driver** bulunur.

Ek bir yazılım kurmanız gerekmez.

Açın

Applications

↓

Utilities

↓

Audio MIDI Setup

↓

Window

↓

Show MIDI Studio

↓

IAC Driver

"Device is online" seçeneğini aktif edin.

WhiteKeyMapper'da:

Input

↓

MIDI Klavye

Output

↓

IAC Driver Bus

Logic Pro veya Cubase içerisinde MIDI Input olarak IAC Driver Bus'u seçin.

Akış

```
MIDI Klavye

↓

WhiteKeyMapper

↓

IAC Driver

↓

DAW

↓

VST Enstrümanı
```

---

## Base Note

Base Note, klavyedeki ilk beyaz tuşun hangi notaya karşılık geleceğini belirler.

Örneğin Base Note = C2 seçildiğinde:

```
C D E F G A B

↓

C C# D D# E F F#
```

---

## Transpose

Transpose, bütün notaları topluca kaydırır.

+12

↓

Bir oktav yukarı

-12

↓

Bir oktav aşağı

---

## Gelecek Özellikler

- Preset Sistemi
- Velocity Eğrileri
- MIDI Monitor
- Panic Butonu
- Scale Mapper
- Custom Scale
- Microtonal Mod
- Chord Mode
- Split Keyboard
- Görsel Klavye