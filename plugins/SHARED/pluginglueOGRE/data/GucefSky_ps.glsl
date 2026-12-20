OGRE_NATIVE_GLSL_VERSION_DIRECTIVE
// The sky of a scene look (CSkyRenderable). The view direction of the fragment comes from its clip space position through
// the inverse projection and view matrices. skyParams.x selects the kind:
//   1 atmosphere: the sky view table of CAtmosphereLuts times the sun illuminance and the sky luminance factor, and the
//     sun disc seen through the transmittance of the atmosphere
//   2 gradient: zenith, horizon and ground colours times the intensity; the zenith and ground colours take over from the
//     horizon colour by |y| x falloff (the gradient sky of the HDRP with its diffusion, the Unreal sky sphere colours)
//   3 cube: the cube texture times the intensity, turned about the up axis by the rotation; the direction d samples the
//     face of d (+X, -X, +Y, -Y, +Z, -Z = _rt, _lf, _up, _dn, _fr, _bk)
//   4 equirectangular: u = 0.5 + atan2( x, -z ) / 2 pi (the forward axis -Z in the middle, +X to the right of it),
//     v = acos( y ) / pi (up in the first row), turned about the up axis by the rotation, times the intensity
//   5 Unity procedural: the scattering model of O'Neil (GPU Gems 2, chapter 16) with the Unity parameters, see below
// The sun disc (atmosphere and gradient kinds) has the luminance that gives the sun illuminance over its solid angle,
// with the limb darkening I( mu ) = 1 - 0.6 ( 1 - mu ) normalised to it; the stars (skyHorizon.w brightness) show when
// the sun is below the horizon. The clouds (GucefCloud.glsl) cover the sky and the stars: the sky times the
// transmittance of the clouds plus their light. The colour is multiplied by the exposure (skyParams.w).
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
SAMPLER2D(skyViewLut, 1);
SAMPLERCUBE(skyCube, 2);
SAMPLER2D(skyPanorama, 3);
SAMPLER3D(cloudShapeVolume, 4);
SAMPLER3D(cloudDetailVolume, 5);

OGRE_UNIFORMS(
uniform mat4 invProjection;
uniform mat4 invView;
uniform vec4 skyParams;
uniform vec4 skySun;
uniform vec4 skySunIlluminance;
uniform vec4 skyZenith;
uniform vec4 skyHorizon;
uniform vec4 skyGround;
uniform vec4 skyLuminance;
uniform vec4 skyUnity0;
uniform vec4 skyUnity1;
uniform vec4 skyUnity2;
uniform vec4 atmoRadii;
uniform vec4 atmoRayleigh;
uniform vec4 atmoMieScattering;
uniform vec4 atmoMieExtinction;
uniform vec4 atmoOzone;
uniform vec4 atmoOzoneShape;
uniform vec4 atmoGround;
uniform vec4 atmoView;
uniform vec4 cloudLayer;
uniform vec4 cloudShape;
uniform vec4 cloudWind;
uniform vec4 cloudAlbedo;
uniform vec4 cloudCamera;
)

#include "GucefAtmosphereCommon.glsl"
#include "GucefCloud.glsl"

float GUCEF_atan2(float y, float x)
{
#if defined(OGRE_HLSL) || defined(OGRE_CG)
    return atan2(y, x);
#else
    return atan(y, x);
#endif
}

vec3 GUCEF_srgbDecode(vec3 c)
{
    vec3 low = c / 12.92;
    vec3 high = pow((c + vec3_splat(0.055)) / 1.055, vec3_splat(2.4));
    return mix(low, high, step(vec3_splat(0.04045), c));
}

// The direction turned about the up axis by -angle (a texture turned by +angle)
vec3 GUCEF_turnAboutUp(vec3 d, float angle)
{
    float c = cos(angle);
    float s = sin(angle);
    return vec3(c * d.x + s * d.z, d.y, -s * d.x + c * d.z);
}

// The sun disc: the luminance of the point of the disc in 'direction', zero outside it
vec3 GUCEF_sunDisc(vec3 direction)
{
    float cosHalf = skySun.w;
    if (skySunIlluminance.w <= 0.0 || cosHalf >= 1.0)
        return vec3_splat(0.0);
    float cosAngle = dot(direction, skySun.xyz);
    if (cosAngle < cosHalf)
        return vec3_splat(0.0);
    float sinHalf = sqrt(saturate(1.0 - cosHalf * cosHalf));
    float sinAngle = sqrt(saturate(1.0 - cosAngle * cosAngle));
    float x = saturate(sinAngle / max(sinHalf, 1.0e-9));
    float mu = sqrt(saturate(1.0 - x * x));
    float solidAngle = 2.0 * GUCEF_PI * (1.0 - cosHalf);
    float limb = (1.0 - 0.6 * (1.0 - mu)) / (1.0 - 0.6 / 3.0);
    return skySunIlluminance.rgb * skySunIlluminance.w * limb / solidAngle;
}

