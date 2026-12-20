// The mipmaps and blocks of the runtime virtual textures (COgreNextRuntimeVirtualTexture); the text is in GucefVirtualTexture.any.
// For Direct3D 11, shader model 4; the entry point is GucefVirtualTexturePS.

#include "GucefLanguage_hlsl.any"
#include "GucefVirtualTexture.any"

GUCEF_COLOUR GucefVirtualTexturePS( SQuadVertexOut input ) : SV_Target
{
    return GucefMain( input.clipPosition.xy, input.quadUv );
}
