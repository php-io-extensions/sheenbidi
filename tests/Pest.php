<?php

declare(strict_types=1);

if (! extension_loaded('sheenbidi')) {
    throw new RuntimeException('The sheenbidi extension is not loaded; run ./install-macos.sh or ./install-debian-trixie.sh');
}

/** Signal numbers a child process dies by (SIGBUS is 10 on macOS, 7 on Linux). */
const PROBE_SIGBUS = PHP_OS_FAMILY === 'Darwin' ? 10 : 7;
const PROBE_SIGSEGV = 11;

/** Bytes from one SBRun, SBScriptAgent or SBMirrorAgent record to the next on a 64-bit build. */
const RUN_RECORD = 24;
const SCRIPT_AGENT_RECORD = 24;
const MIRROR_AGENT_RECORD = 16;

/**
 * Skips a tests/Probes test unless the loaded ext-sheenbidi is a probe build (--enable-sheenbidi-probes),
 * the only build where env PHPSB_PROBE_OFF turns a kept refusal off.
 */
function requireProbeBuild(): void
{
    if (! defined('PHPSB_PROBES')) {
        test()->markTestSkipped('ext-sheenbidi is not a probe build (configure --enable-sheenbidi-probes): PHPSB_PROBES is undefined');
    }
}

/** A sequence over $text in $encoding, its length every code unit of the string. */
function sequence(string $text, int $encoding = SBStringEncodingUTF8): SBCodepointSequence
{
    $sequence = new SBCodepointSequence();
    $sequence->stringEncoding = $encoding;
    $sequence->stringBuffer = $text;
    $sequence->stringLength = intdiv(strlen($text), [SBStringEncodingUTF8 => 1, SBStringEncodingUTF16 => 2, SBStringEncodingUTF32 => 4][$encoding]);

    return $sequence;
}

/** $text as UTF-16 code units in host byte order, as SBStringEncodingUTF16 reads them. */
function utf16(string $text): string
{
    return mb_convert_encoding($text, pack('S', 1) === "\x01\x00" ? 'UTF-16LE' : 'UTF-16BE', 'UTF-8');
}

/**
 * The $count bytes at $address: copied into memory ext-posi holds, read there, and that memory freed. Skips the
 * test when ext-posi is not loaded.
 */
function bytesAt(int $address, int $count): string
{
    if (! extension_loaded('posi')) {
        test()->markTestSkipped('ext-posi is not loaded: it copies the memory SheenBidi lends so the test can read it');
    }
    if ($count === 0) {
        return '';
    }
    $copy = posi_mem_alloc($count);
    memcpy($copy, $address, $count);
    $bytes = posi_mem_read($copy, $count);
    posi_mem_free($copy);

    return $bytes;
}

/** @return list<int> the paragraph's level of each code unit, read where the paragraph keeps them */
function levels(SBParagraphRef $paragraph): array
{
    return array_values(unpack('C*', bytesAt(SBParagraphGetLevelsPtr($paragraph), SBParagraphGetLength($paragraph))) ?: []);
}

/** @return list<array{int, int, int}> the line's runs in visual order: offset, length and level */
function runs(SBLineRef $line): array
{
    $count = SBLineGetRunCount($line);
    $bytes = bytesAt(SBLineGetRunsPtr($line), RUN_RECORD * $count);

    return array_map(static fn (int $i): array => array_values(unpack('Q2a/Cc', $bytes, RUN_RECORD * $i)), range(0, $count - 1));
}

/** @return list<array{int, int, int}> every script run the locator finds: offset, length and script */
function scriptRuns(SBScriptLocatorRef $locator): array
{
    $runs = [];
    while (SBScriptLocatorMoveNext($locator)) {
        $runs[] = array_values(unpack('Q2a/Cc', bytesAt(SBScriptLocatorGetAgent($locator), SCRIPT_AGENT_RECORD)));
    }

    return $runs;
}

/** @return list<array{int, int, int}> every mirror the locator finds: index, mirror and codepoint */
function mirrors(SBMirrorLocatorRef $locator): array
{
    $mirrors = [];
    while (SBMirrorLocatorMoveNext($locator)) {
        $mirrors[] = array_values(unpack('Qa/L2b', bytesAt(SBMirrorLocatorGetAgent($locator), MIRROR_AGENT_RECORD)));
    }

    return $mirrors;
}

/**
 * The paragraph SheenBidi resolves for the whole of $text at $baseLevel, and its algorithm.
 *
 * @return array{0: SBAlgorithmRef, 1: SBParagraphRef}
 */
function paragraph(string $text, int $baseLevel = SBLevelDefaultLTR): array
{
    $algorithm = SBAlgorithmCreate(sequence($text)) ?? throw new RuntimeException('SBAlgorithmCreate answered null');
    $paragraph = SBAlgorithmCreateParagraph($algorithm, 0, strlen($text), $baseLevel) ?? throw new RuntimeException('SBAlgorithmCreateParagraph answered null');

    return [$algorithm, $paragraph];
}

/**
 * Runs $code in a child of this PHP, with the same ini configuration. The code is a function body: what it
 * returns comes back as 'result' (JSON), a throw as 'threw' ("Class: message"). $siteOff names the kept site
 * env PHPSB_PROBE_OFF turns off (a probe build only); null keeps every site.
 *
 * @return array{signal: ?int, exit: ?int, result: mixed, threw: ?string, survived: bool, stdout: string, stderr: string}
 */
function sbChild(string $code, ?string $siteOff = null): array
{
    $script = <<<PHP
    <?php
    declare(strict_types=1);
    try {
        \$result = (static function () {
    {$code}
        })();
        echo "\\nRESULT ", json_encode(\$result, JSON_PRESERVE_ZERO_FRACTION | JSON_PARTIAL_OUTPUT_ON_ERROR), "\\n";
    } catch (Throwable \$t) {
        echo "\\nREFUSED ", get_class(\$t), ': ', \$t->getMessage(), "\\n";
    }
    echo "SURVIVED\\n";
    PHP;

    $base = tempnam(sys_get_temp_dir(), 'sb-child');
    $file = $base.'.php';
    file_put_contents($file, $script);

    $env = getenv();
    unset($env['PHPSB_PROBE_OFF']);
    $env['XDEBUG_MODE'] = 'off';
    if ($siteOff !== null) {
        $env['PHPSB_PROBE_OFF'] = $siteOff;
    }

    // No -n: the child reads the same ini files and PHP_INI_SCAN_DIR as this PHP, so it loads the same module.
    $process = proc_open([PHP_BINARY, '-d', 'memory_limit=128M', $file],
        [0 => ['file', '/dev/null', 'r'], 1 => ['pipe', 'w'], 2 => ['pipe', 'w']], $pipes, null, $env);
    $stdout = (string) stream_get_contents($pipes[1]);
    $stderr = (string) stream_get_contents($pipes[2]);
    fclose($pipes[1]);
    fclose($pipes[2]);
    do {
        $status = proc_get_status($process);
    } while ($status['running'] && usleep(10_000) === null);
    proc_close($process);
    @unlink($base);
    @unlink($file);

    return [
        'signal' => $status['signaled'] ? $status['termsig'] : null,
        'exit' => $status['signaled'] ? null : $status['exitcode'],
        'result' => preg_match('/^RESULT (.*)$/m', $stdout, $m) === 1 ? json_decode($m[1], true) : null,
        'threw' => preg_match('/^REFUSED (.*)$/m', $stdout, $m) === 1 ? $m[1] : null,
        'survived' => str_contains($stdout, "SURVIVED\n"),
        'stdout' => $stdout,
        'stderr' => $stderr,
    ];
}
