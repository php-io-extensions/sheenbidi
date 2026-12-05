<?php

declare(strict_types=1);

/*
 * The support list: every function SheenBidi 3.0.0, the floor this extension builds against, declares in its
 * public headers, marked bound when a stub declares the PHP function of the same name.
 *
 *   php84 scripts/support.php           writes SUPPORT.md and the README badge
 *   php84 scripts/support.php --check   exits 1 when either differs (the date is not compared)
 *
 * The headers are read at the v3.0.0 tag, cached under scripts/.support-cache/. A member is an
 * `SB_PUBLIC … name (` declaration in a header SheenBidi/SheenBidi.h includes, outside `#if
 * SB_TEXT_API_SUPPORTED`: that text API is compiled only with SB_CONFIG_EXPERIMENTAL_TEXT_API, which neither
 * SheenBidi's own build nor a distribution's turns on, so the library has none of it.
 */

const SUPPORT_LABEL = 'SheenBidi API';
const SUPPORT_VERSION = '3.0.0';
const SUPPORT_HEADERS = [
    'SBAlgorithm.h', 'SBAllocator.h', 'SBAttributeInfo.h', 'SBAttributeRegistry.h', 'SBBase.h', 'SBBidiType.h',
    'SBCodepoint.h', 'SBCodepointSequence.h', 'SBGeneralCategory.h', 'SBLine.h', 'SBMirrorLocator.h',
    'SBParagraph.h', 'SBRun.h', 'SBScript.h', 'SBScriptLocator.h', 'SBText.h', 'SBTextConfig.h',
    'SBTextIterators.h', 'SBTextType.h', 'SBVersion.h',
];
const SUPPORT_URL = 'https://raw.githubusercontent.com/Tehreer/SheenBidi/v'.SUPPORT_VERSION.'/Headers/SheenBidi/';

/** A header without the lines inside `#if SB_TEXT_API_SUPPORTED`, through its matching `#else` or `#endif`. */
function support_without_text_api(string $source): string
{
    $kept = [];
    $stack = [];
    foreach (explode("\n", $source) as $line) {
        if (preg_match('/^\s*#\s*if(?:def|ndef)?\b(.*)$/', $line, $m) === 1) {
            $stack[] = trim($m[1]) === 'SB_TEXT_API_SUPPORTED';
        } elseif (preg_match('/^\s*#\s*else\b/', $line) === 1 && $stack !== []) {
            $stack[count($stack) - 1] = false;
        } elseif (preg_match('/^\s*#\s*endif\b/', $line) === 1 && $stack !== []) {
            array_pop($stack);
        } elseif (! in_array(true, $stack, true)) {
            $kept[] = $line;
        }
    }

    return implode("\n", $kept);
}

/**
 * @param array<string, string> $headers file name => source
 * @return array<string, list<string>> header => sorted function names
 */
function support_counted(array $headers): array
{
    $counted = [];
    ksort($headers, SORT_STRING);
    foreach ($headers as $name => $source) {
        $code = preg_replace('~/\*.*?\*/~s', ' ', $source);
        $code = support_without_text_api($code);
        $code = preg_replace('/^\s*#.*$/m', ' ', $code);
        preg_match_all('/\bSB_PUBLIC\b[^;{]*?\b(SB\w+)\s*\(/s', $code, $m);
        $names = array_values(array_unique($m[1]));
        sort($names, SORT_STRING);
        if ($names !== []) {
            $counted[$name] = $names;
        }
    }

    return $counted;
}

/** The free functions the stubs declare. @return array<string, true> */
function support_bound(string $stubDir): array
{
    $bound = [];
    foreach (glob(rtrim($stubDir, '/').'/*.stub.php') ?: [] as $file) {
        foreach (support_functions(file_get_contents($file)) as $function) {
            $bound[$function] = true;
        }
    }

    return $bound;
}

/**
 * The top-level functions of one stub, without class methods.
 * @return list<string>
 */
function support_functions(string $source): array
{
    $tokens = token_get_all($source);
    $out = [];
    $depth = 0;
    foreach ($tokens as $i => $token) {
        if ($token === '{' || (is_array($token) && in_array($token[0], [T_CURLY_OPEN, T_DOLLAR_OPEN_CURLY_BRACES], true))) {
            $depth++;
        } elseif ($token === '}') {
            $depth--;
        } elseif (is_array($token) && $token[0] === T_FUNCTION && $depth === 0) {
            for ($j = $i + 1; is_array($tokens[$j]) && $tokens[$j][0] === T_WHITESPACE; $j++) {
            }
            if (is_array($tokens[$j]) && $tokens[$j][0] === T_STRING) {
                $out[] = $tokens[$j][1];
            }
        }
    }

    return array_values(array_unique($out));
}

/**
 * @param array<string, list<string>> $counted
 * @param array<string, true> $bound
 */
