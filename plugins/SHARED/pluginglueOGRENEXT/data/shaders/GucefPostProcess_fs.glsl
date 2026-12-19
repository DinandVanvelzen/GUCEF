#version ogre_glsl_ver_330

// The passes of the look on the picture of the scene; the text is in GucefPostProcess.any.
// One source for the render systems GL3Plus (glsl) and Vulkan (glslvk); GucefPostProcess.hlsl is the same for Direct3D 11.

#include "GucefLanguage_glsl.any"
#include "GucefPostProcess.any"

void main()
{
    fragColour = GucefMain( gl_FragCoord.xy, quadUv );
}
