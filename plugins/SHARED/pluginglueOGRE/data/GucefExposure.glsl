// The shader library of the sub render state GucefExposure (CExposureSubRenderState): the function that the state calls
// at the end of the fragment shader. 'exposure' is gucefExposure of the shared parameter set GucefSceneLook. The sub work
// package WS21c adds the library to the shader generator and calls the function from the state.
#include <OgreUnifiedShader.h>

void GUCEF_applyExposure(in vec4 colourIn, in float exposure, out vec4 colourOut)
{
    colourOut = vec4(colourIn.rgb * exposure, colourIn.a);
}