function support_render(array $counted, array $bound, string $library, string $date): string
{
    $sections = [];
    $hits = 0;
    $total = 0;
    $countedKeys = [];
    foreach ($counted as $owner => $keys) {
        $lines = [];
        $ownerHits = 0;
        foreach ($keys as $key) {
            $countedKeys[$key] = true;
            $isBound = isset($bound[$key]);
            $ownerHits += $isBound ? 1 : 0;
            $lines[] = '- ['.($isBound ? 'x' : ' ')."] `{$key}`";
        }
        $hits += $ownerHits;
        $total += count($keys);
        $sections[] = "## {$owner} ({$ownerHits} / ".count($keys).")\n\n".implode("\n", $lines)."\n";
    }
    $outside = array_map(static fn (string $f): string => "- `{$f}`", array_keys(array_diff_key($bound, $countedKeys)));
    sort($outside, SORT_STRING);

    return '# '.SUPPORT_LABEL." support\n\n"
        .support_summary($library, $hits, $total, $date)."\n\n"
        .'Generated by `php84 scripts/support.php` from the SheenBidi '.SUPPORT_VERSION.' headers and `stubs/`. One line per function: `[x]` bound, `[ ]` not bound. '
        ."The text API behind `SB_TEXT_API_SUPPORTED` is not counted: SheenBidi builds it only when asked, and no package of the library has it.\n\n"
        .implode("\n", $sections)
        ."\n## Bound outside the measured library\n\n"
        ."Functions the stubs declare that SheenBidi does not; none of them is counted.\n\n"
        .(count($outside) === 0 ? "None.\n" : implode("\n", $outside)."\n");
}

function support_summary(string $library, int $hits, int $total, string $date): string
{
    return sprintf('%s — %d / %d members bound (%.1f%%) — %s', $library, $hits, $total, $total === 0 ? 0 : 100 * $hits / $total, $date);
}

function support_badge(string $label, int $bound, int $total): string
{
    $percent = sprintf('%.1f', $total === 0 ? 0 : 100 * $bound / $total);
    $message = str_replace('%20', '_', rawurlencode("{$percent}% ({$bound}/{$total})"));

    return "[![{$label}](https://img.shields.io/badge/".str_replace(' ', '_', $label)."-{$message}-blue?style=flat-square)](SUPPORT.md)";
}

/** Two support lists alike but for the date of their summary line. */
function support_same(string $a, string $b): bool
{
    $undated = static fn (string $s): string => preg_replace('/ — \d{4}-\d{2}-\d{2}$/m', '', $s);

    return $undated($a) === $undated($b);
}

/** The README with the badge line set: replaced where it is, else after the CI badge. */
function support_readme(string $readme, string $badge): string
{
    $lines = explode("\n", $readme);
    foreach ($lines as $i => $line) {
        if (str_starts_with($line, '[!['.SUPPORT_LABEL.']')) {
            $lines[$i] = $badge;

            return implode("\n", $lines);
        }
    }
    foreach ($lines as $i => $line) {
        if (str_starts_with($line, '[![CI]')) {
            array_splice($lines, $i + 1, 0, [$badge]);

            return implode("\n", $lines);
        }
    }
    throw new RuntimeException('The README has no CI badge line to put the API badge after.');
}

/** @return array{int, int} bound and total, read back from a support list's summary line */
function support_totals(string $md): array
{
    preg_match('/ (\d+) \/ (\d+) members bound/', $md, $m);

    return [(int) $m[1], (int) $m[2]];
}

/** A pinned upstream file, downloaded once into the cache. */
function support_fetch(string $url, string $cache): string
{
    if (! is_file($cache)) {
        $context = stream_context_create(['http' => ['header' => "User-Agent: php-io-extensions-support\r\n"]]);
        $body = @file_get_contents($url, false, $context);
        if ($body === false) {
            throw new RuntimeException("Cannot download {$url}.");
        }
        @mkdir(dirname($cache), 0777, true);
        file_put_contents($cache, $body);
    }

    return file_get_contents($cache);
}

function support_main(array $argv): int
{
    $root = dirname(__DIR__);
    $cache = "{$root}/scripts/.support-cache/sheenbidi-".SUPPORT_VERSION;
    try {
        $headers = [];
        foreach (SUPPORT_HEADERS as $name) {
            $headers[$name] = support_fetch(SUPPORT_URL.$name, "{$cache}/{$name}");
        }
    } catch (RuntimeException $e) {
        fwrite(STDERR, $e->getMessage()."\n");

        return 2;
    }
    $md = support_render(support_counted($headers), support_bound("{$root}/stubs"), 'SheenBidi '.SUPPORT_VERSION, date('Y-m-d'));
    [$hits, $total] = support_totals($md);
    $readme = support_readme(file_get_contents("{$root}/README.md"), support_badge(SUPPORT_LABEL, $hits, $total));

    if (in_array('--check', $argv, true)) {
        $current = is_file("{$root}/SUPPORT.md") ? file_get_contents("{$root}/SUPPORT.md") : '';
        $same = support_same($current, $md) && $readme === file_get_contents("{$root}/README.md");
        fwrite(STDOUT, $same ? "SUPPORT.md and the badge are current.\n" : "SUPPORT.md or the badge differs: run php84 scripts/support.php.\n");

        return $same ? 0 : 1;
    }
    file_put_contents("{$root}/SUPPORT.md", $md);
    file_put_contents("{$root}/README.md", $readme);
    fwrite(STDOUT, "{$hits} / {$total}\n");

    return 0;
}

if (PHP_SAPI === 'cli' && isset($argv[0]) && realpath($argv[0]) === __FILE__) {
    exit(support_main($argv));
}
