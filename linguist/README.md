# Getting Eidos recognized by GitHub (Linguist)

GitHub detects languages with [github/linguist](https://github.com/github/linguist).
It has no "Eidos" entry, and the `.eide` extension is currently **unclaimed** by any
language, so today Eidos source is simply *uncounted* (the language bar shows the
repo's C and Shell). This directory is a **ready-to-submit** package that adds Eidos
to Linguist. Because `.eide` collides with nothing, no content heuristic is required —
the extension maps straight to Eidos.

> **Adoption caveat.** Linguist only accepts a language that is *already in use* —
> its guideline is "used in hundreds of repositories." Submit this once Eidos has
> that footprint (and ideally after publishing the TextMate grammar as its own
> repo). Until then, keep it staged here.

## What to submit (a PR to github/linguist)

1. **`lib/linguist/languages.yml`** — add the block in [`languages.yml`](languages.yml)
   (entries are alphabetical). It claims `.eide` (primary) and `.eidos` (long-form
   alias). `language_id` must be unique; run `script/set-language-ids -f` in the
   linguist checkout to assign one.
2. **`samples/Eidos/`** — copy the files in [`samples/`](samples) into
   linguist's `samples/Eidos/`. Linguist requires representative samples; they also
   power the classifier tests.
3. **Grammar** — `tm_scope: source.eidos` points at a TextMate grammar for syntax
   highlighting. Publish [`eidos.tmLanguage.json`](eidos.tmLanguage.json) (e.g. as
   `montanalabs/eidos-tmLanguage`) and add it as a submodule under linguist's
   `vendor/grammars/`, then run `script/list-grammars`. (If you'd rather ship
   without highlighting first, set `tm_scope: none`.)

## Verify locally in a linguist checkout

```sh
bundle exec rake test                      # sample + classifier tests
bundle exec bin/github-linguist path/to/eidos-lang   # should report Eidos
```

## Why `.eide` and not `.do`

Eidos originally used `.do`, which Linguist maps to **Stata**, so GitHub mislabeled
the repo as Stata. Rather than rely on a content heuristic to disambiguate every
`.do` file from Stata do-files, the toolchain moved to `.eide` — unclaimed upstream,
so there is no wrong language to fall back to and no heuristic to maintain. The
trade is that until this submission lands, `.eide` files are uncounted rather than
mislabeled.
