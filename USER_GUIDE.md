# Ink Bible User Guide

**Ink Bible** is a dedicated handheld **NET Bible (New English Translation)** firmware for FreeInk-supported e-paper devices (including Xteink X3, X4, X4 Pro, and more; built on CrossPoint Reader / FreeInk). The entire 66-book, 1,189-chapter, 31,102-verse NET Bible is embedded directly in firmware flash and opens straight into Scripture on boot.

---

## Table of Contents

1. [Getting Started](#1-getting-started)
2. [Reading Controls](#2-reading-controls)
3. [Passages, Footnotes & Bookmarks](#3-passages-footnotes--bookmarks)
4. [BibleProject 1-Year Reading Plan](#4-bibleproject-1-year-reading-plan)
5. [Reader Menu](#5-reader-menu)
6. [Settings & File Transfer](#6-settings--file-transfer)
7. [Troubleshooting Issues & Escaping Bootloop](#7-troubleshooting-issues--escaping-bootloop)

---

## 1. Getting Started

- **Built-in NET Bible:** No Bible files need to be copied to the SD card. An SD card is used only for saving reading progress, layout caches, bookmarks, reading plan progress, settings, and optional custom fonts.
- **First Boot:** Powering on for the first time shows a run-once **Welcome** quick-start screen before jumping straight to Genesis 1. Subsequent boots resume your exact last reading position.
- **On-Device User Guide:** Reopen the built-in 4-page quick guide anytime from **Settings → System → User Guide**.

---

## 2. Reading Controls

### Button Devices (X3 / X4)

| Button | Short Press | Long Press (Hold) |
| --- | --- | --- |
| **Side Up / Down** | Previous / Next page | Skip chapter backward / forward *(configurable in Settings → Controls)* |
| **Front Left / Right** | Skip chapter backward / forward | Skip book backward / forward *(configurable to Page turn or Links and Footnotes in Settings → Controls → Front buttons)* |
| **Confirm** | Open **Go to Passage** (`Book → Chapter → Verse`) — or return to Reading Plan when in Reading Plan mode | Open **Reader Menu** |
| **Back** | Open **Bookmarks** list | Toggle bookmark on current page |
| **Power** | Configurable *(Ignore, Sleep, Page Turn, Force Refresh, Footnotes)*; **double click** forces a screen refresh by default | Sleep / Power off |

- **Orientation:** Directional front and side buttons automatically follow screen rotation by default (**Settings → Controls → Front buttons → Orient Front Buttons**). `Back` and `Confirm` stay on their physical buttons.

### Touch Devices (X4 Pro)

- **Turn pages:** Swipe left/right, tap the side zones, or use the side buttons (hold side buttons to skip chapters).
- **Reader Menu:** Tap the center of the page (or hold **Home** on X4 Pro).
- **Passage Picker:** Tap **Home** (X4 Pro) or open **Reader Menu → Go to Passage**.
- **Footnotes:** Tap any footnote marker or link on the page; tap **Home** or **Back** to return to your verse.
- **Frontlight:** Swipe down from the top edge to adjust brightness, or double-tap **Home** on X4 Pro to toggle it on/off.

---

## 3. Passages, Footnotes & Bookmarks

### Go to Passage (`Book → Chapter → Verse`)
Press **Confirm** while reading (or open **Reader Menu → Go to Passage**) to jump directly to any passage in three quick steps:
1. **Book** (Genesis – Revelation, showing chapter counts)
2. **Chapter** (`1 .. N`)
3. **Verse** (`1 .. M`) — jumps directly to the exact page containing that verse.

Press **Back** at any stage to step backward (`Verse → Chapter → Book → Reading Page`).

### Footnotes
- Open **Reader Menu → Links and Footnotes** (shown when the current page has notes), set **Settings → Controls → Front buttons → Left / Right buttons** to **Links and Footnotes**, or tap footnote markers directly on touch devices.
- Press **Back** to return to your verse. To use **Power** instead, set **Settings → Controls → Power button → Short click** to **Footnotes**.

### Bookmarks
- **Toggle bookmark:** Hold **Back** while reading, or select **Reader Menu → Toggle Bookmark**.
- **Jump to a bookmark:** Short-press **Back** while reading, or select **Reader Menu → Bookmarks**.

---

## 4. BibleProject 1-Year Reading Plan

Open **Reader Menu → Reading Plan** to follow BibleProject's *"One Story That Leads to Jesus"* 358-day plan (Genesis – Revelation + daily Psalm):

- Opens directly to your first unread day.
- **Read a passage:** Select any chapter or the daily Psalm to jump straight to it in Reading Plan mode. Turning past the last page of that chapter automatically checks it off and returns you to the Reading Plan.
- **Return early:** Press **Confirm** (or **Home** on X4 Pro) while reading a plan chapter to jump back to the Reading Plan.
- **Manual check-off:** Hold **Confirm** (or long-press on touch) on any chapter/Psalm row, or select **Mark Day Complete**.
- **Companion Videos:** Select **BibleProject Video** on any day that has a video to display an on-screen QR code you can scan with your phone (228 videos included).
- **All Days & Reset:** Press **Back** from a day view to browse all 358 days or select **Reset Reading Plan** at the bottom of the list.

---

## 5. Reader Menu

Hold **Confirm** (button devices) or tap the center of the screen (touch devices) to open the **Reader Menu**:

- **Go to Passage** – Open the 3-stage `Book → Chapter → Verse` picker.
- **Reading Plan** – Open the BibleProject 1-year reading plan.
- **Links and Footnotes** – Inspect footnotes on the current page *(shown when footnotes are present)*.
- **Bookmarks** – View saved bookmarks *(shown after adding a bookmark)*.
- **Toggle Bookmark** – Add or remove a bookmark on the current page.
- **Night Mode** – Invert display colors for low-light reading.
- **Frontlight** – Adjust screen light *(devices with a frontlight)*.
- **Bluetooth Page Turner** – Toggle a paired Bluetooth remote *(shown when paired)*.
- **Orientation** – Switch between Portrait, Landscape CW, Portrait Inverted, and Landscape CCW.
- **Text Settings** – Adjust font family, font size, line spacing, margins, alignment, and anti-aliasing.
- **Settings** – Open full device settings.

---

## 6. Settings & File Transfer

Open **Reader Menu → Settings** to configure your device across five sections:

- **System:** User Guide, Clock (RTC boards), Check for Updates (OTA via Wi-Fi), SD Firmware Update, and **About** (hardware info and firmware version).
  - **Hidden Factory Reset:** Inside **Settings → System → About**, hold **Confirm** for ~1 second (or long-press the **Firmware** row on touch devices) to open a confirmation dialog that wipes `/.crosspoint` (all settings, Wi-Fi credentials, bookmarks, reading plan progress, and caches) and restarts into the first-boot Welcome screen.
- **Display:** Sleep Screen, Sleep Timeout, Quick Resume Timeout, Refresh Frequency, Restore Light on Wake (frontlight boards), and Sunlight Fading Fix (X3/X4).
- **Reader:** Text Settings, Manage Fonts (custom `.cpfont` files in `/fonts/`), Reader Menu Style, Customise Status Bar, and **Clear Reading Cache** (deletes pre-parsed layout caches only; keeps settings, Wi-Fi, bookmarks, and reading plan).
- **Controls:** grouped by button. **Front buttons** has Left / Right buttons (`Chapter / Book`, `Page turn`, `Links and Footnotes`), Orient Front Buttons, Remap Front Buttons, and Long-Press Behavior. **Side buttons** has Side Button Layout, orientation, and Long-Press Behavior. **Power button** has Short click and, where supported, Double click. **Home button gestures** (X4 Pro) and **Taps and gestures** (touch devices) appear on boards that have them. Tilt Page Turn (X3) stays at the top level.
- **Connectivity:** Wi-Fi Networks, **File Transfer** (Wi-Fi hotspot `Ink-Bible` at `http://inkbible.local/`, station mode, or USB Drive on supported boards), and Bluetooth Page Turner.

---

## 7. Troubleshooting Issues & Escaping Bootloop

### Escaping a Bootloop or Bad Cache
- **Boot to File Browser:** Hold **Back** while powering on to bypass auto-opening the last book and open the SD card File Browser instead.
- **Clear Reading Cache:** Open **Settings → Reader → Clear Reading Cache** to rebuild chapter pagination caches without losing settings, bookmarks, or reading plan progress.
- **Factory Reset:** Open **Settings → System → About**, hold **Confirm** (~1 s) or long-press **Firmware** on touch, and confirm **Reset** to wipe `/.crosspoint` and reboot fresh.
- **Manual SD Cleanup:** You can also insert the SD card into a computer and delete the `/.crosspoint` folder directly.

### Hard Reset / Recovery
- If the device becomes unresponsive, hold **Power** for 10+ seconds (or press the physical reset pinhole if present) to force a reboot.
- For flashing recovery or bricked devices, see [docs/fix-bricked-xteink.md](docs/fix-bricked-xteink.md) and [docs/troubleshooting.md](docs/troubleshooting.md).
