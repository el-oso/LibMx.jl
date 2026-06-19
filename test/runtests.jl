# Run with: julia --project=test test/runtests.jl
using Libdl
using LibMx
using ReTestItems

# On Linux, preload the libmx stub so :matlab-tagged marshaler tests run without a
# real MATLAB. With RTLD_GLOBAL the bare ccall(:mxGetScalar, ...) resolves to it.
if Sys.islinux()
    stub = joinpath(@__DIR__, "matlab", "libmx_stub", "libmx_stub.so")
    if isfile(stub)
        dlopen(stub, RTLD_GLOBAL | RTLD_NOW)
    end
end

const MATLAB_AVAILABLE = try
    ptr = cglobal(:mxGetScalar)
    ptr != C_NULL
catch
    false
end

runtests(
    ti -> !((!MATLAB_AVAILABLE) && (:matlab in ti.tags)),
    LibMx;
    testitem_timeout = 120,
    nworkers = 0,
)
