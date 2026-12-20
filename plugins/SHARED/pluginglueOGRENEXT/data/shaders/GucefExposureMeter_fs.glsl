#version ogre_glsl_ver_330

// The passes of the automatic exposure (COgreNextExposureMeter), chosen by meterParams.x:
//   0  64 x 64 texels, each with ( weight x mean log2 of the luminance, weight ) of 4 x 4 samples of its part of the scene (firstTexture). The
//      weight is 1, or with meterParams.y the one that falls to 0.25 in the corners
//   1  one texel: the mean of these (firstTexture), or with meterParams.z the mean between the shares histogramParams.xy of a histogram with 16
//      steps per EV from -24 to 16. The EV100 of the last frame (secondTexture) moves to the one that meters it, between adaptParams.xy, by the
//      part adaptParams.z of the way for a brighter and adaptParams.w for a darker picture. With meterParams.w it is histogramParams.z.
//      The result is ( EV100, log2 of the metered luminance, 1 with a metered luminance, 0 )
//   2  a copy of firstTexture
// One source for the render systems GL3Plus (glsl) and Vulkan (glslvk); GucefExposureMeter.hlsl is the same for Direct3D 11 and
// GucefExposureMeter.metal for Metal.

vulkan_layout( ogre_t0 ) uniform texture2D firstTexture;
vulkan_layout( ogre_t1 ) uniform texture2D secondTexture;
vulkan( layout( ogre_s0 ) uniform sampler firstSampler; )
vulkan( layout( ogre_s1 ) uniform sampler secondSampler; )

vulkan( layout( ogre_P0 ) uniform Params { )
    uniform vec4 meterParams;
    uniform vec4 adaptParams;
    uniform vec4 histogramParams;
vulkan( }; )

vulkan_layout( location = 0 ) in vec2 quadUv;

vulkan_layout( location = 0 ) out vec4 fragColour;

vec2 luminanceTexel( int index )
{
    return texelFetch( vkSampler2D( firstTexture, firstSampler ), ivec2( index % 64, index / 64 ), 0 ).xy;
}

// x the log2 of the luminance, y 0 when nothing was metered
vec2 meanLuminance()
{
    vec2 sum = vec2( 0.0, 0.0 );
    for( int i = 0; i < 4096; ++i )
        sum += luminanceTexel( i );
    return sum.y > 0.0 ? vec2( sum.x / sum.y, 1.0 ) : vec2( 0.0, 0.0 );
}

vec2 histogramLuminance()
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
        vec2 texel = luminanceTexel( i );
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
        return vec2( 0.0, 0.0 );
    float low = total * histogramParams.x;
    float high = total * histogramParams.y;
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
    return vec2( sumWeight > 0.0 ? sum / sumWeight : atLow, 1.0 );
}

void main()
{
    if( meterParams.x < 0.5 )
    {
        float logSum = 0.0;
        for( int y = 0; y < 4; ++y )
        {
            for( int x = 0; x < 4; ++x )
            {
                vec2 offset = ( vec2( float( x ), float( y ) ) - vec2( 1.5, 1.5 ) ) / 256.0;
                float luminance = dot( textureLod( vkSampler2D( firstTexture, firstSampler ), quadUv + offset, 0.0 ).rgb, vec3( 0.2126, 0.7152, 0.0722 ) );
                logSum += clamp( log2( max( luminance, 5.9604645e-8 ) ), -24.0, 16.0 );
            }
        }
        vec2 fromCentre = ( quadUv - vec2( 0.5, 0.5 ) ) * 2.0;
        float weight = meterParams.y > 0.5 ? 1.0 - 0.375 * dot( fromCentre, fromCentre ) : 1.0;
        fragColour = vec4( weight * logSum / 16.0, weight, 0.0, 1.0 );
    }
    else if( meterParams.x < 1.5 )
    {
        vec2 metered = meterParams.z > 0.5 ? histogramLuminance() : meanLuminance();
        float exposure = texelFetch( vkSampler2D( secondTexture, secondSampler ), ivec2( 0, 0 ), 0 ).x;
        if( meterParams.w > 0.5 )
            exposure = histogramParams.z;
        else if( metered.y > 0.5 )
        {
            // EV100 = log2( luminance x 100 / 12.5 )
            float target = clamp( metered.x + 3.0, adaptParams.x, adaptParams.y );
            exposure += ( target - exposure ) * ( target < exposure ? adaptParams.z : adaptParams.w );
        }
        fragColour = vec4( exposure, metered, 0.0 );
    }
    else
        fragColour = texelFetch( vkSampler2D( firstTexture, firstSampler ), ivec2( 0, 0 ), 0 );
}
