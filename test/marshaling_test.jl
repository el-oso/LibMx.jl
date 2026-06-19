@testitem "marshaler_for returns correct marshaler type" begin
    using LibMx, Test
    @test LibMx.marshaler_for(Float64) isa LibMx.Float64Marshaler
    @test LibMx.marshaler_for(Vector{Float64}) isa LibMx.VectorFloat64Marshaler
    @test LibMx.marshaler_for(Matrix{Float64}) isa LibMx.MatrixFloat64Marshaler
    @test LibMx.marshaler_for(Int32) isa LibMx.Int32Marshaler
    @test LibMx.marshaler_for(Int64) isa LibMx.Int64Marshaler
    @test LibMx.marshaler_for(Bool) isa LibMx.BoolMarshaler
    import SparseArrays: SparseMatrixCSC
    @test LibMx.marshaler_for(SparseMatrixCSC{Float64, Int}) isa LibMx.SparseFloat64Marshaler
end

@testitem "marshaler_for: non-Float64 sparse" begin
    using LibMx, Test, SparseArrays
    @test LibMx.marshaler_for(SparseMatrixCSC{ComplexF64, Int}) isa
        LibMx.SparseComplexF64Marshaler
    @test LibMx.marshaler_for(SparseMatrixCSC{Bool, Int}) isa LibMx.SparseLogicalMarshaler
    @test LibMx.mx_class_id(LibMx.SparseComplexF64Marshaler()) == LibMx.mxDOUBLE_CLASS
    @test LibMx.mx_class_id(LibMx.SparseLogicalMarshaler()) == LibMx.mxLOGICAL_CLASS
end

@testitem "marshaler_for errors on unsupported type" begin
    using LibMx, Test
    @test_throws ErrorException LibMx.marshaler_for(Complex{Int32})
    @test_throws ErrorException LibMx.marshaler_for(AbstractVector)
end

@testitem "mx_class_id returns Cint for all marshalers" begin
    using LibMx, Test
    @test LibMx.mx_class_id(LibMx.Float64Marshaler()) isa Cint
    @test LibMx.mx_class_id(LibMx.VectorFloat64Marshaler()) isa Cint
    @test LibMx.mx_class_id(LibMx.MatrixFloat64Marshaler()) isa Cint
    @test LibMx.mx_class_id(LibMx.Int32Marshaler()) isa Cint
    @test LibMx.mx_class_id(LibMx.Int64Marshaler()) isa Cint
    @test LibMx.mx_class_id(LibMx.BoolMarshaler()) == LibMx.mxLOGICAL_CLASS
    @test LibMx.mx_class_id(LibMx.SparseFloat64Marshaler()) isa Cint
    @test LibMx.mx_class_id(LibMx.ComplexFloat64Marshaler()) isa Cint
end

@testitem "marshaler_for: extended numeric scalars" begin
    using LibMx, Test
    @test LibMx.marshaler_for(Float32) isa LibMx.Float32Marshaler
    @test LibMx.marshaler_for(Int8) isa LibMx.Int8Marshaler
    @test LibMx.marshaler_for(Int16) isa LibMx.Int16Marshaler
    @test LibMx.marshaler_for(UInt8) isa LibMx.UInt8Marshaler
    @test LibMx.marshaler_for(UInt16) isa LibMx.UInt16Marshaler
    @test LibMx.marshaler_for(UInt32) isa LibMx.UInt32Marshaler
    @test LibMx.mx_class_id(LibMx.Float32Marshaler()) == LibMx.mxSINGLE_CLASS
    @test LibMx.mx_class_id(LibMx.UInt8Marshaler()) == LibMx.mxUINT8_CLASS
end

