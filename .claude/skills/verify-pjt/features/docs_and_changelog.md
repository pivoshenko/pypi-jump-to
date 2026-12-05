# Docs and Changelog

`d` opens the documentation and `c` opens the changelog listed in the package's PyPI metadata. Each walks an ordered list of `project_urls` keys and errors when none is present.

## Sub-features

- `docs-open` opens the first of `Documentation`, `Docs` or `Document`
- `docs-missing` errors with `No documentation URL found`
- `changelog-open` opens the first of `Changelog`, `Change Log`, `Changes`, `History` or `Release Notes`
- `changelog-missing` errors with `No changelog URL found`

## How to get to it (user POV)

- Run `pjt <package> d` or `pjt <package> documentation`
- Run `pjt <package> c` or `pjt <package> changelog`

## Driving it with pjt-verify

Preconditions:

- `pjt-verify doctor` exits 0 and reports pypi.org reachable
- `pjt-verify pypi httpx` shows both `Documentation` and `Changelog`. They were `https://www.python-httpx.org` and `https://github.com/encode/httpx/blob/master/CHANGELOG.md` when this map was written
- `pjt-verify pypi requests` shows no changelog key, and `pjt-verify pypi inkex` shows no documentation key

- **Documentation.** Run `pjt-verify drive docs-d --expect-exit 0 --expect-url <httpx Documentation> -- httpx d`. `http_status.txt` is `200`
- **Documentation long name.** Run `pjt-verify drive docs-documentation --expect-exit 0 --expect-url <httpx Documentation> -- httpx documentation`. Same URL
- **Changelog.** Run `pjt-verify drive changelog-c --expect-exit 0 --expect-url <httpx Changelog> -- httpx c`. The URL is opened exactly as listed, with no trimming
- **Changelog long name.** Run `pjt-verify drive changelog-changelog --expect-exit 0 --expect-url <httpx Changelog> -- httpx changelog`. Same URL
- **Missing documentation.** Run `pjt-verify drive docs-missing --expect-exit 1 --expect-no-open --expect-stderr 'No documentation URL found' -- inkex d`. Nothing opens
- **Missing changelog.** Run `pjt-verify drive changelog-missing --expect-exit 1 --expect-no-open --expect-stderr 'No changelog URL found' -- requests c`. Nothing opens
- **Proof.** Run `pjt-verify report`. Every `docs-*` and `changelog-*` label is `PASS`

## Gotchas

- `d` and `c` open the stored value unchanged. A trailing slash in metadata stays in the URL, unlike the GitHub paths
- `Homepage` and `Tracker` keys are never used by `d` or `c`, so a package whose docs live only under `Homepage` fails `d`
- Fixture packages drift. If `requests` adds a changelog key, `changelog-missing` fails. Find another package without one, record it here, and keep the expectation
