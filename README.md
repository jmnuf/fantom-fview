# Fantom File View

A small library for memory mapping a file in a cross-platform fashion relatively easily. I needed this for something that's, as of the writing of this, a big private project and desired to have it in a separate space.

## Name Origins
Originally planned to be called 「幻影調書」 (Gen'ei chōsho) (Phantom Dossier) but decided to pick a name that felt easy to find what would be the prefix and wasn't in Japanese for simplicity so I picked the initials of Final Fantasy V which I never played but heard it's good so you should try it if you like JRPGs, I'll get to it eventually (been saying this since 2017).

## Usage
Uses the [nob.h](https://github.com/tsoding/nob.h) build system (bs) so you must bootstrap the bs to then run the example program file.

```shell
$ cc -o nob nob.c
$ ./nob run nob
```
