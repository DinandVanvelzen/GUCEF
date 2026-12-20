// The mipmaps and blocks of the runtime virtual textures (COgreNextRuntimeVirtualTexture); the text is in GucefVirtualTexture.any.
// For Metal; the entry point is GucefVirtualTexturePS.

#include "GucefLanguage_metal.any"

struct GucefProgram
{
#include "GucefVirtualTexture.any"
};

fragment GUCEF_COLOUR GucefVirtualTexturePS( SQuadVertexOut input [[stage_in]],
    GUCEF_ARGUMENT2D( stripTexture, 0 )
    bool isFront [[front_facing]] )
{
    GucefProgram program = {
        GUCEF_PASS( stripTexture )
    };
    return program.GucefMain( input.clipPosition.xy, input.quadUv );
}
