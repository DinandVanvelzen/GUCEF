// The passes of the look on the picture of the scene; the text is in GucefPostProcess.any.
// For Metal; the entry point is GucefPostProcessPS.

#include "GucefLanguage_metal.any"

struct GucefProgram
{
#include "GucefPostProcess.any"
};

// The passes 8 and 9 have the scene texture only: Metal wants a sampler for each sampler that the entry point has
fragment float4 GucefPostProcessPS( SQuadVertexOut input [[stage_in]],
    GUCEF_ARGUMENT2D( sceneTex, 0 )
#if GUCEF_POST_PASS != 8 && GUCEF_POST_PASS != 9
    GUCEF_ARGUMENT2D( depthTex, 1 )
#endif
#if GUCEF_POST_PASS >= 7 && GUCEF_POST_PASS != 8 && GUCEF_POST_PASS != 9
    GUCEF_ARGUMENT2D( auxTex, 2 )
#endif
#if GUCEF_POST_PASS == 10
    GUCEF_ARGUMENT2D( auxTex2, 3 )
    GUCEF_ARGUMENT2D( injectTex, 4 )
#endif
    constant GucefProgram::GucefUniforms& gucefParams [[buffer( PARAMETER_SLOT )]] )
{
#if GUCEF_POST_PASS == 8 || GUCEF_POST_PASS == 9
    texture2d<float> depthTex;
    sampler depthTexSampler;
    texture2d<float> auxTex;
    sampler auxTexSampler;
#endif
    GucefProgram program = {
        GUCEF_PASS( sceneTex )
        GUCEF_PASS( depthTex )
#if GUCEF_POST_PASS >= 7
        GUCEF_PASS( auxTex )
#endif
#if GUCEF_POST_PASS == 10
        GUCEF_PASS( auxTex2 )
        GUCEF_PASS( injectTex )
#endif
        &gucefParams
    };
    return program.GucefMain( input.clipPosition.xy, input.quadUv );
}
