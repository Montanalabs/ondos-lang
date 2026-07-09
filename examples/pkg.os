#! The Ondos package manager (`ondos-pkg`), written in Ondos. Resolves path,
#! versioned/registry, and git dependencies (with caret semver + transitive
#! resolution) into `ondos_modules/` and writes `ondos.lock`; also `publish`.
#! @requires loadSource, writeFile — read manifests, write modules + lockfile
#! @effect io — filesystem
#! @effect net — fetches registry/git dependencies (curl/git via runCmd)

# pkg.os — the Ondos package manager, written in Ondos (compiled natively via
# ondosc). Increment 2: PATH deps + VERSIONED registry deps with caret semantics,
# transitive resolution (deps-of-deps), dedup, and conflict detection.
#
# Manifest `ondos.toml` (a TOML subset):
#     name = "<name>" ; version = "<x.y.z>" ; description/author/license/… metadata
#     [dependencies]
#     utils = { path = "<dir>" }   # path dependency (vendored)
#     mathx = "<X.Y.Z>"            # registry dependency, ^X.Y.Z (>=X.Y.Z, same major)
#
# Registry (file-based): $ONDOS_REGISTRY/<name>/<version>/  (its *.os files + its
# own ondos.toml). Installs into ondos_modules/ and writes ondos.lock.
grant writeFile
grant emit

type PkgSt = PkgSt(names, vers, lock, err)

# --- tiny list helpers (pkg.os imports nothing) ---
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
fn _pick_version(vers, i, req, best) {
  if i >= len(vers) { return best }
  else {
    let v = vers[i]
    if satisfies(v, req) {
      if best == "" { return _pick_version(vers, i + 1, req, v) }
      else { if ver_cmp(v, best) == 2 { return _pick_version(vers, i + 1, req, v) } else { return _pick_version(vers, i + 1, req, best) } }
    } else { return _pick_version(vers, i + 1, req, best) }
  }
}

# --- registry access: local directory OR remote HTTP (curl) ---
# A hosted registry serves, per package `<name>`:
#     <registry>/<name>/index            newline-separated available versions
#     <registry>/<name>/<version>.tar.gz a tarball of that version's *.os + ondos.toml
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
    let stage = "ondos_modules/.stage/" + name
    runCmd("mkdir -p " + stage + " && curl -fsS -o " + stage + "/pkg.tgz " + registry + "/" + name + "/" + version + ".tar.gz && tar xzf " + stage + "/pkg.tgz -C " + stage)
    return stage
  } else { return registry + "/" + name + "/" + version }
}

# --- copy a package's *.os files into ondos_modules/ ---
fn copy_do(files, i, srcdir) {
  if i >= len(files) { return 0 }
  else {
    let fname = files[i]
    if ends_with(fname, ".os") { writeFile("ondos_modules/" + fname, readPath(srcdir + "/" + fname))  return copy_do(files, i + 1, srcdir) }
    else { return copy_do(files, i + 1, srcdir) }
  }
}

