![banner](banner.png)

# ☀️ SOL - Spelis's Object Language

`sol` is a lightweight data serialization library written in C. It provides a simple, human-readable language for storing and exchanging structured data.

SOL supports C99, but is best used in C11+

Inspired by JSON, SOL keeps the familiar data model while offering a more relaxed syntax.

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

### JSON vs. SOL

JSON:
```json
{
    "string": "Hello, World!",
    "int": 123,
    "float": 12.34,
    "bool": true,
    "nil": null,
    "list": [
        "Hi",
        234,
        34.98
    ],
    "object": {
        "member": "I'm a member!"
    }
}
```

SOL:
```
{
    string "Hello, World!"
    int 123
    float = 12.34
    "bool": true
    nil null
    list [
        "Hi"
        234
        34.98
    ]
    object {
        member "I'm a member!"
    }
}
```

SOL offers several syntactic conveniences:

* **Optional assignment operators:** `key value` and `key = value` are both valid.

* **Optional commas:** Entries can be separated by whitespace or commas.

* **Flexible keys:** Object keys can be identifiers or quoted strings.

* **Trailing commas:** Commas are allowed where convenient.

* **Duplicate keys:** Duplicate keys are allowed, though they only make your life harder.

SOL can also read (at least most) JSON data. That's pretty neat.

## Compatibility

As mentioned, SOL supports C99, but the takeaway is that you lose:

* `sol_get_value`
* `sol_set_value`
* `sol_new_value`

They're not all that important.

## Installation

```sh
meson setup build --prefix=/usr
meson compile -C build
meson install -C build
```

Then use `#include <sol.h>` in your C files.

And `${pkg-config --cflags --libs sol}` in your compile command.

Examples get built in `build/examples/`

## [API Reference](https://git.spelis.li/Spelis/sol/wiki/API-Reference)

## License
MIT License
