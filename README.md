# ☀️ SOL - *S*pelis's *O*bject *L*anguage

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

Compile the libraries:
```sh
make libsol
```

Choose either `libsol.a` (static) or `libsol.so` (shared) from `build/`.

Copy `build/sol.h` into your project's include directory and link against the chosen library.

## Examples

You can build all examples automatically with:

```sh
make examples
```

And run them from `build/examples/`

## [API Reference](https://git.spelis.li/Spelis/sol/wiki/API-Reference)

## License
MIT License
