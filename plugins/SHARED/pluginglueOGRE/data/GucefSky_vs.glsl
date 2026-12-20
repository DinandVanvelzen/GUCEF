OGRE_NATIVE_GLSL_VERSION_DIRECTIVE
// The sky: one triangle that covers the screen at the far plane; the view direction goes to the fragment program.
#include <OgreUnifiedShader.h>

MAIN_PARAMETERS
IN(vec4 vertex, POSITION)
OUT(vec2 oNdc, TEXCOORD0)
MAIN_DECLARATION
{
    gl_Position = vec4(vertex.xy, 1.0, 1.0);
    oNdc = vertex.xy;
}
