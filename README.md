# Flynn

A Telnet and Finger client for classic 68000 Macintosh systems, from the Mac Plus and up. Supports monochrome on System 6 and 256 colors on System 7. Works with MacTCP and Open Transport's MacTCP compatibility layer. Cross-compiled on Linux using [Retro68](https://github.com/autc04/Retro68).

This project was 100% built agentically using [Claude Code](https://docs.anthropic.com/en/docs/claude-code).

<p align="center">
<a href="https://ecliptik.github.io/flynn/">Website</a> · <a href="#download">Download</a> · <a href="#features">Features</a> · <a href="#keyboard-shortcuts">Keyboard Shortcuts</a> · <a href="#themes">Themes</a> · <a href="#building">Building</a> · <a href="#testing">Testing</a> · <a href="#acknowledgments">Acknowledgments</a> · <a href="#license">License</a>
</p>

### System 6

| | |
|:---:|:---:|
| ![Flynn telnet session with neofetch](docs/screenshots/flynn-neofetch.png) | ![Flynn running tmux with split panes](docs/screenshots/flynn-tmux.png) |
| **Telnet Session** | **tmux Split Panes** |
| ![Flynn connect dialog](docs/screenshots/flynn-connect.png) | ![Flynn BBS and terminal multi-window](docs/screenshots/flynn-bbs-multiwindow.png) |
| **Connect Dialog** | **Multi-Session and ANSI-BBS** |

### System 7

<p align="center">
<img src="docs/screenshots/flynn-256color.png" alt="Flynn 256-color on System 7" width="100%">
<br>
<strong>256-Color Multi-Session</strong>
</p>

---

## Download

Pre-built binaries are available on the [Releases](https://github.com/ecliptik/flynn/releases) page, [Macintosh Garden](https://macintoshgarden.org/apps/flynn), and [Macintosh Repository](https://www.macintoshrepository.org/87841-flynn):

| Edition | Description | Memory | Download |
|---------|-------------|--------|----------|
| **Flynn** | All features — 4 sessions, 256-color themes, scrollback | ~1024KB | [.dsk](https://github.com/ecliptik/flynn/releases/download/v1.13.4/Flynn-1.13.4.dsk) · [.hqx](https://github.com/ecliptik/flynn/releases/download/v1.13.4/Flynn-1.13.4.hqx) · [.sit](https://github.com/ecliptik/flynn/releases/download/v1.13.4/Flynn-1.13.4.sit) |
| **Flynn Lite** | Core features — 1 session, favorites, monochrome | ~340KB | [.dsk](https://github.com/ecliptik/flynn/releases/download/v1.13.4/Flynn-Lite-1.13.4.dsk) · [.hqx](https://github.com/ecliptik/flynn/releases/download/v1.13.4/Flynn-Lite-1.13.4.hqx) · [.sit](https://github.com/ecliptik/flynn/releases/download/v1.13.4/Flynn-Lite-1.13.4.sit) |
| **Flynn Minimal** | Only essentials — 1 session, smallest footprint | ~256KB | [.dsk](https://github.com/ecliptik/flynn/releases/download/v1.13.4/Flynn-Minimal-1.13.4.dsk) · [.hqx](https://github.com/ecliptik/flynn/releases/download/v1.13.4/Flynn-Minimal-1.13.4.hqx) · [.sit](https://github.com/ecliptik/flynn/releases/download/v1.13.4/Flynn-Minimal-1.13.4.sit) |
| **Flynn 512Ke** | Minimal plus Finger for the Macintosh 512Ke over LocalTalk — no MacTCP or INIT needed | ~266KB | [.dsk](https://github.com/ecliptik/flynn/releases/download/v1.13.4/Flynn-512Ke-1.13.4.dsk) · [.hqx](https://github.com/ecliptik/flynn/releases/download/v1.13.4/Flynn-512Ke-1.13.4.hqx) · [.sit](https://github.com/ecliptik/flynn/releases/download/v1.13.4/Flynn-512Ke-1.13.4.sit) |

Each edition is available as `.dsk` (800K floppy image), `.hqx` (BinHex archive), or `.sit` (StuffIt 1.5.1 archive). See [docs/BUILD.md](docs/BUILD.md) for custom builds.

## Requirements

- Macintosh Plus or later (4MB RAM, 68000 CPU)
- System 6.0.8 or System 7 with MacTCP or Open Transport
- ~154KB disk space, ~73KB RAM per session (mono) / ~123KB (color)

## Features

**Telnet & Finger**
- **Telnet client** with full IAC negotiation, VT100/VT220/xterm terminal emulation, ANSI-BBS mode with CP437 rendering, and OSC sequences (window title, palette/color queries)
- **Finger client** (RFC 1288) with user queries, verbose mode, and forwarding
- **Up to 4 simultaneous sessions** in resizable windows with 192-line scrollback
- **Bookmarks** with per-bookmark protocol, font, terminal type, and theme

**Display**
- **256-color support** on System 7 with Color QuickDraw
- **11 built-in color themes** plus [Ghostty](https://ghostty.org)-format theme import/export
- **UTF-8 with box-drawing, Unicode glyphs, emoji, and Braille patterns**
- **8 fonts** (Monaco, Geneva, Chicago, Courier, New York, Helvetica, Times, Palatino) in 4 sizes

**Input**
- **M0110 keyboard support** — full mappings for Escape, Control, and function keys
- **Mouse text selection** with copy, paste, Select All, and bracketed paste mode
- **Find in Scrollback** (Cmd+F / Cmd+G) and session logging (Cmd+L)

**System Integration**
- **System 6.0.8 through 7.5.5** — MacTCP and Open Transport compatibility
- **System 7 enhancements**: movable modal dialogs, Apple Events, telnet:// URL handling
- **Persistent settings**, window position, and Preferences folder support
- Aligned with [Apple Human Interface Guidelines](https://archive.org/details/apple-human-interface-guidelines-1992)

## Keyboard Shortcuts

Flynn is designed for the Apple M0110/M0110A keyboard, which lacks Escape and Control keys. These mappings also work on modern USB/ADB keyboards.

| Action | Keys | Notes |
|--------|------|-------|
| Escape | Cmd+. | Classic Mac "Cancel" convention |
| Escape | Clear (keypad) | M0110A numeric keypad key |
| Escape | Esc key | Modern keyboards only (not on M0110) |
| Ctrl+key | Option+key | e.g., Option+C = Ctrl+C |
| Scroll up/down | Cmd+Up/Down | One line at a time |
| Scroll page | Cmd+Shift+Up/Down | One page at a time |
| Select text | Click+drag | Stream selection with inverse video |
| Select word | Double-click | Selects contiguous non-space word |
| Extend selection | Shift+click | Extends selection to click point |
| Copy | Cmd+C | Copies selection, or full screen if none |
| Paste | Cmd+V | Sends clipboard to connection |
| Select All | Cmd+A | Selects entire terminal screen |
| Switch session | Cmd+1..0 | Jump to window 1-10 (see Window menu) |
| Full Screen | Cmd+M | Toggle the terminal filling the screen below the menu bar (Window menu) |
| Find | Cmd+F | Search scrollback and screen |
| Find Again | Cmd+G | Repeat last search |
| Show Clipboard | Cmd+K | Show clipboard viewer window |
| Reset Terminal | Cmd+E | Clear screen and reset parser state |
| Bookmarks | Cmd+B | Open bookmark manager |
| Add Favorite | Cmd+D | Save current session as bookmark |
| Finger | Cmd+I | Finger protocol query |
| New Session | Cmd+N | New session (new window if connected) |
| Reconnect | Cmd+R | Reconnect to same host after disconnect |
| Start/Stop Logging | Cmd+L | Log session output to text file |
| Print | Cmd+P | Print scrollback and screen content |
| Save Contents | Cmd+S | Save scrollback and screen to text file |
| Close Window | Cmd+W | Close active session window |
| Quit | Cmd+Q | Quit Flynn |

## Themes

Flynn ships with 11 built-in themes selectable from Options > Theme:

| Theme | Type | Description |
|-------|------|-------------|
| [Light](src/themes/light.h) | Mono | Black on white, default. Works on all systems. |
| [Dark](src/themes/dark.h) | Mono | White on black. Works on all systems. |
| [Solarized Light](src/themes/solarized_light.h) / [Dark](src/themes/solarized_dark.h) | Color | Ethan Schoonover's Solarized palette. |
| [TokyoNight Day](src/themes/tokyo_light.h) / [TokyoNight](src/themes/tokyo_dark.h) | Color | Based on the Tokyo Night color scheme. |
| [Amber CRT](src/themes/amber_crt.h) | Color | Amber phosphor CRT aesthetic. |
| [System 7](src/themes/system7.h) | Color | Macintosh System 7 CLUT palette. |
| [Compact Mac](src/themes/compact_mac.h) | Color | P7 phosphor warmth (Mac Plus/SE/Classic). |
| [Dracula](src/themes/dracula.h) | Color | Dark purple-accented palette. |
| [Nord](src/themes/nord.h) | Color | Arctic blue-tinted palette. |

Mono themes work on all systems including the Mac Plus. Color themes require a Mac II or later with Color QuickDraw (detected automatically at runtime). Up to 4 additional custom themes can be imported from [Ghostty](https://ghostty.org)-format files (Options > Theme > Import Theme).

To create custom themes or learn how the theme engine works, see the full [Theme Guide](docs/THEMES.md).

## Building

Requires the [Retro68](https://github.com/autc04/Retro68) cross-compilation toolchain. Build it from source (68k only):

```bash
git clone https://github.com/autc04/Retro68.git
cd Retro68 && git submodule update --init && cd ..
mkdir Retro68-build && cd Retro68-build
bash ../Retro68/build-toolchain.bash --no-ppc --no-carbon --prefix=$(pwd)/toolchain
```

Then build Flynn:

```bash
./scripts/build.sh
```

### Macintosh 512Ke without MacTCP: Flynn 512Ke on talkip

MacTCP doesn't fit in a 512K Mac alongside System 6 and AppleShare. [talkip](https://github.com/ecliptik/talkip) is
a small TCP/IP stack for LocalTalk Macs (MacIP to a gateway such as netatalk's `macipgw`) with the same `_TCP*`/`_UDP*`
API as Flynn's `tcp.c`, so Flynn can be built against it. The **Flynn 512Ke** download is that build: Minimal plus
Finger, with no MacTCP or INIT needed. To build it yourself, clone talkip next to this repository (or set
`TALKIP_DIR=<path>`), then:

```bash
./scripts/build.sh --preset 512ke
```

Alternatively, talkip's TalkIP Driver INIT ([talkip releases](https://github.com/ecliptik/talkip/releases)) lets MacTCP apps run on a 512Ke; Flynn Minimal is the edition sized for
that, but it hasn't been tested over the driver yet.

### Build Presets

Flynn supports fully customizable builds. Four presets cover common configurations:

| Preset | Sessions | Features | Memory |
|--------|----------|----------|--------|
| `full` | 4 | all features | ~1024KB |
| `lite` | 1 | core features | ~340KB |
| `minimal` | 1 | only essentials | ~256KB |
| `512ke` | 1 | minimal plus finger, talkip instead of MacTCP | ~266KB |

The default build uses the **full** preset. Select a preset with `--preset`:

```bash
./scripts/build.sh --preset minimal    # stripped, for 1MB Macs
./scripts/build.sh --preset full       # everything, 4 sessions
```

Individual features can be toggled with `--feature` / `--no-feature` flags. Presets are applied first, then individual flags override:

```bash
./scripts/build.sh --preset minimal --finger --bookmarks
./scripts/build.sh --sessions 2 --color --no-darkmode
```

See [docs/BUILD.md](docs/BUILD.md) for the complete list of build flags, feature details, memory costs, and examples.

## Testing

Uses [Snow](https://snowemu.com/) emulator (v1.3.1) with a Mac Plus ROM and System 6.0.8 SCSI hard drive image. Snow supports DaynaPORT SCSI/Link Ethernet emulation for MacTCP networking. The emulator can be fully automated via X11 for unattended testing. See `docs/TESTING.md` for details.

## Acknowledgments

- **[Claude Code](https://claude.ai/code)** by [Anthropic](https://www.anthropic.com/)
- **[Retro68](https://github.com/autc04/Retro68)** by Wolfgang Thaller
- **[Snow](https://snowemu.com/)** emulator
- **[wallops](https://jcs.org/wallops)** by joshua stein — MacTCP wrapper (`tcp.c`/`tcp.h`), utility functions (`sysutil.c`/`sysutil.h`) and `MacTCP.h`. ISC license.
- **[subtext](https://jcs.org/subtext)** by joshua stein — Flynn's client-side telnet engine (`telnet.c`/`telnet.h`) is adapted from its Telnet implementation. ISC license.
- **University of Illinois Board of Trustees** — TCP networking code (`tcp.c`/`tcp.h`, 1990-1992)

## License

ISC License. See [LICENSE](LICENSE) for full details.

Flynn contains code from other projects. Their copyright and license notices are in [THIRD-PARTY-NOTICES](THIRD-PARTY-NOTICES), which also comes with every download.

---

> **Note:** Please open issues on [GitHub](https://github.com/ecliptik/flynn/issues).
