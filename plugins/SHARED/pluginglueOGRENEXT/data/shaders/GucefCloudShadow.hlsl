// The shadow map of the clouds (COgreNextCloudShadow); the text is in GucefCloudShadow.any.
// For Direct3D 11, shader model 4; the entry point is GucefCloudShadowPS.

#include "GucefLanguage_hlsl.any"
#include "GucefCloudShadow.any"

float4 GucefCloudShadowPS( SQuadVertexOut input ) : SV_Target
{
    return GucefMain( input.clipPosition.xy, input.quadUv );
}
