// The last pass of a look on the finished picture; the text is in GucefFinish.any.
// For Metal; the entry point is GucefFinishPS.

#include "GucefLanguage_metal.any"

struct GucefProgram
{
#include "GucefFinish.any"
};

fragment float4 GucefFinishPS( SQuadVertexOut input [[stage_in]],
    GUCEF_ARGUMENT2D( pictureTex, 0 )
#if GUCEF_FINISH_OUTLINE == 1
    GUCEF_ARGUMENT2D( sceneDepthTex, 1 )
    GUCEF_ARGUMENT2D( outlineDepthTex, 2 )
#endif
    constant GucefProgram::GucefUniforms& gucefParams [[buffer( PARAMETER_SLOT )]] )
{
    GucefProgram program = {
        GUCEF_PASS( pictureTex )
#if GUCEF_FINISH_OUTLINE == 1
        GUCEF_PASS( sceneDepthTex )
        GUCEF_PASS( outlineDepthTex )
#endif
        &gucefParams
    };
    return program.GucefMain( input.clipPosition.xy, input.quadUv );
}
