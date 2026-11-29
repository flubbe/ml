# Simple header-only mathematics library

[![License](https://img.shields.io/github/license/flubbe/ml)](https://github.com/flubbe/ml/blob/main/LICENSE.txt)
[![Build Status](https://github.com/flubbe/ml/actions/workflows/ci.yml/badge.svg?branch=main)](https://github.com/flubbe/ml/actions)

## Description

A collection of mathematical classes and functions that I use. The library is mainly a learning tool.

The library contains:

- 2d/3d/4d float vector classes and a 4d float matrix class: `vec2, vec3, vec4, mat4x4`
- templated 2d vector class `tvec2<T>`
- planes and lines: `plane`, `line<T>` (with specializations for 3d and 4d lines `line3, line4`) and `create_line` for obtaining a line through two points
- special matrices, e.g. for projections, translation, scaling and rotation: namespace `matrices`
- convenient names for fixed-point types from the compositional numeric library (`fixed_t` for 15.16 signed fixed-point, `fixed_24_8_t` for signed 23.8 fixed-point and `fixed_28_4_t` for signed 27.4 fixed-point) and some utility functions (`integral_part`, `round`, `to_float` and `truncate_unchecked`)
- fixed-point 2d vector class using the compositional numeric library: `vec2_fixed`
- a fixed-point representation of the (closed) unit interval [0,1]: `fixed_32_t`
- linear interpolation for general types (`lerp`), clamp vector components to unit interval (`clamp_to_unit_interval`), number truncation (`truncate_unchecked`, only for positive numbers).

## Dependencies

By default, the main library header `ml/all.h` will also include some C++ math headers, some boost math headers and parts of the compositional numeric library (CNL).
This can is controlled by the switches `ML_NO_BOOST, ML_NO_CNL`.

The tests rely on the [Boost.Test](https://www.boost.org) framework.

## Setup

The project uses C++20.

As a header-only library, simpliy include:
```cpp
#include <ml/all.h>
```

## SIMD support

The library provides architecture-specific SIMD implementations:

- x86_64: SSE4.1
- ARM64: NEON

SIMD implementations are used by default on supported architectures. Define `ML_NO_SIMD` to 
disable SIMD implementations and use the scalar implementations instead.

## Vector component accessors

The library provides vector component accessors similar to GLSL-style swizzling (e.g. `v.xyxy()`).

These can be disabled by defining `ML_NO_SWIZZLE` before including `ml/all.h`.

## Building and running the tests

Configure and build the project:

```bash
cmake -B build
cmake --build build
```

Run the tests:

```bash
ctest --test-dir build
```

Test executables are placed in `bin/`.

## References and other libraries

- [Compositional Numeric Library](https://github.com/johnmcfarlane/cnl)
- [glm](https://github.com/g-truc/glm)
- [DirectXMath](https://github.com/microsoft/DirectXMath)
