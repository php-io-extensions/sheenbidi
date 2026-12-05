<?php

declare(strict_types=1);

// Site sheenbidi-null-record (outcome 1): a property of SBRun or SBScriptAgent reads a field of the native record
// at the address the handle holds. A record made by fromPointer(0) holds no address: the read dereferences NULL.

beforeEach(fn () => requireProbeBuild());

it('refuses a run field read through fromPointer(0), which dereferences NULL (SIGSEGV) without the refusal', function (): void {
    $code = 'return SBRun::fromPointer(0)->offset;';

    $kept = sbChild($code);
    $off = sbChild($code, 'sheenbidi-null-record');

    expect($kept['signal'])->toBeNull()
        ->and($kept['threw'])->toBe('ValueError: SBRun holds NULL: it was made from address 0')
        ->and($off['signal'])->toBe(PROBE_SIGSEGV);
});

it('refuses a script agent field read through fromPointer(0), which dereferences NULL (SIGSEGV) without the refusal', function (): void {
    $code = 'return SBScriptAgent::fromPointer(0)->script;';

    $kept = sbChild($code);
    $off = sbChild($code, 'sheenbidi-null-record');

    expect($kept['threw'])->toBe('ValueError: SBScriptAgent holds NULL: it was made from address 0')
        ->and($off['signal'])->toBe(PROBE_SIGSEGV);
});

it('answers isset() of a field false for a record that holds NULL, reading nothing', function (): void {
    $child = sbChild('return [isset(SBRun::fromPointer(0)->level), isset(SBScriptAgent::fromPointer(0)->length)];');

    expect($child['survived'])->toBeTrue()
        ->and($child['result'])->toBe([false, false]);
});
