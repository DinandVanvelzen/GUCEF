OGRE_NATIVE_GLSL_VERSION_DIRECTIVE
// A full screen quad: the texture coordinate set 0 goes to the fragment program. The clip space position goes through the world view
// projection matrix of the render system (the identity projection of the quad), which gives the depth range of the render system (the
// quads of Ogre have the depth -1, outside the clip space of Vulkan and Direct3D) and turns the quad over for the targets that are
// stored upside down (OpenGL textures as targets), so that a pass writes the texel it reads.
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
