# Eidos icon for the Material Icon Theme

This folder stages a submission to the popular
[**Material Icon Theme**](https://github.com/material-extensions/vscode-material-icon-theme)
so `.eide` files get a **native** icon that matches the size and placement of every
other language icon (Python, TypeScript, Rust, …). Material icons are the "official"
path — `contributes.languages.icon` in our own extension is only a *fallback* VS Code
shows when the active file-icon theme has no icon for the file type.

- [`eidos.svg`](eidos.svg) — the icon: a **vector** (no `<text>`) Greek epsilon ε in the
  Eidos teal `#4A9EAB`, 24×24 viewBox, per Material's icon spec.

## How to submit the PR

1. Fork + clone `material-extensions/vscode-material-icon-theme` and install deps
   (`pnpm install`). Read its `CONTRIBUTING.md`.
2. Copy `eidos.svg` into the theme's `icons/` folder.
3. Register the file icon — add an entry to `src/icons/fileIcons.ts`:

   ```ts
   { name: 'eidos', fileExtensions: ['eide'] },
   ```

   (Optionally also map the language id: `languageIds: ['eidos']`.)
4. Regenerate + validate: `pnpm run build` (or the repo's generate/check scripts),
   which rebuilds the manifest and runs the icon/SVGO checks.
5. Add a line to the changelog and open the PR.

Once merged, every Material Icon Theme user gets a correctly-sized, natively-placed
`.eide` icon — no fallback quirks.

## Meanwhile

Until that lands, our VS Code extension ships a language-icon **fallback**
(`editors/vscode/icons/eidos-mark-{light,dark}.svg`) — a clean, centered ε that VS Code
positions itself. It only appears for users whose file-icon theme lacks a `.eide` icon.