# --- ondos.toml (a TOML subset): manifest -> dep records + metadata ----------
# Each line is blank, a `# comment`, a `[table]` header, or `key = value`. Values are
# quoted strings ("…") or inline tables ({ path = "…" } / { git = "…", rev = "…" }).
fn strip_quotes(s) {
  if len(s) >= 2 {
    if starts_with(s, "\"") and ends_with(s, "\"") { return substring(s, 1, len(s) - 1) } else { return s }
  } else { return s }
}
fn section_name(ln) { return trim(substring(ln, 1, len(ln) - 1)) }   # "[deps]" -> "deps"
fn inline_get(parts, i, key) {
  if i >= len(parts) { return "" }
  else {
    let idx = index_of(parts[i], "=")
    if idx >= 0 {
      if trim(substring(parts[i], 0, idx)) == key { return strip_quotes(trim(substring(parts[i], idx + 1, len(parts[i])))) }
      else { return inline_get(parts, i + 1, key) }
    } else { return inline_get(parts, i + 1, key) }
  }
}
# `name = "1.2.0"` -> ver dep; `name = { path=".." }` / `{ git="..", rev=".." }`.
fn parse_dep_line(ln) {
  let idx = index_of(ln, "=")
  let name = trim(substring(ln, 0, idx))
  let val = trim(substring(ln, idx + 1, len(ln)))
  if starts_with(val, "{") {
    let parts = split(substring(val, 1, len(val) - 1), ",")
    let p = inline_get(parts, 0, "path")
    if p != "" { return {name: name, kind: "path", val: p, rev: ""} }
    else { return {name: name, kind: "git", val: inline_get(parts, 0, "git"), rev: inline_get(parts, 0, "rev")} }
  } else { return {name: name, kind: "ver", val: strip_quotes(val), rev: ""} }
}
fn parse_deps_toml(lines, i, section, acc) {
  if i >= len(lines) { return acc }
  else {
    let ln = trim(lines[i])
    if ln == "" { return parse_deps_toml(lines, i + 1, section, acc) }
    else {
      if starts_with(ln, "#") { return parse_deps_toml(lines, i + 1, section, acc) }
      else {
        if starts_with(ln, "[") { return parse_deps_toml(lines, i + 1, section_name(ln), acc) }
        else {
          if section == "dependencies" { return parse_deps_toml(lines, i + 1, section, append(acc, parse_dep_line(ln))) }
          else { return parse_deps_toml(lines, i + 1, section, acc) }
        }
      }
    }
  }
}
## Parse a manifest's [dependencies] table into records `{name, kind, val, rev}`.
## @param lines — the manifest split into lines
## @param acc — the accumulated dep records (start [])
## @returns — the list of dependency records
## @pure
fn _parse_deps(lines, i, acc) { return parse_deps_toml(lines, i, "", acc) }
# Read a top-level `key = value` metadata field (stops at the first [table]).
fn field_toml(lines, i, key) {
  if i >= len(lines) { return "" }
  else {
    let ln = trim(lines[i])
    if starts_with(ln, "[") { return "" }
    else {
      if ln == "" { return field_toml(lines, i + 1, key) }
      else {
        if starts_with(ln, "#") { return field_toml(lines, i + 1, key) }
        else {
          let idx = index_of(ln, "=")
          if idx >= 0 {
            if trim(substring(ln, 0, idx)) == key { return strip_quotes(trim(substring(ln, idx + 1, len(ln)))) }
            else { return field_toml(lines, i + 1, key) }
          } else { return field_toml(lines, i + 1, key) }
        }
      }
    }
  }
}
# Format a dep spec ("x 1.2.0" | "x path <dir>" | "x git <url> <rev>") as a TOML line.
fn toml_dep(spec) {
  let toks = split(trim(spec), " ")
  if len(toks) >= 3 {
    if toks[1] == "path" { return toks[0] + " = { path = \"" + toks[2] + "\" }" }
    else {
      if toks[1] == "git" {
        if len(toks) >= 4 { return toks[0] + " = { git = \"" + toks[2] + "\", rev = \"" + toks[3] + "\" }" }
        else { return toks[0] + " = { git = \"" + toks[2] + "\" }" }
      } else { return toks[0] + " = \"" + toks[1] + "\"" }
    }
  } else {
    if len(toks) >= 2 { return toks[0] + " = \"" + toks[1] + "\"" } else { return toks[0] + " = \"\"" }
  }
}

