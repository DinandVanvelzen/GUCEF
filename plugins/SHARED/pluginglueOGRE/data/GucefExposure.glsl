// The shader library of the sub render state GucefExposure (CExposureSubRenderState): the function that the state calls
// after the fog stage of the fragment shader. 'exposure' is the uniform gucefExposure that the state sets from the shared
// parameter set GucefSceneLook. The library does not include OgreUnifiedShader.h: the program that the shader generator
// writes includes it once before its libraries, and the header has no include guard.

void GUCEF_applyExposure(in vec4 colourIn, in float exposure, out vec4 colourOut)
{
    colourOut = vec4(colourIn.rgb * exposure, colourIn.a);
}
