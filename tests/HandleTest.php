<?php

declare(strict_types=1);

it('answers the same object for a retain, and releases the handle with the last of PHP\'s references', function (): void {
    $algorithm = SBAlgorithmCreate(sequence('abc'));
    $address = $algorithm->pointer();

    $retained = SBAlgorithmRetain($algorithm);
    SBAlgorithmRelease($algorithm);
    $afterOne = $algorithm->pointer();
    SBAlgorithmRelease($algorithm);

    expect($retained)->toBe($algorithm)
        ->and($afterOne)->toBe($address)
        ->and($algorithm->pointer())->toBe(0);
});

it('keeps a handle when another class boxes its address', function (): void {
    $locator = SBScriptLocatorCreate();
    $address = $locator->pointer();

    SBMirrorLocatorRef::fromPointer($address);

    expect($locator->pointer())->toBe($address)
        ->and(SBScriptLocatorRef::fromPointer($address))->toBe($locator);

    SBScriptLocatorRelease($locator);
});

it('holds no reference for a handle made from an address, so its one release releases it', function (): void {
    $algorithm = SBAlgorithmCreate(sequence('abc'));
    $address = $algorithm->pointer();
    SBAlgorithmRetain($algorithm);
    unset($algorithm);

    $again = SBAlgorithmRef::fromPointer($address);
    SBAlgorithmRelease($again);
    $released = $again->pointer();
    SBAlgorithmRelease(SBAlgorithmRef::fromPointer($address));

    expect($released)->toBe(0);
});

it('answers a handle that holds NULL for address 0', function (): void {
    expect(SBLineRef::fromPointer(0)->pointer())->toBe(0)
        ->and(SBLineRef::fromPointer(0))->not->toBe(SBLineRef::fromPointer(0));
});

it('keeps the string SheenBidi reads after PHP lets go of it', function (): void {
    $text = str_repeat("\u{5D0}\u{5D1} ", 3).'abc';
    $sequence = sequence($text);
    $algorithm = SBAlgorithmCreate($sequence);
    $locator = SBScriptLocatorCreate();
    SBScriptLocatorLoadCodepoints($locator, $sequence);
    $length = strlen($text);
    unset($text, $sequence);
    gc_collect_cycles();
    str_repeat('x', $length);

    $paragraph = SBAlgorithmCreateParagraph($algorithm, 0, $length, SBLevelDefaultLTR);

    expect(SBParagraphGetBaseLevel($paragraph))->toBe(1)
        ->and(scriptRuns($locator))->toBe([[0, 15, SBScriptHEBR], [15, 3, SBScriptLATN]]);

    SBParagraphRelease($paragraph);
    SBScriptLocatorRelease($locator);
    SBAlgorithmRelease($algorithm);
});

it('keeps a paragraph working after its algorithm is released, and a mirror locator after its line', function (): void {
    $sequence = sequence("\u{5D0} (\u{5D1})");
    $algorithm = SBAlgorithmCreate($sequence);
    $paragraph = SBAlgorithmCreateParagraph($algorithm, 0, $sequence->stringLength, SBLevelDefaultLTR);
    SBAlgorithmRelease($algorithm);
    $line = SBParagraphCreateLine($paragraph, 0, SBParagraphGetLength($paragraph));
    $locator = SBMirrorLocatorCreate();
    SBMirrorLocatorLoadLine($locator, $line, $sequence->stringBuffer);
    SBLineRelease($line);
    SBParagraphRelease($paragraph);
    unset($sequence);

    expect($algorithm->pointer())->toBe(0)
        ->and(mirrors($locator))->toBe([[3, 0x29, 0x28], [6, 0x28, 0x29]]);

    SBMirrorLocatorRelease($locator);
});

it('copies a sequence in for each call, so changing it afterwards changes nothing SheenBidi holds', function (): void {
    $sequence = sequence("\u{5D0}\u{5D1}");
    $algorithm = SBAlgorithmCreate($sequence);
    $sequence->stringBuffer = 'ab';
    $sequence->stringLength = 2;
    $paragraph = SBAlgorithmCreateParagraph($algorithm, 0, 4, SBLevelDefaultLTR);

    expect(levels($paragraph))->toBe([1, 1, 1, 1]);

    SBParagraphRelease($paragraph);
    SBAlgorithmRelease($algorithm);
});

it('throws PHP\'s own Error for a sequence property that was unset', function (): void {
    $sequence = sequence('ab');
    unset($sequence->stringLength);

    expect(fn () => SBAlgorithmCreate($sequence))->toThrow(Error::class, 'must not be accessed before initialization');
});
