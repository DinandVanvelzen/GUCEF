// The bloom (COgreNextBloom) for Direct3D 11, shader model 4: the entry points GucefBloomVS and GucefBloomPS do what GucefBloom_vs.glsl
// and GucefBloom_fs.glsl do, where the passes are described.

struct SBloomVertexOut
{
    float4 clipPosition : SV_POSITION;
    float2 quadUv       : TEXCOORD0;
};

SBloomVertexOut GucefBloomVS( float2 vertex : POSITION, float2 uv0 : TEXCOORD0, uniform float4x4 worldViewProj )
{
    SBloomVertexOut output;
    output.clipPosition = mul( worldViewProj, float4( vertex, 0.0, 1.0 ) );
    output.quadUv = uv0;
    return output;
}

Texture2D firstTexture : register( t0 );
Texture2D secondTexture : register( t1 );
Texture2D thirdTexture : register( t2 );
SamplerState firstSampler : register( s0 );
SamplerState secondSampler : register( s1 );
SamplerState thirdSampler : register( s2 );

float3 first( float2 uv )
{
    return firstTexture.SampleLevel( firstSampler, uv, 0.0 ).rgb;
}

float3 second( float2 uv )
{
    return secondTexture.SampleLevel( secondSampler, uv, 0.0 ).rgb;
}

float exposure( float4 bloomParams )
{
    return bloomParams.y * ( bloomParams.z > 0.5 ? exp2( -thirdTexture.SampleLevel( thirdSampler, float2( 0.5, 0.5 ), 0.0 ).x ) / 1.2 : 1.0 );
}

float3 bright( float2 uv, float4 bloomParams )
{
    float3 colour = first( uv ) * exposure( bloomParams );
    float luminance = dot( colour, float3( 0.3, 0.59, 0.11 ) );
    float amount = bloomParams.x <= -1.0 ? 1.0 : clamp( ( luminance - bloomParams.x ) * 0.5, 0.0, 1.0 );
    return colour * amount;
}

float4 GucefBloomPS( SBloomVertexOut input, uniform float4 bloomParams ) : SV_Target
{
    uint width;
    uint height;
    firstTexture.GetDimensions( width, height );
    float2 d = 1.0 / float2( width, height );
    float2 uv = input.quadUv;
    if( bloomParams.w < 0.5 )
    {
        float2 h = d * 0.5;
        float3 sum = bright( uv + float2( -h.x, -h.y ), bloomParams ) + bright( uv + float2( h.x, -h.y ), bloomParams ) + bright( uv + float2( -h.x, h.y ), bloomParams ) + bright( uv + float2( h.x, h.y ), bloomParams );
        return float4( sum * 0.25, 1.0 );
    }
    else if( bloomParams.w < 1.5 )
    {
        float3 corners = first( uv + d * float2( -2.0, 2.0 ) ) + first( uv + d * float2( 2.0, 2.0 ) ) + first( uv + d * float2( -2.0, -2.0 ) ) + first( uv + d * float2( 2.0, -2.0 ) );
        float3 sides = first( uv + d * float2( 0.0, 2.0 ) ) + first( uv + d * float2( -2.0, 0.0 ) ) + first( uv + d * float2( 2.0, 0.0 ) ) + first( uv + d * float2( 0.0, -2.0 ) );
        float3 inner = first( uv + d * float2( -1.0, 1.0 ) ) + first( uv + d * float2( 1.0, 1.0 ) ) + first( uv + d * float2( -1.0, -1.0 ) ) + first( uv + d * float2( 1.0, -1.0 ) );
        return float4( first( uv ) * 0.125 + corners * 0.03125 + sides * 0.0625 + inner * 0.125, 1.0 );
    }
    else if( bloomParams.w < 2.5 )
    {
        secondTexture.GetDimensions( width, height );
        d = 1.0 / float2( width, height );
        float3 corners = second( uv + d * float2( -1.0, 1.0 ) ) + second( uv + d * float2( 1.0, 1.0 ) ) + second( uv + d * float2( -1.0, -1.0 ) ) + second( uv + d * float2( 1.0, -1.0 ) );
        float3 sides = second( uv + d * float2( 0.0, 1.0 ) ) + second( uv + d * float2( -1.0, 0.0 ) ) + second( uv + d * float2( 1.0, 0.0 ) ) + second( uv + d * float2( 0.0, -1.0 ) );
        float3 tent = ( corners + sides * 2.0 + second( uv ) * 4.0 ) * 0.0625;
        return float4( lerp( first( uv ), tent, bloomParams.x ), 1.0 );
    }
    else
    {
        float4 scene = firstTexture.SampleLevel( firstSampler, uv, 0.0 );
        return float4( scene.rgb * exposure( bloomParams ) + second( uv ) * bloomParams.x, scene.a );
    }
}
