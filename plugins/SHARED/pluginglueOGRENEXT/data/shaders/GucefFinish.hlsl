// The last pass of a look on the finished picture; the text is in GucefFinish.any.
// For Direct3D 11, shader model 4; the entry point is GucefFinishPS.

#include "GucefLanguage_hlsl.any"
#include "GucefFinish.any"

float4 GucefFinishPS( SQuadVertexOut input ) : SV_Target
{
    return GucefMain( input.clipPosition.xy, input.quadUv );
}
