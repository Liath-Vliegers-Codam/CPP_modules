# C++ modules — my notes

1. [Fixed-point numbers (module 02)](#fixed-point-numbers-module-02)
2. [C++ casts (module 06)](#c-casts-module-06)

---

## Fixed-point numbers (module 02)

A fixed-point number is stored as an **integer** (`_rawBits`), but read as if there is a decimal point at a fixed position: the lowest bits are the fractional part. With **8 fractional bits**, `1.0` is stored as `1 << 8 = 256`.

This gives decimal numbers with fast integer arithmetic.

**Example:** `Fixed(5)` with 8 fractional bits:

```cpp
_rawBits = 5 << 8;   // 5 * 256 = 1280
```

`1280` in binary is `00000101 00000000`: the integer part `5` sits in the upper bits, and the lower 8 bits (the fractional part) are 0. So `1280` means `5.0`.

| Conversion | Code | What it does |
|---|---|---|
| int → fixed | `value << fractionalBits` | shift left to make room for the fractional bits |
| float → fixed | `roundf(value * (1 << fractionalBits))` | scale up by 256, then round to an integer |
| fixed → float | `(float)_rawBits / (1 << fractionalBits)` | scale down by 256 |
| fixed → int | `_rawBits >> fractionalBits` | shift right: drops the fractional part (`1280 >> 8 = 5`) |

The smallest step this format can represent is `1 / 256 ≈ 0.0039`, so floats like `1.234` are rounded to the nearest multiple of that.

---

## C++ casts (module 06)

| | `static_cast` | `dynamic_cast` | `reinterpret_cast` |
|---|---|---|---|
| **Purpose** | normal explicit conversion | safe downcast in a class hierarchy | reinterpret the raw bits / pointer |
| **Checked** | at compile time | at compile time **and** at runtime (RTTI) | barely |
| **Needs** | — | inheritance, and a base class with at least one `virtual` function | — |
| **On failure** | no signal | pointer: returns `NULL`; reference: throws `std::bad_cast` | no signal |
| **Cost** | none | a runtime type lookup | none |
| **Risk if misused** | medium | lowest | highest (easy undefined behaviour) |

### How the module uses them

- **ex00 (`ScalarConverter`):** `static_cast` between `char`, `int`, `float` and `double`. These conversions are well-defined, so an explicit `static_cast` is the right tool.
- **ex01 (`Serializer`):** `reinterpret_cast` turns a `Data*` into a `uintptr_t` and back. The pointer value is stored as an integer, and the data itself doesn't change.
- **ex02 (identify):** `dynamic_cast` checks at runtime whether a `Base*` or `Base&` is really an `A`, `B` or `C`.

### `static_cast`

For conversions that are logically valid:
- numbers: `static_cast<int>(3.14)` gives `3` (truncated);
- **upcasts** (`Derived*` → `Base*`);
- downcasts **only** when you're sure of the real type;
- `void*` back to the original pointer type.

It's fast, but if your assumption is wrong (an unsafe downcast), the result is wrong without any warning.

### `dynamic_cast`

For **downcasts** when you don't know the real type. The base class must be polymorphic:

```cpp
class Base { public: virtual ~Base() {} };
class Derived : public Base {};

Base	*b = new Derived();
Derived	*d = dynamic_cast<Derived *>(b);   // NULL if b isn't really a Derived
if (d)
	// it is a Derived
```

With references there's no "null reference", so a failed cast throws `std::bad_cast` instead; catch it with `try`/`catch`.

### `reinterpret_cast`

Tells the compiler to treat the bits as another type, without converting or checking anything. Use it only for low-level work, like pointer ↔ integer conversions:

```cpp
uintptr_t	raw = reinterpret_cast<uintptr_t>(ptr);
Data		*back = reinterpret_cast<Data *>(raw);
```

It compiles easily, but can cause undefined behaviour (alignment, aliasing, objects that no longer exist).

### Which one to use

1. A normal explicit conversion → `static_cast`.
2. A downcast where you're not sure of the real type → `dynamic_cast`.
3. Reinterpreting raw memory or a pointer on purpose → `reinterpret_cast`, carefully.

**Common mistakes:** `static_cast` for an uncertain downcast; `dynamic_cast` on a class without a `virtual` function; `reinterpret_cast` as a shortcut for a normal conversion; thinking code is safe because it compiles.
