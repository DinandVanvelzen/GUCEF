OGRE_NATIVE_GLSL_VERSION_DIRECTIVE
// The look up tables of the atmosphere (CAtmosphereLuts), one pass per table selected with GUCEF_ATMOSPHERE_PASS:
//   1 transmittance (256 x 64): the transmittance to the top of the atmosphere, Bruneton and Neyret parameterisation
//   2 multiple scattering (32 x 32): the luminance of all orders above one per unit of sun illuminance, Hillaire 2020:
//     the second order luminance L2 and the transfer f of an isotropic medium, averaged over 64 directions, give
//     L2 / ( 1 - f ); the ground reflects the sun with its albedo
//   3 sky view (192 x 108): the luminance seen from the camera height per unit of sun illuminance, single scattering
//     with the Rayleigh and Henyey-Greenstein phases plus the multiple scattering of table 2
//   4 aerial perspective (1024 x 32, 32 slices of 32 x 32): the inscattering per unit of sun illuminance (rgb) and the
//     mean transmittance (a) from the camera to the end of each slice, the layout of GucefHeightFog.glsl
// The texel is taken from the window position of the fragment, so the table does not depend on how the render system
// orients a render texture. Lengths are kilometres.
// GLSL before 1.30 has the texture functions with an explicit level in a fragment program from an extension only
#if defined(OGRE_GLSL) && __VERSION__ < 130
#extension GL_ARB_shader_texture_lod : require
#endif
#include <OgreUnifiedShader.h>
#ifdef OGRE_GLSLES
// the distances and the noise need more than the medium precision that is the default there
precision highp float;
#endif

SAMPLER2D(transmittanceLut, 0);
SAMPLER2D(multiScatteringLut, 1);

OGRE_UNIFORMS(
uniform vec4 atmoRadii;
uniform vec4 atmoRayleigh;
uniform vec4 atmoMieScattering;
uniform vec4 atmoMieExtinction;
uniform vec4 atmoOzone;
uniform vec4 atmoOzoneShape;
uniform vec4 atmoGround;
uniform vec4 atmoView;
uniform vec4 atmoSun;
uniform vec4 atmoTarget;
)

#include "GucefAtmosphereCommon.glsl"

// atmoView: camera height above the ground sphere (km), the distance the aerial perspective table covers (km)
// atmoSun: the unit vector towards the sun
// atmoTarget: the width and height of the table in texels

// The light scattered towards the origin along a ray, per unit of sun illuminance: single scattering with the phase
// functions (or the isotropic phase), and the multiple scattering of the table when 'useMultiScattering'
void GUCEF_integrateScattering(vec3 origin, vec3 direction, vec3 sunDirection, float maxLength, int steps, bool isotropic,
                               bool useMultiScattering, out vec3 luminance, out vec3 throughputOut, out vec3 transfer)
{
    luminance = vec3_splat(0.0);
    transfer = vec3_splat(0.0);
    throughputOut = vec3_splat(1.0);
    float bottom = atmoRadii.x;
    float top = atmoRadii.y;
    float tTop = GUCEF_raySphere(origin, direction, top);
    if (tTop < 0.0)
        return;
    float tGround = GUCEF_raySphere(origin, direction, bottom);
    float tMax = tTop;
    if (tGround > 0.0)
        tMax = min(tMax, tGround);
    tMax = min(tMax, maxLength);

    float cosAngle = dot(direction, sunDirection);
    float phaseR = isotropic ? 1.0 / (4.0 * GUCEF_PI) : GUCEF_rayleighPhase(cosAngle);
    float phaseM = isotropic ? 1.0 / (4.0 * GUCEF_PI) : GUCEF_miePhase(atmoMieScattering.w, cosAngle);

    vec3 throughput = vec3_splat(1.0);
    float dt = tMax / float(steps);
    // a constant loop bound (GLSL ES 1.0) with the step count as the end
    for (int i = 0; i < 64; ++i)
    {
        if (i >= steps)
            break;
        float t = (float(i) + 0.5) * dt;
        vec3 position = origin + direction * t;
        float r = length(position);
        float height = max(r - bottom, 0.0);
        vec3 up = position / r;
        float cosSunZenith = dot(up, sunDirection);

        vec3 rayleigh = GUCEF_rayleighScattering(height);
        vec3 mie = GUCEF_mieScattering(height);
        vec3 scattering = rayleigh + mie;
        vec3 extinction = GUCEF_extinction(height);
        vec3 stepTransmittance = exp(-extinction * dt);

        vec3 sunTransmittance = GUCEF_transmittanceToTop(transmittanceLut, r, cosSunZenith);
        vec3 inscattered = sunTransmittance * (rayleigh * phaseR + mie * phaseM);
        if (useMultiScattering)
            inscattered += scattering * GUCEF_multiScattering(multiScatteringLut, cosSunZenith, height);

        // the integral of the source over the step with the transmittance falling inside it
        vec3 safeExtinction = max(extinction, vec3_splat(1.0e-9));
        luminance += throughput * (inscattered - inscattered * stepTransmittance) / safeExtinction;
        transfer += throughput * (scattering - scattering * stepTransmittance) / safeExtinction;
        throughput *= stepTransmittance;
    }
    throughputOut = throughput;
}

