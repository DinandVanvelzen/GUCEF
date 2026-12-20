// The last pass of the look of a scene (COgreNextSceneLook) for Metal: the entry point GucefTonemapPS does what GucefTonemap_fs.glsl does,
// where the parameters are described. The vertex program is GucefBloomVS.

#include <metal_stdlib>
using namespace metal;

struct SQuadVertexOut
{
    float4 clipPosition [[position]];
    float2 quadUv;
};

struct STonemapParameters
{
    float4 exposureParams;
    float4 bloomTint;
    float4 lutParams;
    float4 vignetteParams;
    float4 vignetteColour;
};

// The textures and the parameters are members, as Metal has neither outside of a function
struct STonemapPass
{
    texture2d<float> firstTexture;
    sampler firstSampler;
    texture2d<float> secondTexture;
    sampler secondSampler;
    texture2d<float> thirdTexture;
    sampler thirdSampler;
    texture3d<float> fourthTexture;
    sampler fourthSampler;
    constant STonemapParameters* parameters;

    float3 srgbToLinear( float3 c )
    {
        return mix( c / 12.92, pow( ( c + float3( 0.055 ) ) / 1.055, float3( 2.4 ) ), step( float3( 0.04045 ), c ) );
    }

    float3 linearToSrgb( float3 c )
    {
        return mix( c * 12.92, 1.055 * pow( c, float3( 1.0 / 2.4 ) ) - float3( 0.055 ), step( float3( 0.0031308 ), c ) );
    }

    float4 Main( float2 quadUv )
    {
        float4 scene = firstTexture.sample( firstSampler, quadUv, level( 0.0 ) );
        float exposure = parameters->exposureParams.x;
        if( parameters->exposureParams.y > 0.5 )
            exposure *= exp2( -thirdTexture.sample( thirdSampler, float2( 0.5, 0.5 ), level( 0.0 ) ).x ) / 1.2;
        float3 colour = scene.rgb * exposure;
        if( dot( parameters->bloomTint.rgb, float3( 1.0 ) ) > 0.0 )
            colour += secondTexture.sample( secondSampler, quadUv, level( 0.0 ) ).rgb * parameters->bloomTint.rgb;

        if( parameters->vignetteParams.x > 0.0 )
        {
            float2 d = abs( quadUv - float2( 0.5 ) ) * parameters->vignetteParams.x;
            colour *= mix( parameters->vignetteColour.rgb, float3( 1.0 ), pow( clamp( 1.0 - dot( d, d ), 0.0, 1.0 ), parameters->vignetteParams.y ) );
        }

        float3 display;
        if( parameters->lutParams.w > 0.5 )
        {
            float3 ev = log2( max( colour, float3( 1.0e-12 ) ) / 0.18 );
            float3 encoded = clamp( ( ev - float3( parameters->lutParams.y ) ) / ( parameters->lutParams.z - parameters->lutParams.y ), float3( 0.0 ), float3( 1.0 ) );
            display = fourthTexture.sample( fourthSampler, ( encoded * ( parameters->lutParams.x - 1.0 ) + float3( 0.5 ) ) / parameters->lutParams.x, level( 0.0 ) ).rgb;
        }
        else
            display = linearToSrgb( clamp( colour, float3( 0.0 ), float3( 1.0 ) ) );
        return float4( parameters->vignetteColour.w > 0.5 ? srgbToLinear( display ) : display, scene.a );
    }
};

fragment float4 GucefTonemapPS( SQuadVertexOut input [[stage_in]],
    texture2d<float> firstTexture [[texture( 0 )]],
    sampler firstSampler [[sampler( 0 )]],
    texture2d<float> secondTexture [[texture( 1 )]],
    sampler secondSampler [[sampler( 1 )]],
    texture2d<float> thirdTexture [[texture( 2 )]],
    sampler thirdSampler [[sampler( 2 )]],
    texture3d<float> fourthTexture [[texture( 3 )]],
    sampler fourthSampler [[sampler( 3 )]],
    constant STonemapParameters& parameters [[buffer( PARAMETER_SLOT )]] )
{
    STonemapPass pass = { firstTexture, firstSampler, secondTexture, secondSampler, thirdTexture, thirdSampler, fourthTexture, fourthSampler, &parameters };
    return pass.Main( input.quadUv );
}
