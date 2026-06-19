# LibMx.jl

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

Used by:
- **Mexicah** — compiles Julia → MEX (Julia is the callee); generated MEX wrappers
  call into these marshalers.
- **Unmex** — calls a MEX from Julia (Julia is the caller).

Everything here is kept `juliac --trim=safe` compatible, because Mexicah compiles
generated wrappers that depend on it.

## Test

```bash
# build the libmx stub so the :matlab-tagged marshaler tests run without MATLAB
cc -O2 -shared -fPIC -o test/matlab/libmx_stub/libmx_stub.so \
   test/matlab/libmx_stub/libmx_stub.c
julia --project=test test/runtests.jl
```