MAIN_PARAMETERS
IN(vec2 oUv0, TEXCOORD0)
MAIN_DECLARATION
{
    vec2 texel = floor(gl_FragCoord.xy);
    vec2 uv = (texel + vec2_splat(0.5)) / atmoTarget.xy;
    float bottom = atmoRadii.x;
    float top = atmoRadii.y;

#if GUCEF_ATMOSPHERE_PASS == 1
    float xMu = GUCEF_unitFromTexel(uv.x, 256.0);
    float xR = GUCEF_unitFromTexel(uv.y, 64.0);
    float H = sqrt(top * top - bottom * bottom);
    float rho = H * xR;
    float r = sqrt(rho * rho + bottom * bottom);
    float dMin = top - r;
    float dMax = rho + H;
    float d = dMin + xMu * (dMax - dMin);
    float mu = 1.0;
    if (d > 0.0)
        mu = clamp((H * H - rho * rho - d * d) / (2.0 * r * d), -1.0, 1.0);
    vec3 origin = vec3(0.0, r, 0.0);
    vec3 direction = vec3(sqrt(max(1.0 - mu * mu, 0.0)), mu, 0.0);
    vec3 depth = vec3_splat(0.0);
    float dt = d / 64.0;
    for (int i = 0; i < 64; ++i)
    {
        vec3 position = origin + direction * ((float(i) + 0.5) * dt);
        depth += GUCEF_extinction(max(length(position) - bottom, 0.0)) * dt;
    }
    gl_FragColor = vec4(exp(-depth), 1.0);

#elif GUCEF_ATMOSPHERE_PASS == 2
    float cosSunZenith = GUCEF_unitFromTexel(uv.x, 32.0) * 2.0 - 1.0;
    float height = max(GUCEF_unitFromTexel(uv.y, 32.0) * (top - bottom), 1.0e-3);
    vec3 origin = vec3(0.0, bottom + height, 0.0);
    vec3 sunDirection = vec3(sqrt(saturate(1.0 - cosSunZenith * cosSunZenith)), cosSunZenith, 0.0);
    vec3 secondOrder = vec3_splat(0.0);
    vec3 transferSum = vec3_splat(0.0);
    for (int i = 0; i < 8; ++i)
    {
        for (int j = 0; j < 8; ++j)
        {
            // 64 directions of equal solid angle
            float cosTheta = 1.0 - 2.0 * (float(i) + 0.5) / 8.0;
            float phi = 2.0 * GUCEF_PI * (float(j) + 0.5) / 8.0;
            float sinTheta = sqrt(saturate(1.0 - cosTheta * cosTheta));
            vec3 direction = vec3(sinTheta * cos(phi), cosTheta, sinTheta * sin(phi));
            vec3 luminance;
            vec3 throughput;
            vec3 transfer;
            GUCEF_integrateScattering(origin, direction, sunDirection, 1.0e9, 20, true, false, luminance, throughput, transfer);

            // the ground lit by the sun, a Lambert reflector
            float tGround = GUCEF_raySphere(origin, direction, bottom);
            if (tGround > 0.0)
            {
                vec3 ground = origin + direction * tGround;
                vec3 normal = normalize(ground);
                float cosSun = dot(normal, sunDirection);
                vec3 sunAtGround = GUCEF_transmittanceToTop(transmittanceLut, bottom, cosSun);
                luminance += throughput * sunAtGround * saturate(cosSun) * atmoGround.rgb / GUCEF_PI;
            }
            secondOrder += luminance;
            transferSum += transfer;
        }
    }
    secondOrder /= 64.0;
    // the transfer of an isotropic medium: the scattered share times the isotropic phase over the sphere
    vec3 f = transferSum / 64.0;
    gl_FragColor = vec4(secondOrder / max(vec3_splat(1.0) - f, vec3_splat(1.0e-3)), 1.0);

#elif GUCEF_ATMOSPHERE_PASS == 3
    float r = bottom + max(atmoView.x, 1.0e-3);
    float u = GUCEF_unitFromTexel(uv.x, 192.0);
    float v = GUCEF_unitFromTexel(uv.y, 108.0);
    float zenithHorizon = GUCEF_zenithHorizonAngle(r);
    float beta = GUCEF_PI - zenithHorizon;
    float viewZenith = 0.0;
    if (v < 0.5)
    {
        float c = 1.0 - 2.0 * v;
        viewZenith = zenithHorizon * (1.0 - c * c);
    }
    else
    {
        float c = 2.0 * v - 1.0;
        viewZenith = zenithHorizon + beta * c * c;
    }
    float cosAzimuth = 1.0 - 2.0 * u * u;
    float sinAzimuth = sqrt(saturate(1.0 - cosAzimuth * cosAzimuth));
    float sinZenith = sin(viewZenith);
    vec3 direction = vec3(sinZenith * cosAzimuth, cos(viewZenith), sinZenith * sinAzimuth);
    float cosSunZenith = clamp(atmoSun.y, -1.0, 1.0);
    vec3 sunDirection = vec3(sqrt(saturate(1.0 - cosSunZenith * cosSunZenith)), cosSunZenith, 0.0);
    vec3 luminance;
    vec3 throughput;
    vec3 transfer;
    GUCEF_integrateScattering(vec3(0.0, r, 0.0), direction, sunDirection, 1.0e9, 32, false, true, luminance, throughput, transfer);
    gl_FragColor = vec4(luminance, 1.0);

#else
    float r = bottom + max(atmoView.x, 1.0e-3);
    float slice = floor(texel.x / 32.0);
    float u = GUCEF_unitFromTexel((texel.x - slice * 32.0 + 0.5) / 32.0, 32.0);
    float v = GUCEF_unitFromTexel(uv.y, 32.0);
    // u: the angle about the up axis to the sun over pi; v: 0.5 + 0.5 sign( y ) sqrt( |y| ) of the view direction
    float azimuth = u * GUCEF_PI;
    float s = 2.0 * v - 1.0;
    float y = sign(s) * s * s;
    float horizontal = sqrt(saturate(1.0 - y * y));
    vec3 direction = vec3(horizontal * cos(azimuth), y, horizontal * sin(azimuth));
    float cosSunZenith = clamp(atmoSun.y, -1.0, 1.0);
    vec3 sunDirection = vec3(sqrt(saturate(1.0 - cosSunZenith * cosSunZenith)), cosSunZenith, 0.0);
    float sliceDistance = (slice + 1.0) / 32.0 * atmoView.y;
    vec3 luminance;
    vec3 throughput;
    vec3 transfer;
    GUCEF_integrateScattering(vec3(0.0, r, 0.0), direction, sunDirection, sliceDistance, 16, false, true, luminance, throughput, transfer);
    gl_FragColor = vec4(luminance, (throughput.r + throughput.g + throughput.b) / 3.0);
#endif
}
