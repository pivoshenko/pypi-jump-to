# PyPI Pages

`h` opens the package page on PyPI and `v` opens its release history. Both URLs are built from the package name alone, so they open without a call to the PyPI API. Running `pjt <package>` with no destination behaves like `h`.

## Sub-features

- `pypi-homepage` opens `https://pypi.org/project/<package>/`
- `pypi-default` opens the same page when the destination is omitted
- `pypi-versions` opens `https://pypi.org/project/<package>/#history`
- `pypi-offline` opens both pages with the PyPI API unreachable

## How to get to it (user POV)

- Run `pjt <package>` with no destination
- Run `pjt <package> h` or `pjt <package> homepage`
- Run `pjt <package> v` or `pjt <package> versions`

## Driving it with pjt-verify

Preconditions:

- `pjt-verify doctor` exits 0
- No network is needed. These journeys run with `--offline` on purpose

- **Default destination.** Run `pjt-verify drive pypi-default --offline --expect-exit 0 --expect-url https://pypi.org/project/httpx/ -- httpx`. The verdict is `PASS` and `opened_url.txt` is the PyPI project page
- **Homepage alias.** Run `pjt-verify drive pypi-h --offline --expect-exit 0 --expect-url https://pypi.org/project/httpx/ -- httpx h`. Same URL as the default
- **Homepage long name.** Run `pjt-verify drive pypi-homepage --offline --expect-exit 0 --expect-url https://pypi.org/project/httpx/ -- httpx homepage`. Same URL
- **Versions alias.** Run `pjt-verify drive pypi-v --offline --expect-exit 0 --expect-url 'https://pypi.org/project/httpx/#history' -- httpx v`. The URL ends in `#history`
- **Versions long name.** Run `pjt-verify drive pypi-versions --offline --expect-exit 0 --expect-url 'https://pypi.org/project/httpx/#history' -- httpx versions`. Same URL
- **Pages exist.** Run `pjt-verify drive pypi-h-online --expect-exit 0 --expect-url https://pypi.org/project/httpx/ -- httpx h`. `http_status.txt` is `200`
- **Proof.** Run `pjt-verify report`. Every `pypi-*` label is `PASS`. The offline labels prove no PyPI API call happened, because a metadata destination fails under the same proxy, as `errors.md` shows

## Gotchas

- The package name is not checked against PyPI. `pjt no-such-package h` opens a 404 page and exits 0. That is current behavior, not a bug in the run
- `#` in the URL must be quoted in the shell, or `--expect-url` gets a truncated value in some shells
- The homepage URL ends in a slash. The versions URL has the slash before `#history`
