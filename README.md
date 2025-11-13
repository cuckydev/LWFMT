# LWFMT

A light-weight C++23 string formatter implementation, made for use on embedded systems.

This is still a work-in-progress, but the core functionality is implemented.

API is subject to change.

## Work in Progress

- Any sort of error handling is still needed, but not sure how to go about it yet.

- Floating point formatting is not yet implemented, and is not available on my current targets, and thus isn't currently high priority.

- Padding specifiers for numbers are not currently implemented.

- Other basic character types, right now only works with char.

## Features

- Fully constexpr.

- Simple C-like format strings.

- Templates are used instead of variadic arguments, ensuring data going in is interpreted as intended, and avoiding catastrophic failure due to mismatched format specifiers.

- No heap allocations.

- Minimal dependencies (only `<cstddef>` for `size_t` and `uintptr_t`).

## Goals

- Small code size.

- Simple to use.

## Format Specifiers

The currently supported format specifiers are:

- `%d` - Decimal (base 10) integer
- `%x` - Hexadecimal (base 16) integer
- `%o` - Octal (base 8) integer
- `%b` - Binary (base 2) integer
- `%s` - String
- `%c` - Character
- `%p` - Pointer (formatted as hexadecimal)
- `%%` - Literal percent sign

## Example Usage

```cpp
#include <LWFMT/LWFMT.h>

void Example()
{
	char buffer[128];
	
	LWFMT::Format(buffer, "Hello, %s!", "World"); // --> "Hello, World!"

	LWFMT::Format(buffer, "Dec: %d, Hex: %x", 1234, 1234); // --> "Dec: 1234, Hex: 4D2"

	LWFMT::Format(buffer, "Char: %c, Percent: %%", 'A'); // --> "Char: A, Percent: %"
}
```

## License
Licensed under the terms of the [Apache License, Version 2.0](https://www.apache.org/licenses/LICENSE-2.0).

Copyright 2025 Regan "CKDEV" Green
