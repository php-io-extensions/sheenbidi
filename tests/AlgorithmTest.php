<?php

declare(strict_types=1);

it('finds a paragraph\'s boundary and the length of its separator', function (): void {
    $algorithm = SBAlgorithmCreate(sequence("ab\r\ncd"));

    SBAlgorithmGetParagraphBoundary($algorithm, 0, 6, $first, $firstSeparator);
    SBAlgorithmGetParagraphBoundary($algorithm, 4, 2, $second, $secondSeparator);

    expect([$first, $firstSeparator])->toBe([4, 2])
        ->and([$second, $secondSeparator])->toBe([2, 0]);

    SBAlgorithmRelease($algorithm);
});

it('ends a paragraph at its separator, however long the length suggested', function (): void {
    $algorithm = SBAlgorithmCreate(sequence("ab\ncd"));
    $paragraph = SBAlgorithmCreateParagraph($algorithm, 0, PHP_INT_MAX, SBLevelDefaultLTR);

    expect(SBParagraphGetOffset($paragraph))->toBe(0)
        ->and(SBParagraphGetLength($paragraph))->toBe(3);

    SBParagraphRelease($paragraph);
    SBAlgorithmRelease($algorithm);
});

it('answers null for a sequence SheenBidi declines and a paragraph past the text', function (): void {
    $algorithm = SBAlgorithmCreate(sequence('ab'));
    $unknown = sequence('ab');
    $unknown->stringEncoding = 7;

    expect(SBAlgorithmCreate(sequence('')))->toBeNull()
        ->and(SBAlgorithmCreate($unknown))->toBeNull()
        ->and(SBAlgorithmCreate(new SBCodepointSequence()))->toBeNull()
        ->and(SBAlgorithmCreateParagraph($algorithm, 2, 1, SBLevelDefaultLTR))->toBeNull();

    SBAlgorithmRelease($algorithm);
});

it('lends one bidi type for each code unit, the trailing bytes of a character BN', function (): void {
    $algorithm = SBAlgorithmCreate(sequence("a \u{5D0}"));

    expect(array_values(unpack('C*', bytesAt(SBAlgorithmGetBidiTypesPtr($algorithm), 4))))
        ->toBe([SBBidiTypeL, SBBidiTypeWS, SBBidiTypeR, SBBidiTypeBN]);

    SBAlgorithmRelease($algorithm);
});

it('resolves a level for each byte of a left-to-right paragraph holding right-to-left text', function (): void {
    [$algorithm, $paragraph] = paragraph("abc (\u{5D0}\u{5D1}\u{5D2}) def");

    expect(SBParagraphGetBaseLevel($paragraph))->toBe(0)
        ->and(levels($paragraph))->toBe([...array_fill(0, 5, 0), ...array_fill(0, 6, 1), ...array_fill(0, 5, 0)]);

    SBParagraphRelease($paragraph);
    SBAlgorithmRelease($algorithm);
});

it('takes the base level from the first strong character, or as given', function (): void {
    [$a, $derived] = paragraph("\u{5D0}\u{5D1} c", SBLevelDefaultLTR);
    [$b, $given] = paragraph("\u{5D0}\u{5D1} c", 0);
    [$c, $neutral] = paragraph('123', SBLevelDefaultRTL);

    expect(SBParagraphGetBaseLevel($derived))->toBe(1)
        ->and(SBParagraphGetBaseLevel($given))->toBe(0)
        ->and(SBParagraphGetBaseLevel($neutral))->toBe(1);

    array_map(SBParagraphRelease(...), [$derived, $given, $neutral]);
    array_map(SBAlgorithmRelease(...), [$a, $b, $c]);
});

it('orders a right-to-left line\'s runs for display, last first', function (): void {
    $text = "\u{5D0}\u{5D1}\u{5D2} abc \u{5D3}\u{5D4}";
    [$algorithm, $paragraph] = paragraph($text);
    $line = SBParagraphCreateLine($paragraph, 0, strlen($text));

    expect(SBLineGetOffset($line))->toBe(0)
        ->and(SBLineGetLength($line))->toBe(strlen($text))
        ->and(runs($line))->toBe([[10, 5, 1], [7, 3, 2], [0, 7, 1]]);

    SBLineRelease($line);
    SBParagraphRelease($paragraph);
    SBAlgorithmRelease($algorithm);
});

it('orders a line that is part of a paragraph', function (): void {
    $text = "abc \u{5D0}\u{5D1} def";
    [$algorithm, $paragraph] = paragraph($text);
    $line = SBParagraphCreateLine($paragraph, 4, 5);

    expect(runs($line))->toBe([[4, 4, 1], [8, 1, 0]]);

    SBLineRelease($line);
    SBParagraphRelease($paragraph);
    SBAlgorithmRelease($algorithm);
});

it('answers null for a line outside its paragraph or of no length', function (): void {
    [$algorithm, $paragraph] = paragraph('abc');

    expect(SBParagraphCreateLine($paragraph, 2, 5))->toBeNull()
        ->and(SBParagraphCreateLine($paragraph, 1, 0))->toBeNull();

    SBParagraphRelease($paragraph);
    SBAlgorithmRelease($algorithm);
});

it('counts a UTF-16 paragraph in 16-bit units', function (): void {
    $sequence = sequence(utf16("ab \u{5D0}\u{5D1}"), SBStringEncodingUTF16);
    $algorithm = SBAlgorithmCreate($sequence);
    $paragraph = SBAlgorithmCreateParagraph($algorithm, 0, $sequence->stringLength, SBLevelDefaultLTR);

    expect(SBParagraphGetLength($paragraph))->toBe(5)
        ->and(levels($paragraph))->toBe([0, 0, 0, 1, 1]);

    SBParagraphRelease($paragraph);
    SBAlgorithmRelease($algorithm);
});
