#version ogre_glsl_ver_330

// The tables of the atmosphere (COgreNextSkyAtmosphere); the text is in GucefAtmosphere.any.
// One source for the render systems GL3Plus (glsl) and Vulkan (glslvk); GucefAtmosphere.hlsl is the same for Direct3D 11.

#include "GucefLanguage_glsl.any"
#include "GucefAtmosphere.any"

void main()
{
    fragColour = GucefMain( gl_FragCoord.xy, quadUv );
}
