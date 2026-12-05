---
type: Runbook
title: Adding a binding
description: Declare it in the stub for its group, regenerate arginfo, implement it beside that group, test it, and refresh coverage.
resource: stubs/
tags: [sheenbidi, contributing]
status: draft
generated: { by: claude/opus-5.5, at: 2026-12-04T20:00:00-05:00 }
sources:
  - id: build
    resource: runbooks/build.md
    title: Build runbook
---

# Overview

1. Check the function exists in SheenBidi 3.0.0 (the floor) outside `#if SB_TEXT_API_SUPPORTED`, and that it is not `SB_DEPRECATED`. Add it, its class or its `@cvalue` constant to the stub of its group: `stubs/SBCodepoint.stub.php`, `SBAlgorithm.stub.php`, `SBLocator.stub.php`, or `sheenbidi.stub.php` for constants. A new group is a new stub and a new `src/<Group>.c`, added to `config.m4` and registered from `PHP_MINIT_FUNCTION` in `src/sheenbidi.c`. ext-guard checks the stub against the SheenBidi headers.
2. `php84 /opt/homebrew/opt/php@8.4/lib/php/build/gen_stub.php stubs`. Commit the stub and the arginfo.
3. Implement it in the C file that includes that arginfo, one written-out `ZEND_FUNCTION` per stub function. Take a handle through `phpsb_live_ptr`, a sequence through `phpsb_sequence_in`, and a decoder buffer through `phpsb_units`; probe what SheenBidi does with NULL before passing NULL through. A call that keeps reading a sequence's string after it returns stores that string on the handle with `phpsb_keep`. A new handle class gets `phpsb_handle_setup` and `PHPSB_HANDLE_METHODS`, and `pointer`/`fromPointer` under `glue` in `bindings.json`; a new `const T *` return answered as an address needs its `typemap` entry (the maintainer adds those).
4. Write the test first, watch it fail, build per [build](/runbooks/build.md), watch it pass.
5. `php84 scripts/support.php` refreshes SUPPORT.md and the README badge.

[^build]: Build runbook
