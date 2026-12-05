# pjt Verification Map

This folder is the maintained source for verifying what a user of `pjt` sees. Read this index before driving, then use the matching feature file as the recipe. `../SKILL.md` covers launch, doctor, evidence and cleanup.

## Baseline Preconditions

- A run is launched with `pjt-verify launch` and `PJT_VERIFY_RUN` names it
- `pjt-verify doctor` exits 0 for that run
- pypi.org is reachable, except in journeys marked `--offline`
- Never drive a run another agent launched, and never run `pjt` under the shim outside `pjt-verify drive`

## Driving Conventions

- In every feature file, `pjt-verify` stands for `PJT_VERIFY_RUN=<run> .claude/skills/verify-pjt/bin/pjt-verify`, run from the repo root
- Everything after `--` is the literal `pjt` command line. Keep package names, destinations and flags unchanged
- Each label must be new within the run. Add a suffix such as `-2` to repeat a journey
- Take every expected metadata URL from `pjt-verify pypi <package>` in the same run, never from this map or from memory. The URLs quoted here were correct when the map was written and show the shape only
- Destinations accept the long name, the one-letter alias, and for `homepage` no argument at all. A feature is verified only when each entry point it lists was driven

## Proof and Skip Reporting

- A proof for an opened page is `opened_url.txt` matching the second view, plus `http_status.txt`
- A proof for a failure is `stderr.txt`, `exit_code.txt` and a `launcher.tsv` holding only the `loaded` line
- Report the label and evidence path with every claim
- Report an entry point that could not be driven with its command and the unmet precondition. Do not report it as verified through another entry point
- When a fixture package no longer has the metadata a journey needs, the journey fails. Record the change in that feature's `Gotchas` and pick a new fixture. Never relax the expectation to make it pass

## Feature Entry Contract

Each feature file starts with an H1 title and one paragraph describing the user-visible behavior. It then uses exactly four H2 sections in this order:

1. `Sub-features` lists short IDs with one line for each behavior
2. `How to get to it (user POV)` lists every entry point the user types
3. `Driving it with pjt-verify` starts with `Preconditions:`, then uses labeled bullets that pair each user action with an exact command and the observable result
4. `Gotchas` lists traps that can waste or invalidate a run

## Features

- [PyPI pages](./pypi_pages.md) covers the package homepage and version history, which need no network call
- [GitHub pages](./github_pages.md) covers the repository, issues, pull requests, releases and tags, resolved from PyPI metadata
- [Docs and changelog](./docs_and_changelog.md) covers documentation and changelog pages and their missing-key errors
- [Errors](./errors.md) covers unknown packages, no network and usage errors
- [Help](./help.md) covers `--help` output with the destination list and examples
