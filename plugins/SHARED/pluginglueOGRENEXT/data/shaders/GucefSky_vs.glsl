#version ogre_glsl_ver_330

// The full screen quad of the sky (COgreNextSky) at the depth of the far plane; the coordinates that go to the fragment program are its place in
// clip space. One source for the render systems GL3Plus (glsl) and Vulkan (glslvk).

vulkan_layout( OGRE_POSITION ) in vec2 vertex;

vulkan( layout( ogre_P0 ) uniform Params { )
    uniform vec4 skyDepth;
vulkan( }; )

vulkan_layout( location = 0 ) out vec2 quadUv;

out gl_PerVertex
{
    vec4 gl_Position;
};

void main()
{
    gl_Position = vec4( vertex, skyDepth.x, 1.0 );
    quadUv = vertex;
}
