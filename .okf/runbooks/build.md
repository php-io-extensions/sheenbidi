---
type: Runbook
title: Build, install, test
description: SheenBidi from its v3.0.0 tag where no package has it, release and probe builds on macOS and Linux, and the test runs that gate a commit.
resource: install-macos.sh
tags: [sheenbidi, build]
status: draft
generated: { by: claude/opus-5.5, at: 2026-12-04T20:00:00-05:00 }
sources:
  - id: mac
    resource: install-macos.sh
    title: macOS installer
  - id: ci
    resource: .github/workflows/ci.yml
    title: CI workflow
---

# Overview

SheenBidi: Homebrew bottles 3.0.0 (`brew install sheenbidi pkgconf`) and Debian forky packages it (`libsheenbidi-dev`). Debian Trixie, Ubuntu 24.04 and 26.04 and Raspberry Pi OS do not, so there it is built from the v3.0.0 tag with CMake (`-DBUILD_SHARED_LIBS=ON`), installed into `/usr/local` with its `sheenbidi.pc`, then `ldconfig`. CI does the same on ubuntu-24.04.[^ci]

macOS: `bash install-macos.sh` builds in a temp copy for Homebrew `php@8.4` and `php@8.4-zts`, installs, ad-hoc signs and enables `30-sheenbidi.ini`.[^mac]

Linux: `bash install-debian-trixie.sh` in the checkout. It needs sudo to install the `.so` and the ini files, and stops with the two ways to get SheenBidi when `pkg-config` does not find 3.0.0 or newer.

Probe build: `SHEENBIDI_CONFIGURE=--enable-sheenbidi-probes bash install-macos.sh /opt/homebrew/opt/php@8.4/bin/php`. Run `tests/Probes`, then reinstall the release build. Never ship a probe build.

Tests: `composer install` (with `--ignore-platform-req=ext-posi` where ext-posi is not loaded; its memory tests then skip), then `XDEBUG_MODE=off php84 -d memory_limit=128M vendor/bin/pest` and the same with `zhp`. Gate a commit on the exit code.

[^mac]: macOS installer
[^ci]: CI workflow
