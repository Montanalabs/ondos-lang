# Eidos packages

Eidos has its own package manager, **`eidos-pkg`** — and, on brand, it is itself an
Eidos program compiled to a standalone native binary (`examples/pkg.eide` →
`eidos-pkg`). It supports **path** and **versioned/registry** dependencies with
**transitive resolution**, caret version selection, and conflict detection — the
resolver and semver logic are all written in Eidos.

## Manifest — `eidos.toml`

A **TOML subset** (the resolver reads it with a small line-oriented parser — quoted
strings, `[tables]`, and inline tables; no full TOML machinery):

```toml
name = "myapp"
version = "0.1.0"
description = "A short one-line summary"
author = "Montana Labs <info@montanalabs.ai>"
license = "Apache-2.0"
repository = "https://github.com/you/myapp"
keywords = ["agent", "injection-safe"]

[dependencies]
mathx = "1.2.0"                       # registry dep: ^1.2.0 (>=1.2.0, same major)
utils = { path = "../shared/utils" }  # path dep (vendored)
fastjson = { git = "<url>", rev = "<rev>" }  # git dep: clone <url>, checkout <rev>
```

> Named `eidos.toml` (not `eidos.pkg`) on purpose — `.pkg` collides with the macOS/iOS
> installer-package format. The manifest is plain text, so `.toml` is the honest label.

**Project fields** (`name`/`version` are required; the rest are optional metadata,
carried verbatim by `publish` and shown by `eidos info`):

- `name` / `version` — this project's identity.
- `description` — a one-line summary.
- `author` — pre-filled from `git config` by `eidos init`/`new`.
- `license` — e.g. `Apache-2.0` (the scaffold default).
- `repository` · `keywords` — optional.

**Dependencies** (in the `[dependencies]` table):

- `name = { path = "<dir>" }` — a **path dependency**: every `*.eide` file in `<dir>`.
- `name = "<X.Y.Z>"` — a **registry dependency**, caret-resolved: the highest available
  version with the same major that is `>= X.Y.Z`.
- `name = { git = "<url>", rev = "<rev>" }` — a **git dependency**: `git clone <url>` and
  `checkout <rev>`, then install its `*.eide` files (via the `runCmd` effect).

Unknown keys (and anything after `#`) are ignored, so the format stays forward-compatible.

## Commands

```
eidos-pkg new <name>       # create ./<name>/ and scaffold a project inside it
eidos-pkg init [name]      # scaffold a project in the current dir: eidos.toml + main.eide + .gitignore
eidos-pkg add <name> <ver> # add a dependency line to eidos.toml (also: add <name> path <dir> | git <url> <rev>)
eidos-pkg info       # print project metadata (name, version, author, license) + dependencies
eidos-pkg            # (= install) resolve + install deps into eidos_modules/ + eidos.lock
eidos-pkg publish    # copy this package's *.eide + manifest into $EIDOS_REGISTRY/<name>/<version>/
```

These are also the front half of the umbrella **`eidos`** CLI — `eidos new`, `eidos init`,
`eidos add`, `eidos install`, `eidos publish` (alongside `eidos check` / `build` / `run` /
`fmt` / `lint` / `doc`).

`init`/`new` is idempotent: it writes an `eidos.toml` (with `name`/`version` +
scaffolded metadata), an injection-safe starter `main.eide` (the canonical
`fetch → quarantined { extract } → privileged` pattern), and a `.gitignore` (ignoring
`eidos_modules/` and build output) — never clobbering files that already exist. `add`
inserts a dependency under `[dependencies]` if it isn't already present.

## Registry (local **or** hosted over HTTP)

`$EIDOS_REGISTRY` is the index — either a local directory (default
`~/.eidos/registry`) or an `http://…` URL. Both use the same layout, per package:

```
<registry>/<name>/index             # newline-separated available versions
<registry>/<name>/<version>.tar.gz  # a tarball of that version's *.eide + eidos.toml
<registry>/<name>/<version>/…        # (local only) the same files, unpacked
```

- **Local:** `eidos-pkg publish` writes all three (dir, tarball, index entry).
- **Hosted:** serve a published registry directory with any static file server
  (nginx, S3, GitHub Pages, …). Clients set
  `EIDOS_REGISTRY=https://…`; `eidos-pkg` fetches the index and version tarballs
  over HTTP (via `curl`, through the `runCmd` effect) and extracts them.

`eidos-pkg` resolves each registry dep against the index, and reads each installed
package's `eidos.toml` to install its dependencies **transitively** (deps-of-deps),
deduplicating by name. If a package is required at two incompatible majors it
reports a **conflict**; if no available version satisfies a request it reports
that too — and does not write a partial lockfile as success.

## Workflow

```
native-codegen/eidos-pkg              # install deps -> eidos_modules/ + eidos.lock
native-codegen/check   app.eide         # prove injection-safe (native checker)
native-codegen/eidosc  app.eide -o app  # compile to native (auto-resolves eidos_modules/)
./app                                 # run
```

- **`eidos_modules/`** — the installed dependency modules (like `node_modules`).
  `import mathx` in your program resolves to `eidos_modules/mathx.eide`.
- **`eidos.lock`** — the resolved set, regenerated on install:

  ```
  # eidos.lock (generated by eidos-pkg)
  mathx path vendor/mathx
  ```

The drivers are in `native-codegen/`: `eidos-pkg`, `check`, `eidosc`. Build them
once with `native-codegen/bootstrap.sh` (`cc` only).

## Capabilities

`eidos-pkg` is native and self-hosted, built on the runtime effects `readPath`,
`writeFile`, `listDir`, `makeDir`, `fileExists`, `getEnv`, and `runCmd`. It
supports:

- manifest parsing (`eidos.toml`);
- **path**, **versioned/registry**, and **git** dependencies;
- caret version resolution against a **file-based** or **HTTP-hosted** registry;
- **transitive** resolution (deps-of-deps) with de-duplication by name;
- **conflict** and no-satisfying-version detection (no partial lockfile on failure);
- `publish`, `eidos_modules/` install, and `eidos.lock` generation;
- integration so `check` and `eidosc` resolve installed packages automatically.

## Limitations

- **Publishing is local-first.** `publish` writes a registry *directory* that you
  then serve over HTTP; there is no direct push to a remote endpoint yet.
- **Semver is caret-only.** Pre-release tags, arbitrary ranges, and cross-package
  version unification are not yet supported — resolution is highest-compatible with
  a conflict report.
- **No integrity verification.** The lockfile does not yet record content hashes,
  so installs are not verified against a checksum.
