// The sky: a flat colour. The sky kinds (atmosphere, gradient, cube, equirectangular, procedural), the sun disc, the stars
// and the clouds are added by the sub work packages WS21e1 and WS21e2.
#include <OgreUnifiedShader.h>

OGRE_UNIFORMS(
    uniform vec4 skyColour;
)

MAIN_PARAMETERS
IN(vec2 ndc, TEXCOORD0)
MAIN_DECLARATION
{
    gl_FragColor = skyColour;
}
