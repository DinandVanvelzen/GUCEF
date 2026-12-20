// The tables of the atmosphere (COgreNextSkyAtmosphere); the text is in GucefAtmosphere.any.
// For Metal; the entry point is GucefAtmospherePS.

#include "GucefLanguage_metal.any"

struct GucefProgram
{
#include "GucefAtmosphere.any"
};

fragment float4 GucefAtmospherePS( SQuadVertexOut input [[stage_in]],
#if GUCEF_ATMOSPHERE_PASS > 1
    GUCEF_ARGUMENT2D( transmittanceLut, 0 )
#endif
#if GUCEF_ATMOSPHERE_PASS > 2
    GUCEF_ARGUMENT2D( multiScatteringLut, 1 )
#endif
    constant GucefProgram::GucefUniforms& gucefParams [[buffer( PARAMETER_SLOT )]] )
{
    GucefProgram program = {
#if GUCEF_ATMOSPHERE_PASS > 1
        GUCEF_PASS( transmittanceLut )
#endif
#if GUCEF_ATMOSPHERE_PASS > 2
        GUCEF_PASS( multiScatteringLut )
#endif
        &gucefParams
    };
    return program.GucefMain( input.clipPosition.xy, input.quadUv );
}
