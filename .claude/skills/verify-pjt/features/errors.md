# Errors

When `pjt` cannot resolve a URL, it prints a red `Error:` line to stderr, exits 1 and opens nothing. Argument mistakes are caught by clap first, which prints its own usage error and exits 2.

## Sub-features

- `error-not-found` reports a package PyPI does not know
- `error-offline` reports a failed connection to PyPI for a metadata destination
- `error-bad-destination` rejects an unknown destination and lists the valid ones
- `error-missing-package` rejects a call with no package name

## How to get to it (user POV)

- Run `pjt <unknown package> <metadata destination>`, such as `g`
- Run any metadata destination without network access
- Run `pjt <package> <unknown destination>`
- Run `pjt` with no arguments

## Driving it with pjt-verify

Preconditions:

- `pjt-verify doctor` exits 0
- `pjt-verify pypi pjt-verify-no-such-package-zz9` reports `http_status` 404

- **Unknown package.** Run `pjt-verify drive err-not-found --expect-exit 1 --expect-no-open --expect-stderr "Package 'pjt-verify-no-such-package-zz9' not found on PyPI" -- pjt-verify-no-such-package-zz9 g`. stderr starts with `Error: Failed to fetch metadata for 'pjt-verify-no-such-package-zz9':`
- **No network.** Run `pjt-verify drive err-offline --offline --expect-exit 1 --expect-no-open --expect-stderr "Failed to connect to PyPI for package 'httpx'" -- httpx g`. stderr ends with `Connection refused (os error 61)`
- **Unknown destination.** Run `pjt-verify drive err-bad-destination --expect-exit 2 --expect-no-open --expect-stderr "invalid value 'x' for '[DESTINATION]'" -- httpx x`. stderr lists the possible values
- **No package name.** Run `pjt-verify drive err-missing-package --expect-exit 2 --expect-no-open --expect-stderr 'the following required arguments were not provided' --`. stderr names `<PACKAGE_NAME>`
- **Proof.** Run `pjt-verify report`. Every `err-*` label is `PASS`, and each `launcher.tsv` holds only the `loaded` line

## Gotchas

- The not-found message depends on the text of the `ureq` error containing `404`. A `ureq` upgrade that changes that text turns `err-not-found` into a generic `Failed to connect` or `PyPI API error` message. Run this journey after every `ureq` bump
- The offline journey only works because `ureq` reads `HTTPS_PROXY`. If it stops honoring proxy variables, `err-offline` reaches PyPI and opens a URL. The verdict fails instead of passing silently
- clap errors exit 2 and start with a lowercase `error:`. `pjt` errors exit 1 and start with `Error:`. Do not mix the two up in assertions
- `Failed to open browser` is unreachable under the shim, because the shim always runs `/usr/bin/true`. Report it as unverified
