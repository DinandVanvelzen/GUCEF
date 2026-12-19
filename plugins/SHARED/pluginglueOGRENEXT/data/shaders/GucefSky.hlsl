// The sky of a look (COgreNextSky); the text is in GucefSky.any.
// For Direct3D 11, shader model 4; the entry point is GucefSkyPS.

#include "GucefLanguage_hlsl.any"
#include "GucefSky.any"

float4 GucefSkyPS( SQuadVertexOut input ) : SV_Target
{
    return GucefMain( input.clipPosition.xy, input.quadUv );
}

struct SSkyVertexIn
{
    float3 position : POSITION;
};

uniform float4 skyDepth;

// the coordinates of the quad are its place in clip space, at the depth of the far plane
SQuadVertexOut GucefSkyVS( SSkyVertexIn input )
{
    SQuadVertexOut output;
    output.clipPosition = float4( input.position.xy, skyDepth.x, 1.0 );
    output.quadUv = input.position.xy;
    return output;
}
