# Security Policy

## Supported versions

ext-sheenbidi is pre-1.0. No 0.x release receives security fixes or advisories; fixes land in the
next release line. Security support starts with 1.0.

| Version | Security fixes |
|---------|----------------|
| < 1.0   | No             |

## Reporting a vulnerability

Please don't open a public issue for a security problem.

Report it privately through GitHub: the **Report a vulnerability** button on the
[php-io-extensions/sheenbidi](https://github.com/php-io-extensions/sheenbidi) repository's **Security** tab.
If that isn't available, email **info@projectsaturnstudios.com**.

Include what you found, the affected version, your platform, PHP build (NTS or ZTS) and the
SheenBidi version (`php --ri sheenbidi`), the text and encoding that trigger it, and the smallest PHP
script that shows it. Reports are read and weighed for the release line in development; before 1.0
there is no response-time commitment.

A defect in SheenBidi itself belongs with the SheenBidi project. Report it here as well when
ext-sheenbidi should guard against it.

## Security model

ext-sheenbidi binds SheenBidi one to one: it passes what PHP gives it to SheenBidi, so it is
exactly as robust as the SheenBidi it is linked against. Keep it patched; the installers link
whatever pkg-config finds. SheenBidi reads only the strings it is given; the extension opens nothing
itself.

- **Refusals.** The extension refuses a call only where SheenBidi would read memory it should not:
  an algorithm, paragraph, line or locator handle that holds NULL, in any call that takes one; an
  `SBCodepointSequence` whose `stringLength` is past the end of its `stringBuffer`, or that has a
  `stringLength` and no `stringBuffer` where SheenBidi reads it; a decoder `$length` past the end
  of its buffer; and a field read on an `SBRun` or `SBScriptAgent` made from address 0. Each refusal is a `ValueError`, and each has a probe test that shows the crash
  without it.
- **Pass-through.** A null `stringBuffer` to `SBAlgorithmCreate()` answers `null`, and a `null` line
  to `SBMirrorLocatorLoadLine()` loads nothing.
- **Ownership.** Each handle keeps the PHP string its native object reads until its last release, so
  SheenBidi never reads a string PHP has freed through a handle PHP can reach. A handle emptied by
  its last release is refused, never used as a live one.
- **Addresses.** `fromPointer()` trusts any address other than 0, and a handle made from one keeps no
  string. Never pass it an integer from untrusted input. The addresses the `*Ptr()` and
  `*GetAgent()` calls answer are SheenBidi's memory until the last release of their owner.

A report is in scope when ext-sheenbidi itself reads or writes memory it should not, leaks, or
crashes on a call that its README does not document as a pass-through.
