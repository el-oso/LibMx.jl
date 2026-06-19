# Run with: julia --project=test test/runtests.jl
using Libdl
using LibMx
using ReTestItems

# On Linux, build + preload the canonical libmx host (cruntime/libmxhost.c) so
# :matlab-tagged marshaler tests run without a real MATLAB. With RTLD_GLOBAL the bare
# ccall(:mxGetScalar, ...) resolves to it.
if Sys.islinux()
    host = LibMx.build_libmxhost(joinpath(@__DIR__, "libmxhost.so"))
    dlopen(host, RTLD_GLOBAL | RTLD_NOW)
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
