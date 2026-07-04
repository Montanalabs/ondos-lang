#! The Eidos package manager (`eidos-pkg`), written in Eidos. Resolves path,
#! versioned/registry, and git dependencies (with caret semver + transitive
#! resolution) into `eidos_modules/` and writes `eidos.lock`; also `publish`.
#! @requires loadSource, writeFile — read manifests, write modules + lockfile
#! @effect io — filesystem
#! @effect net — fetches registry/git dependencies (curl/git via runCmd)

# pkg.do — the Eidos package manager, written in Eidos (compiled natively via
# eidosc). Increment 2: PATH deps + VERSIONED registry deps with caret semantics,
# transitive resolution (deps-of-deps), dedup, and conflict detection.
#
# Manifest `eidos.pkg` (line-based):
#     package <name> <version>
#     dep <name> path <dir>     # path dependency (vendored)
#     dep <name> <X.Y.Z>        # registry dependency, ^X.Y.Z (>=X.Y.Z, same major)
#
# Registry (file-based): $EIDOS_REGISTRY/<name>/<version>/  (its *.do files + its
# own eidos.pkg). Installs into eidos_modules/ and writes eidos.lock.
grant writeFile
grant emit

type PkgSt = PkgSt(names, vers, lock, err)

# --- tiny list helpers (pkg.do imports nothing) ---
fn has(xs, x, i) { if i >= len(xs) { return false } else { if xs[i] == x { return true } else { return has(xs, x, i + 1) } } }
fn idx_of(xs, x, i) { if i >= len(xs) { return 0 } else { if xs[i] == x { return i } else { return idx_of(xs, x, i + 1) } } }

# --- semver (numeric X.Y.Z) ---
fn digit_val(c) { return index_of("0123456789", c) }
fn s2i_loop(s, i, acc) { if i >= len(s) { return acc } else { return s2i_loop(s, i + 1, acc * 10 + digit_val(substring(s, i, i + 1))) } }
fn s2i(s) { return s2i_loop(s, 0, 0) }
fn part(v, k) { let p = split(v, ".")  if len(p) > k { return s2i(p[k]) } else { return 0 } }
fn cmp_i(a, b) { if a < b { return 0 } else { if a > b { return 2 } else { return 1 } } }   # 0 lt, 1 eq, 2 gt
fn ver_cmp(a, b) {
  let c0 = cmp_i(part(a, 0), part(b, 0))
  if c0 == 1 {
    let c1 = cmp_i(part(a, 1), part(b, 1))
    if c1 == 1 { return cmp_i(part(a, 2), part(b, 2)) } else { return c1 }
  } else { return c0 }
}
## Caret compatibility: does `avail` satisfy a `^req` constraint (same major, and
## `avail >= req`)?
## @param avail — an available version "X.Y.Z"
## @param req — the requested version "X.Y.Z"
## @returns — true if `avail` satisfies `^req`
## @pure
fn satisfies(avail, req) { if part(avail, 0) == part(req, 0) { return ver_cmp(avail, req) >= 1 } else { return false } }

## The highest available version satisfying `^req`, or "" if none.
## @param vers — the available versions
## @param req — the requested version
## @param best — the best match so far (start "")
## @returns — the resolved version, or ""
## @pure
fn pick_version(vers, i, req, best) {
  if i >= len(vers) { return best }
  else {
    let v = vers[i]
    if satisfies(v, req) {
      if best == "" { return pick_version(vers, i + 1, req, v) }
      else { if ver_cmp(v, best) == 2 { return pick_version(vers, i + 1, req, v) } else { return pick_version(vers, i + 1, req, best) } }
    } else { return pick_version(vers, i + 1, req, best) }
  }
}

