---
type: API
title: Bindings
description: Every bound SheenBidi function, handle, record and constant group, by the stub that declares it, and the layout of the memory the address calls answer.
resource: stubs/
tags: [sheenbidi, api]
status: draft
generated: { by: claude/opus-5.5, at: 2026-12-04T22:40:00-05:00 }
sources:
  - id: stubs
    resource: stubs/
    title: The stubs
---

# Overview

| Stub | C file | Functions | Classes |
|---|---|---|---|
| `sheenbidi.stub.php` | `src/sheenbidi.c` | — | — (constants: 24 `SBBidiType*`, 31 `SBGeneralCategory*`, 176 `SBScript*`, 3 `SBStringEncoding*`, 4 `SBLevel*`, `SBCodepointMax`, `SBCodepointInvalid`, `SBCodepointFaulty`, 4 `SHEENBIDI_VERSION_*`) |
| `SBCodepoint.stub.php` | `src/SBCodepoint.c` | `SBCodepointGetBidiType`, `SBCodepointGetGeneralCategory`, `SBCodepointGetMirror`, `SBCodepointGetScript`, `SBCodepointDecodeNextFromUTF8`, `SBCodepointDecodePreviousFromUTF8`, `SBCodepointDecodeNextFromUTF16`, `SBCodepointDecodePreviousFromUTF16`, `SBCodepointSequenceGetCodepointBefore`, `SBCodepointSequenceGetCodepointAt`, `SBScriptGetUnicodeTag`, `SBVersionGetString` | `SBCodepointSequence` |
| `SBAlgorithm.stub.php` | `src/SBAlgorithm.c` | `SBAlgorithmCreate`, `SBAlgorithmGetBidiTypesPtr`, `SBAlgorithmGetParagraphBoundary`, `SBAlgorithmCreateParagraph`, `SBAlgorithmRetain`, `SBAlgorithmRelease`, `SBParagraphGetOffset`, `SBParagraphGetLength`, `SBParagraphGetBaseLevel`, `SBParagraphGetLevelsPtr`, `SBParagraphCreateLine`, `SBParagraphRetain`, `SBParagraphRelease`, `SBLineGetOffset`, `SBLineGetLength`, `SBLineGetRunCount`, `SBLineGetRunsPtr`, `SBLineRetain`, `SBLineRelease` | `SBAlgorithmRef`, `SBParagraphRef`, `SBLineRef`, `SBRun` |
| `SBLocator.stub.php` | `src/SBLocator.c` | `SBScriptLocatorCreate`, `SBScriptLocatorLoadCodepoints`, `SBScriptLocatorGetAgent`, `SBScriptLocatorMoveNext`, `SBScriptLocatorReset`, `SBScriptLocatorRetain`, `SBScriptLocatorRelease`, `SBMirrorLocatorCreate`, `SBMirrorLocatorLoadLine`, `SBMirrorLocatorGetAgent`, `SBMirrorLocatorMoveNext`, `SBMirrorLocatorReset`, `SBMirrorLocatorRetain`, `SBMirrorLocatorRelease` | `SBScriptLocatorRef`, `SBMirrorLocatorRef`, `SBScriptAgent` |

`SBCodepointSequence` is a `final` record of `int $stringEncoding`, `?string $stringBuffer` and `int $stringLength`, copied into a C `SBCodepointSequence` for each call that takes one; its `stringBuffer` points into the PHP string for the length of the call. `stringLength` counts code units of the encoding, in host byte order.[^stubs]

`SBAlgorithmGetBidiTypesPtr`, `SBParagraphGetLevelsPtr` and `SBLineGetRunsPtr` answer the address of the array their owner keeps: one `SBBidiType` byte per code unit of the sequence, one `SBLevel` byte per code unit of the paragraph, and `SBLineGetRunCount` `SBRun` records in visual order. `SBScriptLocatorGetAgent` and `SBMirrorLocatorGetAgent` answer the address of the record the locator rewrites at each `MoveNext`. On a 64-bit build an `SBRun` and an `SBScriptAgent` are 24 bytes (offset and length as 64-bit unsigned integers, the level or script as a byte, seven bytes of padding) and an `SBMirrorAgent` 16 (index as a 64-bit unsigned integer, mirror and codepoint as 32-bit unsigned integers), checked with `offsetof` and `sizeof` against the 3.0.0 headers. `bindings.json` `typemap` maps each of those `const T *` returns to `int`.[^stubs]

`SBRun` (`offset`, `length`, `level`) and `SBScriptAgent` (`offset`, `length`, `script`) read those records at an address: `final` handle classes with `pointer()` and `fromPointer()`, listed under `glue`, whose `readonly int` properties read the native record each time PHP reads them, so one `SBScriptAgent` answers each run its locator moves to. Run `$i` of a line is `SBRun::fromPointer(SBLineGetRunsPtr($line) + 24 * $i)` on a 64-bit build. A record holds no reference and keeps no string; it is valid while its owner is.[^stubs]

`SBMirrorLocatorLoadLine` loads the line only when `$stringBuffer` is the string the line's sequence was made from, compared by address, so the PHP string must be the same, unchanged.[^stubs]

Not bound: the five `SBAllocator*` calls, and `SBScriptGetOpenTypeTag`, which is `SB_DEPRECATED` at 3.0.0 (`SBScript.h` line 273). The text API (`SBText*`, `SBAttribute*`) is compiled only with `SB_CONFIG_EXPERIMENTAL_TEXT_API`; neither Homebrew's library nor a source build exports it, and `scripts/support.php` does not count it.[^stubs]

[^stubs]: The stubs
