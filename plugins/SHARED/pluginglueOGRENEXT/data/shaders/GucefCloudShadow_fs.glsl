#version ogre_glsl_ver_330

// The shadow map of the clouds (COgreNextCloudShadow); the text is in GucefCloudShadow.any.
// One source for the render systems GL3Plus (glsl) and Vulkan (glslvk); GucefCloudShadow.hlsl is the same for Direct3D 11.

#include "GucefLanguage_glsl.any"
#include "GucefCloudShadow.any"

void main()
{
    fragColour = GucefMain( gl_FragCoord.xy, quadUv );
}