# --- registry access: local directory OR remote HTTP (curl) ---
# A hosted registry serves, per package `<name>`:
#     <registry>/<name>/index            newline-separated available versions
#     <registry>/<name>/<version>.tar.gz a tarball of that version's *.do + eidos.pkg
# A local registry is a directory with the same layout (plus <name>/<version>/ dirs).
fn is_http(url) { return starts_with(url, "http") }
fn fetch_versions(registry, name) {
  if is_http(registry) { return split(trim(runCmd("curl -fsS " + registry + "/" + name + "/index")), "\n") }
  else {
    let idx = readPath(registry + "/" + name + "/index")
    if idx == "" { return listDir(registry + "/" + name) } else { return split(trim(idx), "\n") }
  }
}
# Ensure a resolved version's files are on disk; return the directory to read them from.
fn pkg_dir(registry, name, version) {
  if is_http(registry) {
    let stage = "eidos_modules/.stage/" + name
    runCmd("mkdir -p " + stage + " && curl -fsS -o " + stage + "/pkg.tgz " + registry + "/" + name + "/" + version + ".tar.gz && tar xzf " + stage + "/pkg.tgz -C " + stage)
    return stage
  } else { return registry + "/" + name + "/" + version }
}

# --- copy a package's *.do files into eidos_modules/ ---
fn copy_do(files, i, srcdir) {
  if i >= len(files) { return 0 }
  else {
    let fname = files[i]
    if ends_with(fname, ".do") { writeFile("eidos_modules/" + fname, readPath(srcdir + "/" + fname))  return copy_do(files, i + 1, srcdir) }
    else { return copy_do(files, i + 1, srcdir) }
  }
}

# --- manifest -> list of {name, kind, val, rev} dep records ---
#   dep <name> <X.Y.Z>          -> {kind:"ver",  val:version, rev:""}
#   dep <name> path <dir>       -> {kind:"path", val:dir,     rev:""}
#   dep <name> git <url> <rev>  -> {kind:"git",  val:url,     rev:rev}
fn mk_dep(toks) {
  if len(toks) >= 5 {
    if toks[2] == "git" { return {name: toks[1], kind: "git", val: toks[3], rev: toks[4]} }
    else { return {name: toks[1], kind: "path", val: toks[3], rev: ""} }
  } else {
    if len(toks) >= 4 {
      if toks[2] == "path" { return {name: toks[1], kind: "path", val: toks[3], rev: ""} }
      else { return {name: toks[1], kind: "ver", val: toks[2], rev: ""} }
    } else { return {name: toks[1], kind: "ver", val: toks[2], rev: ""} }
  }
}
## Parse a manifest's `dep` lines into dependency records `{name, kind, val, rev}`.
## @param lines — the manifest split into lines
## @param acc — the accumulated dep records (start [])
## @returns — the list of dependency records
## @pure
fn parse_deps(lines, i, acc) {
  if i >= len(lines) { return acc }
  else {
    let toks = split(trim(lines[i]), " ")
    if len(toks) >= 3 {
      if toks[0] == "dep" { return parse_deps(lines, i + 1, append(acc, mk_dep(toks))) }
      else { return parse_deps(lines, i + 1, acc) }
    } else { return parse_deps(lines, i + 1, acc) }
  }
}

