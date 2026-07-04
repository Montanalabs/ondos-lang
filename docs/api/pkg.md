# examples/pkg

The Eidos package manager (`eidos-pkg`), written in Eidos. Resolves path,
versioned/registry, and git dependencies (with caret semver + transitive
resolution) into `eidos_modules/` and writes `eidos.lock`; also `publish`.
- **@requires** loadSource, writeFile — read manifests, write modules + lockfile
- **@effect** io — filesystem
- **@effect** net — fetches registry/git dependencies (curl/git via runCmd)

### `fn satisfies(avail, req)`

Caret compatibility: does `avail` satisfy a `^req` constraint (same major, and
`avail >= req`)?
- **@param** avail — an available version "X.Y.Z"
- **@param** req — the requested version "X.Y.Z"
- **@returns** — true if `avail` satisfies `^req`
- **@pure**

### `fn pick_version(vers, i, req, best)`

The highest available version satisfying `^req`, or "" if none.
- **@param** vers — the available versions
- **@param** req — the requested version
- **@param** best — the best match so far (start "")
- **@returns** — the resolved version, or ""
- **@pure**

### `fn parse_deps(lines, i, acc)`

Parse a manifest's `dep` lines into dependency records `{name, kind, val, rev}`.
- **@param** lines — the manifest split into lines
- **@param** acc — the accumulated dep records (start [])
- **@returns** — the list of dependency records
- **@pure**

### `fn install_deps(deps, i, st, registry)`

Transitively install a list of dependencies (DFS): resolve each (path / registry
version / git), copy its modules into `eidos_modules/`, dedup by name, detect
version conflicts, and recurse into each installed package's own `eidos.pkg`.
- **@param** deps — dependency records to install
- **@param** st — the running state `PkgSt(names, vers, lock, err)`
- **@param** registry — the registry path or http URL
- **@returns** — the final `PkgSt`
- **@requires** writeFile — installs modules
- **@effect** io, net — filesystem + registry/git fetches
