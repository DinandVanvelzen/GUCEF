// The prefilter of the cube of the sky light (COgreNextSkyLight); the text is in GucefSkyPrefilter.any.
// For Direct3D 11, shader model 4; the entry point is GucefSkyPrefilterPS.

#include "GucefLanguage_hlsl.any"
#include "GucefSkyPrefilter.any"

float4 GucefSkyPrefilterPS( SQuadVertexOut input ) : SV_Target
{
    return GucefMain( input.clipPosition.xy, input.quadUv );
}
