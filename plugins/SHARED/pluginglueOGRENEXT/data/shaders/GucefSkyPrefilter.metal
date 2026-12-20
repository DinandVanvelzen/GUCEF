// The prefilter of the cube of the sky light (COgreNextSkyLight); the text is in GucefSkyPrefilter.any.
// For Metal; the entry point is GucefSkyPrefilterPS.

#include "GucefLanguage_metal.any"

struct GucefProgram
{
#include "GucefSkyPrefilter.any"
};

fragment float4 GucefSkyPrefilterPS( SQuadVertexOut input [[stage_in]],
    GUCEF_ARGUMENTCUBE( sourceCube, 0 )
    constant GucefProgram::GucefUniforms& gucefParams [[buffer( PARAMETER_SLOT )]] )
{
    GucefProgram program = {
        GUCEF_PASS( sourceCube )
        &gucefParams
    };
    return program.GucefMain( input.clipPosition.xy, input.quadUv );
}
