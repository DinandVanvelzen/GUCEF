// The gas volume (COgreNextGasVolume) for Metal: the entry points GucefGasVS and GucefGasPS do what GucefGasRaymarch_vs.glsl and
// GucefGasRaymarch_fs.glsl do, where the model is described.

#include <metal_stdlib>
using namespace metal;

struct SGasVertexIn
{
    float4 position [[attribute( VES_POSITION )]];
};

struct SGasVertexOut
{
    float4 clipPosition [[position]];
    float3 position;
};

struct SGasVertexParameters
{
    float4x4 worldViewProj;
};

vertex SGasVertexOut GucefGasVS( SGasVertexIn input [[stage_in]],
                                 constant SGasVertexParameters& parameters [[buffer( PARAMETER_SLOT )]] )
{
    SGasVertexOut output;
    output.position = input.position.xyz;
    output.clipPosition = parameters.worldViewProj * float4( input.position.xyz, 1.0 );
    return output;
}

struct SGasParameters
{
    float4 cameraObject;
    float4 boxMin;
    float4 boxSize;
    float4 gasParams;
    float4 gasRanges;
    float4 gasColour;
    float4 gasLight0Colour;
    float4 gasLight1Colour;
};

constant int MaxSteps = 256;

fragment float4 GucefGasPS( SGasVertexOut input [[stage_in]],
    texture3d<float> gasDensity [[texture( 0 )]],
    sampler densitySampler [[sampler( 0 )]],
    texture3d<float> gasTemperature [[texture( 1 )]],
    sampler temperatureSampler [[sampler( 1 )]],
    texture2d<float> gasRamp [[texture( 2 )]],
    sampler rampSampler [[sampler( 2 )]],
    texture3d<float> gasLight0 [[texture( 3 )]],
    sampler light0Sampler [[sampler( 3 )]],
    texture3d<float> gasLight1 [[texture( 4 )]],
    sampler light1Sampler [[sampler( 4 )]],
    constant SGasParameters& parameters [[buffer( PARAMETER_SLOT )]] )
{
    // gasParams: x densityGain, y temperatureOpacityGain, z albedo, w step in metres
    // gasRanges: x,y density range, z,w temperature range
    // gasColour: rgb tint times temperatureColourGain is applied per term below, w overall opacity factor
    // gasLight0Colour / gasLight1Colour: rgb colour times intensity, w temperatureColourGain
    float3 origin = parameters.cameraObject.xyz;
    float3 direction = normalize(input.position - origin);

    float3 safe = float3(direction.x == 0.0 ? 1.0e-6 : direction.x, direction.y == 0.0 ? 1.0e-6 : direction.y, direction.z == 0.0 ? 1.0e-6 : direction.z);
    float3 inverse = float3(1.0) / safe;
    float3 t0 = (parameters.boxMin.xyz - origin) * inverse;
    float3 t1 = (parameters.boxMin.xyz + parameters.boxSize.xyz - origin) * inverse;
    float3 tMin = min(t0, t1);
    float3 tMax = max(t0, t1);
    float tNear = max(max(max(tMin.x, tMin.y), tMin.z), 0.0);
    float tFar = min(min(tMax.x, tMax.y), tMax.z);

    float4 result = float4(0.0, 0.0, 0.0, 0.0);
    if (tFar > tNear)
    {
        float rayLength = tFar - tNear;
        float stepCount = min(ceil(rayLength / max(parameters.gasParams.w, 1.0e-4)), float(MaxSteps));
        float ds = rayLength / stepCount;
        float3 invSize = float3(1.0) / parameters.boxSize.xyz;
        float densityScale = 1.0 / max(parameters.gasRanges.y - parameters.gasRanges.x, 1.0e-6);
        float temperatureScale = 1.0 / max(parameters.gasRanges.w - parameters.gasRanges.z, 1.0e-6);
        float3 accumulated = float3(0.0);
        float alpha = 0.0;
        for (int i = 0; i < MaxSteps; ++i)
        {
            if (float(i) >= stepCount || alpha > 0.997)
                break;
            float3 position = origin + direction * (tNear + (float(i) + 0.5) * ds);
            float3 uvw = (position - parameters.boxMin.xyz) * invSize;
            float density = gasDensity.sample( densitySampler, uvw, level( 0.0 ) ).x;
            float temperature = gasTemperature.sample( temperatureSampler, uvw, level( 0.0 ) ).x;
            float dn = clamp((density - parameters.gasRanges.x) * densityScale, 0.0, 1.0);
            float tn = clamp((temperature - parameters.gasRanges.z) * temperatureScale, 0.0, 1.0);
            float sigma = parameters.gasParams.x * dn + parameters.gasParams.y * tn;
            float a = 1.0 - exp(-sigma * ds);
            if (a > 0.0)
            {
                float3 ramp = gasRamp.sample( rampSampler, float2((tn * 255.0 + 0.5) / 256.0, 0.5), level( 0.0 ) ).rgb;
                float l0 = gasLight0.sample( light0Sampler, uvw, level( 0.0 ) ).x;
                float l1 = gasLight1.sample( light1Sampler, uvw, level( 0.0 ) ).x;
                float3 lit = parameters.gasLight0Colour.rgb * l0 + parameters.gasLight1Colour.rgb * l1;
                float3 c = (ramp * parameters.gasLight0Colour.w + parameters.gasParams.z * lit) * parameters.gasColour.rgb;
                float w = (1.0 - alpha) * a;
                accumulated += w * c;
                alpha += w;
            }
        }
        result = float4(accumulated, alpha) * parameters.gasColour.w;
    }
    return result;
}
