<?php

declare(strict_types=1);

it('finds the script runs of a sequence, common characters joining the run before them', function (): void {
    $locator = SBScriptLocatorCreate();
    SBScriptLocatorLoadCodepoints($locator, sequence("abc \u{5D0}\u{5D1}\u{5D2} \u{4E2D}\u{6587}"));

    expect(scriptRuns($locator))->toBe([[0, 4, SBScriptLATN], [4, 7, SBScriptHEBR], [11, 6, SBScriptHANI]]);

    SBScriptLocatorRelease($locator);
});

it('starts over after a reset, and after the last run', function (): void {
    $locator = SBScriptLocatorCreate();
    SBScriptLocatorLoadCodepoints($locator, sequence("a\u{5D0}"));
    SBScriptLocatorMoveNext($locator);
    SBScriptLocatorReset($locator);

    $again = scriptRuns($locator);

    expect($again)->toBe([[0, 1, SBScriptLATN], [1, 2, SBScriptHEBR]])
        ->and(scriptRuns($locator))->toBe($again);

    SBScriptLocatorRelease($locator);
});

it('lends one agent the locator rewrites on each move', function (): void {
    $locator = SBScriptLocatorCreate();

    expect(SBScriptLocatorGetAgent($locator))->not->toBe(0)
        ->and(SBScriptLocatorGetAgent($locator))->toBe(SBScriptLocatorGetAgent($locator));

    SBScriptLocatorRelease($locator);
});

it('finds the mirrored characters of a line\'s right-to-left runs', function (): void {
    $sequence = sequence("\u{5D0} (\u{5D1}) a");
    $algorithm = SBAlgorithmCreate($sequence);
    $paragraph = SBAlgorithmCreateParagraph($algorithm, 0, $sequence->stringLength, SBLevelDefaultLTR);
    $line = SBParagraphCreateLine($paragraph, 0, $sequence->stringLength);
    $locator = SBMirrorLocatorCreate();
    SBMirrorLocatorLoadLine($locator, $line, $sequence->stringBuffer);

    expect(SBParagraphGetBaseLevel($paragraph))->toBe(1)
        ->and(mirrors($locator))->toBe([[3, 0x29, 0x28], [6, 0x28, 0x29]]);

    SBMirrorLocatorRelease($locator);
    SBLineRelease($line);
    SBParagraphRelease($paragraph);
    SBAlgorithmRelease($algorithm);
});

it('loads no line from a string other than the one the line was created with, nor from null', function (): void {
    $sequence = sequence("\u{5D0} (\u{5D1})");
    $algorithm = SBAlgorithmCreate($sequence);
    $paragraph = SBAlgorithmCreateParagraph($algorithm, 0, $sequence->stringLength, SBLevelDefaultLTR);
    $line = SBParagraphCreateLine($paragraph, 0, $sequence->stringLength);
    $locator = SBMirrorLocatorCreate();
    $copy = implode('', str_split($sequence->stringBuffer));

    SBMirrorLocatorLoadLine($locator, $line, $copy);
    $fromCopy = mirrors($locator);
    SBMirrorLocatorLoadLine($locator, null, $sequence->stringBuffer);
    $fromNull = mirrors($locator);
    SBMirrorLocatorLoadLine($locator, $line, $sequence->stringBuffer);

    expect($copy)->toBe($sequence->stringBuffer)
        ->and($fromCopy)->toBe([])
        ->and($fromNull)->toBe([])
        ->and(mirrors($locator))->toHaveCount(2);

    SBMirrorLocatorRelease($locator);
    SBLineRelease($line);
    SBParagraphRelease($paragraph);
    SBAlgorithmRelease($algorithm);
});
