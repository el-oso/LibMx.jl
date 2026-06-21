# LibMx.jl

[![Build Status](https://github.com/el-oso/LibMx.jl/actions/workflows/CI.yml/badge.svg?branch=master)](https://github.com/el-oso/LibMx.jl/actions/workflows/CI.yml?query=branch%3Amaster)
[![Coverage](https://coveralls.io/repos/github/el-oso/LibMx.jl/badge.svg?branch=master)](https://coveralls.io/github/el-oso/LibMx.jl?branch=master)
[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](LICENSE)

The shared **mxArray FFI + marshaling core** for working with MATLAB `mxArray`s
from Julia. Extracted from [Mexicah](https://github.com/el-oso/Mexicah.jl) so it can
be shared with [Unmex](https://github.com/el-oso/Unmex.jl).

- **`api.jl`** — `ccall` wrappers for the MATLAB C Matrix API (`mx*`/`mex*`), with
  per-platform symbol resolution. No MATLAB headers required.
- **`marshaling.jl`** — per-Julia-type marshalers that convert Julia ↔ `mxArray`
  (`load` / `store!` / `create`), selected by `marshaler_for`.
- **`types.jl`** — `MxArray`, the `mxClassID` constants, `mex_ext`.
- **`contracts.jl`** — the `AbstractMexMarshaler` / `AbstractMexExportable`
  [TypeContracts](https://github.com/el-oso/TypeContracts.jl) interfaces.

Everything here is kept `juliac --trim=safe` compatible, because Mexicah compiles
generated wrappers that depend on it.

## Installation

LibMx is not registered; add it directly from GitHub:

```julia
pkg> add https://github.com/el-oso/LibMx.jl
```

## Used by

- **[Mexicah](https://github.com/el-oso/Mexicah.jl)** — compiles Julia → MEX (Julia
  is the callee); generated MEX wrappers call into these marshalers.
- **[Unmex](https://github.com/el-oso/Unmex.jl)** — calls a MEX from Julia (Julia is
  the caller).

## Testing

```bash
julia --project=test test/runtests.jl
```

`runtests.jl` builds and preloads the canonical libmx host (`cruntime/libmxhost.c`, via
`LibMx.build_libmxhost`) so the `:matlab`-tagged marshaler tests run without MATLAB.

## Design notes — evaluated alternatives

**FixedSizeArrays.jl as the marshaling array type — evaluated and rejected (2026-06).**
The `Array` ↔ `mxArray` marshaling deliberately stays on `Base.Array`. We evaluated
switching the contract to [FixedSizeArrays.jl](https://github.com/JuliaArrays/FixedSizeArrays.jl)
(motivation: a possibly smaller/cleaner `juliac --trim=safe` MEX, plus fixed-size semantics).
Findings, gated then confirmed with a full `build_mex` prototype (preserved on the unmerged
`spike/fsa` branches of LibMx and Mexicah):

- **Zero-copy works** — a `FixedSizeArray` can view a foreign pointer without copying via
  `unsafe_wrap(Memory{T}, ptr, dims)` + `FixedSizeArrays.new_fixed_size_array(mem, size)`.
- **It trims clean**, but the trimmed MEX is **~3% *larger*** (the package + its 3 micro-deps
  trim in), not smaller — a real `build_mex` of a Float64-matrix function was 2.063 MB (FSA)
  vs 2.008 MB (Array).
- **Runtime is at parity** (both are `Memory`-backed `DenseArray`s; the marshalers only
  wrap+copy, never resize, so Array's growth machinery is never pulled in).

So FixedSizeArrays is viable but buys no speed or size — only minor fixed-size semantics,
which doesn't justify a dependency in this trim-critical core. **Do not re-propose without a
new, measured reason.**

## License

MIT — see [LICENSE](LICENSE).

## Provenance & trademarks

This software is an independent, clean-room implementation of the publicly
documented MATLAB® C Matrix API — it contains no MathWorks headers, source, or
binaries. MATLAB and MEX are trademarks of The MathWorks, Inc.; this project is
not affiliated with, sponsored by, or endorsed by The MathWorks, Inc. See
[NOTICE](NOTICE) for details.
