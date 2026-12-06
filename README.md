# ![](sol.png) SOL - Spelis's Object Language

`sol` is a lightweight data serialization library written in C. It provides a simple, human-readable language for storing and exchanging structured data.

SOL supports C99, but is best used in C11+

Inspired by JSON, SOL keeps the familiar data model while offering a more relaxed syntax.

For more details, please read [Wiki](https://wiki.spelis.li/doku.php?id=projects:sol:start)

## The Language

SOL supports the following data types:

* `null`
* Booleans (`true`, `false`)
* Integers
* Floating-point numbers
* Strings
* Characters
* Arrays
* Objects

## Installation

```sh
meson setup build --prefix=/usr
meson compile -C build
meson install -C build
```

Then use `#include <sol.h>` in your C files.

And `${pkg-config --cflags --libs sol}` in your compile command.

Examples get built in `build/examples/`

## License
MIT License
