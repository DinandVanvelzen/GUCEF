#version ogre_glsl_ver_330

// The mipmaps and blocks of the runtime virtual textures (COgreNextRuntimeVirtualTexture); the text is in GucefVirtualTexture.any.
// One source for the render systems GL3Plus (glsl) and Vulkan (glslvk); GucefVirtualTexture.hlsl is the same for Direct3D 11.

#include "GucefLanguage_glsl.any"
#include "GucefVirtualTexture.any"

void main()
{
    fragColour = GucefMain( gl_FragCoord.xy, quadUv );
}
