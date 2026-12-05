<?php

/** @generate-class-entries */

/**
 * An SBCodepointSequence, copied in for each call that takes one. stringLength counts code units of
 * stringEncoding: bytes for SBStringEncodingUTF8, 16-bit units for SBStringEncodingUTF16, 32-bit units for
 * SBStringEncodingUTF32, in host byte order.
 */
final class SBCodepointSequence
{
    public int $stringEncoding = 0;
    public ?string $stringBuffer = null;
    public int $stringLength = 0;
}

function SBCodepointGetBidiType(int $codepoint): int {}

function SBCodepointGetGeneralCategory(int $codepoint): int {}

function SBCodepointGetMirror(int $codepoint): int {}

function SBCodepointGetScript(int $codepoint): int {}

/** @throws ValueError When $length is past the end of $buffer. */
function SBCodepointDecodeNextFromUTF8(string $buffer, int $length, int &$index): int {}

/** @throws ValueError When $length is past the end of $buffer. */
function SBCodepointDecodePreviousFromUTF8(string $buffer, int $length, int &$index): int {}

/** $length counts 16-bit units of $buffer, in host byte order. @throws ValueError When $length is past the end of $buffer. */
function SBCodepointDecodeNextFromUTF16(string $buffer, int $length, int &$index): int {}

/** $length counts 16-bit units of $buffer, in host byte order. @throws ValueError When $length is past the end of $buffer. */
function SBCodepointDecodePreviousFromUTF16(string $buffer, int $length, int &$index): int {}

/** @throws ValueError When stringLength is past the end of stringBuffer. */
function SBCodepointSequenceGetCodepointBefore(SBCodepointSequence $codepointSequence, int &$stringIndex): int {}

/** @throws ValueError When stringLength is past the end of stringBuffer. */
function SBCodepointSequenceGetCodepointAt(SBCodepointSequence $codepointSequence, int &$stringIndex): int {}

function SBScriptGetUnicodeTag(int $script): int {}

function SBVersionGetString(): string {}
