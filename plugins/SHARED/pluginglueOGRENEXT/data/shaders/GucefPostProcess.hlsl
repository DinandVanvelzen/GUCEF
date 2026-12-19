// The passes of the look on the picture of the scene; the text is in GucefPostProcess.any.
// For Direct3D 11, shader model 4; the entry point is GucefPostProcessPS.

#include "GucefLanguage_hlsl.any"
#include "GucefPostProcess.any"

float4 GucefPostProcessPS( SQuadVertexOut input ) : SV_Target
{
    return GucefMain( input.clipPosition.xy, input.quadUv );
}
