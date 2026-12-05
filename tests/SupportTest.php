<?php

declare(strict_types=1);

require_once __DIR__.'/../scripts/support.php';

it('counts the SB_PUBLIC functions of each header, across lines, sorted, once each, not in comments or macros', function (): void {
    $header = "SB_PUBLIC SBParagraphRef SBAlgorithmCreateParagraph(SBAlgorithmRef algorithm,\n    SBUInteger paragraphOffset, SBUInteger suggestedLength, SBLevel baseLevel);\n"
        ."SB_PUBLIC SBAlgorithmRef SBAlgorithmCreate(const SBCodepointSequence *codepointSequence);\n"
        ."/* SB_PUBLIC void SBCommentedOut(void); */\n"
        ."#define SB_PUBLIC\n";

    expect(support_counted(['SBAlgorithm.h' => $header]))
        ->toBe(['SBAlgorithm.h' => ['SBAlgorithmCreate', 'SBAlgorithmCreateParagraph']]);
});

it('does not count the text API behind SB_TEXT_API_SUPPORTED, nested conditionals and all', function (): void {
    $header = "#ifndef _SB_PUBLIC_TEXT_H\n#define _SB_PUBLIC_TEXT_H\n"
        ."SB_PUBLIC SBBoolean SBKept(void);\n"
        ."#if SB_TEXT_API_SUPPORTED\n#ifdef __cplusplus\n#endif\n"
        ."SB_PUBLIC SBTextRef SBTextCreate(const void *string);\n"
        ."#endif\n"
        ."SB_PUBLIC SBBoolean SBAlsoKept(void);\n"
        ."#endif\n";

    expect(support_counted(['SBText.h' => $header]))->toBe(['SBText.h' => ['SBAlsoKept', 'SBKept']]);
});

it('reads the top-level functions of a stub, not class methods', function (): void {
    $stub = "<?php\nfunction SBLineGetOffset(SBLineRef \$line): int {}\nfinal class SBLineRef { public function pointer(): int {} }\nfunction SBLineRelease(SBLineRef \$line): void {}\n";

    expect(support_functions($stub))->toBe(['SBLineGetOffset', 'SBLineRelease']);
});

it('renders one line per function and lists the bindings that match none', function (): void {
    $md = support_render(['SBLine.h' => ['SBLineGetOffset', 'SBLineRelease']], ['SBLineGetOffset' => true, 'sb_helper' => true], 'SheenBidi 3.0.0', '2026-12-04');

    expect($md)->toContain('- [x] `SBLineGetOffset`')
        ->toContain('- [ ] `SBLineRelease`')
        ->toContain('## SBLine.h (1 / 2)')
        ->toContain('SheenBidi 3.0.0 — 1 / 2 members bound (50.0%) — 2026-12-04')
        ->toContain('- `sb_helper`');
});

it('computes the badge from the counts', function (): void {
    expect(support_badge('SheenBidi API', 45, 51))
        ->toBe('[![SheenBidi API](https://img.shields.io/badge/SheenBidi_API-88.2%25_%2845%2F51%29-blue?style=flat-square)](SUPPORT.md)');
});

it('compares a support list without its date', function (): void {
    expect(support_same("SheenBidi 3.0.0 — 2 / 4 members bound (50.0%) — 2026-12-04\n", "SheenBidi 3.0.0 — 2 / 4 members bound (50.0%) — 2026-12-09\n"))->toBeTrue();
});
