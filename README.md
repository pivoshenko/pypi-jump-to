<p align="center">
  <a href="https://github.com/pivoshenko/pypi-jump-to">
    <picture>
      <source media="(prefers-color-scheme: dark)" srcset="https://raw.githubusercontent.com/pivoshenko/pypi-jump-to/main/assets/preview_readme_dark.svg" />
      <img alt="pypi-jump-to - Quick navigation tool for PyPI packages" src="https://raw.githubusercontent.com/pivoshenko/pypi-jump-to/main/assets/preview_readme_light.svg" width="640" />
    </picture>
  </a>
</p>

<p align="center">
  <a href="https://github.com/pivoshenko/pypi-jump-to/actions/workflows/ci.yaml"><img alt="CI" src="https://img.shields.io/github/actions/workflow/status/pivoshenko/pypi-jump-to/ci.yaml?style=flat-square&logo=github&logoColor=white&label=CI&color=0a6847"></a>
  <a href="https://pypi.org/project/pypi-jump-to"><img alt="PyPI" src="https://img.shields.io/pypi/v/pypi-jump-to?style=flat-square&logo=pypi&logoColor=white&color=4856cd&label=PyPI"></a>
  <a href="https://pypi.org/project/pypi-jump-to"><img alt="Python" src="https://img.shields.io/pypi/pyversions/pypi-jump-to?style=flat-square&logo=python&logoColor=white&color=f74c00&label=Python"></a>
  <a href="https://docs.astral.sh/ruff"><img alt="Ruff" src="https://img.shields.io/badge/Style-Ruff-d7ff64?style=flat-square&logo=ruff&logoColor=black"></a>
  <a href="https://github.com/pivoshenko/pypi-jump-to/blob/main/LICENSE"><img alt="License" src="https://img.shields.io/badge/License-MIT-0a6847?style=flat-square&logo=opensourceinitiative&logoColor=white"></a>
  <a href="https://stand-with-ukraine.pp.ua"><img alt="Stand with Ukraine" src="https://img.shields.io/badge/Stand_With-Ukraine-ffd700?style=flat-square&labelColor=0057b7"></a>
</p>

## Overview

`pypi-jump-to (pjt)` - a quick navigation tool for the PyPI packages. Save five seconds thousands of times by jumping straight to the right URL:

```shell
pjt <package> [destination]
```

### Features

`pjt` is a single Rust binary with no runtime dependencies. It builds the URL from the package name, or reads it from the package's PyPI metadata, and opens it in the default browser.

### Available Destinations

- `h` - PyPI project page (default)
- `c` - Changelog
- `d` - Documentation
- `g` - Source code page (GitHub)
- `i` - Issues page (GitHub)
- `p` - Pull requests page (GitHub)
- `r` - Releases page (GitHub)
- `t` - Tags page (GitHub)
- `v` - Version history page (PyPI)

Omitting the destination takes you to the package page on PyPI as if you used `h`.

## Installation

Install `pypi-jump-to` with [`uv`](https://docs.astral.sh/uv), `pipx`, or `pip`:

```shell
uv tool install pypi-jump-to

pipx install pypi-jump-to

pip install pypi-jump-to
```

## Usage

`pjt httpx` (no specified destination)

Opens https://pypi.org/project/httpx

`pjt fastapi d` (documentation)

Opens https://fastapi.tiangolo.com

`pjt pydantic r` (releases)

Opens https://github.com/samuelcolvin/pydantic/releases

## See Also

This project is inspired by the [`njt`](https://github.com/kachkaev/njt) tool for npm packages.
