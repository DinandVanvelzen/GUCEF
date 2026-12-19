#version ogre_glsl_ver_330

// Fragment program of the GUI material of guidriverOgreNext (COgreNextGuiMaterial). One source for the render systems
// GL3Plus (glsl) and Vulkan (glslvk).

vulkan_layout( ogre_t0 ) uniform texture2D guiTexture;
vulkan( layout( ogre_s0 ) uniform sampler guiSampler; )

vulkan_layout( location = 0 ) in vec4 guiColour;
vulkan_layout( location = 1 ) in vec2 guiUv;

vulkan_layout( location = 0 ) out vec4 fragColour;

void main()
{
    fragColour = guiColour * texture( vkSampler2D( guiTexture, guiSampler ), guiUv );
}
