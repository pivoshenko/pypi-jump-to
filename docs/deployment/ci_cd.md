# CI/CD

This file owns the GitHub Actions workflows: what CI checks on each change and how a release is tagged and published to [PyPI](https://pypi.org). The local commands those workflows run, and the pull request gate, are in [`CONTRIBUTING.md`](../../CONTRIBUTING.md).

## Workflows

Workflows live in `.github/workflows`:

| Workflow | Trigger | What it does |
| --- | --- | --- |
| CI | Push to `main`, pull requests, `workflow_dispatch` | Runs the `ci-package`, `ci-leaks`, and `ci-workflows` jobs on `ubuntu-26.04-arm`. `ci-leaks` checks out the full history, installs [`just`](https://github.com/casey/just) and the pinned [betterleaks](https://github.com/betterleaks/betterleaks) release, verifies its SHA-256 and runs `just audit-leaks`. `ci-workflows` runs [zizmor](https://github.com/zizmorcore/zizmor) over the workflows. `ci-package` sets up just and Rust through `dtolnay/rust-toolchain@stable`, which cargo then overrides with the 1.96.0 pin from `rust-toolchain.toml`. It also sets up [cargo-deny](https://github.com/EmbarkStudios/cargo-deny), [uv](https://docs.astral.sh/uv) and a cached Cargo registry, then fetches dependencies, lints, audits and tests the package through the `*-package` recipes. There is no separate package audit job |
| Release | `workflow_dispatch` (optional `version` input) | Runs five chained jobs. `tag` on `ubuntu-26.04-arm` resolves the next version from the `version` input (must be `MAJOR.MINOR.PATCH`) or from the commit history via [git-cliff](https://github.com/orhun/git-cliff). It bumps the version in `Cargo.toml`, refreshes `Cargo.lock` and regenerates `CHANGELOG.md`, then commits and pushes `main` with the new tag and uploads the release notes as the `notes` artifact. `release`, `build-wheels` and `build-sdist` each need `tag` and run in parallel. `release` publishes the GitHub Release with those notes as its body. `build-wheels` builds release wheels with [maturin](https://github.com/PyO3/maturin) across `ubuntu-latest` (`x86_64`, `aarch64`), `macos-latest` (`x86_64`, `aarch64`) and `windows-latest` (`x64`), and uploads each as an artifact. `build-sdist` builds the source distribution on `ubuntu-26.04-arm`. `publish-pypi` needs all four and uploads the collected wheels and sdist to PyPI with uv trusted publishing |
