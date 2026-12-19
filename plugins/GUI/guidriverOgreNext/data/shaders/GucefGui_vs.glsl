#version ogre_glsl_ver_330

// Vertex program of the GUI material of guidriverOgreNext (COgreNextGuiMaterial): a vertex colour times a texture, for
// GUI geometry in pixels of the GUI. One source for the render systems GL3Plus (glsl) and Vulkan (glslvk).

vulkan_layout( OGRE_POSITION ) in vec2 vertex;
vulkan_layout( OGRE_DIFFUSE ) in vec4 colour;
vulkan_layout( OGRE_TEXCOORD0 ) in vec2 uv0;

vulkan( layout( ogre_P0 ) uniform Params { )
    uniform mat4 projection;
    uniform mat4 transform;
    uniform vec4 translation;
vulkan( }; )

vulkan_layout( location = 0 ) out vec4 guiColour;
vulkan_layout( location = 1 ) out vec2 guiUv;
vulkan_layout( location = 2 ) flat out float guiEncode;

out gl_PerVertex
{
    vec4 gl_Position;
};

void main()
{
    guiColour = colour;
    guiUv = uv0;
    guiEncode = translation.z;
    gl_Position = projection * ( transform * vec4( vertex + translation.xy, 0.0, 1.0 ) );
}
