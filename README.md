# Pandora Microbes

A tower defense game about the immune system. Instead of towers, you deploy white blood cells; the microbes don't
follow a fixed path, and they attack your cells.

**Play it in your browser: <https://sneyers.info/microbes/>** (click or tap; keyboard shortcuts are listed on the page).

Originally written in 2012–2013 for the [OpenPandora](https://en.wikipedia.org/wiki/Pandora_(computer)), a Linux
handheld, and entered in the DragonBox Coding Competition 2012/13. The background music consists of loops I recorded on
a Roland FP-7F digital piano.

More about the Pandora and these games: [Reopening Pandora’s box](https://sneyers.info/mock/en/pandora/), on my blog.

## What's in here

- [`original/`](original/): the original game as released for the Pandora (C++, SDL 1.2), with the code written by hand by me,
  Jon Sneyers, in 2012–2013. Prebuilt ARM binaries from the original package are left out.
- [`web/`](web/): the web port, which runs the same game code in the browser via Emscripten (WebAssembly) and the
  SDL2 ports. The web port was made in 2026 with the help of [Claude](https://claude.ai), following my instructions on
  how to adapt the controls to mouse, keyboard and touchscreen.

## Building the web version

Requires [Emscripten](https://emscripten.org/). Then:

```sh
web/build.sh
```

The result is in `web/out/`; serve that folder with any static web server.

The original package contains a few files whose names differ only in case (for example `bigA.png` and `biga.png`).
On a case-insensitive file system such as macOS, those can't live side by side, so the lower-case ones are kept in
`web/casefix/` and mapped back to their original paths by the build script. For the same reason, they are missing from
`original/`; you can find them in `web/casefix/`.

## License

The game was released under the GNU General Public License, version 3 (see [LICENSE](LICENSE)), and so is the web
port. The music is mine; the sound effects are by Askarus. Full credits are in
[`original/credits.txt`](original/credits.txt).
