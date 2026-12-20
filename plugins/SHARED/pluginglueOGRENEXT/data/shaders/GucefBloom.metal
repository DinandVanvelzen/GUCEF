// The bloom (COgreNextBloom) for Metal: the entry points GucefBloomVS and GucefBloomPS do what GucefBloom_vs.glsl and GucefBloom_fs.glsl
// do, where the passes are described.

#include <metal_stdlib>
using namespace metal;

struct SQuadVertexOut
{
    float4 clipPosition [[position]];
    float2 quadUv;
};

struct SBloomVertexIn
{
    float4 position [[attribute( VES_POSITION )]];
    float2 uv0      [[attribute( VES_TEXTURE_COORDINATES0 )]];
};

struct SBloomVertexParameters
{
    float4x4 worldViewProj;
};

vertex SQuadVertexOut GucefBloomVS( SBloomVertexIn input [[stage_in]],
                                    constant SBloomVertexParameters& parameters [[buffer( PARAMETER_SLOT )]] )
{
    SQuadVertexOut output;
    output.clipPosition = parameters.worldViewProj * float4( input.position.xy, 0.0, 1.0 );
    output.quadUv = input.uv0;
    return output;
}

struct SBloomParameters
{
    float4 bloomParams;
};

// The textures and the parameters are members, as Metal has neither outside of a function
struct SBloomPass
{
    texture2d<float> firstTexture;
    sampler firstSampler;
    texture2d<float> secondTexture;
    sampler secondSampler;
    texture2d<float> thirdTexture;
    sampler thirdSampler;
    constant SBloomParameters* parameters;

    float3 first( float2 uv )
    {
        return firstTexture.sample( firstSampler, uv, level( 0.0 ) ).rgb;
    }

    float3 second( float2 uv )
    {
        return secondTexture.sample( secondSampler, uv, level( 0.0 ) ).rgb;
    }

    float exposure()
    {
        return parameters->bloomParams.y * ( parameters->bloomParams.z > 0.5 ? exp2( -thirdTexture.sample( thirdSampler, float2( 0.5, 0.5 ), level( 0.0 ) ).x ) / 1.2 : 1.0 );
    }

    float3 bright( float2 uv )
    {
        float3 colour = first( uv ) * exposure();
        float luminance = dot( colour, float3( 0.3, 0.59, 0.11 ) );
        float amount = parameters->bloomParams.x <= -1.0 ? 1.0 : clamp( ( luminance - parameters->bloomParams.x ) * 0.5, 0.0, 1.0 );
        return colour * amount;
    }

    float4 Main( float2 quadUv )
    {
        float2 d = 1.0 / float2( firstTexture.get_width(), firstTexture.get_height() );
        float2 uv = quadUv;
        if( parameters->bloomParams.w < 0.5 )
        {
            float2 h = d * 0.5;
            float3 sum = bright( uv + float2( -h.x, -h.y ) ) + bright( uv + float2( h.x, -h.y ) ) + bright( uv + float2( -h.x, h.y ) ) + bright( uv + float2( h.x, h.y ) );
            return float4( sum * 0.25, 1.0 );
        }
        else if( parameters->bloomParams.w < 1.5 )
        {
            float3 corners = first( uv + d * float2( -2.0, 2.0 ) ) + first( uv + d * float2( 2.0, 2.0 ) ) + first( uv + d * float2( -2.0, -2.0 ) ) + first( uv + d * float2( 2.0, -2.0 ) );
            float3 sides = first( uv + d * float2( 0.0, 2.0 ) ) + first( uv + d * float2( -2.0, 0.0 ) ) + first( uv + d * float2( 2.0, 0.0 ) ) + first( uv + d * float2( 0.0, -2.0 ) );
            float3 inner = first( uv + d * float2( -1.0, 1.0 ) ) + first( uv + d * float2( 1.0, 1.0 ) ) + first( uv + d * float2( -1.0, -1.0 ) ) + first( uv + d * float2( 1.0, -1.0 ) );
            return float4( first( uv ) * 0.125 + corners * 0.03125 + sides * 0.0625 + inner * 0.125, 1.0 );
        }
        else if( parameters->bloomParams.w < 2.5 )
        {
            d = 1.0 / float2( secondTexture.get_width(), secondTexture.get_height() );
            float3 corners = second( uv + d * float2( -1.0, 1.0 ) ) + second( uv + d * float2( 1.0, 1.0 ) ) + second( uv + d * float2( -1.0, -1.0 ) ) + second( uv + d * float2( 1.0, -1.0 ) );
            float3 sides = second( uv + d * float2( 0.0, 1.0 ) ) + second( uv + d * float2( -1.0, 0.0 ) ) + second( uv + d * float2( 1.0, 0.0 ) ) + second( uv + d * float2( 0.0, -1.0 ) );
            float3 tent = ( corners + sides * 2.0 + second( uv ) * 4.0 ) * 0.0625;
            return float4( mix( first( uv ), tent, parameters->bloomParams.x ), 1.0 );
        }
        else
        {
            float4 scene = firstTexture.sample( firstSampler, uv, level( 0.0 ) );
            return float4( scene.rgb * exposure() + second( uv ) * parameters->bloomParams.x, scene.a );
        }
    }
};

fragment float4 GucefBloomPS( SQuadVertexOut input [[stage_in]],
    texture2d<float> firstTexture [[texture( 0 )]],
    sampler firstSampler [[sampler( 0 )]],
    texture2d<float> secondTexture [[texture( 1 )]],
    sampler secondSampler [[sampler( 1 )]],
    texture2d<float> thirdTexture [[texture( 2 )]],
    sampler thirdSampler [[sampler( 2 )]],
    constant SBloomParameters& parameters [[buffer( PARAMETER_SLOT )]] )
{
    SBloomPass pass = { firstTexture, firstSampler, secondTexture, secondSampler, thirdTexture, thirdSampler, &parameters };
    return pass.Main( input.quadUv );
}
