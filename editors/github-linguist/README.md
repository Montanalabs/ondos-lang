# Adding Ondos to GitHub Linguist

[Linguist](https://github.com/github-linguist/linguist) is what GitHub uses to
detect a repository's language, drive syntax highlighting, and compute the
language bar. This directory holds everything needed to upstream **Ondos** —
except the one thing code can't manufacture: adoption.

## The criteria (from Linguist's `CONTRIBUTING.md`)

A new language is accepted only when **all** of these hold:

1. **Adoption — the real gate.** The extension must be *in use in at least 200
   unique `:user/:repo` repositories* on GitHub. A code-search link proving this
   is required in the PR. This is about breadth across the ecosystem, **not** how
   much code lives in one repo — one large repository does **not** qualify.
2. **An open-source highlighting grammar.** We have it: `editors/vscode/syntaxes/ondos.tmLanguage.json`
   (scopeName `source.ondos`, Apache-2.0). Upstream adds it as a `vendor/grammars`
   submodule and maps the scope in `grammars.yml`.
3. **Sample files** in `samples/Ondos/`. Copy a handful from the language repo `examples/` and the sibling `ondos-examples/` corpus, e.g.
   `examples/apps/` (e.g. `agent_safe.wave`, an app's `_safe.wave`).
4. **A `languages.yml` entry.** Ready in [`languages.yml`](./languages.yml).
5. **A unique, unambiguous extension.** `.wave` — no known collision.

## Status

| Criterion | State |
|-----------|-------|
| Grammar (tmLanguage, OSS) | ✅ `editors/vscode/syntaxes/ondos.tmLanguage.json` |
| `languages.yml` stanza | ✅ `editors/github-linguist/languages.yml` |
| Samples | ✅ available in `ondos-examples/` (copy into `samples/Ondos/` at PR time) |
| Unique extension `.wave` | ✅ |
| **200 unique repositories** | ⏳ **the only blocker** — tracked separately |

## When adoption is reached — the PR steps

1. Fork `github-linguist/linguist`.
2. Add the grammar repo as a submodule under `vendor/grammars/` and register its
   scope in `grammars.yml` (`bundle exec rake add_grammar[<url>]`).
3. Paste the [`languages.yml`](./languages.yml) block into `lib/linguist/languages.yml`
   (alphabetical order).
4. Copy sample `.wave` files into `samples/Ondos/`.
5. Run `bundle exec rake` and `script/update-ids` (assigns the canonical
   `language_id`), then `bundle exec rake test`.
6. Open the PR with the code-search link showing **≥200 unique repos** using `.wave`.

## Meanwhile — label *this* repo correctly today

You can't invent a new language name via `.gitattributes` (overrides must name a
language Linguist already knows). But you can keep this repo's language stats
honest — mark generated/vendored files so they don't skew the bar or hide the
hand-written Ondos source. See the repo-root `.gitattributes`.
