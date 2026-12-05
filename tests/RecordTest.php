<?php

declare(strict_types=1);

/* SBRun and SBScriptAgent: records read where SheenBidi keeps them. Each field is checked against the same bytes
 * read with ext-posi (runs() and scriptRuns() in Pest.php). */

it('reads a line\'s runs through SBRun, in visual order, as the bytes say', function (): void {
    [$algorithm, $paragraph] = paragraph("abc \u{5D0}\u{5D1} def");
    $line = SBParagraphCreateLine($paragraph, 0, SBParagraphGetLength($paragraph));
    $runs = SBLineGetRunsPtr($line);

    $read = array_map(static function (int $i) use ($runs): array {
        $run = SBRun::fromPointer($runs + $i * RUN_RECORD);

        return [$run->offset, $run->length, $run->level];
    }, range(0, SBLineGetRunCount($line) - 1));

    expect($read)->toBe(runs($line))
        ->and($read)->toBe([[0, 4, 0], [4, 4, 1], [8, 4, 0]]);

    SBLineRelease($line);
    SBParagraphRelease($paragraph);
    SBAlgorithmRelease($algorithm);
});

it('reads the script agent through SBScriptAgent, one object that answers each run as the locator moves', function (): void {
    $locator = SBScriptLocatorCreate();
    SBScriptLocatorLoadCodepoints($locator, sequence("abc \u{5D0}\u{5D1}\u{5D2} \u{4E2D}\u{6587}"));
    $agent = SBScriptAgent::fromPointer(SBScriptLocatorGetAgent($locator));

    $read = [];
    while (SBScriptLocatorMoveNext($locator)) {
        $read[] = [$agent->offset, $agent->length, $agent->script];
    }
    SBScriptLocatorReset($locator);

    expect($read)->toBe([[0, 4, SBScriptLATN], [4, 7, SBScriptHEBR], [11, 6, SBScriptHANI]])
        ->and($read)->toBe(scriptRuns($locator));

    SBScriptLocatorRelease($locator);
});

it('answers one object for an address, the address it was made from, and isset() and var_dump() from the record', function (): void {
    [$algorithm, $paragraph] = paragraph("\u{5D0}\u{5D1}");
    $line = SBParagraphCreateLine($paragraph, 0, SBParagraphGetLength($paragraph));
    $runs = SBLineGetRunsPtr($line);
    $run = SBRun::fromPointer($runs);

    ob_start();
    var_dump($run);
    $dump = (string) ob_get_clean();

    expect(SBRun::fromPointer($runs))->toBe($run)
        ->and($run->pointer())->toBe($runs)
        ->and(isset($run->level))->toBeTrue()
        ->and(empty($run->offset))->toBeTrue()
        ->and($dump)->toContain('["offset"]=>'."\n  int(0)")
        ->and($dump)->toContain('["length"]=>'."\n  int(4)")
        ->and($dump)->toContain('["level"]=>'."\n  int(1)");

    SBLineRelease($line);
    SBParagraphRelease($paragraph);
    SBAlgorithmRelease($algorithm);
});

it('refuses writing a field, cloning, serializing and constructing a record', function (): void {
    $locator = SBScriptLocatorCreate();
    $agent = SBScriptAgent::fromPointer(SBScriptLocatorGetAgent($locator));

    expect(fn () => $agent->script = 1)->toThrow(Error::class)
        ->and(fn () => clone $agent)->toThrow(Error::class)
        ->and(fn () => serialize($agent))->toThrow(Exception::class)
        ->and(fn () => new SBRun())->toThrow(Error::class);

    SBScriptLocatorRelease($locator);
});

it('refuses a field read on a record made from address 0, and answers 0 for its address', function (): void {
    $run = SBRun::fromPointer(0);

    expect($run->pointer())->toBe(0)
        ->and(fn () => $run->offset)->toThrow(ValueError::class, 'SBRun holds NULL: it was made from address 0')
        ->and(fn () => SBScriptAgent::fromPointer(0)->length)->toThrow(ValueError::class, 'SBScriptAgent holds NULL: it was made from address 0');
});
