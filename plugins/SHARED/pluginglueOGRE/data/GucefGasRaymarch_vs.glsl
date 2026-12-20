OGRE_NATIVE_GLSL_VERSION_DIRECTIVE
// The box of a gas volume: the position in the frame of the volume goes to the fragment program, which marches the ray
// from the camera through it.
#include <OgreUnifiedShader.h>

OGRE_UNIFORMS(
uniform mat4 worldViewProj;
)

MAIN_PARAMETERS
IN(vec4 vertex, POSITION)
OUT(vec3 oPosition, TEXCOORD0)
MAIN_DECLARATION
{
    gl_Position = mul(worldViewProj, vertex);
    oPosition = vertex.xyz;
}
