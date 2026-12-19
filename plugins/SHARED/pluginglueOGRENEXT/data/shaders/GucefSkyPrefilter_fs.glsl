#version ogre_glsl_ver_330

// The prefilter of the cube of the sky light (COgreNextSkyLight); the text is in GucefSkyPrefilter.any.
// One source for the render systems GL3Plus (glsl) and Vulkan (glslvk); GucefSkyPrefilter.hlsl is the same for Direct3D 11.

#include "GucefLanguage_glsl.any"
#include "GucefSkyPrefilter.any"

void main()
{
    fragColour = GucefMain( gl_FragCoord.xy, quadUv );
}
