---
name: verify-pjt
description: Drive the real `pjt` CLI (pypi-jump-to) on macOS and prove which URL it hands to the browser, without opening one. Use to confirm a change to a destination, the PyPI metadata extractors, error messages or help output works in the built binary and not only in `cargo test`, or whenever asked to run, try or verify pjt.
---

# Verify pjt

`pjt <package> [destination]` resolves a URL and passes it to `/usr/bin/open`. The user-visible result is the URL the browser receives, plus stderr and the exit code when resolution fails. This skill runs the real binary with `/usr/bin/open` intercepted, so every drive records the exact URL without opening a browser tab.

All commands below run from the repo root. The helper is `.claude/skills/verify-pjt/bin/pjt-verify`, and `pjt-verify help` prints its usage.

## How the Interception Works

The `open` crate calls the absolute path `/usr/bin/open` on macOS, so a fake `open` on `PATH` is never used. `bin/open_shim.c` is a small dylib that `pjt-verify` injects with `DYLD_INSERT_LIBRARIES`. It writes the launcher argv to a log and runs `/usr/bin/true` in its place. It also writes a `loaded` line at startup. A drive with no `loaded` line fails, because the real launcher may have run and opened a browser.

macOS strips `DYLD_*` variables when exec passes through a SIP-protected binary such as `/usr/bin/env`, `/bin/sh`, `script` or `expect`. Never run `pjt` under the shim by hand through those. Use `pjt-verify drive`, which sets the variables on the `pjt` exec itself.

## Launch

```bash
RUN=$(.claude/skills/verify-pjt/bin/pjt-verify launch)
export PJT_VERIFY_RUN=$RUN
```

`launch` runs `cargo build --bin pjt`, copies `target/debug/pjt` into `target/verify-pjt/runs/<run>/`, compiles the shim next to it and writes a manifest with the git HEAD, a digest of `src/` and the Cargo files, and the binary hash. It prints only the run id on stdout. Cargo output goes to stderr. The copy freezes the build, so a later `cargo build` by another agent does not change what this run drives.

Shell state does not persist between tool calls. Put `PJT_VERIFY_RUN=<run>` in front of every later `pjt-verify` command.

`pjt` is a short-lived CLI, so there is no server to keep alive. Ready means `doctor` exits 0.

## Doctor

```bash
PJT_VERIFY_RUN=<run> .claude/skills/verify-pjt/bin/pjt-verify doctor
```

Doctor is read-only. It checks the platform, the frozen binary and its hash, that `src/` and the Cargo files are unchanged since launch, that `pjt --help` under the shim exits 0 with a `loaded` line and the `pypi-jump-to (pjt)` banner, and that pypi.org answers. A `FAIL` line exits 1. Do not drive that run. A stale-sources failure means you edited code after launch, so launch a new run. A pypi.org warning means only `--offline` journeys give meaningful results.

Run doctor first after launch and again whenever a result looks wrong.

## Drive

```bash
PJT_VERIFY_RUN=<run> .claude/skills/verify-pjt/bin/pjt-verify drive <label> [options] -- <pjt args...>
```

The arguments after `--` go to `pjt` unchanged, so `-- httpx g` runs `pjt httpx g`. The options are:

- `--expect-exit N` fails the verdict unless `pjt` exits with `N`
- `--expect-url URL` fails unless `pjt` handed exactly `URL` to the launcher
- `--expect-stdout TEXT` and `--expect-stderr TEXT` fail unless that stream contains `TEXT`
- `--expect-no-open` fails if `pjt` called the launcher at all, and allows exit 0 without a launcher call, as for `--help`
- `--offline` sets `HTTPS_PROXY`, `HTTP_PROXY` and `ALL_PROXY` to `http://127.0.0.1:9`, a closed port. `ureq` honors these variables, so every PyPI request fails with `Connection refused`

A drive also fails when the shim did not load, or when `pjt` exited 0 without calling the launcher and `--expect-no-open` was not given. The helper exits 0 on `PASS` and 1 on `FAIL`, and prints the verdict.

Do not hardcode expected URLs for metadata destinations. They come from the live `info.project_urls` on PyPI and change when a maintainer edits them. Take the expected value from a second view first:

```bash
PJT_VERIFY_RUN=<run> .claude/skills/verify-pjt/bin/pjt-verify pypi httpx
```

This saves `project_urls` and `home_page` to `evidence/<run>/pypi/httpx.json` and prints them. Only `h` and `v` have URLs fixed by the package name alone.

The journeys for each destination are in `features/`. Read `features/README.md` first.

## Evidence

Evidence goes to `target/verify-pjt/evidence/<run>/`, one folder per drive label:

- `command.txt` is the exact `pjt` command line, with the proxy variable when `--offline` was used
- `stdout.txt`, `stderr.txt` and `exit_code.txt` hold what `pjt` printed and returned
- `launcher.tsv` is the raw shim log. The `loaded` line comes first, then one line per launcher call with `/usr/bin/open`, `--` and the URL separated by tabs
- `opened_url.txt` holds the URL `pjt` handed to the browser, when there was one
- `http_status.txt` holds the final status of `curl -L` on that URL, recorded on online drives only
- `verdict.txt` has `PASS` or `FAIL`, a summary and the failed checks

`pypi/<package>.json` holds each second view, and `manifest` records which build the run drove. `pjt-verify report` lists every verdict in the run.

A proof meets these standards:

- It drives the frozen binary through its command line, never a library function or a unit test
- An opened URL is checked against the second view from `pjt-verify pypi`, not against a remembered value
- A failure proof shows the stderr text, exit code 1 and an empty launcher log apart from `loaded`. A usage error from clap exits 2
- A claim that a destination needs no network is proven with `--offline`, not inferred from the code
- `http_status.txt` shows the page exists. It does not show the URL is the right one, so it never replaces the second view

What the shim does not prove: the handoff from `/usr/bin/open` to the default browser, and the `Failed to open browser` error path. The shim always runs `/usr/bin/true`, so the launcher never fails. A run on Linux is also unproven. There the `open` crate looks up `xdg-open` on `PATH`, so a fake `xdg-open` that logs its argument would replace the dylib. If a change touches `open::that` or the error handling around it, say that those paths stayed unverified.

## Cleanup

```bash
PJT_VERIFY_RUN=<run> .claude/skills/verify-pjt/bin/pjt-verify cleanup
```

Cleanup deletes `target/verify-pjt/runs/<run>/`, which holds the frozen binary, the shim and the doctor log. It keeps `target/verify-pjt/evidence/<run>/` and prints that path, then exits 1 if the evidence folder is missing. Drives start no background processes, so there is nothing to kill. Clean up after every failed attempt as well.

`target/` is gitignored, so evidence never shows up in `git status`. `cargo clean` deletes it along with the rest of `target/`. Copy the evidence elsewhere first when it must outlive the build directory.

## Isolation

Runs do not share state. Each run has its own binary copy, shim and evidence folder, and `drive` refuses to overwrite an existing label. Two agents can drive in parallel, but they still share the working tree. If one agent edits `src/`, the other agent's `doctor` reports stale sources.