@testitem "marshaler_for: dense numeric arrays of any rank/eltype" begin
    using LibMx, Test
    @test LibMx.marshaler_for(Vector{Float32}) isa LibMx.DenseArrayMarshaler{Float32, 1}
    @test LibMx.marshaler_for(Matrix{Int32}) isa LibMx.DenseArrayMarshaler{Int32, 2}
    @test LibMx.marshaler_for(Array{Float64, 3}) isa LibMx.DenseArrayMarshaler{Float64, 3}
    @test LibMx.marshaler_for(Array{UInt8, 4}) isa LibMx.DenseArrayMarshaler{UInt8, 4}
    # Float64 Vector/Matrix keep their dedicated (non-parametric) marshalers
    @test LibMx.marshaler_for(Vector{Float64}) isa LibMx.VectorFloat64Marshaler
    @test LibMx.marshaler_for(Matrix{Float64}) isa LibMx.MatrixFloat64Marshaler
    @test LibMx.mx_class_id(LibMx.DenseArrayMarshaler{Int16, 2}()) == LibMx.mxINT16_CLASS
end

@testitem "marshaler_for: logical (Bool) arrays" begin
    using LibMx, Test
    @test LibMx.marshaler_for(Vector{Bool}) isa LibMx.LogicalArrayMarshaler{1}
    @test LibMx.marshaler_for(Matrix{Bool}) isa LibMx.LogicalArrayMarshaler{2}
    @test LibMx.marshaler_for(Array{Bool, 3}) isa LibMx.LogicalArrayMarshaler{3}
    # Bool scalar keeps its dedicated marshaler
    @test LibMx.marshaler_for(Bool) isa LibMx.BoolMarshaler
    @test LibMx.mx_class_id(LibMx.LogicalArrayMarshaler{2}()) == LibMx.mxLOGICAL_CLASS
end

@testitem "marshaler_for: complex matrices / N-D" begin
    using LibMx, Test
    @test LibMx.marshaler_for(Matrix{ComplexF64}) isa LibMx.ComplexArrayMarshaler{2}
    @test LibMx.marshaler_for(Array{ComplexF64, 3}) isa LibMx.ComplexArrayMarshaler{3}
    # Vector{ComplexF64} keeps its dedicated marshaler
    @test LibMx.marshaler_for(Vector{ComplexF64}) isa LibMx.ComplexFloat64Marshaler
    @test LibMx.mx_class_id(LibMx.ComplexArrayMarshaler{2}()) == LibMx.mxDOUBLE_CLASS
    # ComplexF32 arrays (single-precision complex)
    @test LibMx.marshaler_for(Vector{ComplexF32}) isa LibMx.ComplexF32ArrayMarshaler{1}
    @test LibMx.marshaler_for(Matrix{ComplexF32}) isa LibMx.ComplexF32ArrayMarshaler{2}
    @test LibMx.mx_class_id(LibMx.ComplexF32ArrayMarshaler{2}()) == LibMx.mxSINGLE_CLASS
end

@testitem "marshaler_for: cell arrays and string vectors" begin
    using LibMx, Test
    @test LibMx.marshaler_for(Tuple{Float64, Int64}) isa
        LibMx.CellArrayMarshaler{Tuple{Float64, Int64}}
    @test LibMx.marshaler_for(Tuple{Float64, String}) isa
        LibMx.CellArrayMarshaler{Tuple{Float64, String}}
    @test LibMx.marshaler_for(Vector{String}) isa LibMx.StringVectorMarshaler
    @test LibMx.mx_class_id(LibMx.CellArrayMarshaler{Tuple{Float64, Int64}}()) ==
        LibMx.mxCELL_CLASS
    @test LibMx.mx_class_id(LibMx.StringVectorMarshaler()) == LibMx.mxCELL_CLASS
    # Matrix{String} → MATLAB string array (distinct from Vector{String} → cell)
    @test LibMx.marshaler_for(Matrix{String}) isa LibMx.StringArrayMarshaler
    @test LibMx.mx_class_id(LibMx.StringArrayMarshaler()) isa Cint
end

