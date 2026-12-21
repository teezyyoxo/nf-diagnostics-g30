<!-- SPDX-License-Identifier: MPL-2.0 -->
<p align="center">
  <img src="docs/hero.jpg" alt="Diagnostics · G30 edition for NBT Evo" width="1200" />
</p>

<p align="center">
  <a href="CHANGELOG.md"><img src="docs/status.svg" alt="Preview 0.1.0 · NBT Evo · Bridge 1.20 · MPL-2.0" width="491" /></a>
</p>

<p align="center">
  <strong>A fault count is only useful when the module answers.</strong><br />
  Read individual control units, inspect fault details and see where a scan stopped.
</p>

<p align="center">
  <a href="#reading-the-results">Reading the results</a> &nbsp;·&nbsp;
  <a href="#build">Build</a> &nbsp;·&nbsp;
  <a href="#roadmap">Roadmap</a> &nbsp;·&nbsp;
  <a href="CHANGELOG.md">Changelog</a>
</p>

> [!IMPORTANT]
> **Developer preview.** This fork uses [`tg-diagnostics`](release/package.args) and appears as **Diagnostics Dev**. No signed build has been published. Modifying the head unit can disable it and require professional recovery. Read the [disclaimer](DISCLAIMER.md) before testing. Use the controls only while parked.

## Reading the results

| Result | Interpretation |
| --- | --- |
| **No codes** | This control unit answered with an empty fault list. |
| **Codes found** | Open the unit to review fault numbers, status and available descriptions. |
| **No answer** or **Not reached** | No reliable count is available for that unit. |
| **Refused** | The read was declined. The scanner records it separately. |

Turn to move through the list, push to open a unit and press **BACK** to return. Touch supports row selection and a right swipe to go back. Save the original codes and their context before considering a clear. Clearing requires a separate confirmation while parked.

## Scan coverage

Nine selectable targets span the engine computers (DME and DME2), gearbox (EGS), transfer case (VTG), stability control (DSC), airbags (ACSM), steering (EPS), body controller (BDC) and tailgate (HKFM). Actual equipment varies by car.

A gearbox fault read that times out or has no route over MOST gets **one more attempt after 250 ms**. The extra attempt never applies to a refusal, a negative reply, a clear command or its follow-up read.

## Build

Use the [pinned SDK](https://github.com/NBTFoundry/sdk/tree/f741f167e8e1702ae44a6362c2d3ca4f724759ef) in `../sdk` with its submodules. The full Linux build needs Python 3, GCC and the X11, EGL and GLES development headers. Initialize the app submodules and fetch the Git LFS fault assets before the full build. The first command runs the focused regression tests without a car.

```sh
bash tests/preview.sh
make host test
```

For the head unit, run `make -C ../sdk toolchain` once, then `make native native-check`. Signing is a separate step. See the [original build and usage notes](https://github.com/NBTFoundry/nf-diagnostics/blob/4e60fb7b8efd1d8b03279dbcb202aef06c861df3/README.md) for additional dependencies and background.

## Roadmap

- [x] Report unknown counts explicitly and bound the gearbox retry.
- [ ] Compare repeated read-only scans on an intermittent MOST link.
- [ ] Expose a compact per-unit summary of the last successful read.

## Credits

This independent [NBT Manager](https://github.com/NBTFoundry/manager) fork starts from [NBTFoundry/nf-diagnostics](https://github.com/NBTFoundry/nf-diagnostics/tree/4e60fb7b8efd1d8b03279dbcb202aef06c861df3) · [MPL-2.0](LICENSE). Original work by Fabien Poussin and NBTFoundry. Generic OBD descriptions include [OBDex](https://github.com/foerbsnavi/OBDex) under CC0. See the [distribution notices](legal/NOTICE.txt).

---

<p align="center">
  <strong>G30 &nbsp; / &nbsp; NBT Evo</strong><br />
  <a href="https://github.com/teezyyoxo/mdeck-engine-codes-g30">MDeck Engine Codes</a> &nbsp;·&nbsp; <a href="https://github.com/teezyyoxo/mdeck-gauges-g30">MDeck Gauges</a> &nbsp;·&nbsp; <a href="https://github.com/teezyyoxo/mdeck-shift-g30">MDeck Shift</a> &nbsp;·&nbsp; <a href="https://github.com/teezyyoxo/nbt-manager-decks-g30">NBT Manager Decks</a><br />
  <a href="https://github.com/teezyyoxo/bmw-evo-compass-g30">Compass</a> &nbsp;·&nbsp; <a href="https://github.com/teezyyoxo/nf-gauges-g30">Gauges</a> &nbsp;·&nbsp; <strong>Diagnostics</strong> &nbsp;·&nbsp; <a href="https://github.com/teezyyoxo/nf-aura-g30">Aura</a>
</p>
