# Help

`pjt --help` prints the usage line, the two arguments, every destination with its one-letter alias, and an examples block. It opens nothing.

## Sub-features

- `help-long` prints the full help for `--help`
- `help-short` prints a condensed help for `-h`
- `help-destinations` lists all nine destinations with their aliases
- `help-examples` prints the `Examples:` block with three sample commands

## How to get to it (user POV)

- Run `pjt --help`
- Run `pjt -h`

## Driving it with pjt-verify

Preconditions:

- `pjt-verify doctor` exits 0
- No network is needed

- **Long help.** Run `pjt-verify drive help-long --offline --expect-exit 0 --expect-no-open --expect-stdout 'pypi-jump-to (pjt) - a quick navigation tool for the PyPI packages' -- --help`. stdout starts with that line, then `Usage: pjt <PACKAGE_NAME> [DESTINATION]`
- **Destinations.** Check `help-long/stdout.txt` for `(alias: c) Changelog` through `(alias: v) PyPI versions`, nine lines in all, one per alias `c d g h i p r t v`
- **Examples.** Check `help-long/stdout.txt` for `Examples:` followed by `pjt httpx`, `pjt django g` and `pjt requests d`
- **Short help.** Run `pjt-verify drive help-short --offline --expect-exit 0 --expect-no-open --expect-stdout 'Usage: pjt <PACKAGE_NAME> [DESTINATION]' -- -h`. stdout lists the destination names without the alias help text
- **Proof.** Run `pjt-verify report`. Both `help-*` labels are `PASS`, and `stdout.txt` holds the text checked above

## Gotchas

- Captured output is not a terminal, so `console` and clap drop the ANSI colors. Match plain text, never escape codes
- clap has no `--version` flag set, so `pjt --version` is a usage error with exit 2
- Each example line puts a non-ASCII emoji and arrow between the command and the URL. Match the command and URL text separately, not the whole line
