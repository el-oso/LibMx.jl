@testitem "marshaler_for(String) returns StringMarshaler" begin
    using LibMx, Test
    @test LibMx.marshaler_for(String) isa LibMx.StringMarshaler
end

@testitem "mx_class_id(StringMarshaler) equals mxCHAR_CLASS" begin
    using LibMx, Test
    @test LibMx.mx_class_id(LibMx.StringMarshaler()) == LibMx.mxCHAR_CLASS
end

@testitem "StringMarshaler load from mx_create_string" tags = [:matlab] begin
    using LibMx, Test
    m = LibMx.StringMarshaler()
    for s in ("hello", "", "unicode: α β γ", "with spaces and\nnewlines")
        pa = LibMx.mx_create_string(s)
        @test pa != C_NULL
        @test LibMx.mx_is_char(pa)
        v = LibMx.load(m, pa)
        @test v isa String
        @test v == s
        LibMx.mx_destroy_array(pa)
    end
end

@testitem "store_result(String) writes a char mxArray" tags = [:matlab] begin
    using LibMx, Test
    slot = Vector{LibMx.MxArray}(undef, 1)
    slot[1] = C_NULL
    GC.@preserve slot begin
        # plhs is `mxArray *plhs[]` == `mxArray**` == Ptr{MxArray}.
        plhs = pointer(slot)
        LibMx.store_result(plhs, 1, "hello, LibMx!")
    end
    pa = slot[1]
    @test pa != C_NULL
    @test LibMx.mx_is_char(pa)
    @test LibMx.mx_get_string(pa) == "hello, LibMx!"
    LibMx.mx_destroy_array(pa)
end
