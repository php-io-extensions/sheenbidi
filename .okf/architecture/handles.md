---
type: Module
title: Handles
description: One PHP object per native pointer and class, the reference count PHP holds, the PHP string each handle keeps, and the refusals.
resource: src/runtime.c
tags: [sheenbidi, zend, lifetime]
status: draft
generated: { by: claude/opus-5.5, at: 2026-12-04T22:40:00-05:00 }
sources:
  - id: runtime
    resource: src/runtime.h
    title: phpsb_handle and the identity table
---

# Overview

A handle is `phpsb_handle { void *ptr; zval keep; uint32_t refs; zend_object std; }`. `ptr` is the native object, or NULL once released or when made by `fromPointer(0)`. `keep` is the PHP string the native object reads. `refs` is the number of references PHP holds: 1 from a Create call, one more for each Retain. `free_obj` drops the identity entry and the string; it never calls a release function.[^runtime]

`phpsb_box(rv, ptr, ce, keep, refs)` returns the PHP object already stored for that address and class, or a new one. The identity table is module global `boxes`, keyed by (address, class), one per ZTS thread, so a `fromPointer()` of another class at the same address does not disturb a live handle. A Retain answers the same object with `refs` one higher; a Release lowers it, and the release that takes it to 0 clears `ptr`, drops the identity entry and lets go of the string. A handle made by `fromPointer()` holds no reference and keeps no string.[^runtime]

SheenBidi reads the string of a sequence long after the call that took it: an algorithm, and the paragraphs and lines made from it, read the string `SBAlgorithmCreate` was given; a script locator reads the string `SBScriptLocatorLoadCodepoints` was given; a mirror locator reads the string of the line it loaded. Each of those handles keeps that string, so a string reassigned or unset in PHP is not freed while a handle PHP can reach still reads it. SheenBidi's own counts are separate: a paragraph retains its algorithm and a mirror locator the line it loaded (`Source/API/SBParagraph.c` line 658, `SBMirrorLocator.c` line 57 at 3.0.0); a line does not retain its paragraph.[^runtime]

SheenBidi reads every algorithm, paragraph, line and locator without a NULL check, and its Retain and Release change the count in place, so `phpsb_live_ptr` (a `helpers.marshal` function) refuses a handle holding NULL in every call that takes one (site `sheenbidi-null-handle`). `SBMirrorLocatorLoadLine` checks its line for NULL itself, so a `null` line passes through. `phpsb_sequence_in` copies an `SBCodepointSequence` and refuses a `stringLength` past the end of its string (site `sheenbidi-sequence-length`), and a `stringLength` over a null `stringBuffer` for the calls that read one; `SBAlgorithmCreate` declines a null buffer and answers null, so it passes through there. `phpsb_units` refuses a decoder `$length` past the end of its buffer (site `sheenbidi-buffer-length`). `SBRun` and `SBScriptAgent` are record classes, set up by `phpsb_record_setup(ce, read)`: a handle class whose `read_property`, `has_property` and `get_debug_info` read the native record through the class's reader, and refuse a read on one holding NULL, made by `fromPointer(0)` (site `sheenbidi-null-record`); `isset()` on one answers false and reads nothing. `phpsb_handle_setup` is a macro that gives each call site its own static handler table, so there is no limit on the number of handle classes.[^runtime]

[^runtime]: phpsb_handle and the identity table