@testitem "marshaler_for: structs and NamedTuples" begin
    using LibMx, Test
    struct Pt
        x::Float64
        y::Float64
    end
    @test LibMx.marshaler_for(Pt) isa LibMx.StructMarshaler{Pt}
    @test LibMx.marshaler_for(@NamedTuple{a::Float64, n::Int64}) isa
        LibMx.StructMarshaler
    @test LibMx.mx_class_id(LibMx.StructMarshaler{Pt}()) == LibMx.mxSTRUCT_CLASS
    # Array of structs → N-D MATLAB struct array (one StructArrayMarshaler{T,N});
    # StructVectorMarshaler/StructMatrixMarshaler are aliases for N=1/N=2.
    @test LibMx.marshaler_for(Vector{Pt}) isa LibMx.StructVectorMarshaler{Pt}
    @test LibMx.marshaler_for(Vector{Pt}) isa LibMx.StructArrayMarshaler{Pt, 1}
    @test LibMx.marshaler_for(Matrix{Pt}) isa LibMx.StructMatrixMarshaler{Pt}
    @test LibMx.marshaler_for(Matrix{Pt}) isa LibMx.StructArrayMarshaler{Pt, 2}
    @test LibMx.marshaler_for(Array{Pt, 3}) isa LibMx.StructArrayMarshaler{Pt, 3}
    @test LibMx.mx_class_id(LibMx.StructArrayMarshaler{Pt, 3}()) == LibMx.mxSTRUCT_CLASS
    # Not struct-marshaled: Complex scalar (a Number) is excluded;
    # Tuple now routes to CellArrayMarshaler (no longer an error here).
    @test_throws ErrorException LibMx.marshaler_for(ComplexF64)
end

@testitem "marshaler_for: Matrix{Char} char matrix" begin
    using LibMx, Test
    @test LibMx.marshaler_for(Matrix{Char}) isa LibMx.CharMatrixMarshaler
    @test LibMx.mx_class_id(LibMx.CharMatrixMarshaler()) == LibMx.mxCHAR_CLASS
end

# ── Tests requiring MATLAB API symbols in the process ─────────────────────────
# Tagged :matlab — skipped automatically when MATLAB is not loaded.

@testitem "Float64Marshaler scalar round-trip" tags = [:matlab] begin
    using LibMx, Test
    m = LibMx.Float64Marshaler()
    pa = LibMx.mx_create_double_scalar(Cdouble(3.14))
    @test pa != C_NULL
    v = LibMx.load(m, pa)
    @test v isa Float64
    @test v ≈ 3.14
    LibMx.mx_destroy_array(pa)
end

@testitem "VectorFloat64Marshaler zero-copy load" tags = [:matlab] begin
    using LibMx, Test
    m = LibMx.VectorFloat64Marshaler()
    pa = LibMx.mx_create_double_matrix(Csize_t(4), Csize_t(1), LibMx.mxREAL)
    ptr = LibMx.mx_get_pr(pa)
    for i in 1:4
        unsafe_store!(ptr, Float64(i * 10), i)
    end
    v = LibMx.load(m, pa)
    @test v isa Vector{Float64}
    @test length(v) == 4
    @test v == [10.0, 20.0, 30.0, 40.0]
    v[1] = 99.0
    @test unsafe_load(ptr, 1) == 99.0
    LibMx.mx_destroy_array(pa)
end

@testitem "VectorFloat64Marshaler store! round-trip" tags = [:matlab] begin
    using LibMx, Test
    m = LibMx.VectorFloat64Marshaler()
    src = [1.1, 2.2, 3.3]
    pa = LibMx.create(m, (3,))
    LibMx.store!(m, pa, src)
    @test LibMx.load(m, pa) ≈ src
    LibMx.mx_destroy_array(pa)
end

@testitem "MatrixFloat64Marshaler zero-copy load is column-major" tags = [:matlab] begin
    using LibMx, Test
    m = LibMx.MatrixFloat64Marshaler()
    pa = LibMx.mx_create_double_matrix(Csize_t(2), Csize_t(3), LibMx.mxREAL)
    ptr = LibMx.mx_get_pr(pa)
    for i in 1:6
        unsafe_store!(ptr, Float64(i), i)
    end
    A = LibMx.load(m, pa)
    @test size(A) == (2, 3)
    @test A[:, 1] == [1.0, 2.0]
    @test A[:, 2] == [3.0, 4.0]
    LibMx.mx_destroy_array(pa)
end