# --- transitive install (DFS, threading PkgSt) ---
## Transitively install a list of dependencies (DFS): resolve each (path / registry
## version / git), copy its modules into `ondos_modules/`, dedup by name, detect
## version conflicts, and recurse into each installed package's own `ondos.toml`.
## @param deps — dependency records to install
## @param st — the running state `PkgSt(names, vers, lock, err)`
## @param registry — the registry path or http URL
## @returns — the final `PkgSt`
## @requires writeFile — installs modules
## @effect io, net — filesystem + registry/git fetches
fn _install_deps(deps, i, st, registry) {
  if i >= len(deps) { return st }
  else {
    match st {
      PkgSt(names, vers, lock, err) => {
        let d = deps[i]
        if has(names, d.name, 0) {
          let rv = vers[idx_of(names, d.name, 0)]
          if d.kind == "ver" {
            if rv == "path" { return _install_deps(deps, i + 1, st, registry) }
            else {
              if satisfies(rv, d.val) { return _install_deps(deps, i + 1, st, registry) }
              else { return _install_deps(deps, i + 1, PkgSt(names, vers, lock, err + "conflict: " + d.name + " needs " + d.val + " but " + rv + " installed\n"), registry) }
            }
          } else { return _install_deps(deps, i + 1, st, registry) }
        } else {
          if d.kind == "path" {
            copy_do(listDir(d.val), 0, d.val)
            let st2 = PkgSt(append(names, d.name), append(vers, "path"), lock + d.name + " path " + d.val + "\n", err)
            let st3 = _install_deps(_parse_deps(split(readPath(d.val + "/ondos.toml"), "\n"), 0, []), 0, st2, registry)
            return _install_deps(deps, i + 1, st3, registry)
          } else {
          if d.kind == "git" {
            let dest = "ondos_modules/.src/" + d.name
            runCmd("mkdir -p ondos_modules/.src && rm -rf " + dest + " && git clone -q " + d.val + " " + dest + " && git -C " + dest + " checkout -q " + d.rev)
            copy_do(listDir(dest), 0, dest)
            let st2 = PkgSt(append(names, d.name), append(vers, "git"), lock + d.name + " git " + d.val + " " + d.rev + "\n", err)
            let st3 = _install_deps(_parse_deps(split(readPath(dest + "/ondos.toml"), "\n"), 0, []), 0, st2, registry)
            return _install_deps(deps, i + 1, st3, registry)
          } else {
            let rv = _pick_version(fetch_versions(registry, d.name), 0, d.val, "")
            if rv == "" {
              return _install_deps(deps, i + 1, PkgSt(names, vers, lock, err + "no version of " + d.name + " satisfies " + d.val + "\n"), registry)
            } else {
              let vdir = pkg_dir(registry, d.name, rv)
              copy_do(listDir(vdir), 0, vdir)
              let st2 = PkgSt(append(names, d.name), append(vers, rv), lock + d.name + " " + rv + "\n", err)
              let st3 = _install_deps(_parse_deps(split(readPath(vdir + "/ondos.toml"), "\n"), 0, []), 0, st2, registry)
              return _install_deps(deps, i + 1, st3, registry)
            }
          }
          }
        }
      }
    }
  }
}

# --- publish: copy this package's *.os + manifest into the registry ---
fn copy_to(files, i, srcdir, destdir) {
  if i >= len(files) { return 0 }
  else {
    let f = files[i]
    if ends_with(f, ".os") { writeFile(destdir + "/" + f, readPath(srcdir + "/" + f))  return copy_to(files, i + 1, srcdir, destdir) }
    else { return copy_to(files, i + 1, srcdir, destdir) }
  }
}

# --- init: scaffold a new project (idempotent; never clobbers existing files) ---
fn author_or_default(a) { if a == "" { return "Your Name <you@example.com>" } else { return a } }
fn starter_manifest(name, author) {
  return "name = \"" + name + "\"\n"
       + "version = \"0.1.0\"\n"
       + "description = \"A new injection-safe Ondos project\"\n"
       + "author = \"" + author_or_default(author) + "\"\n"
       + "license = \"Apache-2.0\"\n"
       + "# repository = \"https://github.com/you/" + name + "\"\n"
       + "# keywords = [\"agent\", \"injection-safe\"]\n"
       + "\n"
       + "[dependencies]\n"
       + "# add with `ondos add <name> <version>`, e.g.:\n"
       + "#   mathx = \"1.2.0\"\n"
       + "#   utils = { path = \"../utils\" }\n"
}
fn info_line(lines, key, label) {
  let v = field_toml(lines, 0, key)
  if v == "" { return "" } else { return "\n  " + label + " " + v }
}
fn dep_one(d) {
  if d.kind == "path" { return d.name + " (path " + d.val + ")" }
  else { if d.kind == "git" { return d.name + " (git " + d.val + ")" } else { return d.name + " ^" + d.val } }
}
fn dep_join(deps, i) {
  if i >= len(deps) { return "" }
  else { if i == len(deps) - 1 { return dep_one(deps[i]) } else { return dep_one(deps[i]) + ", " + dep_join(deps, i + 1) } }
}
fn dep_lines(deps) { if len(deps) == 0 { return "" } else { return "\n  dependencies " + dep_join(deps, 0) } }
fn starter_main(name) {
  return "#! " + name + " — a new injection-safe Ondos program. Untrusted input can only\n"
       + "#! ever become one of a fixed set of commands before it reaches a privileged action.\n"
       + "grant run\n"
       + "type Command = Start | Stop | Status\n"
       + "\n"
       + "let input = fetch<web>                              # UNTRUSTED input — tainted\n"
       + "quarantined { let cmd = extract<Command>(input) }  # the trust boundary\n"
       + "privileged { run(cmd) }                            # act on the trusted command only\n"
}
fn starter_gitignore() { return "ondos_modules/\n" + "a.out\n" + "*.o\n" }
fn write_new(path, content) {
  if readPath(path) == "" { writeFile(path, content)  return 1 } else { return 0 }
}

