# Branches and Pushes

TLOAT keeps a small branch model. All work goes through pull requests.

## Main branches

| Branch | Role |
| --- | --- |
| `main` | Stable. Only receives merges from `dev`. Tagged for releases. |
| `dev` | Integration branch for finished features. CI must be green. |

Never commit directly to `main`.

## Feature branches

Branch from `dev` using one of:

- `feature/<short-name>` — new functionality
- `fix/<short-name>` — bug fix
- `refactor/<short-name>` — cleanup with no behavior change
- `docs/<short-name>` — documentation only
- `ci/<short-name>` — build or CI changes

Use lowercase letters, digits and `-`. No spaces or underscores.
Keep names short and descriptive: `feature/graph-abi`, `fix/tensor-offset`.

Keep one logical change per branch. Rebase onto `dev` before opening a PR,
and do not push unrelated files.

## Commit messages

One concise subject line, lowercase imperative mood, no trailing period:

```
fix: restore CMake build and stub kernel frontend implementations
feat: add tensor stride ABI validation
docs: describe comment style
```

Allowed prefixes: `feat:`, `fix:`, `refactor:`, `test:`, `docs:`, `ci:`,
`build:`, `chore:`.

## Pushing and pull requests

1. Run locally before pushing:

   ```
   cmake -S . -B build -DTLOAT_BUILD_TESTS=ON
   cmake --build build -j 4
   ctest --test-dir build --output-on-failure
   clang-format --dry-run --Werror <changed c/c++ files>
   ```

2. Push only your feature branch:

   ```
   git push -u origin feature/<short-name>
   ```

3. Open a PR into `dev`. Describe what changed, why, and how it was tested.
   CI runs on every branch push and all PRs, and must pass before merge.

4. After `dev` passes CI, merge `dev` into `main` via PR. Create a GitHub
   release from `main` to publish assets through the CD workflow.

## Protected boundaries

Do not change the C ABI layout, function signatures, error codes, or symbol
names inside a feature PR without an explicit design decision recorded in the
PR description. Follow `docs/conventions/comment_style.md`.
