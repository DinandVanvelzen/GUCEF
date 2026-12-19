#version ogre_glsl_ver_330

// Fragment program of the GUI material of guidriverOgreNext (COgreNextGuiMaterial). One source for the render systems
// GL3Plus (glsl) and Vulkan (glslvk).

vulkan_layout( ogre_t0 ) uniform texture2D guiTexture;
vulkan( layout( ogre_s0 ) uniform sampler guiSampler; )

vulkan_layout( location = 0 ) in vec4 guiColour;
vulkan_layout( location = 1 ) in vec2 guiUv;
// 1 when the texture has the sRGB format, so its texels arrive in linear light, and the target takes the values of the display as they are
vulkan_layout( location = 2 ) flat in float guiEncode;

vulkan_layout( location = 0 ) out vec4 fragColour;

void main()
{
    vec4 texel = texture( vkSampler2D( guiTexture, guiSampler ), guiUv );
    if ( guiEncode > 0.5 )
        texel.xyz = mix( texel.xyz * 12.92, 1.055 * pow( max( texel.xyz, vec3( 0.0 ) ), vec3( 1.0 / 2.4 ) ) - 0.055, step( 0.0031308, texel.xyz ) );
    fragColour = guiColour * texel;
}
