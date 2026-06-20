# The canonical libmx/libmex **host** C source: a from-scratch implementation of the
# MATLAB C Matrix API (`mx*`/`mex*`), with no MathWorks headers/source. One source of
# truth shared by:
#   * LibMx's and Mexicah's marshaler tests (as a MATLAB-free test double), and
#   * Unmex's runtime (as the host a loaded MEX resolves its symbols against).
# It also carries Unmex's `setjmp`/`longjmp` error shim, the interpreter-only stubs, the
# `_730` large-array aliases, and a live-array counter (`mx_stub_live_count`) used by the
# leak-discipline regression test.

"""
    libmxhost_source() -> String

Absolute path to the canonical `libmxhost.c` source shipped with LibMx.
"""
libmxhost_source()::String = joinpath(pkgdir(@__MODULE__), "cruntime", "libmxhost.c")

"""
    build_libmxhost(out; cc=auto, soname=nothing) -> out

Compile [`libmxhost_source`](@ref) into the shared library at `out` (`cc -shared`).
Pass `soname` (e.g. `"libmx.so"`) to set the ELF `DT_SONAME`, so a later `dlopen`'d MEX
whose `DT_NEEDED` names that library is satisfied by this already-loaded host (how Unmex
loads real MATLAB-compiled MEX). Linux/`ld` only.
"""
function build_libmxhost(
        out::String;
        cc::Union{String, Nothing} = something(
            Sys.which("cc"), Sys.which("gcc"), Sys.which("clang"), Some(nothing),
        ),
        soname::Union{String, Nothing} = nothing,
    )::String
    cc === nothing && error("LibMx: no C compiler (cc/gcc/clang) found on PATH")
    mkpath(dirname(out))
    sonameflag = soname === nothing ? `` : `-Wl,-soname,$soname`
    run(`$cc -O2 -shared -fPIC $sonameflag -o $out $(libmxhost_source())`)
    return out
end
