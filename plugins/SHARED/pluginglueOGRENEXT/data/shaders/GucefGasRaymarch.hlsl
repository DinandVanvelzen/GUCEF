// The gas volume (COgreNextGasVolume) for Direct3D 11, shader model 4: the entry points GucefGasVS and GucefGasPS do what
// GucefGasRaymarch_vs.glsl and GucefGasRaymarch_fs.glsl do, where the model is described.

struct SGasVertexOut
{
    float4 clipPosition : SV_POSITION;
    float3 position     : TEXCOORD0;
};

SGasVertexOut GucefGasVS( float3 vertex : POSITION, uniform float4x4 worldViewProj )
{
    SGasVertexOut output;
    output.position = vertex;
    output.clipPosition = mul( worldViewProj, float4( vertex, 1.0 ) );
    return output;
}

Texture3D gasDensity : register( t0 );
Texture3D gasTemperature : register( t1 );
Texture2D gasRamp : register( t2 );
Texture3D gasLight0 : register( t3 );
Texture3D gasLight1 : register( t4 );
SamplerState densitySampler : register( s0 );
SamplerState temperatureSampler : register( s1 );
SamplerState rampSampler : register( s2 );
SamplerState light0Sampler : register( s3 );
SamplerState light1Sampler : register( s4 );

static const int MaxSteps = 256;

float4 GucefGasPS( SGasVertexOut input,
                   uniform float4 cameraObject,
                   uniform float4 boxMin,
                   uniform float4 boxSize,
                   uniform float4 gasParams,
                   uniform float4 gasRanges,
                   uniform float4 gasColour,
                   uniform float4 gasLight0Colour,
                   uniform float4 gasLight1Colour ) : SV_Target
{
    // gasParams: x densityGain, y temperatureOpacityGain, z albedo, w step in metres
    // gasRanges: x,y density range, z,w temperature range
    // gasColour: rgb tint times temperatureColourGain is applied per term below, w overall opacity factor
    // gasLight0Colour / gasLight1Colour: rgb colour times intensity, w temperatureColourGain
    float3 origin = cameraObject.xyz;
    float3 direction = normalize(input.position - origin);

    float3 safe = float3(direction.x == 0.0 ? 1.0e-6 : direction.x, direction.y == 0.0 ? 1.0e-6 : direction.y, direction.z == 0.0 ? 1.0e-6 : direction.z);
    float3 inverse = float3( 1.0, 1.0, 1.0 ) / safe;
    float3 t0 = (boxMin.xyz - origin) * inverse;
    float3 t1 = (boxMin.xyz + boxSize.xyz - origin) * inverse;
    float3 tMin = min(t0, t1);
    float3 tMax = max(t0, t1);
    float tNear = max(max(max(tMin.x, tMin.y), tMin.z), 0.0);
    float tFar = min(min(tMax.x, tMax.y), tMax.z);

    float4 result = float4(0.0, 0.0, 0.0, 0.0);
    if (tFar > tNear)
    {
        float rayLength = tFar - tNear;
        float stepCount = min(ceil(rayLength / max(gasParams.w, 1.0e-4)), float(MaxSteps));
        float ds = rayLength / stepCount;
        float3 invSize = float3( 1.0, 1.0, 1.0 ) / boxSize.xyz;
        float densityScale = 1.0 / max(gasRanges.y - gasRanges.x, 1.0e-6);
        float temperatureScale = 1.0 / max(gasRanges.w - gasRanges.z, 1.0e-6);
        float3 accumulated = float3( 0.0, 0.0, 0.0 );
        float alpha = 0.0;
        for (int i = 0; i < MaxSteps; ++i)
        {
            if (float(i) >= stepCount || alpha > 0.997)
                break;
            float3 position = origin + direction * (tNear + (float(i) + 0.5) * ds);
            float3 uvw = (position - boxMin.xyz) * invSize;
            float density = gasDensity.SampleLevel( densitySampler, uvw, 0.0 ).x;
            float temperature = gasTemperature.SampleLevel( temperatureSampler, uvw, 0.0 ).x;
            float dn = clamp((density - gasRanges.x) * densityScale, 0.0, 1.0);
            float tn = clamp((temperature - gasRanges.z) * temperatureScale, 0.0, 1.0);
            float sigma = gasParams.x * dn + gasParams.y * tn;
            float a = 1.0 - exp(-sigma * ds);
            if (a > 0.0)
            {
                float3 ramp = gasRamp.SampleLevel( rampSampler, float2((tn * 255.0 + 0.5) / 256.0, 0.5), 0.0 ).rgb;
                float l0 = gasLight0.SampleLevel( light0Sampler, uvw, 0.0 ).x;
                float l1 = gasLight1.SampleLevel( light1Sampler, uvw, 0.0 ).x;
                float3 lit = gasLight0Colour.rgb * l0 + gasLight1Colour.rgb * l1;
                float3 c = (ramp * gasLight0Colour.w + gasParams.z * lit) * gasColour.rgb;
                float w = (1.0 - alpha) * a;
                accumulated += w * c;
                alpha += w;
            }
        }
        result = float4(accumulated, alpha) * gasColour.w;
    }
    return result;
}
