// The last pass of the look of a scene (COgreNextSceneLook) for Direct3D 11, shader model 4: the entry point GucefTonemapPS does what
// GucefTonemap_fs.glsl does, where the parameters are described. The vertex program is GucefBloomVS.

struct STonemapVertexOut
{
    float4 clipPosition : SV_POSITION;
    float2 quadUv       : TEXCOORD0;
};

Texture2D firstTexture : register( t0 );
Texture2D secondTexture : register( t1 );
Texture2D thirdTexture : register( t2 );
Texture3D fourthTexture : register( t3 );
SamplerState firstSampler : register( s0 );
SamplerState secondSampler : register( s1 );
SamplerState thirdSampler : register( s2 );
SamplerState fourthSampler : register( s3 );

float3 srgbToLinear( float3 c )
{
    return lerp( c / 12.92, pow( ( c + 0.055 ) / 1.055, 2.4 ), step( 0.04045, c ) );
}

float3 linearToSrgb( float3 c )
{
    return lerp( c * 12.92, 1.055 * pow( c, 1.0 / 2.4 ) - 0.055, step( 0.0031308, c ) );
}

float4 GucefTonemapPS( STonemapVertexOut input, uniform float4 exposureParams, uniform float4 bloomTint, uniform float4 lutParams, uniform float4 vignetteParams, uniform float4 vignetteColour ) : SV_Target
{
    float4 scene = firstTexture.SampleLevel( firstSampler, input.quadUv, 0.0 );
    float exposure = exposureParams.x;
    if( exposureParams.y > 0.5 )
        exposure *= exp2( -thirdTexture.SampleLevel( thirdSampler, float2( 0.5, 0.5 ), 0.0 ).x ) / 1.2;
    float3 colour = scene.rgb * exposure;
    if( dot( bloomTint.rgb, float3( 1.0, 1.0, 1.0 ) ) > 0.0 )
        colour += secondTexture.SampleLevel( secondSampler, input.quadUv, 0.0 ).rgb * bloomTint.rgb;

    if( vignetteParams.x > 0.0 )
    {
        float2 d = abs( input.quadUv - 0.5 ) * vignetteParams.x;
        colour *= lerp( vignetteColour.rgb, float3( 1.0, 1.0, 1.0 ), pow( saturate( 1.0 - dot( d, d ) ), vignetteParams.y ) );
    }

    float3 display;
    if( lutParams.w > 0.5 )
    {
        float3 ev = log2( max( colour, 1.0e-12 ) / 0.18 );
        float3 encoded = saturate( ( ev - lutParams.y ) / ( lutParams.z - lutParams.y ) );
        display = fourthTexture.SampleLevel( fourthSampler, ( encoded * ( lutParams.x - 1.0 ) + 0.5 ) / lutParams.x, 0.0 ).rgb;
    }
    else
        display = linearToSrgb( saturate( colour ) );
    return float4( vignetteColour.w > 0.5 ? srgbToLinear( display ) : display, scene.a );
}
