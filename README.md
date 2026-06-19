# LibMx.jl

[![Build Status](https://github.com/el-oso/LibMx.jl/actions/workflows/CI.yml/badge.svg?branch=master)](https://github.com/el-oso/LibMx.jl/actions/workflows/CI.yml?query=branch%3Amaster)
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
# build the libmx stub so the :matlab-tagged marshaler tests run without MATLAB
cc -O2 -shared -fPIC -o test/matlab/libmx_stub/libmx_stub.so \
   test/matlab/libmx_stub/libmx_stub.c
julia --project=test test/runtests.jl
```

## License

MIT — see [LICENSE](LICENSE).

## Provenance & trademarks

This software is an independent, clean-room implementation of the publicly
documented MATLAB® C Matrix API — it contains no MathWorks headers, source, or
binaries. MATLAB and MEX are trademarks of The MathWorks, Inc.; this project is
not affiliated with, sponsored by, or endorsed by The MathWorks, Inc. See
[NOTICE](NOTICE) for details.
