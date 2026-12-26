#version ogre_glsl_ver_330

// The last pass of a look on the finished picture; the text is in GucefFinish.any.
// One source for the render systems GL3Plus (glsl) and Vulkan (glslvk); GucefFinish.hlsl is the same for Direct3D 11.

#include "GucefLanguage_glsl.any"
#include "GucefFinish.any"

void main()
{
    fragColour = GucefMain( gl_FragCoord.xy, quadUv );
}
