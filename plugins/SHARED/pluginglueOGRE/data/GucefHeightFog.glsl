// The shader library of the sub render state GucefHeightFog (CHeightFogSubRenderState): the function that the state calls
// at the fog stage of the fragment shader. 'fogFactor' is the share of the fog colour: 0 leaves the colour, 1 is all fog.
// The sub work package WS21d adds the integral of the exponential height fog layers, the inscattering, the aerial
// perspective and the cloud shadow.
#include <OgreUnifiedShader.h>

void GUCEF_applyHeightFog(in vec4 colourIn, in vec3 fogColour, in float fogFactor, out vec4 colourOut)
{
    colourOut = vec4(mix(colourIn.rgb, fogColour, saturate(fogFactor)), colourIn.a);
}
