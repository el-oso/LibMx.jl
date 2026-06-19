@testitem "AbstractMexMarshaler contract is registered" begin
    using LibMx, TypeContracts, Test
    @test TypeContracts.interface_trait(
        LibMx.AbstractMexMarshaler,
        LibMx.Float64Marshaler,
    ) isa TypeContracts.Implemented{LibMx.AbstractMexMarshaler}
end

@testitem "Every marshaler structurally satisfies AbstractMexMarshaler (+ trim scan)" begin
    using LibMx, TypeContracts, Test
    I = LibMx.AbstractMexMarshaler
    SP = LibMx._StructProbe
    CP = LibMx._CellProbe
    # Structural verification for EVERY marshaler. Marshalers implement the contract
    # via Holy-Trait dispatch and do NOT subtype it, so this uses the two-arg
    # `check_contract(T, I)` (TypeContracts ≥ 0.13.1) — the precompile-time @verify
    # in src/contracts.jl was a vacuous no-op for these (see the note there).
    # check_contract throws InterfaceError on a mismatch (method existence + return
    # types); check_trim_compat scans each impl's IR for juliac --trim=safe hazards.
    marshalers = Any[
        LibMx.Float64Marshaler,
        LibMx.VectorFloat64Marshaler,
        LibMx.MatrixFloat64Marshaler,
        LibMx.Int32Marshaler,
        LibMx.Int64Marshaler,
        LibMx.UInt64Marshaler,
        LibMx.BoolMarshaler,
        LibMx.SparseFloat64Marshaler,
        LibMx.SparseComplexF64Marshaler,
        LibMx.SparseLogicalMarshaler,
        LibMx.ComplexFloat64Marshaler,
        LibMx.StringMarshaler,
        LibMx.Float32Marshaler,
        LibMx.Int8Marshaler,
        LibMx.Int16Marshaler,
        LibMx.UInt8Marshaler,
        LibMx.UInt16Marshaler,
        LibMx.UInt32Marshaler,
        LibMx.DenseArrayMarshaler{Float64, 2},
        LibMx.DenseArrayMarshaler{Int32, 1},
        LibMx.DenseArrayMarshaler{Float32, 3},
        LibMx.ComplexArrayMarshaler{2},
        LibMx.ComplexF32ArrayMarshaler{2},
        LibMx.LogicalArrayMarshaler{2},
        LibMx.StructMarshaler{SP},
        LibMx.StructVectorMarshaler{SP},
        LibMx.StructMatrixMarshaler{SP},
        LibMx.StructArrayMarshaler{SP, 3},
        LibMx.CellArrayMarshaler{CP},
        LibMx.StringVectorMarshaler,
        LibMx.StringArrayMarshaler,
        LibMx.CharMatrixMarshaler,
    ]
    for T in marshalers
        @test TypeContracts.check_contract(T, I).passed
        TypeContracts.check_trim_compat(T, I)
    end
end

@testitem "A struct missing required methods does not satisfy AbstractMexMarshaler" begin
    using LibMx, TypeContracts, Test
    struct IncompleteMarshaler end
    @test TypeContracts.interface_trait(
        LibMx.AbstractMexMarshaler,
        IncompleteMarshaler,
    ) isa TypeContracts.NotImplemented{LibMx.AbstractMexMarshaler}
end

@testitem "AbstractMexExportable contract is registered" begin
    using LibMx, TypeContracts, Test
    # Verify the contract spec was created (checking by absence of error)
    @test TypeContracts.interface_trait(
        LibMx.AbstractMexExportable,
        LibMx.Float64Marshaler,  # deliberately a non-implementer
    ) isa TypeContracts.NotImplemented{LibMx.AbstractMexExportable}
end
