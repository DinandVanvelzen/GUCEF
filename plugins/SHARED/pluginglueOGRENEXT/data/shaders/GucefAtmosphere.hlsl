// The tables of the atmosphere (COgreNextSkyAtmosphere); the text is in GucefAtmosphere.any.
// For Direct3D 11, shader model 4; the entry point is GucefAtmospherePS.

#include "GucefLanguage_hlsl.any"
#include "GucefAtmosphere.any"

float4 GucefAtmospherePS( SQuadVertexOut input ) : SV_Target
{
    return GucefMain( input.clipPosition.xy, input.quadUv );
}
