// A full screen quad: the vertices are in clip space, the texture coordinate set 0 goes to the fragment program.
#include <OgreUnifiedShader.h>

MAIN_PARAMETERS
IN(vec4 vertex, POSITION)
IN(vec2 uv0, TEXCOORD0)
OUT(vec2 oUv0, TEXCOORD0)
MAIN_DECLARATION
{
    gl_Position = vertex;
    oUv0 = uv0;
}
