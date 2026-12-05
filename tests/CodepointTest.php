<?php

declare(strict_types=1);

it('answers the bidi type of a codepoint', function (int $codepoint, int $type): void {
    expect(SBCodepointGetBidiType($codepoint))->toBe($type);
})->with([
    'Latin A' => [0x41, SBBidiTypeL],
    'Hebrew alef' => [0x05D0, SBBidiTypeR],
    'Arabic alef' => [0x0627, SBBidiTypeAL],
    'digit zero' => [0x30, SBBidiTypeEN],
    'space' => [0x20, SBBidiTypeWS],
    'left parenthesis' => [0x28, SBBidiTypeON],
    'paragraph separator' => [0x2029, SBBidiTypeB],
]);

it('answers the general category, mirror and script of a codepoint', function (): void {
    expect(SBCodepointGetGeneralCategory(0x41))->toBe(SBGeneralCategoryLU)
        ->and(SBCodepointGetGeneralCategory(0x61))->toBe(SBGeneralCategoryLL)
        ->and(SBCodepointGetGeneralCategory(0x35))->toBe(SBGeneralCategoryND)
        ->and(SBCodepointGetMirror(0x28))->toBe(0x29)
        ->and(SBCodepointGetMirror(0x41))->toBe(0)
        ->and(SBCodepointGetScript(0x03B1))->toBe(SBScriptGREK)
        ->and(SBCodepointGetScript(0x41))->toBe(SBScriptLATN)
        ->and(SBCodepointGetScript(0x35))->toBe(SBScriptZYYY);
});

it('decodes UTF-8 forward and back, moving the index by the code units it read', function (): void {
    $text = "a\u{E9}";

    $index = 0;
    $first = SBCodepointDecodeNextFromUTF8($text, strlen($text), $index);
    $atFirst = $index;
    $second = SBCodepointDecodeNextFromUTF8($text, strlen($text), $index);
    $atSecond = $index;
    $past = SBCodepointDecodeNextFromUTF8($text, strlen($text), $index);
    $back = SBCodepointDecodePreviousFromUTF8($text, strlen($text), $index);

    expect([$first, $atFirst, $second, $atSecond, $past])->toBe([0x61, 1, 0xE9, 3, SBCodepointInvalid])
        ->and([$back, $index])->toBe([0xE9, 1]);
});

it('decodes a malformed UTF-8 byte as the faulty codepoint', function (): void {
    $index = 0;

    expect(SBCodepointDecodeNextFromUTF8("\xFF", 1, $index))->toBe(SBCodepointFaulty)
        ->and($index)->toBe(1);
});

it('decodes a UTF-16 surrogate pair, counting the index in 16-bit units', function (): void {
    $units = utf16("\u{1F600}x");

    $index = 0;
    $first = SBCodepointDecodeNextFromUTF16($units, 3, $index);
    $atFirst = $index;
    $back = SBCodepointDecodePreviousFromUTF16($units, 3, $index);

    expect([$first, $atFirst])->toBe([0x1F600, 2])
        ->and([$back, $index])->toBe([0x1F600, 0]);
});

it('reads the codepoints of a sequence at and before an index', function (): void {
    $sequence = sequence("\u{5D0}b");

    $index = 0;
    $at = SBCodepointSequenceGetCodepointAt($sequence, $index);
    $atIndex = $index;
    $index = 3;
    $before = SBCodepointSequenceGetCodepointBefore($sequence, $index);

    expect([$at, $atIndex])->toBe([0x05D0, 2])
        ->and([$before, $index])->toBe([0x62, 2]);
});

it('reads a UTF-32 sequence one 32-bit unit a codepoint', function (): void {
    $sequence = sequence(pack('L2', 0x05D0, 0x1F600), SBStringEncodingUTF32);
    $index = 1;

    expect($sequence->stringLength)->toBe(2)
        ->and(SBCodepointSequenceGetCodepointAt($sequence, $index))->toBe(0x1F600)
        ->and($index)->toBe(2);
});

it('answers a script\'s ISO 15924 tag', function (int $script, string $tag): void {
    expect(pack('N', SBScriptGetUnicodeTag($script)))->toBe($tag);
})->with([
    'Arabic' => [SBScriptARAB, 'Arab'],
    'Hebrew' => [SBScriptHEBR, 'Hebr'],
    'Latin' => [SBScriptLATN, 'Latn'],
    'Common' => [SBScriptZYYY, 'Zyyy'],
]);

it('answers the version of the library it runs with', function (): void {
    expect(SBVersionGetString())->toMatch('/^\d+\.\d+\.\d+$/')
        ->and(version_compare(SBVersionGetString(), '3.0.0', '>='))->toBeTrue()
        ->and(SHEENBIDI_VERSION_STRING)->toBe(SHEENBIDI_VERSION_MAJOR.'.'.SHEENBIDI_VERSION_MINOR.'.'.SHEENBIDI_VERSION_PATCH);
});
