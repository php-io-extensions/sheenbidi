<?php

/** @generate-class-entries */

/**
 * An SBScriptLocatorRef. One PHP object per native pointer; dropping it does not call SBScriptLocatorRelease().
 * It keeps the string of the SBCodepointSequence it last loaded, which SheenBidi reads. fromPointer() trusts any
 * address other than 0.
 */
final class SBScriptLocatorRef
{
    private function __construct() {}

    public function pointer(): int {}

    public static function fromPointer(int $pointer): static {}
}

/**
 * An SBMirrorLocatorRef. One PHP object per native pointer; dropping it does not call SBMirrorLocatorRelease().
 * It keeps the string of the line it last loaded. fromPointer() trusts any address other than 0.
 */
final class SBMirrorLocatorRef
{
    private function __construct() {}

    public function pointer(): int {}

    public static function fromPointer(int $pointer): static {}
}

/**
 * An SBScriptAgent: the script run a locator last found, read where the locator keeps it. Each property reads the
 * native record when PHP reads it, so after SBScriptLocatorMoveNext() the same object answers the next run.
 * SBScriptAgent::fromPointer(SBScriptLocatorGetAgent($locator)); the locator owns the record until its last
 * release. One PHP object per address; it holds no reference. fromPointer() trusts any address other than 0;
 * reading a property of one made from 0 is refused.
 */
final class SBScriptAgent
{
    /** The index to the first code unit of the run in the source string. */
    public readonly int $offset;
    /** The number of code units the run covers. */
    public readonly int $length;
    /** The script of the run, an SBScript* value. */
    public readonly int $script;

    private function __construct() {}

    public function pointer(): int {}

    public static function fromPointer(int $pointer): static {}
}

function SBScriptLocatorCreate(): ?SBScriptLocatorRef {}

/** @throws ValueError When stringLength is past the end of stringBuffer. */
function SBScriptLocatorLoadCodepoints(SBScriptLocatorRef $locator, SBCodepointSequence $codepointSequence): void {}

/**
 * The address of the locator's SBScriptAgent, which SBScriptLocatorMoveNext() rewrites and the locator owns until
 * its last release. On a 64-bit build it is 24 bytes: offset and length as 64-bit unsigned integers, the script
 * as a byte, then seven bytes of padding. SBScriptAgent::fromPointer() reads it.
 */
function SBScriptLocatorGetAgent(SBScriptLocatorRef $locator): int {}

function SBScriptLocatorMoveNext(SBScriptLocatorRef $locator): bool {}

function SBScriptLocatorReset(SBScriptLocatorRef $locator): void {}

function SBScriptLocatorRetain(SBScriptLocatorRef $locator): SBScriptLocatorRef {}

function SBScriptLocatorRelease(SBScriptLocatorRef $locator): void {}

function SBMirrorLocatorCreate(): ?SBMirrorLocatorRef {}

/**
 * SheenBidi loads $line only when $stringBuffer is the very string its sequence was created with, compared by
 * address; any other string, or null, leaves the locator with no line.
 */
function SBMirrorLocatorLoadLine(SBMirrorLocatorRef $locator, ?SBLineRef $line, ?string $stringBuffer): void {}

/**
 * The address of the locator's SBMirrorAgent, which SBMirrorLocatorMoveNext() rewrites and the locator owns until
 * its last release. On a 64-bit build it is 16 bytes: index as a 64-bit unsigned integer, then mirror and
 * codepoint as 32-bit unsigned integers.
 */
function SBMirrorLocatorGetAgent(SBMirrorLocatorRef $locator): int {}

function SBMirrorLocatorMoveNext(SBMirrorLocatorRef $locator): bool {}

function SBMirrorLocatorReset(SBMirrorLocatorRef $locator): void {}

function SBMirrorLocatorRetain(SBMirrorLocatorRef $locator): SBMirrorLocatorRef {}

function SBMirrorLocatorRelease(SBMirrorLocatorRef $locator): void {}
