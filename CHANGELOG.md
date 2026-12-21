<!-- SPDX-License-Identifier: MPL-2.0 -->
# Diagnostics · Changelog

This fork tracks its own [VERSION](VERSION). The development packages use [`tg-diagnostics`](release/package.args) to keep catalog installations separate.

## 0.1.0 · Unreleased

Development started December 21, 2026. Hardware validation is pending.

### Fault scanner

- Give the EGS one delayed retry after a MOST timeout or no-route result. Respect shutdown while waiting.
- Exclude refusals, negative replies, clears and post-clear reads from the retry.
- Log unknown counts for unsuccessful reads, including the route, transport status and negative response code when available.

### Tests

- Added an offline scanner test for recovery, repeated timeout, refusal and repeated no-route results. A successful empty result remains distinguishable from failure.

### Fork history

- Started the independent preview series with a new [README](README.md), original banner, build steps and roadmap. The package build defaults to the version in VERSION and sequence `1000` for this preview.
- Based on [NBTFoundry/nf-diagnostics · 0.14.1](https://github.com/NBTFoundry/nf-diagnostics/tree/4e60fb7b8efd1d8b03279dbcb202aef06c861df3) at [`4e60fb7b`](https://github.com/NBTFoundry/nf-diagnostics/commit/4e60fb7b8efd1d8b03279dbcb202aef06c861df3). [Earlier history](https://github.com/NBTFoundry/nf-diagnostics/commits/4e60fb7b8efd1d8b03279dbcb202aef06c861df3/) stays with the original project.
