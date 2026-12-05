<?php

declare(strict_types=1);

// Site sheenbidi-buffer-length (outcome 1): SheenBidi's decoders read as many code units as $length says the
// buffer holds. A $length past the end of the PHP string has them read at an index past the string, here by
// far more than is mapped.

beforeEach(fn () => requireProbeBuild());

it('refuses a $length past the buffer in SBCodepointDecodeNextFromUTF8, which reads at the index (SIGSEGV or SIGBUS) without the refusal', function (): void {
    $code = <<<'PHP'
        $index = 1 << 36;

        return SBCodepointDecodeNextFromUTF8('a', 1 << 40, $index);
    PHP;

    expect(sbChild($code)['threw'])->toBe('ValueError: SBCodepointDecodeNextFromUTF8(): Argument #2 ($length) is 1099511627776 code units, past the 1 the buffer holds')
        ->and(sbChild($code, 'sheenbidi-buffer-length')['signal'])->toBeIn([PROBE_SIGSEGV, PROBE_SIGBUS]);
});

