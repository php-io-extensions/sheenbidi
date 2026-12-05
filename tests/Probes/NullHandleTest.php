<?php

declare(strict_types=1);

// Site sheenbidi-null-handle (outcome 1): every SheenBidi call that takes an algorithm, paragraph, line or
// locator reads it without a check, and SBxRetain/SBxRelease change its count in place. A handle that holds NULL
// (released by its last SBxRelease, or made by fromPointer(0)) gives them NULL.

beforeEach(fn () => requireProbeBuild());

it('refuses a NULL paragraph in SBParagraphGetLength, which reads it (SIGSEGV) without the refusal', function (): void {
    $code = 'return SBParagraphGetLength(SBParagraphRef::fromPointer(0));';

    $kept = sbChild($code);
    $off = sbChild($code, 'sheenbidi-null-handle');

    expect($kept['signal'])->toBeNull()
        ->and($kept['threw'])->toBe('ValueError: SBParagraphGetLength(): Argument #1 ($paragraph) holds NULL: it was released, or made from address 0')
        ->and($off['signal'])->toBe(PROBE_SIGSEGV);
});

it('refuses a second release of a line, which lowers a NULL object\'s count (SIGSEGV) without the refusal', function (): void {
    $code = <<<'PHP'
        $sequence = new SBCodepointSequence();
        $sequence->stringBuffer = 'abc';
        $sequence->stringLength = 3;
        $algorithm = SBAlgorithmCreate($sequence);
        $paragraph = SBAlgorithmCreateParagraph($algorithm, 0, 3, SBLevelDefaultLTR);
        $line = SBParagraphCreateLine($paragraph, 0, 3);
        SBLineRelease($line);

        return SBLineRelease($line);
    PHP;

    $kept = sbChild($code);
    $off = sbChild($code, 'sheenbidi-null-handle');

    expect($kept['threw'])->toBe('ValueError: SBLineRelease(): Argument #1 ($line) holds NULL: it was released, or made from address 0')
        ->and($off['signal'])->toBe(PROBE_SIGSEGV);
});

it('refuses a NULL script locator in SBScriptLocatorMoveNext, which reads it (SIGSEGV) without the refusal', function (): void {
    $code = 'return SBScriptLocatorMoveNext(SBScriptLocatorRef::fromPointer(0));';

    expect(sbChild($code)['threw'])->toBe('ValueError: SBScriptLocatorMoveNext(): Argument #1 ($locator) holds NULL: it was released, or made from address 0')
        ->and(sbChild($code, 'sheenbidi-null-handle')['signal'])->toBe(PROBE_SIGSEGV);
});

it('passes a NULL line to SBMirrorLocatorLoadLine, which checks for it and loads nothing', function (): void {
    $code = <<<'PHP'
        $locator = SBMirrorLocatorCreate();
        SBMirrorLocatorLoadLine($locator, SBLineRef::fromPointer(0), 'abc');

        return SBMirrorLocatorMoveNext($locator);
    PHP;

    $child = sbChild($code);

    expect($child['survived'])->toBeTrue()
        ->and($child['result'])->toBeFalse();
});
