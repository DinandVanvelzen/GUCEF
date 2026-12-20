// The automatic exposure (COgreNextExposureMeter) for Metal: the entry point GucefExposureMeterPS does what GucefExposureMeter_fs.glsl
// does, where the passes are described. The vertex program is GucefBloomVS.

#include <metal_stdlib>
using namespace metal;

struct SQuadVertexOut
{
    float4 clipPosition [[position]];
    float2 quadUv;
};

struct SExposureMeterParameters
{
    float4 meterParams;
    float4 adaptParams;
    float4 histogramParams;
};

// The textures and the parameters are members, as Metal has neither outside of a function
struct SExposureMeterPass
{
    texture2d<float> firstTexture;
    sampler firstSampler;
    texture2d<float> secondTexture;
    sampler secondSampler;
    constant SExposureMeterParameters* parameters;

    float2 luminanceTexel( int index )
    {
        return firstTexture.read( uint2( index % 64, index / 64 ) ).xy;
    }

    // x the log2 of the luminance, y 0 when nothing was metered
    float2 meanLuminance()
    {
        float2 sum = float2( 0.0, 0.0 );
        for( int i = 0; i < 4096; ++i )
            sum += luminanceTexel( i );
        return sum.y > 0.0 ? float2( sum.x / sum.y, 1.0 ) : float2( 0.0, 0.0 );
    }

    float2 histogramLuminance()
    {
        float binWeight[640];
        float binSum[640];
        for( int b = 0; b < 640; ++b )
        {
            binWeight[b] = 0.0;
            binSum[b] = 0.0;
        }
        float total = 0.0;
        for( int i = 0; i < 4096; ++i )
        {
            float2 texel = luminanceTexel( i );
            if( texel.y > 0.0 )
            {
                float value = clamp( texel.x / texel.y, -24.0, 16.0 );
                int bin = int( clamp( ( value + 24.0 ) * 16.0, 0.0, 639.0 ) );
                binWeight[bin] += texel.y;
                binSum[bin] += texel.y * value;
                total += texel.y;
            }
        }
        if( !( total > 0.0 ) )
            return float2( 0.0, 0.0 );
        float low = total * parameters->histogramParams.x;
        float high = total * parameters->histogramParams.y;
        float passed = 0.0;
        float sum = 0.0;
        float sumWeight = 0.0;
        float atLow = 0.0;
        bool hasAtLow = false;
        for( int b = 0; b < 640; ++b )
        {
            float weight = binWeight[b];
            if( weight > 0.0 )
            {
                float mean = binSum[b] / weight;
                if( !hasAtLow && passed + weight >= low )
                {
                    atLow = mean;
                    hasAtLow = true;
                }
                float part = min( passed + weight, high ) - max( passed, low );
                if( part > 0.0 )
                {
                    sum += part * mean;
                    sumWeight += part;
                }
                passed += weight;
            }
        }
        return float2( sumWeight > 0.0 ? sum / sumWeight : atLow, 1.0 );
    }

    float4 Main( float2 quadUv )
    {
        if( parameters->meterParams.x < 0.5 )
        {
            float logSum = 0.0;
            for( int y = 0; y < 4; ++y )
            {
                for( int x = 0; x < 4; ++x )
                {
                    float2 offset = ( float2( float( x ), float( y ) ) - float2( 1.5, 1.5 ) ) / 256.0;
                    float luminance = dot( firstTexture.sample( firstSampler, quadUv + offset, level( 0.0 ) ).rgb, float3( 0.2126, 0.7152, 0.0722 ) );
                    logSum += clamp( log2( max( luminance, 5.9604645e-8 ) ), -24.0, 16.0 );
                }
            }
            float2 fromCentre = ( quadUv - float2( 0.5, 0.5 ) ) * 2.0;
            float weight = parameters->meterParams.y > 0.5 ? 1.0 - 0.375 * dot( fromCentre, fromCentre ) : 1.0;
            return float4( weight * logSum / 16.0, weight, 0.0, 1.0 );
        }
        else if( parameters->meterParams.x < 1.5 )
        {
            float2 metered = parameters->meterParams.z > 0.5 ? histogramLuminance() : meanLuminance();
            float exposure = secondTexture.read( uint2( 0, 0 ) ).x;
            if( parameters->meterParams.w > 0.5 )
                exposure = parameters->histogramParams.z;
            else if( metered.y > 0.5 )
            {
                // EV100 = log2( luminance x 100 / 12.5 )
                float target = clamp( metered.x + 3.0, parameters->adaptParams.x, parameters->adaptParams.y );
                exposure += ( target - exposure ) * ( target < exposure ? parameters->adaptParams.z : parameters->adaptParams.w );
            }
            return float4( exposure, metered, 0.0 );
        }
        else
            return firstTexture.read( uint2( 0, 0 ) );
    }
};

fragment float4 GucefExposureMeterPS( SQuadVertexOut input [[stage_in]],
    texture2d<float> firstTexture [[texture( 0 )]],
    sampler firstSampler [[sampler( 0 )]],
    texture2d<float> secondTexture [[texture( 1 )]],
    sampler secondSampler [[sampler( 1 )]],
    constant SExposureMeterParameters& parameters [[buffer( PARAMETER_SLOT )]] )
{
    SExposureMeterPass pass = { firstTexture, firstSampler, secondTexture, secondSampler, &parameters };
    return pass.Main( input.quadUv );
}