@testitem "BoolMarshaler round-trip" tags = [:matlab] begin
    using LibMx, Test
    m = LibMx.BoolMarshaler()
    for val in (true, false)
        pa = LibMx.create(m, Dims{0}(()))
        LibMx.store!(m, pa, val)
        @test LibMx.load(m, pa) === val
        LibMx.mx_destroy_array(pa)
    end
end

@testitem "StructMatrixMarshaler 2×3 round-trip" tags = [:matlab] begin
    using LibMx, Test
    struct GridPt
        x::Float64
        y::Float64
    end
    m = LibMx.StructMatrixMarshaler{GridPt}()
    src = [GridPt(Float64(i + j), Float64(i * j)) for i in 1:2, j in 1:3]
    pa = LibMx.create(m, (2, 3))
    LibMx.store!(m, pa, src)
    got = LibMx.load(m, pa)
    @test size(got) == (2, 3)
    @test all(got[i, j] == src[i, j] for i in 1:2, j in 1:3)
    LibMx.mx_destroy_array(pa)
end

@testitem "CharMatrixMarshaler round-trip" tags = [:matlab] begin
    using LibMx, Test
    m = LibMx.CharMatrixMarshaler()
    src = ['A' 'B' 'C'; 'D' 'E' 'F']   # 2×3 Matrix{Char}
    pa = LibMx.create(m, (2, 3))
    LibMx.store!(m, pa, src)
    got = LibMx.load(m, pa)
    @test size(got) == (2, 3)
    @test got == src
    LibMx.mx_destroy_array(pa)
end

@testitem "StructArrayMarshaler 2×2×2 (3-D) round-trip" tags = [:matlab] begin
    using LibMx, Test
    struct Cell3
        a::Float64
        b::Int64
    end
    m = LibMx.StructArrayMarshaler{Cell3, 3}()
    src = [Cell3(Float64(i + 10j + 100k), i * j * k) for i in 1:2, j in 1:2, k in 1:2]
    pa = LibMx.create(m, (2, 2, 2))
    LibMx.store!(m, pa, src)
    got = LibMx.load(m, pa)
    @test size(got) == (2, 2, 2)
    @test all(got[idx] == src[idx] for idx in eachindex(src))
    LibMx.mx_destroy_array(pa)
end

@testitem "StringArrayMarshaler (Matrix{String}) round-trip" tags = [:matlab] begin
    using LibMx, Test
    src = ["a" "bb"; "ccc" "d"]   # 2×2 Matrix{String}
    # Output goes through the store_result(::Matrix{String}) override (string array
    # built via mexCallMATLAB("string")); load reads it back via "cellstr".
    slot = Ref{LibMx.MxArray}(C_NULL)
    GC.@preserve slot begin
        LibMx.store_result(Base.unsafe_convert(Ptr{LibMx.MxArray}, slot), 1, src)
        got = LibMx.load(LibMx.StringArrayMarshaler(), slot[])
        @test size(got) == (2, 2)
        @test got == src
    end
end

