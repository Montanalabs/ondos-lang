# Getting Eidos recognized by GitHub (Linguist)

GitHub detects languages with [github/linguist](https://github.com/github/linguist).
It has no "Eidos" entry, and the `.do` extension is mapped to **Stata**, so today
Eidos source is labeled Stata. This directory is a **ready-to-submit** package that
adds Eidos to Linguist and disambiguates Eidos `.do` from Stata `.do`.

> **Adoption caveat.** Linguist only accepts a language that is *already in use* —
> its guideline is "used in hundreds of repositories." Submit this once Eidos has
> that footprint (and ideally after publishing the TextMate grammar as its own
> repo). Until then, keep it staged here.

## What to submit (a PR to github/linguist)

1. **`lib/linguist/languages.yml`** — add the block in [`languages.yml`](languages.yml)
   (entries are alphabetical). `language_id` must be unique; run
   `script/set-language-ids -f` in the linguist checkout to assign one.
2. **`lib/linguist/heuristics.yml`** — merge the `.do` disambiguation in
   [`heuristics.yml`](heuristics.yml). This is what routes a `.do` file to Eidos vs
   Stata by content (Eidos has very distinctive markers: `grant`, `quarantined`,
   `privileged`, `extract<…>`, `fetch<…>`).
3. **`samples/Eidos/`** — copy the files in [`samples/`](samples) into
   linguist's `samples/Eidos/`. Linguist requires representative samples; they also
   power the heuristic/classifier tests.
4. **Grammar** — `tm_scope: source.eidos` points at a TextMate grammar for syntax
   highlighting. Publish [`eidos.tmLanguage.json`](eidos.tmLanguage.json) (e.g. as
   `montanalabs/eidos-tmLanguage`) and add it as a submodule under linguist's
   `vendor/grammars/`, then run `script/list-grammars`. (If you'd rather ship
   without highlighting first, set `tm_scope: none`.)

## Verify locally in a linguist checkout

```sh
bundle exec rake test                      # includes heuristic + sample tests
bundle exec bin/github-linguist path/to/eidos-lang   # should report Eidos
```

## Alternative: use the `.eidos` extension

The language entry also claims `.eidos` (unclaimed upstream). Programs may use
`.eidos` to avoid the Stata collision entirely — no heuristic needed for those.
(Eidos's `import`/`loadSource` currently resolve `.do`; switching the primary
extension is a separate, invasive change in the toolchain.)
