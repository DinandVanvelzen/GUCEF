#version ogre_glsl_ver_330

// The passes of the bloom (COgreNextBloom), chosen by bloomParams.w:
//   0  the bright part of the scene (firstTexture) at half size: the mean of four samples, each one times the exposure (bloomParams.y)
//      and weighted by clamp( ( luminance - threshold ) * 0.5 ), threshold = bloomParams.x; -1 or less keeps everything
//   1  a level down: the 13 tap filter of Jimenez over the level before (firstTexture)
//   2  a level up: the level of the way down (firstTexture) blended with the 3 x 3 tent of the coarser level (secondTexture) by the
//      scatter bloomParams.x
//   3  the scene (firstTexture) times the exposure plus the bloom (secondTexture) times the intensity bloomParams.x; the alpha of the
//      scene stays
// bloomParams.z is 1 when thirdTexture holds the adapted exposure of GucefExposureMeter, which multiplies the exposure.
// One source for the render systems GL3Plus (glsl) and Vulkan (glslvk); GucefBloom.hlsl is the same for Direct3D 11 and
// GucefBloom.metal for Metal.

vulkan_layout( ogre_t0 ) uniform texture2D firstTexture;
vulkan_layout( ogre_t1 ) uniform texture2D secondTexture;
vulkan_layout( ogre_t2 ) uniform texture2D thirdTexture;
vulkan( layout( ogre_s0 ) uniform sampler firstSampler; )
vulkan( layout( ogre_s1 ) uniform sampler secondSampler; )
vulkan( layout( ogre_s2 ) uniform sampler thirdSampler; )

vulkan( layout( ogre_P0 ) uniform Params { )
    uniform vec4 bloomParams;
vulkan( }; )

vulkan_layout( location = 0 ) in vec2 quadUv;

vulkan_layout( location = 0 ) out vec4 fragColour;

vec3 first( vec2 uv )
{
    return textureLod( vkSampler2D( firstTexture, firstSampler ), uv, 0.0 ).rgb;
}

vec3 second( vec2 uv )
{
    return textureLod( vkSampler2D( secondTexture, secondSampler ), uv, 0.0 ).rgb;
}

float exposure()
{
    return bloomParams.y * ( bloomParams.z > 0.5 ? exp2( -textureLod( vkSampler2D( thirdTexture, thirdSampler ), vec2( 0.5, 0.5 ), 0.0 ).x ) / 1.2 : 1.0 );
}

vec3 bright( vec2 uv )
{
    vec3 colour = first( uv ) * exposure();
    float luminance = dot( colour, vec3( 0.3, 0.59, 0.11 ) );
    float amount = bloomParams.x <= -1.0 ? 1.0 : clamp( ( luminance - bloomParams.x ) * 0.5, 0.0, 1.0 );
    return colour * amount;
}

void main()
{
    vec2 d = 1.0 / vec2( textureSize( vkSampler2D( firstTexture, firstSampler ), 0 ) );
    vec2 uv = quadUv;
    if( bloomParams.w < 0.5 )
    {
        vec2 h = d * 0.5;
        vec3 sum = bright( uv + vec2( -h.x, -h.y ) ) + bright( uv + vec2( h.x, -h.y ) ) + bright( uv + vec2( -h.x, h.y ) ) + bright( uv + vec2( h.x, h.y ) );
        fragColour = vec4( sum * 0.25, 1.0 );
    }
    else if( bloomParams.w < 1.5 )
    {
        vec3 corners = first( uv + d * vec2( -2.0, 2.0 ) ) + first( uv + d * vec2( 2.0, 2.0 ) ) + first( uv + d * vec2( -2.0, -2.0 ) ) + first( uv + d * vec2( 2.0, -2.0 ) );
        vec3 sides = first( uv + d * vec2( 0.0, 2.0 ) ) + first( uv + d * vec2( -2.0, 0.0 ) ) + first( uv + d * vec2( 2.0, 0.0 ) ) + first( uv + d * vec2( 0.0, -2.0 ) );
        vec3 inner = first( uv + d * vec2( -1.0, 1.0 ) ) + first( uv + d * vec2( 1.0, 1.0 ) ) + first( uv + d * vec2( -1.0, -1.0 ) ) + first( uv + d * vec2( 1.0, -1.0 ) );
        fragColour = vec4( first( uv ) * 0.125 + corners * 0.03125 + sides * 0.0625 + inner * 0.125, 1.0 );
    }
    else if( bloomParams.w < 2.5 )
    {
        d = 1.0 / vec2( textureSize( vkSampler2D( secondTexture, secondSampler ), 0 ) );
        vec3 corners = second( uv + d * vec2( -1.0, 1.0 ) ) + second( uv + d * vec2( 1.0, 1.0 ) ) + second( uv + d * vec2( -1.0, -1.0 ) ) + second( uv + d * vec2( 1.0, -1.0 ) );
        vec3 sides = second( uv + d * vec2( 0.0, 1.0 ) ) + second( uv + d * vec2( -1.0, 0.0 ) ) + second( uv + d * vec2( 1.0, 0.0 ) ) + second( uv + d * vec2( 0.0, -1.0 ) );
        vec3 tent = ( corners + sides * 2.0 + second( uv ) * 4.0 ) * 0.0625;
        fragColour = vec4( mix( first( uv ), tent, bloomParams.x ), 1.0 );
    }
    else
    {
        vec4 scene = textureLod( vkSampler2D( firstTexture, firstSampler ), uv, 0.0 );
        fragColour = vec4( scene.rgb * exposure() + second( uv ) * bloomParams.x, scene.a );
    }
}