# ── Temporary-cleanup discipline guard (NOT a real-MATLAB leak detector) ───────
# The libmx stub counts live mx_stub_t arrays via mx_stub_live_count(). The stub does
# NOT emulate MATLAB's auto-free of temporaries at MEX return, so it is intentionally
# stricter than MATLAB: a round trip (incl. the throwing path) must net back to the
# starting count, which catches a marshaler that orphans a temporary without destroying
# it. In real MATLAB such a temporary is reclaimed at return — explicit cleanup is
# peak-memory/robustness hygiene, not a leak fix (see CLAUDE.md Memory-safety section).
@testitem "leak-regression: store_result frees intermediates on success + error" tags = [:matlab] begin
    using LibMx, Test

    # `_LeakS` has a Vector field (so an intermediate child mxArray is created and
    # attached) followed by a String field carrying an embedded NUL, which makes
    # mx_create_string's Cstring conversion throw *after* the parent struct + the
    # vector child are allocated — the canonical mid-store! throw shape.
    struct _LeakS
        v::Vector{Float64}
        s::String
    end

    live() = ccall(:mx_stub_live_count, Clong, ())

    # Sanity: the counter is wired up (a create+destroy nets to baseline).
    base = live()
    pa = LibMx.mx_create_double_matrix(Csize_t(3), Csize_t(1), LibMx.mxREAL)
    @test live() == base + 1
    LibMx.mx_destroy_array(pa)
    @test live() == base

    # 1. Clean Matrix{String} round trip nets to baseline (load + store_result both
    #    own a mexCallMATLAB array now destroyed promptly; under this strict stub it
    #    showed as a non-zero net before the guard — in MATLAB it freed at return).
    base = live()
    slot = Ref{LibMx.MxArray}(C_NULL)
    GC.@preserve slot begin
        src = ["a" "bb"; "ccc" "d"]
        LibMx.store_result(Base.unsafe_convert(Ptr{LibMx.MxArray}, slot), 1, src)
        got = LibMx.load(LibMx.StringArrayMarshaler(), slot[])
        @test got == src
        LibMx.mx_destroy_array(slot[])   # the plhs output is the caller's to free here
    end
    @test live() == base

    # 2. Throwing path: store_result on a struct whose String field has an embedded
    #    NUL throws inside the nested mx_create_string AFTER the parent struct and the
    #    Vector child are allocated. The try/finally guard must destroy the parent
    #    (recursively freeing the attached child) so the count returns to baseline.
    base = live()
    slot2 = Ref{LibMx.MxArray}(C_NULL)
    GC.@preserve slot2 begin
        bad = _LeakS([1.0, 2.0, 3.0], "embedded\0nul")
        @test_throws ArgumentError LibMx.store_result(
            Base.unsafe_convert(Ptr{LibMx.MxArray}, slot2), 1, bad,
        )
    end
    @test live() == base   # no orphaned struct/vector intermediate

    # 3. Clean cell-array (Tuple) round trip nets to baseline — exercises the
    #    per-element guard's SUCCESS path (the "disarm"/ownership-transfer move):
    #    each child must be handed to the cell exactly once, no double-free, no leak.
    base = live()
    slot3 = Ref{LibMx.MxArray}(C_NULL)
    GC.@preserve slot3 begin
        tup = ([4.0, 5.0], Int32(7))
        LibMx.store_result(Base.unsafe_convert(Ptr{LibMx.MxArray}, slot3), 1, tup)
        @test slot3[] != C_NULL
        LibMx.mx_destroy_array(slot3[])
    end
    @test live() == base

    # 4. Throwing path through a struct ARRAY (per-element field guard): the Vector
    #    field is created + attached, then the String-with-NUL field throws.
    base = live()
    slot4 = Ref{LibMx.MxArray}(C_NULL)
    GC.@preserve slot4 begin
        badarr = [_LeakS([1.0], "ok"), _LeakS([2.0, 3.0], "bad\0here")]
        @test_throws ArgumentError LibMx.store_result(
            Base.unsafe_convert(Ptr{LibMx.MxArray}, slot4), 1, badarr,
        )
    end
    @test live() == base
end

@testitem "store_result creates sparse with correct nzmax (round-trip)" tags = [:matlab] begin
    using LibMx, SparseArrays, Test
    for v in (sparse([1.0 0.0; 0.0 2.0]), sparse([true false; false true]))
        buf = LibMx.MxArray[C_NULL]
        GC.@preserve buf v LibMx.store_result(pointer(buf), 1, v)
        m = LibMx.marshaler_for(typeof(v))
        @test LibMx.load(m, buf[1]) == v
        LibMx.mx_destroy_array(buf[1])
    end
end

@testitem "cell with a nested String element round-trips (not empty)" tags = [:matlab] begin
    using LibMx, Test
    for v in ((1.0, "hi", Int32(2)), ("a", ("b", 3.0)))
        buf = LibMx.MxArray[C_NULL]
        GC.@preserve buf v LibMx.store_result(pointer(buf), 1, v)
        m = LibMx.marshaler_for(typeof(v))
        @test LibMx.load(m, buf[1]) == v
        LibMx.mx_destroy_array(buf[1])
    end
end
