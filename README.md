# Ariadne Symbolic

[![Format](https://github.com/ariadne-cps/symbolic/actions/workflows/format.yml/badge.svg)](https://github.com/ariadne-cps/symbolic/actions/workflows/format.yml)
[![macOS Status](https://github.com/ariadne-cps/symbolic/actions/workflows/macos.yml/badge.svg)](https://github.com/ariadne-cps/symbolic/actions/workflows/macos.yml)
[![Ubuntu Status](https://github.com/ariadne-cps/symbolic/actions/workflows/ubuntu.yml/badge.svg)](https://github.com/ariadne-cps/symbolic/actions/workflows/ubuntu.yml)
[![Windows Status](https://github.com/ariadne-cps/symbolic/actions/workflows/win.yml/badge.svg)](https://github.com/ariadne-cps/symbolic/actions/workflows/win.yml)
[![Sanitizers Status](https://github.com/ariadne-cps/symbolic/actions/workflows/sanitizers.yml/badge.svg)](https://github.com/ariadne-cps/symbolic/actions/workflows/sanitizers.yml)
[![Coverage Status](https://github.com/ariadne-cps/symbolic/actions/workflows/coverage.yml/badge.svg)](https://github.com/ariadne-cps/symbolic/actions/workflows/coverage.yml)
[![codecov](https://codecov.io/gh/ariadne-cps/symbolic/branch/main/graph/badge.svg)](https://codecov.io/gh/ariadne-cps/symbolic)

Ariadne Symbolic is the standalone C++20 symbolic-expression layer used by Ariadne. It provides named variables and spaces, expressions, valuations, assignments, conversions from symbolic descriptions to callable functions on top of Ariadne Function.
Although independently maintained and usable, this repository is also part of the [Ariadne repository structure](https://github.com/ariadne-cps/ariadne/blob/main/doc/structure.md).

## Layout

Public headers live under `include/symbolic`, implementations under `src`, C++ tests under `tests`, Python bindings and tests under `python`, and standalone examples under `tutorials`.

The umbrella header is `include/ariadne-symbolic.hpp`.

## Retained Function applications

`apply(f, arguments)` constructs a scalar or vector real expression holding
the original effective multivariate Function and a vector expression of its
arguments. It checks dimensions at construction. For example:

```cpp
RealVariable x("x"), y("y");
RealSpace space({x, y});
auto f = make_function(space, x*x + y);
auto e = apply(f, RealVectorExpression({y, x}));
auto g = make_function(space, e + 1);
```

Unlike `make_expression(f, space)`, which explicitly expands through Formula,
`apply` retains the function representation. `make_function` compiles
ordinary subexpressions through Formula and retained applications through
Function composition; identical applications share their intermediate vector
results in a compiled evaluation. Explicit `make_formula` expands applications
and can fail if a Function does not support Formula evaluation.

The direct application node exposes `is_application()`, `application_function`
and `application_argument`. It is not a Numeric operator: `has_operator()`
returns false, and `op()` throws for a direct application. Structural identity
requires the same Function handle and identical arguments; no semantic equality
of arbitrary functions is assumed. Independence and polynomial/affine tests
are conservative for opaque functions. Differentiation uses the Function's
derivative contract and the chain rule, and unsupported derivatives propagate
their existing errors. No ANN or Neural Function dependency is introduced.

Python provides the same explicit `RealVectorExpression` and `apply` API.

## Dependencies

Symbolic depends directly on:

- [ariadne-cps/function](https://github.com/ariadne-cps/function), included as a Git submodule.
- [ariadne-cps/build](https://github.com/ariadne-cps/build), used for shared build configuration.

Function supplies the lower Ariadne layers and their external dependencies.

## Build

```bash
git clone --recurse-submodules https://github.com/ariadne-cps/symbolic.git
cd symbolic
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel --target everything
ctest --test-dir build --output-on-failure
```

## Python bindings

When a compatible Python development environment is available, the standalone build produces `pyariadne` from the Function bindings plus the Symbolic bindings.

## Contribution guidelines

If you would like to contribute to Ariadne Symbolic, please contact the developer:

- Luca Geretti <luca.geretti@univr.it>
