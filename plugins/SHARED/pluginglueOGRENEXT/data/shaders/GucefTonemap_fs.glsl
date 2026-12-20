#version ogre_glsl_ver_330

// The last pass of the look of a scene (COgreNextSceneLook): the linear colour of the scene (firstTexture) times the exposure plus the bloom
// (secondTexture) times bloomTint, the vignette, and the grading table (fourthTexture) that CColourGradingLut bakes.
//   exposureParams  x the exposure, y 1 when thirdTexture holds the adapted EV100 (GucefExposureMeter), which multiplies it by 1 / ( 1.2 x 2^EV100 )
//   lutParams       x the texels along a side of the table, yz the EV range of its shaper log2( colour / 0.18 ), w 0 for the colour without table
//   vignetteParams  x the intensity, y the exponent: the colour is multiplied by mix( vignetteColour, 1, saturate( 1 - |d|^2 )^y ), d = |uv - 0.5| x
//   vignetteColour  w 1 for a target that encodes sRGB itself
// The table holds the colour of the display, sRGB encoded.
// One source for the render systems GL3Plus (glsl) and Vulkan (glslvk); GucefTonemap.hlsl is the same for Direct3D 11 and
// GucefTonemap.metal for Metal.

vulkan_layout( ogre_t0 ) uniform texture2D firstTexture;
vulkan_layout( ogre_t1 ) uniform texture2D secondTexture;
vulkan_layout( ogre_t2 ) uniform texture2D thirdTexture;
vulkan_layout( ogre_t3 ) uniform texture3D fourthTexture;
vulkan( layout( ogre_s0 ) uniform sampler firstSampler; )
vulkan( layout( ogre_s1 ) uniform sampler secondSampler; )
vulkan( layout( ogre_s2 ) uniform sampler thirdSampler; )
vulkan( layout( ogre_s3 ) uniform sampler fourthSampler; )

vulkan( layout( ogre_P0 ) uniform Params { )
    uniform vec4 exposureParams;
    uniform vec4 bloomTint;
    uniform vec4 lutParams;
    uniform vec4 vignetteParams;
    uniform vec4 vignetteColour;
vulkan( }; )

vulkan_layout( location = 0 ) in vec2 quadUv;

vulkan_layout( location = 0 ) out vec4 fragColour;

vec3 srgbToLinear( vec3 c )
{
    return mix( c / 12.92, pow( ( c + vec3( 0.055 ) ) / 1.055, vec3( 2.4 ) ), step( vec3( 0.04045 ), c ) );
}

vec3 linearToSrgb( vec3 c )
{
    return mix( c * 12.92, 1.055 * pow( c, vec3( 1.0 / 2.4 ) ) - vec3( 0.055 ), step( vec3( 0.0031308 ), c ) );
}

void main()
{
    vec4 scene = textureLod( vkSampler2D( firstTexture, firstSampler ), quadUv, 0.0 );
    float exposure = exposureParams.x;
    if( exposureParams.y > 0.5 )
        exposure *= exp2( -textureLod( vkSampler2D( thirdTexture, thirdSampler ), vec2( 0.5, 0.5 ), 0.0 ).x ) / 1.2;
    vec3 colour = scene.rgb * exposure;
    if( dot( bloomTint.rgb, vec3( 1.0 ) ) > 0.0 )
        colour += textureLod( vkSampler2D( secondTexture, secondSampler ), quadUv, 0.0 ).rgb * bloomTint.rgb;

    if( vignetteParams.x > 0.0 )
    {
        vec2 d = abs( quadUv - vec2( 0.5 ) ) * vignetteParams.x;
        colour *= mix( vignetteColour.rgb, vec3( 1.0 ), pow( clamp( 1.0 - dot( d, d ), 0.0, 1.0 ), vignetteParams.y ) );
    }

    vec3 display;
    if( lutParams.w > 0.5 )
    {
        vec3 ev = log2( max( colour, vec3( 1.0e-12 ) ) / 0.18 );
        vec3 encoded = clamp( ( ev - vec3( lutParams.y ) ) / ( lutParams.z - lutParams.y ), vec3( 0.0 ), vec3( 1.0 ) );
        display = textureLod( vkSampler3D( fourthTexture, fourthSampler ), ( encoded * ( lutParams.x - 1.0 ) + vec3( 0.5 ) ) / lutParams.x, 0.0 ).rgb;
    }
    else
        display = linearToSrgb( clamp( colour, vec3( 0.0 ), vec3( 1.0 ) ) );
    fragColour = vec4( vignetteColour.w > 0.5 ? srgbToLinear( display ) : display, scene.a );
}