# --- driver ---
let registry = getEnv("ONDOS_REGISTRY")
let cmd = getEnv("ONDOS_PKG_CMD")
if cmd == "init" {
  let name = getEnv("ONDOS_PKG_NAME")
  if readPath("ondos.toml") == "" {
    writeFile("ondos.toml", starter_manifest(name, getEnv("ONDOS_PKG_AUTHOR")))
    write_new("main.os", starter_main(name))
    write_new(".gitignore", starter_gitignore())
    privileged { emit("ondos-pkg: initialized project '" + name + "' — wrote ondos.toml, main.os, .gitignore") }
  } else { privileged { emit("ondos-pkg: ondos.toml already exists here — leaving the project untouched") } }
} else {
if cmd == "add" {
  let cur = readPath("ondos.toml")
  let spec = getEnv("ONDOS_PKG_ADD")
  let dname = split(trim(spec), " ")[0]
  let dep = toml_dep(spec)
  if cur == "" { privileged { emit("ondos-pkg: no ondos.toml here — run `ondos init` first") } }
  else {
    if contains(cur, "\n" + dname + " =") { privileged { emit("ondos-pkg: already present: " + dname) } }
    else {
      if contains(cur, "[dependencies]") { writeFile("ondos.toml", cur + dep + "\n") }
      else { writeFile("ondos.toml", cur + "\n[dependencies]\n" + dep + "\n") }
      privileged { emit("ondos-pkg: added dependency: " + dep + " (run `ondos install` to fetch it)") }
    }
  }
} else {
if cmd == "info" {
  let lines = split(readPath("ondos.toml"), "\n")
  let nm = field_toml(lines, 0, "name")
  if nm != "" {
    let deps = _parse_deps(lines, 0, [])
    privileged {
      emit(nm + " " + field_toml(lines, 0, "version")
        + info_line(lines, "description", "description")
        + info_line(lines, "author", "author     ")
        + info_line(lines, "license", "license    ")
        + info_line(lines, "repository", "repository ")
        + info_line(lines, "keywords", "keywords   ")
        + dep_lines(deps))
    }
  } else { privileged { emit("ondos-pkg: no 'name' field in ondos.toml") } }
} else {
if getEnv("ONDOS_PKG_CMD") == "publish" {
  let lines = split(readPath("ondos.toml"), "\n")
  let pname = field_toml(lines, 0, "name")
  let pver = field_toml(lines, 0, "version")
  if pname != "" and pver != "" {
    let dest = registry + "/" + pname + "/" + pver
    runCmd("mkdir -p " + dest)
    copy_to(listDir("."), 0, ".", dest)
    writeFile(dest + "/ondos.toml", readPath("ondos.toml"))
    # also emit the HTTP-serveable form: a tarball + an index entry
    runCmd("cd " + dest + " && tar czf ../" + pver + ".tar.gz *.os ondos.toml")
    let idxp = registry + "/" + pname + "/index"
    let cur = readPath(idxp)
    if contains(cur, pver) { writeFile(idxp, cur) } else { writeFile(idxp, cur + pver + "\n") }
    privileged { emit("ondos-pkg: published " + pname + " " + pver + " (dir + tarball + index)") }
  } else { privileged { emit("ondos-pkg: publish needs 'name' and 'version' fields") } }
} else {
  let deps = _parse_deps(split(readPath("ondos.toml"), "\n"), 0, [])
  makeDir("ondos_modules")
  match _install_deps(deps, 0, PkgSt([], [], "", ""), registry) {
    PkgSt(names, vers, lock, err) => {
      writeFile("ondos.lock", "# ondos.lock (generated by ondos-pkg)\n" + lock)
      privileged {
        if err == "" { emit("ondos-pkg: installed " + len(names) + " packages into ondos_modules/, wrote ondos.lock") }
        else { emit("ondos-pkg: ERRORS:\n" + err) }
      }
    }
  }
}
}
}
}
