<?php

/** @generate-class-entries */

/**
 * An SBAlgorithmRef. One PHP object per native pointer; dropping it does not call SBAlgorithmRelease(). It keeps
 * the string of the SBCodepointSequence it was created from, which SheenBidi reads. fromPointer() trusts any
 * address other than 0.
 */
final class SBAlgorithmRef
{
    private function __construct() {}

    public function pointer(): int {}

    public static function fromPointer(int $pointer): static {}
}

/**
 * An SBParagraphRef. One PHP object per native pointer; dropping it does not call SBParagraphRelease(). It keeps
 * the string its algorithm reads. fromPointer() trusts any address other than 0.
 */
final class SBParagraphRef
{
    private function __construct() {}

    public function pointer(): int {}

    public static function fromPointer(int $pointer): static {}
}

/**
 * An SBLineRef. One PHP object per native pointer; dropping it does not call SBLineRelease(). It keeps the
 * string its paragraph reads. fromPointer() trusts any address other than 0.
 */
final class SBLineRef
{
    private function __construct() {}

    public function pointer(): int {}

    public static function fromPointer(int $pointer): static {}
}

/**
 * An SBRun: one run of a line, read where the line keeps it. Each property reads the native record when PHP reads
 * it. Run $i of a line is SBRun::fromPointer(SBLineGetRunsPtr($line) + $i * 24) on a 64-bit build; the line owns
 * the record until its last release. One PHP object per address; it holds no reference. fromPointer() trusts any
 * address other than 0; reading a property of one made from 0 is refused.
 */
final class SBRun
{
    /** The index to the first code unit of the run in the source string. */
    public readonly int $offset;
    /** The number of code units the run covers. */
    public readonly int $length;
    /** The embedding level of the run. */
    public readonly int $level;

    private function __construct() {}

    public function pointer(): int {}

    public static function fromPointer(int $pointer): static {}
}

/** @throws ValueError When stringLength is past the end of stringBuffer. */
function SBAlgorithmCreate(SBCodepointSequence $codepointSequence): ?SBAlgorithmRef {}

/**
 * The address of the algorithm's SBBidiType array, one byte for each code unit of its sequence, which the
 * algorithm owns until its last release.
 */
function SBAlgorithmGetBidiTypesPtr(SBAlgorithmRef $algorithm): int {}

function SBAlgorithmGetParagraphBoundary(SBAlgorithmRef $algorithm, int $paragraphOffset, int $suggestedLength, ?int &$acutalLength, ?int &$separatorLength): void {}

function SBAlgorithmCreateParagraph(SBAlgorithmRef $algorithm, int $paragraphOffset, int $suggestedLength, int $baseLevel): ?SBParagraphRef {}

function SBAlgorithmRetain(SBAlgorithmRef $algorithm): SBAlgorithmRef {}

function SBAlgorithmRelease(SBAlgorithmRef $algorithm): void {}

function SBParagraphGetOffset(SBParagraphRef $paragraph): int {}

function SBParagraphGetLength(SBParagraphRef $paragraph): int {}

function SBParagraphGetBaseLevel(SBParagraphRef $paragraph): int {}

/**
 * The address of the paragraph's SBLevel array, one byte for each code unit of the paragraph, which the
 * paragraph owns until its last release.
 */
function SBParagraphGetLevelsPtr(SBParagraphRef $paragraph): int {}

function SBParagraphCreateLine(SBParagraphRef $paragraph, int $lineOffset, int $lineLength): ?SBLineRef {}

function SBParagraphRetain(SBParagraphRef $paragraph): SBParagraphRef {}

function SBParagraphRelease(SBParagraphRef $paragraph): void {}

function SBLineGetOffset(SBLineRef $line): int {}

function SBLineGetLength(SBLineRef $line): int {}

function SBLineGetRunCount(SBLineRef $line): int {}

/**
 * The address of the line's SBRun array, SBLineGetRunCount() records in visual order, which the line owns until
 * its last release. On a 64-bit build each record is 24 bytes: offset and length as 64-bit unsigned integers, the
 * level as a byte, then seven bytes of padding. SBRun::fromPointer() reads one.
 */
function SBLineGetRunsPtr(SBLineRef $line): int {}

function SBLineRetain(SBLineRef $line): SBLineRef {}

function SBLineRelease(SBLineRef $line): void {}
