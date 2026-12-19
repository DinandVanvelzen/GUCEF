#version ogre_glsl_ver_330

// The box of a gas volume (COgreNextGasVolume): the position in the frame of the volume goes to the fragment program, which
// marches the ray from the camera through it. One source for the render systems GL3Plus (glsl) and Vulkan (glslvk).

vulkan_layout( OGRE_POSITION ) in vec3 vertex;

vulkan( layout( ogre_P0 ) uniform Params { )
    uniform mat4 worldViewProj;
vulkan( }; )

vulkan_layout( location = 0 ) out vec3 gasPosition;

out gl_PerVertex
{
    vec4 gl_Position;
};

void main()
{
    gasPosition = vertex;
    gl_Position = worldViewProj * vec4( vertex, 1.0 );
}
