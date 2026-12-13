# Changelog

All notable changes to this project will be documented in this file.

## [1.1.7] - 2026-12-13

### Build

- [deps] Bump dependencies
- Refresh dependencies
- Move to python 3.15
- [deps] Bump serde to 1.0.230 and serde_json to 1.0.157
- [just] Trim the justfile to the base recipe set
- [just] Scan git history for leaks with betterleaks
- [just] Keep update within compatible versions

### CI/CD

- [release] Publish from the prod environment
- [release] Install git-cliff from a checksummed archive
- [release] Push with a step-scoped token and pin fetched tools
- Pin third-party actions to commit SHAs
- Standardize workflow input descriptions
- Bump setup-uv to v10.4.2 and runners to the latest images
- [zizmor] Rename the config to zizmor.yaml
- Add betterleaks secret scan job
- [release] Use the runner rustup toolchain

### Design

- [assets] Match the social preview canvas to the other cards
- [assets] Add the social preview card

### Documentation

- [ci] Describe the hardened release workflow
- [readme] Drop the license badge and crop the banner
- Standardize contributing, docs, tool links and badges
- [readme] Standardize the badge row
- [readme] Crop the banner canvas to its content
- [readme] Serve a transparent banner that follows the GitHub theme
- [changelog] Put scopes in square brackets
- [readme] Center the badges under the social preview card
- [readme] Shrink the social preview card
- Tighten prose and fix stale lines in docs
- Document the audit-leaks recipe
- [agents] Add the verify-pjt skill

### Miscellaneous

- Drop comments from workflows and justfiles
- Format markdown with prettier
- [changelog] Put scopes in square brackets
- Match editorconfig blocks to the languages in the repo
- [editorconfig] Drop the python section
- [deps] Bump dependencies
- Align gitignore with github/gitignore templates

## [1.1.6] - 2026-11-28

### Build

- [just] Audit the whole repository with zizmor
- [just] Add workflow audit and cargo-deny recipes
- Pin toolchain and add lint and cargo-deny config
- [deps] Refresh cargo lockfile

### CI/CD

- Harden workflows and add zizmor audit

### Documentation

- Describe toolchain pin, audits and recipes

### Release

- V1.1.6

## [1.1.5] - 2026-11-20

### Build

- [justfile] Split recipes into package parts
- [deps] Upgrade cargo dependencies
- [deps] Sync uv.lock with pyproject.toml
- [justfile] Add an audit recipe for known dependency vulnerabilities
- [justfile] Build the whole cargo workspace
- Standardize just recipes
- [deps] Update dependencies

### CI/CD

- Fold audit into ci and standardize the release

### Documentation

- Describe the standardized recipes
- Move agent instructions from CLAUDE.md to AGENTS.md

### Release

- V1.1.5

## [1.1.4] - 2026-09-20

### Bug fixes

- Reject non-github.com source urls for github paths

### Build

- Raise python floor to 3.9 and add 3.14 classifier
- Pin local python version to 3.14
- Update dependencies
- Update dependencies
- Update dependencies
- [deps] Update dependencies
- [deps] Update dependencies

### CI/CD

- Pin setup-uv to v10.1.0
- Drop label sync in favor of terraform
- Publish to pypi via trusted publishing instead of a token
- Drop hashFiles guard; move .no-tests sentinel handling into justfile
- Flatten to one job per language
- Bump action versions to latest major
- Standardize workflow to per-language parallel pipelines on ubuntu-24.04-arm

### Documentation

- Use absolute raw url for logo
- Rewrite CLAUDE.md from scratch
- Regenerate CLAUDE.md and add AGENTS.md
- [release] Drop trusted publishing header comments
- Note that releases publish via trusted publishing
- Add pull request template
- Regenerate CLAUDE.md
- Document the module doc comment convention
- Normalize module and package doc comments
- Strip ai tells from docs, comments, and help text

### Miscellaneous

- [assets] Drop svg repo attribution comments
- Repository housekeeping
- Symlink AGENTS.md to CLAUDE.md
- Remove local pull request template
- [deps] Update locked dependencies
- [deps] Update Cargo.lock
- [deps] Update cc to 1.4.2
- Update dependency lockfile
- Add editorconfig
- [justfile] Standardize recipes to workspace vocabulary

### Refactor

- [justfile] Standardize recipe names and ordering

### Release

- V1.1.4

## [1.1.3] - 2026-05-31

### CI/CD

- [release] Use manylinux_2_28 image for wheel builds

### Release

- V1.1.3

## [1.1.2] - 2026-05-31

### CI/CD

- [release] Build manylinux wheels via maturin-action

### Release

- V1.1.2

## [1.1.1] - 2026-05-31

### Build

- Standardize tooling on libs conventions
- Update dev dependencies
- Update dev dependencies
- Update dev dependencies
- Update dev dependencies

### CI/CD

- [workflows] Align workflows with libs conventions

### Documentation

- Refresh project documentation

### Miscellaneous

- Add gitignore for rust artifacts and local files
- Drop legacy repo scaffolding

### Release

- V1.1.1

## [1.1.0] - 2026-03-29

### Bug fixes

- Update metadata

### Build

- Bump version to 1.1.0
- Update dependencies
- [deps] Bump actions/attest-build-provenance from 3 to 4
- [deps] Bump actions/download-artifact from 7 to 8
- [deps] Bump crazy-max/ghaction-github-labeler from 5 to 6
- [deps] Bump actions/upload-artifact from 6 to 7
- [deps] Bump time from 0.3.44 to 0.3.47
- [deps] Bump bytes from 1.10.1 to 1.11.1
- Update dev dependencies
- [deps] Bump serde_json from 1.0.148 to 1.0.149
- Update dev dependencies
- Update dev dependencies
- Update dev dependencies
- Update dev dependencies
- Update dependencies and versions in Cargo.lock and Cargo.toml
- Update dependencies
- Update dependencies
- Update dependencies
- Update dependencies
- Update dependencies
- Update dependencies
- [deps] Bump serde_json from 1.0.142 to 1.0.143
- Update dependencies
- Update dependencies
- Update dependencies
- Update dependencies
- [deps] Bump clap from 4.5.40 to 4.5.41
- Add maturin

### CI/CD

- Replace macos-13 with macos-latest runner
- Remove deprecated GitHub workflows and files
- Upgrade actions
- Update version of the Checkout action
- Upgrade upload-artifact action to v5 in release workflow
- Upgrade download-artifact action to v6 and adjust subject-path formatting
- Update actions version
- Update actions/checkout
- Disable cheker
- Enable ARM flags
- Add workflows

### Documentation

- Center align license badge in README
- Update license
- Remove outdated funding link and badge from README
- Update notes
- Update contributing guidelines

### Miscellaneous

- Update chore files
- Update .gitignore
- Initial commit

### Refactor

- Run linters
- Run linters
- Remove semantic release
- Improve metadata handling
- Update variable names

### Style

- Run formatters

### Testing

- Add core tests