vec3 GUCEF_atmosphereSky(vec3 direction)
{
    float r = atmoRadii.x + max(atmoView.x, 1.0e-3);
    float viewZenith = acos(clamp(direction.y, -1.0, 1.0));
    vec2 horizontal = vec2(direction.x, direction.z);
    vec2 sunHorizontal = vec2(skySun.x, skySun.z);
    float cosAzimuth = 1.0;
    float lengths = length(horizontal) * length(sunHorizontal);
    if (lengths > 1.0e-6)
        cosAzimuth = clamp(dot(horizontal, sunHorizontal) / lengths, -1.0, 1.0);
    vec3 luminance = texture2DLod(skyViewLut, GUCEF_skyViewUv(r, viewZenith, cosAzimuth), 0.0).rgb;
    luminance *= skySunIlluminance.rgb * skyLuminance.rgb;
    vec3 transmittance = GUCEF_transmittanceToTop(transmittanceLut, r, direction.y);
    return luminance + GUCEF_sunDisc(direction) * transmittance;
}

vec3 GUCEF_gradientSky(vec3 direction)
{
    float t = saturate(abs(direction.y) * skyZenith.w);
    vec3 end = direction.y >= 0.0 ? skyZenith.rgb : skyGround.rgb;
    return mix(skyHorizon.rgb, end, t) * skyParams.y + GUCEF_sunDisc(direction);
}

vec3 GUCEF_textureColour(vec3 c)
{
    if (skyGround.w > 0.5)
        return GUCEF_srgbDecode(c);
    return c;
}

// O'Neil's scale function of the optical depth for a scale depth of 0.25
float GUCEF_oneilScale(float cosAngle)
{
    float x = 1.0 - cosAngle;
    return 0.25 * exp(-0.00287 + x * (0.459 + x * (3.83 + x * (-6.80 + x * 5.25))));
}

// The Unity procedural sky: O'Neil's sky seen from the surface of a ground sphere of radius 1 and an atmosphere of 0.025, two
// samples, Kr 0.0025 x the atmosphere thickness, Km 0.0010, a sun of 20, the wavelengths 0.650, 0.570, 0.475 um; the
// sky tint scales the result by tint / 0.5 and the exposure multiplies it; below the horizon the ground colour. The sun
// disc of mode 1 and 2 is the Mie phase with g = -( 1 - sun size ) sharpened by the size convergence.
vec3 GUCEF_unityProceduralSky(vec3 direction)
{
    float innerRadius = 1.0;
    float outerRadius = 1.025;
    float scale = 1.0 / (outerRadius - innerRadius);
    float scaleOverScaleDepth = scale / 0.25;
    float kr = 0.0025 * max(skyUnity0.z, 0.0);
    float km = 0.0010;
    float sunBrightness = 20.0;
    vec3 invWavelength = vec3(1.0 / pow(0.650, 4.0), 1.0 / pow(0.570, 4.0), 1.0 / pow(0.475, 4.0));
    vec3 sunDirection = skySun.xyz;

    vec3 colour;
    if (direction.y >= 0.0)
    {
        vec3 camera = vec3(0.0, innerRadius + 1.0e-4, 0.0);
        float far = GUCEF_raySphere(camera, direction, outerRadius);
        float startDepth = exp(scaleOverScaleDepth * (innerRadius - camera.y));
        float startOffset = startDepth * GUCEF_oneilScale(dot(direction, camera) / camera.y);
        float sampleLength = far / 2.0;
        float scaledLength = sampleLength * scale;
        vec3 samplePoint = camera + direction * (sampleLength * 0.5);
        vec3 front = vec3_splat(0.0);
        for (int i = 0; i < 2; ++i)
        {
            float height = length(samplePoint);
            float depth = exp(scaleOverScaleDepth * (innerRadius - height));
            float lightAngle = dot(sunDirection, samplePoint) / height;
            float cameraAngle = dot(direction, samplePoint) / height;
            float scatter = startOffset + depth * (GUCEF_oneilScale(lightAngle) - GUCEF_oneilScale(cameraAngle));
            vec3 attenuate = exp(-scatter * (invWavelength * kr * 4.0 * GUCEF_PI + vec3_splat(km * 4.0 * GUCEF_PI)));
            front += attenuate * (depth * scaledLength);
            samplePoint += direction * sampleLength;
        }
        vec3 rayleigh = front * invWavelength * kr * sunBrightness;
        float cosAngle = dot(sunDirection, direction);
        colour = 0.75 * (1.0 + cosAngle * cosAngle) * rayleigh;

        if (skyUnity1.w > 0.5)
        {
            vec3 mie = front * km * sunBrightness;
            float g = -(1.0 - clamp(skyUnity0.x, 0.0, 1.0));
            float convergence = max(skyUnity0.y, 1.0);
            float c = -cosAngle;
            float phase = 1.5 * ((1.0 - g * g) / (2.0 + g * g)) * (1.0 + c * c) / pow(max(1.0 + g * g - 2.0 * g * c, 1.0e-6), 1.5);
            colour += mie * pow(phase, convergence / 5.0 + 0.8);
        }
        colour *= skyUnity1.rgb / 0.5;
    }
    else
    {
        colour = skyUnity2.rgb;
    }
    return colour * skyUnity0.w;
}

