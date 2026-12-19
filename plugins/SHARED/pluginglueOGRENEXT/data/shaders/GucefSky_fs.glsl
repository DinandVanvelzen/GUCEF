#version ogre_glsl_ver_330

// The sky of a look (COgreNextSky); the text is in GucefSky.any.
// One source for the render systems GL3Plus (glsl) and Vulkan (glslvk); GucefSky.hlsl is the same for Direct3D 11.

#include "GucefLanguage_glsl.any"
#include "GucefSky.any"

void main()
{
    fragColour = GucefMain( gl_FragCoord.xy, quadUv );
}
