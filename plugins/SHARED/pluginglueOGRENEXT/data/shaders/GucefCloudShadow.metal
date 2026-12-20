// The cloud shadow map (COgreNextCloudShadow); the text is in GucefCloudShadow.any.
// For Metal; the entry point is GucefCloudShadowPS.

#include "GucefLanguage_metal.any"

struct GucefProgram
{
#include "GucefCloudShadow.any"
};

fragment float4 GucefCloudShadowPS( SQuadVertexOut input [[stage_in]],
    GUCEF_ARGUMENT3D( cloudShapeVolume, 0 )
    constant GucefProgram::GucefUniforms& gucefParams [[buffer( PARAMETER_SLOT )]] )
{
    GucefProgram program = {
        GUCEF_PASS( cloudShapeVolume )
        &gucefParams
    };
    return program.GucefMain( input.clipPosition.xy, input.quadUv );
}
