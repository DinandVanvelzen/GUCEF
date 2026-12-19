#version ogre_glsl_ver_330

// The full screen quad of the bloom (COgreNextBloom). One source for the render systems GL3Plus (glsl) and Vulkan (glslvk).

vulkan_layout( OGRE_POSITION ) in vec2 vertex;
vulkan_layout( OGRE_TEXCOORD0 ) in vec2 uv0;

vulkan( layout( ogre_P0 ) uniform Params { )
    uniform mat4 worldViewProj;
vulkan( }; )

vulkan_layout( location = 0 ) out vec2 quadUv;

out gl_PerVertex
{
    vec4 gl_Position;
};

void main()
{
    gl_Position = worldViewProj * vec4( vertex, 0.0, 1.0 );
    quadUv = uv0;
}
