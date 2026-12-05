<?php

declare(strict_types=1);

// Site sheenbidi-sequence-length (outcome 1): SheenBidi reads as many code units as an SBCodepointSequence's
// stringLength says its stringBuffer holds. A stringLength past the end of the PHP string has it read past the
// string, here by a gigabyte, into memory that is not mapped, or read a null stringBuffer.

beforeEach(fn () => requireProbeBuild());

it('refuses a stringLength past the string in SBAlgorithmCreate, which reads it all (SIGSEGV or SIGBUS) without the refusal', function (): void {
    $code = <<<'PHP'
        $sequence = new SBCodepointSequence();
        $sequence->stringBuffer = 'abc';
        $sequence->stringLength = 1 << 30;

        return SBAlgorithmCreate($sequence);
    PHP;

    $kept = sbChild($code);
    $off = sbChild($code, 'sheenbidi-sequence-length');

    expect($kept['signal'])->toBeNull()
        ->and($kept['threw'])->toBe('ValueError: SBAlgorithmCreate(): Argument #1 ($codepointSequence) has a stringLength of 1073741824 code units, past the 3 its stringBuffer holds')
        ->and($off['signal'])->toBeIn([PROBE_SIGSEGV, PROBE_SIGBUS]);
});


it('refuses a stringLength past the string at SBScriptLocatorLoadCodepoints, whose locator reads it as it moves', function (): void {
    $code = <<<'PHP'
        $sequence = new SBCodepointSequence();
        $sequence->stringBuffer = 'abc';
        $sequence->stringLength = 1 << 30;
        $locator = SBScriptLocatorCreate();
        SBScriptLocatorLoadCodepoints($locator, $sequence);
        $moves = 0;
        while (SBScriptLocatorMoveNext($locator)) {
            $moves++;
        }

        return $moves;
    PHP;

    expect(sbChild($code)['threw'])->toBe('ValueError: SBScriptLocatorLoadCodepoints(): Argument #2 ($codepointSequence) has a stringLength of 1073741824 code units, past the 3 its stringBuffer holds')
        ->and(sbChild($code, 'sheenbidi-sequence-length')['signal'])->toBeIn([PROBE_SIGSEGV, PROBE_SIGBUS]);
});


it('refuses a stringLength over a null stringBuffer in SBCodepointSequenceGetCodepointAt, which reads NULL (SIGSEGV) without the refusal', function (): void {
    $code = <<<'PHP'
        $sequence = new SBCodepointSequence();
        $sequence->stringLength = 1;
        $index = 0;

        return SBCodepointSequenceGetCodepointAt($sequence, $index);
    PHP;

    expect(sbChild($code)['threw'])->toBe('ValueError: SBCodepointSequenceGetCodepointAt(): Argument #1 ($codepointSequence) has a stringLength of 1 code units, past the 0 its stringBuffer holds')
        ->and(sbChild($code, 'sheenbidi-sequence-length')['signal'])->toBeIn([PROBE_SIGSEGV, PROBE_SIGBUS]);
});


it('passes a null stringBuffer to SBAlgorithmCreate, which declines it and answers null', function (): void {
    $code = <<<'PHP'
        $sequence = new SBCodepointSequence();
        $sequence->stringLength = 8;

        return SBAlgorithmCreate($sequence);
    PHP;

    $child = sbChild($code);

    expect($child['survived'])->toBeTrue()
        ->and($child['threw'])->toBeNull()
        ->and($child['result'])->toBeNull();
});
