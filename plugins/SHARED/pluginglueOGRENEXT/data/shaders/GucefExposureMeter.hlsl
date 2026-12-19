// The automatic exposure (COgreNextExposureMeter) for Direct3D 11, shader model 4: the entry point GucefExposureMeterPS does what
// GucefExposureMeter_fs.glsl does, where the passes are described. The vertex program is GucefBloomVS.

struct SExposureMeterVertexOut
{
    float4 clipPosition : SV_POSITION;
    float2 quadUv       : TEXCOORD0;
};

Texture2D firstTexture : register( t0 );
Texture2D secondTexture : register( t1 );
SamplerState firstSampler : register( s0 );
SamplerState secondSampler : register( s1 );

float2 luminanceTexel( int index )
{
    return firstTexture.Load( int3( index % 64, index / 64, 0 ) ).xy;
}

float2 meanLuminance()
{
    float2 sum = float2( 0.0, 0.0 );
    [loop] for( int i = 0; i < 4096; ++i )
        sum += luminanceTexel( i );
    return sum.y > 0.0 ? float2( sum.x / sum.y, 1.0 ) : float2( 0.0, 0.0 );
}

float2 histogramLuminance( float4 histogramParams )
{
    // x the weight, y the sum of a step
    float2 bins[640];
    [loop] for( int c = 0; c < 640; ++c )
        bins[c] = float2( 0.0, 0.0 );
    float total = 0.0;
    [loop] for( int i = 0; i < 4096; ++i )
    {
        float2 texel = luminanceTexel( i );
        if( texel.y > 0.0 )
        {
            float value = clamp( texel.x / texel.y, -24.0, 16.0 );
            int bin = int( clamp( ( value + 24.0 ) * 16.0, 0.0, 639.0 ) );
            bins[bin] += float2( texel.y, texel.y * value );
            total += texel.y;
        }
    }
    float low = total * histogramParams.x;
    float high = total * histogramParams.y;
    float passed = 0.0;
    float sum = 0.0;
    float sumWeight = 0.0;
    float atLow = 0.0;
    bool hasAtLow = false;
    [loop] for( int b = 0; b < 640; ++b )
    {
        float weight = bins[b].x;
        if( weight > 0.0 )
        {
            float mean = bins[b].y / weight;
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
    return total > 0.0 ? float2( sumWeight > 0.0 ? sum / sumWeight : atLow, 1.0 ) : float2( 0.0, 0.0 );
}

float4 GucefExposureMeterPS( SExposureMeterVertexOut input, uniform float4 meterParams, uniform float4 adaptParams, uniform float4 histogramParams ) : SV_Target
{
    if( meterParams.x < 0.5 )
    {
        float logSum = 0.0;
        for( int y = 0; y < 4; ++y )
        {
            for( int x = 0; x < 4; ++x )
            {
                float2 offset = ( float2( x, y ) - float2( 1.5, 1.5 ) ) / 256.0;
                float luminance = dot( firstTexture.SampleLevel( firstSampler, input.quadUv + offset, 0.0 ).rgb, float3( 0.2126, 0.7152, 0.0722 ) );
                logSum += clamp( log2( max( luminance, 5.9604645e-8 ) ), -24.0, 16.0 );
            }
        }
        float2 fromCentre = ( input.quadUv - float2( 0.5, 0.5 ) ) * 2.0;
        float weight = meterParams.y > 0.5 ? 1.0 - 0.375 * dot( fromCentre, fromCentre ) : 1.0;
        return float4( weight * logSum / 16.0, weight, 0.0, 1.0 );
    }
    if( meterParams.x < 1.5 )
    {
        float2 metered = float2( 0.0, 0.0 );
        [branch] if( meterParams.z > 0.5 )
            metered = histogramLuminance( histogramParams );
        else
            metered = meanLuminance();
        float exposure = secondTexture.Load( int3( 0, 0, 0 ) ).x;
        if( meterParams.w > 0.5 )
            exposure = histogramParams.z;
        else if( metered.y > 0.5 )
        {
            float target = clamp( metered.x + 3.0, adaptParams.x, adaptParams.y );
            exposure += ( target - exposure ) * ( target < exposure ? adaptParams.z : adaptParams.w );
        }
        return float4( exposure, metered, 0.0 );
    }
    return firstTexture.Load( int3( 0, 0, 0 ) );
}