vec3 GUCEF_stars(vec3 direction)
{
    if (skyHorizon.w <= 0.0 || direction.y <= 0.0)
        return vec3_splat(0.0);
    vec3 cell = floor(direction * 300.0);
    float h = fract(sin(dot(cell, vec3(12.9898, 78.233, 37.719))) * 43758.5453);
    float star = step(0.997, h) * fract(h * 1031.0);
    float night = saturate(-skySun.y * 10.0);
    return vec3_splat(star * night * skyHorizon.w);
}

// The sky of the kind along 'direction', without the stars
vec3 GUCEF_skyColour(vec3 direction)
{
    vec3 colour = vec3_splat(0.0);
    float kind = skyParams.x;
    if (kind < 0.5)
        colour = vec3_splat(0.0);
    else if (kind < 1.5)
        colour = GUCEF_atmosphereSky(direction);
    else if (kind < 2.5)
        colour = GUCEF_gradientSky(direction);
    else if (kind < 3.5)
        colour = GUCEF_textureColour(textureCube(skyCube, GUCEF_turnAboutUp(direction, skyParams.z)).rgb) * skyParams.y;
    else if (kind < 4.5)
    {
        vec3 d = GUCEF_turnAboutUp(direction, skyParams.z);
        vec2 uv = vec2(0.5 + GUCEF_atan2(d.x, -d.z) / (2.0 * GUCEF_PI), acos(clamp(d.y, -1.0, 1.0)) / GUCEF_PI);
        colour = GUCEF_textureColour(texture2DLod(skyPanorama, uv, 0.0).rgb) * skyParams.y;
    }
    else if (kind < 5.5)
        colour = GUCEF_unityProceduralSky(direction);
    return colour;
}

MAIN_PARAMETERS
IN(vec2 oNdc, TEXCOORD0)
MAIN_DECLARATION
{
    vec4 viewPoint = mul(invProjection, vec4(oNdc, 1.0, 1.0));
    vec3 viewDirection = viewPoint.xyz / viewPoint.w;
    vec3 direction = normalize(mul(invView, vec4(viewDirection, 0.0)).xyz);

    vec3 colour = GUCEF_skyColour(direction) + GUCEF_stars(direction);
    if (cloudLayer.x > 0.5 && cloudLayer.w > 0.0)
    {
        // the ambient light of the clouds: the sky straight up, without the sun disc
        vec3 ambientTop = GUCEF_skyColour(normalize(vec3(skySun.x, 1.0e3, skySun.z)));
        vec3 sunIlluminance = skySunIlluminance.rgb;
        if (cloudLayer.x < 1.5)
        {
            vec4 clouds = GUCEF_volumetricClouds(direction, skySun.xyz, sunIlluminance, ambientTop, transmittanceLut, skyParams.x > 0.5 && skyParams.x < 1.5);
            colour = colour * clouds.a + clouds.rgb;
        }
        else
        {
            vec4 layer = GUCEF_layerClouds(direction, skySun.xyz, sunIlluminance, ambientTop);
            colour = mix(colour, layer.rgb, layer.a);
        }
    }
    gl_FragColor = vec4(colour * skyParams.w, 1.0);
}
