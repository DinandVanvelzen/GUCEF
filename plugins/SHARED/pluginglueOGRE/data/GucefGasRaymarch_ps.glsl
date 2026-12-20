OGRE_NATIVE_GLSL_VERSION_DIRECTIVE
// The ray march of a gas volume (CGasVolumeRenderable). The volume is the box boxMin .. boxMin + boxSize in its own
// frame, the grids are sampled by the position in the box as 0..1 coordinates (the cell centres of the grids lie at
// ( i + 0.5 ) / n). Along the ray, from where it enters the box (or the camera, inside) to where it leaves, at
// 'steps' equal intervals sampled at their middle:
//   Dn = clamp( ( D - densityRange.x ) / ( densityRange.y - densityRange.x ), 0, 1 ), Tn likewise with temperatureRange
//   sigma = densityGain * Dn + temperatureOpacityGain * Tn          extinction per metre
//   a = 1 - exp( -sigma * ds )
//   c = ramp( Tn ) * temperatureColourGain + albedo * ( lightColour0 * transmittance0 + lightColour1 * transmittance1 )
// composited front to back, premultiplied: colour += ( 1 - alpha ) * a * c * tint, alpha += ( 1 - alpha ) * a.
// The transmittances are the baked light grids of CGasGridSolver::BakeLighting (one per light, 1 where there is none).
// The ray stops when 1 - alpha is below 0.003.
#include <OgreUnifiedShader.h>
#ifdef OGRE_GLSLES
// the distances and the noise need more than the medium precision that is the default there
precision highp float;
#endif

SAMPLER3D(gasDensity, 0);
SAMPLER3D(gasTemperature, 1);
SAMPLER2D(gasRamp, 2);
SAMPLER3D(gasLight0, 3);
SAMPLER3D(gasLight1, 4);

OGRE_UNIFORMS(
uniform vec4 cameraObject;
uniform vec4 boxMin;
uniform vec4 boxSize;
uniform vec4 gasParams;
uniform vec4 gasRanges;
uniform vec4 gasColour;
uniform vec4 gasLight0Colour;
uniform vec4 gasLight1Colour;
)

#define GUCEF_GAS_MAX_STEPS 256

MAIN_PARAMETERS
IN(vec3 oPosition, TEXCOORD0)
MAIN_DECLARATION
{
    // gasParams: x densityGain, y temperatureOpacityGain, z albedo, w step in metres
    // gasRanges: x,y density range, z,w temperature range
    // gasColour: rgb tint times temperatureColourGain is applied per term below, w overall opacity factor
    // gasLight0Colour / gasLight1Colour: rgb colour times intensity, w temperatureColourGain
    vec3 origin = cameraObject.xyz;
    vec3 direction = normalize(oPosition - origin);

    vec3 safe = vec3(direction.x == 0.0 ? 1.0e-6 : direction.x, direction.y == 0.0 ? 1.0e-6 : direction.y, direction.z == 0.0 ? 1.0e-6 : direction.z);
    vec3 inverse = vec3(1.0) / safe;
    vec3 t0 = (boxMin.xyz - origin) * inverse;
    vec3 t1 = (boxMin.xyz + boxSize.xyz - origin) * inverse;
    vec3 tMin = min(t0, t1);
    vec3 tMax = max(t0, t1);
    float tNear = max(max(max(tMin.x, tMin.y), tMin.z), 0.0);
    float tFar = min(min(tMax.x, tMax.y), tMax.z);

    vec4 result = vec4(0.0, 0.0, 0.0, 0.0);
    if (tFar > tNear)
    {
        float rayLength = tFar - tNear;
        float stepCount = min(ceil(rayLength / max(gasParams.w, 1.0e-4)), float(GUCEF_GAS_MAX_STEPS));
        float ds = rayLength / stepCount;
        vec3 invSize = vec3(1.0) / boxSize.xyz;
        float densityScale = 1.0 / max(gasRanges.y - gasRanges.x, 1.0e-6);
        float temperatureScale = 1.0 / max(gasRanges.w - gasRanges.z, 1.0e-6);
        vec3 accumulated = vec3(0.0);
        float alpha = 0.0;
        for (int i = 0; i < GUCEF_GAS_MAX_STEPS; ++i)
        {
            if (float(i) >= stepCount || alpha > 0.997)
                break;
            vec3 point = origin + direction * (tNear + (float(i) + 0.5) * ds);
            vec3 uvw = (point - boxMin.xyz) * invSize;
            float density = texture3D(gasDensity, uvw).x;
            float temperature = texture3D(gasTemperature, uvw).x;
            float dn = clamp((density - gasRanges.x) * densityScale, 0.0, 1.0);
            float tn = clamp((temperature - gasRanges.z) * temperatureScale, 0.0, 1.0);
            float sigma = gasParams.x * dn + gasParams.y * tn;
            float a = 1.0 - exp(-sigma * ds);
            if (a > 0.0)
            {
                vec3 ramp = texture2D(gasRamp, vec2((tn * 255.0 + 0.5) / 256.0, 0.5)).rgb;
                float l0 = texture3D(gasLight0, uvw).x;
                float l1 = texture3D(gasLight1, uvw).x;
                vec3 lit = gasLight0Colour.rgb * l0 + gasLight1Colour.rgb * l1;
                vec3 c = (ramp * gasLight0Colour.w + gasParams.z * lit) * gasColour.rgb;
                float w = (1.0 - alpha) * a;
                accumulated += w * c;
                alpha += w;
            }
        }
        result = vec4(accumulated, alpha) * gasColour.w;
    }
    gl_FragColor = result;
}