# --- transitive install (DFS, threading PkgSt) ---
## Transitively install a list of dependencies (DFS): resolve each (path / registry
## version / git), copy its modules into `eidos_modules/`, dedup by name, detect
## version conflicts, and recurse into each installed package's own `eidos.pkg`.
## @param deps — dependency records to install
## @param st — the running state `PkgSt(names, vers, lock, err)`
## @param registry — the registry path or http URL
## @returns — the final `PkgSt`
## @requires writeFile — installs modules
## @effect io, net — filesystem + registry/git fetches
fn install_deps(deps, i, st, registry) {
  if i >= len(deps) { return st }
  else {
    match st {
      PkgSt(names, vers, lock, err) => {
        let d = deps[i]
        if has(names, d.name, 0) {
          let rv = vers[idx_of(names, d.name, 0)]
          if d.kind == "ver" {
            if rv == "path" { return install_deps(deps, i + 1, st, registry) }
            else {
              if satisfies(rv, d.val) { return install_deps(deps, i + 1, st, registry) }
              else { return install_deps(deps, i + 1, PkgSt(names, vers, lock, err + "conflict: " + d.name + " needs " + d.val + " but " + rv + " installed\n"), registry) }
            }
          } else { return install_deps(deps, i + 1, st, registry) }
        } else {
          if d.kind == "path" {
            copy_do(listDir(d.val), 0, d.val)
            let st2 = PkgSt(append(names, d.name), append(vers, "path"), lock + d.name + " path " + d.val + "\n", err)
            let st3 = install_deps(parse_deps(split(readPath(d.val + "/eidos.pkg"), "\n"), 0, []), 0, st2, registry)
            return install_deps(deps, i + 1, st3, registry)
          } else {
          if d.kind == "git" {
            let dest = "eidos_modules/.src/" + d.name
            runCmd("mkdir -p eidos_modules/.src && rm -rf " + dest + " && git clone -q " + d.val + " " + dest + " && git -C " + dest + " checkout -q " + d.rev)
            copy_do(listDir(dest), 0, dest)
            let st2 = PkgSt(append(names, d.name), append(vers, "git"), lock + d.name + " git " + d.val + " " + d.rev + "\n", err)
            let st3 = install_deps(parse_deps(split(readPath(dest + "/eidos.pkg"), "\n"), 0, []), 0, st2, registry)
            return install_deps(deps, i + 1, st3, registry)
          } else {
            let rv = pick_version(fetch_versions(registry, d.name), 0, d.val, "")
            if rv == "" {
              return install_deps(deps, i + 1, PkgSt(names, vers, lock, err + "no version of " + d.name + " satisfies " + d.val + "\n"), registry)
            } else {
              let vdir = pkg_dir(registry, d.name, rv)
              copy_do(listDir(vdir), 0, vdir)
              let st2 = PkgSt(append(names, d.name), append(vers, rv), lock + d.name + " " + rv + "\n", err)
              let st3 = install_deps(parse_deps(split(readPath(vdir + "/eidos.pkg"), "\n"), 0, []), 0, st2, registry)
              return install_deps(deps, i + 1, st3, registry)
            }
          }
          }
        }
      }
    }
  }
}

# --- publish: copy this package's *.do + manifest into the registry ---
fn find_package_line(lines, i) {
  if i >= len(lines) { return [] }
  else {
    let toks = split(trim(lines[i]), " ")
    if len(toks) >= 3 { if toks[0] == "package" { return toks } else { return find_package_line(lines, i + 1) } }
    else { return find_package_line(lines, i + 1) }
  }
}
fn copy_to(files, i, srcdir, destdir) {
  if i >= len(files) { return 0 }
  else {
    let f = files[i]
    if ends_with(f, ".do") { writeFile(destdir + "/" + f, readPath(srcdir + "/" + f))  return copy_to(files, i + 1, srcdir, destdir) }
    else { return copy_to(files, i + 1, srcdir, destdir) }
  }
}

# --- driver ---
let registry = getEnv("EIDOS_REGISTRY")
if getEnv("EIDOS_PKG_CMD") == "publish" {
  let pkg = find_package_line(split(readPath("eidos.pkg"), "\n"), 0)
  if len(pkg) >= 3 {
    let dest = registry + "/" + pkg[1] + "/" + pkg[2]
    runCmd("mkdir -p " + dest)
    copy_to(listDir("."), 0, ".", dest)
    writeFile(dest + "/eidos.pkg", readPath("eidos.pkg"))
    # also emit the HTTP-serveable form: a tarball + an index entry
    runCmd("cd " + dest + " && tar czf ../" + pkg[2] + ".tar.gz *.do eidos.pkg")
    let idxp = registry + "/" + pkg[1] + "/index"
    let cur = readPath(idxp)
    if contains(cur, pkg[2]) { writeFile(idxp, cur) } else { writeFile(idxp, cur + pkg[2] + "\n") }
    privileged { emit("eidos-pkg: published " + pkg[1] + " " + pkg[2] + " (dir + tarball + index)") }
  } else { privileged { emit("eidos-pkg: publish needs a 'package <name> <version>' line") } }
} else {
  let deps = parse_deps(split(readPath("eidos.pkg"), "\n"), 0, [])
  makeDir("eidos_modules")
  match install_deps(deps, 0, PkgSt([], [], "", ""), registry) {
    PkgSt(names, vers, lock, err) => {
      writeFile("eidos.lock", "# eidos.lock (generated by eidos-pkg)\n" + lock)
      privileged {
        if err == "" { emit("eidos-pkg: installed " + len(names) + " packages into eidos_modules/, wrote eidos.lock") }
        else { emit("eidos-pkg: ERRORS:\n" + err) }
      }
    }
  }
}
