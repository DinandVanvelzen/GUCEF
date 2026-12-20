OGRE_NATIVE_GLSL_VERSION_DIRECTIVE
// A full screen quad of the compositor of CSubsurfaceCompositor: the clip space position goes through the world view
// projection matrix of the render system, which turns the quad over for the targets that are stored upside down (OpenGL
// textures as targets), so that a pass writes the texel it reads.
#include <OgreUnifiedShader.h>

OGRE_UNIFORMS(
uniform mat4 worldViewProj;
)

MAIN_PARAMETERS
IN(vec4 vertex, POSITION)
IN(vec2 uv0, TEXCOORD0)
OUT(vec2 oUv0, TEXCOORD0)
MAIN_DECLARATION
{
    gl_Position = mul(worldViewProj, vertex);
    oUv0 = uv0;
}
