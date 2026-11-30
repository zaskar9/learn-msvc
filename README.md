# Learn Visual C++ 1.0

An interactive course on writing Windows 3.1 applications with Microsoft Visual C++ 1.0 and MFC 2.0, for programmers who already know modern C++.

The site is published at <https://zaskar9.github.io/learn-msvc/>.

## Working on the site

The site is built with [Astro](https://astro.build/) and its documentation theme [Starlight](https://starlight.astro.build/). You need [Node.js](https://nodejs.org/) 22 or later.

```sh
npm install       # once, to fetch the dependencies
npm run dev       # live preview at http://localhost:4321/learn-msvc/
npm run build     # build the static site into dist/
```

## Where things are

| Path | Contents |
| --- | --- |
| `src/content/docs/` | The pages, written in MDX (Markdown with components). |
| `src/content/docs/lessons/` | One file per lesson. |
| `src/components/` | Interactive pieces: quiz, timeline, checklist, Windows 3.1 style window frame, build diagram. |
| `code/` | The program files of each lesson, one folder per lesson. |
| `scripts/make-disks.mjs` | Turns each folder in `code/` into a 1.44 MB floppy disk image in `public/disks/`. Runs automatically before `dev` and `build`. |
| `src/styles/retro.css` | Colours and the Windows 3.1 touches. |
| `astro.config.mjs` | Site settings and the sidebar. A new lesson must be added to the sidebar here. |
| `.github/workflows/deploy.yml` | Builds and publishes the site on every push to `main`. |

## Publishing

In the repository settings on GitHub, under **Pages**, set **Source** to **GitHub Actions**. After that, every push to `main` publishes the site.
