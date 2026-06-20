# The canonical libmx/libmex **host**: a from-scratch implementation of the MATLAB C
# Matrix API (`mx*`/`mex*`), with no MathWorks headers/source. Two translation units:
#   * `cruntime/libmxhost.c`     — the C API, `setjmp`/`longjmp` error shim, interpreter
#     stubs, `_700/_730/_800` versioned aliases, live-array counter, and
#   * `cruntime/libmxhost_cpp.cpp` — MATLAB's C++ mxArray API (`matrix::detail::…` /
#     `mxArray_tag::…` mangled symbols), thin wrappers forwarding to the C functions, so
#     modern C++-compiled MEX link.
# One source of truth shared by: LibMx's and Mexicah's marshaler tests (as a MATLAB-free
# test double), and Unmex's runtime (the host a loaded MEX resolves its symbols against).

"""
    libmxhost_source() -> String

Absolute path to the canonical C host source (`libmxhost.c`) shipped with LibMx.
"""
libmxhost_source()::String = joinpath(pkgdir(@__MODULE__), "cruntime", "libmxhost.c")

"""
    libmxhost_cpp_source() -> String

Absolute path to the C++ mxArray-API layer (`libmxhost_cpp.cpp`).
"""
libmxhost_cpp_source()::String = joinpath(pkgdir(@__MODULE__), "cruntime", "libmxhost_cpp.cpp")

"""
    build_libmxhost(out; cc=auto, cxx=auto, soname=nothing) -> out

Compile the C host ([`libmxhost_source`](@ref)) and the C++ mxArray-API layer
([`libmxhost_cpp_source`](@ref)) and link them into the shared library at `out` (linked
with the C++ driver for `libstdc++`). Pass `soname` (e.g. `"libmx.so"`) to set the ELF
`DT_SONAME`, so a later `dlopen`'d MEX whose `DT_NEEDED` names that library is satisfied by
this already-loaded host (how Unmex loads real MATLAB-compiled MEX). Linux/`ld` only.
"""
function build_libmxhost(
        out::String;
        cc::Union{String, Nothing} = something(
            Sys.which("cc"), Sys.which("gcc"), Sys.which("clang"), Some(nothing),
        ),
        cxx::Union{String, Nothing} = something(
            Sys.which("g++"), Sys.which("c++"), Sys.which("clang++"), Some(nothing),
        ),
        soname::Union{String, Nothing} = nothing,
    )::String
    cc === nothing && error("LibMx: no C compiler (cc/gcc/clang) found on PATH")
    cxx === nothing && error("LibMx: no C++ compiler (g++/c++/clang++) found on PATH")
    mkpath(dirname(out))
    cobj = tempname() * ".o"
    cppobj = tempname() * ".o"
    try
        run(`$cc -O2 -fPIC -c $(libmxhost_source()) -o $cobj`)
        # -std=c++20: the C++ layer uses std::span / char8_t to match some MEX signatures.
        run(`$cxx -O2 -fPIC -std=c++20 -c $(libmxhost_cpp_source()) -o $cppobj`)
        sonameflag = soname === nothing ? `` : `-Wl,-soname,$soname`
        run(`$cxx -shared -fPIC $sonameflag -o $out $cobj $cppobj`)
    finally
        rm(cobj; force = true)
        rm(cppobj; force = true)
    end
    return out
end
