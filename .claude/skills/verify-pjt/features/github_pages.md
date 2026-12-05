# GitHub Pages

`g` opens the source repository from the package's PyPI metadata. `i`, `p`, `r` and `t` open the issues, pull requests, releases and tags pages of that repository. All five fetch `https://pypi.org/pypi/<package>/json` once and read `info.project_urls`.

## Sub-features

- `github-repo` opens the `Source` URL, or a github.com `Repository` or `Source Code` URL when `Source` is absent
- `github-paths` appends `/issues`, `/pulls`, `/releases` or `/tags` to a github.com repository URL after trimming `.git` and a trailing slash
- `github-non-github-source` opens a non-GitHub `Source` for `g`, but errors for `i`, `p`, `r` and `t`
- `github-missing` errors with `No GitHub repository found` when no usable key exists

## How to get to it (user POV)

- Run `pjt <package> g` or `pjt <package> github`
- Run `pjt <package> i` or `pjt <package> issues`
- Run `pjt <package> p` or `pjt <package> pull-requests`
- Run `pjt <package> r` or `pjt <package> releases`
- Run `pjt <package> t` or `pjt <package> tags`

## Driving it with pjt-verify

Preconditions:

- `pjt-verify doctor` exits 0 and reports pypi.org reachable
- `pjt-verify pypi httpx` shows a github.com `Source`. It was `https://github.com/encode/httpx` when this map was written. Call it `<src>` below, with any `.git` or trailing slash removed
- `pjt-verify pypi ruamel.yaml` shows a `Source` outside github.com, and `pjt-verify pypi inkex` shows only a gitlab.com `Repository`

- **Repository.** Run `pjt-verify drive gh-g --expect-exit 0 --expect-url <src> -- httpx g`. `http_status.txt` is `200`
- **Repository long name.** Run `pjt-verify drive gh-github --expect-exit 0 --expect-url <src> -- httpx github`. Same URL
- **Issues.** Run `pjt-verify drive gh-i --expect-exit 0 --expect-url <src>/issues -- httpx i`, then `gh-issues` with `-- httpx issues`
- **Pull requests.** Run `pjt-verify drive gh-p --expect-exit 0 --expect-url <src>/pulls -- httpx p`, then `gh-pull-requests` with `-- httpx pull-requests`. The path is `/pulls`, not `/pull-requests`
- **Releases.** Run `pjt-verify drive gh-r --expect-exit 0 --expect-url <src>/releases -- httpx r`, then `gh-releases` with `-- httpx releases`
- **Tags.** Run `pjt-verify drive gh-t --expect-exit 0 --expect-url <src>/tags -- httpx t`, then `gh-tags` with `-- httpx tags`
- **Non-GitHub Source for g.** Run `pjt-verify drive gh-g-sourceforge --expect-exit 0 --expect-url <ruamel Source> -- ruamel.yaml g`. `pjt` opens the SourceForge URL unchanged
- **Non-GitHub Source for a path.** Run `pjt-verify drive gh-i-sourceforge --expect-exit 1 --expect-no-open --expect-stderr 'No GitHub repository found' -- ruamel.yaml i`. Nothing opens
- **GitLab Repository only.** Run `pjt-verify drive gh-g-gitlab --expect-exit 1 --expect-no-open --expect-stderr 'No GitHub repository found' -- inkex g`. A `Repository` key counts only when it contains `github.com`
- **Proof.** Run `pjt-verify report`. Every `gh-*` label is `PASS`, and `evidence/<run>/pypi/` holds the three second views the expected URLs came from

## Gotchas

- `g` trusts any `Source` value without checking the domain. That is documented behavior in `AGENTS.md`, so a SourceForge or GitLab URL from `g` is a pass
- `Source` wins over `Repository` and `Source Code` even when it is not on github.com, so `i` errors for a package whose `Repository` is on GitHub but whose `Source` is not
- Key lookup is case-sensitive. A package with `source` in lowercase has no `Source` for `pjt`
- `http_status.txt` can be `429` when GitHub rate-limits anonymous requests. The opened URL is still the evidence, so retry the status check later instead of failing the journey
