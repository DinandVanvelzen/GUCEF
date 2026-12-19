// The shader library of the lighting state GucefPbrLighting (CPbrLightingSubRenderState): the shading models of a material
// graph on the lighting of Ogre's shader generator. The model defaultLit is SGXLib_CookTorrance (included here: the GGX
// distribution, Smith correlated visibility, Schlick Fresnel, Lambert diffuse, energy compensation, the light loop with
// the attenuation of point and spot lights, the shadow factors and the ambient term), so a surface lit by this library and
// the same surface lit by CookTorrance give the same pixels. The models subsurface, twoSidedFoliage and cloth evaluate
// each light in GUCEF_PBR_EvaluateLight: a copy of evaluateLight of SGXLib_CookTorrance (Ogre, adapted from Google
// Filament, Apache-2.0) with the terms of the models of Unreal Engine's ShadingModels.ush (SubsurfaceBxDF, TwoSidedBxDF,
// ClothBxDF) and BRDF.ush (D_GGX, D_InvGGX, Vis_Cloth, F_Schlick). The program that the shader generator writes includes
// OgreUnifiedShader.h before its libraries and defines LIGHT_COUNT: this library does not include or define them again.
// With GUCEF_PBR_LIGHT_PROFILES defined the light loop scales each light by its light profile (CLightProfileLibrary): the
// relative intensity of the profile by the angle from the light's forward axis and the angle about it.
// With GUCEF_PBR_ANISOTROPY defined the specular lobe is the anisotropic lobe of Google Filament (Filament.md "Anisotropic
// model", shading_model_standard.fs anisotropicLobe: the roughness along the tangent and the bitangent of Kulla 2017,
// D_GGX_Anisotropic of Burley 2012, V_SmithGGXCorrelated_Anisotropic of Heitz 2014) in place of the isotropic lobe.

#ifndef GUCEF_PBR_GLSL
#define GUCEF_PBR_GLSL

#include "SGXLib_CookTorrance.glsl"

// The shading models of GUCEF_PBR_Lights; the values of CPbrLightingSubRenderState::EShadingModel
#define GUCEF_PBR_MODEL_SUBSURFACE 2.0
#define GUCEF_PBR_MODEL_TWO_SIDED_FOLIAGE 3.0
#define GUCEF_PBR_MODEL_CLOTH 4.0

// The surface of the default lit model as the light loop takes it: the reflectance of a dielectric is 0.08 x specular
// (specular 0.5 is 0.04, the fixed reflectance of CookTorrance); the roughness is clamped as CookTorrance clamps it
void GUCEF_PBR_MakeParams(in vec3 baseColor, in float metallic, in float specular, in float roughness, in float ao, out PixelParams pixel)
{
    pixel.baseColor = baseColor;
    pixel.ambientOcclusion = saturate(ao);
    pixel.perceptualRoughness = clamp(roughness, MIN_PERCEPTUAL_ROUGHNESS, 1.0);
    pixel.roughness = perceptualRoughnessToRoughness(pixel.perceptualRoughness);
    float m = saturate(metallic);
    pixel.f0 = computeF0(baseColor, m, 0.08 * saturate(specular));
    pixel.diffuseColor = computeDiffuseColor(baseColor, m);
    pixel.dfg = vec3_splat(0.5);
    pixel.energyCompensation = vec3_splat(0.0);
}

// The smallest roughness of the anisotropic lobe: Filament's MIN_ROUGHNESS, the square of MIN_PERCEPTUAL_ROUGHNESS
#define GUCEF_PBR_MIN_ROUGHNESS (MIN_PERCEPTUAL_ROUGHNESS * MIN_PERCEPTUAL_ROUGHNESS)

// D_GGX_Anisotropic of Filament (Burley 2012, "Physically-Based Shading at Disney"): at and ab are the roughness along the
// tangent and the bitangent
float GUCEF_PBR_D_GGX_Anisotropic(float at, float ab, float ToH, float BoH, float NoH)
{
    float a2 = at * ab;
    vec3 d = vec3(ab * ToH, at * BoH, a2 * NoH);
    float d2 = dot(d, d);
    float b2 = a2 / d2;
    return a2 * b2 * b2 * (1.0 / M_PI);
}

// V_SmithGGXCorrelated_Anisotropic of Filament (Heitz 2014, "Understanding the Masking-Shadowing Function in
// Microfacet-Based BRDFs")
float GUCEF_PBR_V_SmithGGXCorrelated_Anisotropic(float at, float ab, float ToV, float BoV, float ToL, float BoL, float NoV, float NoL)
{
    float lambdaV = NoL * length(vec3(at * ToV, ab * BoV, NoV));
    float lambdaL = NoV * length(vec3(at * ToL, ab * BoL, NoL));
    return 0.5 / (lambdaV + lambdaL);
}

// D_GGX of Unreal Engine (BRDF.ush), with a2 = alpha^2
float GUCEF_PBR_D_GGX_UE(float a2, float NoH)
{
    float d = (NoH * a2 - NoH) * NoH + 1.0;
    return a2 / (M_PI * d * d);
}

// D_InvGGX of Unreal Engine (BRDF.ush): the inverted GGX distribution of the cloth model
float GUCEF_PBR_D_InvGGX(float a2, float NoH)
{
    float A = 4.0;
    float d = (NoH - a2 * NoH) * NoH + a2;
    return (1.0 / (M_PI * (1.0 + A * a2))) * (1.0 + 4.0 * a2 * a2 / (d * d));
}

// Vis_Cloth of Unreal Engine (BRDF.ush)
float GUCEF_PBR_Vis_Cloth(float NoV, float NoL)
{
    return 1.0 / (4.0 * (NoL + NoV - NoL * NoV));
}

// F_Schlick of Unreal Engine (BRDF.ush): anything below 2 % reflectance is taken as shadowing
vec3 GUCEF_PBR_F_Schlick_UE(vec3 specularColor, float VoH)
{
    float Fc = pow5(1.0 - VoH);
    return saturate(50.0 * specularColor.g) * Fc + (1.0 - Fc) * specularColor;
}

// One light on a surface of the model 'model'. 'subsurfaceColor' is the subsurface colour (subsurface, twoSidedFoliage)
// or the fuzz colour (cloth), 'opacity' the opacity of the subsurface model, 'cloth' the amount of the cloth lobe. The
// direct part is evaluateLight of SGXLib_CookTorrance (the cloth model mixes its specular lobe with the cloth lobe); the
// transmission of subsurface and twoSidedFoliage is added for every light within range, lit side or not. With
// GUCEF_PBR_ANISOTROPY 'anisotropy' (-1 .. 1) and the frame 'anisotropicT', 'anisotropicB' (unit vectors in the view) give
// the anisotropic lobe.
vec3 GUCEF_PBR_EvaluateLight(
                in float model,
                in f32vec3 vNormal,
                in f32vec3 viewPos,
                in f32vec4 lightPos,
                in vec3 lightColor,
                in vec4 pointParams,
                in vec4 vLightDirView,
                in vec4 spotParams,
                in PixelParams pixel,
                in vec3 subsurfaceColor,
                in float opacity,
#ifdef GUCEF_PBR_ANISOTROPY
                in float anisotropy,
                in vec3 anisotropicT,
                in vec3 anisotropicB,
#endif
                in float cloth)
{
    f32vec3 vLightView = lightPos.xyz;
    float atten = 1.0;

    if (lightPos.w != 0.0)
    {
        vLightView -= viewPos; // to light
        float fLightD = length(vLightView);

        if(fLightD > pointParams.x)
            return vec3_splat(0.0);

        atten *= getDistanceAttenuation(pointParams, fLightD);
    }

    vLightView = normalize(vLightView);
    if(spotParams.w != 0.0)
        atten *= getAngleAttenuation(spotParams.xyz, vLightDirView.xyz, vLightView);

    f32vec3 vNormalView = normalize(vNormal);
    vec3 vView = -normalize(viewPos);
    vec3 h = normalize(vView + vLightView);
    float NoL = saturate(dot(vNormalView, vLightView));
    vec3 color = vec3_splat(0.0);

    if(NoL > 0.0)
    {
        // https://google.github.io/filament/Filament.md.html#toc5.6.2
        float f90 = saturate(dot(pixel.f0, vec3_splat(50.0 * 0.33)));
        float NoH = saturate(dot(vNormalView, h));
        float NoV = clampNoV(abs(dot(vNormalView, vView)));
        float LoH = saturate(dot(vLightView, h));

#ifdef GUCEF_PBR_ANISOTROPY
        // anisotropicLobe of Filament
        float aniso = clamp(anisotropy, -1.0, 1.0);
        float at = max(pixel.roughness * (1.0 + aniso), GUCEF_PBR_MIN_ROUGHNESS);
        float ab = max(pixel.roughness * (1.0 - aniso), GUCEF_PBR_MIN_ROUGHNESS);
        float D = GUCEF_PBR_D_GGX_Anisotropic(at, ab, dot(anisotropicT, h), dot(anisotropicB, h), NoH);
        float V = GUCEF_PBR_V_SmithGGXCorrelated_Anisotropic(at, ab, dot(anisotropicT, vView), dot(anisotropicB, vView),
                                                             dot(anisotropicT, vLightView), dot(anisotropicB, vLightView), NoV, NoL);
#else
        float V = V_SmithGGXCorrelated(pixel.roughness, NoV, NoL);
        float D = D_GGX(pixel.roughness, NoH, h, vNormalView);
#endif
        vec3 F  = F_Schlick(pixel.f0, f90, LoH);
        vec3 Fr = (D * V) * F * pixel.energyCompensation;

        if(model == GUCEF_PBR_MODEL_CLOTH)
        {
            // ClothBxDF: asperity scattering, the inverse GGX layer with the fuzz colour, mixed with the specular by 'cloth'
            float a2 = pixel.roughness * pixel.roughness;
            float clothNoV = saturate(abs(dot(vNormalView, vView)) + 1e-5);
            vec3 spec2 = (GUCEF_PBR_D_InvGGX(a2, NoH) * GUCEF_PBR_Vis_Cloth(clothNoV, NoL)) * GUCEF_PBR_F_Schlick_UE(subsurfaceColor, LoH);
            Fr = mix(Fr, spec2, saturate(cloth));
        }
        color = NoL * (Fr + pixel.diffuseColor * Fd_Lambert());
    }

    if(model == GUCEF_PBR_MODEL_SUBSURFACE)
    {
        // SubsurfaceBxDF: in-scattering when looking through the material towards the light, wrap-around back scatter
        float inScatter = pow(saturate(dot(vLightView, -vView)), 12.0) * mix(3.0, 0.1, opacity);
        float normalContribution = saturate(dot(vNormalView, h) * opacity + 1.0 - opacity);
        float backScatter = pixel.ambientOcclusion * normalContribution / (M_PI * 2.0);
        color += mix(backScatter, 1.0, inScatter) * subsurfaceColor;
    }
    else if(model == GUCEF_PBR_MODEL_TWO_SIDED_FOLIAGE)
    {
        // TwoSidedBxDF: energy conserving wrapped diffuse of the back side, GGX shaped scatter distribution
        float wrap = 0.5;
        float wrapNoL = saturate((-dot(vNormalView, vLightView) + wrap) / ((1.0 + wrap) * (1.0 + wrap)));
        float scatter = GUCEF_PBR_D_GGX_UE(0.6 * 0.6, saturate(-dot(vView, vLightView)));
        color += (wrapNoL * scatter) * subsurfaceColor;
    }

    return color * lightColor * atten;
}

#ifdef GUCEF_PBR_LIGHT_PROFILES
// One texel of the atlas of the light profiles (32 bit floats, nearest filtered): the interpolation is done here in full
// precision instead of by the filtering of the texture unit
float GUCEF_PBR_ProfileTexel(in sampler2D atlas, in vec4 atlasSize, in float x, in float y)
{
    return texture2D(atlas, vec2((x + 0.5) / atlasSize.x, (y + 0.5) / atlasSize.y)).r;
}

// The vertical samples of one row of the atlas at a vertical angle in degrees, linearly interpolated
float GUCEF_PBR_ProfileRow(in sampler2D atlas, in vec4 atlasSize, in float row, in float samples, in float vertical)
{
    float x = saturate(vertical / 180.0) * (samples - 1.0);
    float x0 = floor(x);
    float x1 = min(x0 + 1.0, samples - 1.0);
    float a = GUCEF_PBR_ProfileTexel(atlas, atlasSize, x0, row);
    float b = GUCEF_PBR_ProfileTexel(atlas, atlasSize, x1, row);
    return mix(a, b, x - x0);
}

// The relative intensity of a light profile towards a point. 'profile' holds (first row, R or 0 when the profile is the
// same all around, N vertical samples or 0 without a profile, scale), 'forward' the direction the light points and
// 'axis' the light's local +X axis (horizontal angle 0; 90 degrees is the light's local +Y axis), both in view space,
// 'toLight' the unit vector from the point to the light. The layout is that of CLightProfileLibrary.
float GUCEF_PBR_LightProfile(in sampler2D atlas, in vec4 atlasSize, in vec4 profile, in vec4 forward, in vec4 axis, in vec3 toLight)
{
    if (profile.z < 1.0)
        return 1.0;
    vec3 f = normalize(forward.xyz);
    vec3 w = -toLight;
    float vertical = degrees(acos(clamp(dot(w, f), -1.0, 1.0)));
    if (profile.y < 1.0)
        return profile.w * GUCEF_PBR_ProfileRow(atlas, atlasSize, profile.x, profile.z, vertical);

    vec3 x = normalize(axis.xyz);
    vec3 y = cross(x, f);
    float horizontal = degrees(atan(dot(w, y), dot(w, x)));
    if (horizontal < 0.0)
        horizontal += 360.0;
    float r = horizontal / 360.0 * profile.y;
    float r0 = min(floor(r), profile.y - 1.0);
    float a = GUCEF_PBR_ProfileRow(atlas, atlasSize, profile.x + r0, profile.z, vertical);
    float b = GUCEF_PBR_ProfileRow(atlas, atlasSize, profile.x + r0 + 1.0, profile.z, vertical);
    return profile.w * mix(a, b, r - r0);
}
#endif

#if LIGHT_COUNT > 0
// The light loop of PBR_Lights of SGXLib_CookTorrance for the models of GUCEF_PBR_EvaluateLight (rect area lights go
// through the point light path)
void GUCEF_PBR_Lights(
#ifdef SHADOWLIGHT_COUNT
                in float shadowFactor[SHADOWLIGHT_COUNT],
#endif
#ifdef USE_FROXELS
                in FroxelLights lights,
#endif
                in vec3 vNormal,
                in f32vec3 viewPos,
                in vec4 ambient,
                in f32vec4 lightPos[LIGHT_COUNT],
                in f32vec4 lightColor[LIGHT_COUNT],
                in f32vec4 pointParams[LIGHT_COUNT],
                in f32vec4 vLightDirView[LIGHT_COUNT],
                in f32vec4 spotParams[LIGHT_COUNT],
#ifdef GUCEF_PBR_LIGHT_PROFILES
                in sampler2D profileAtlas,
                in vec4 profileAtlasSize,
                in vec4 profiles[3 * LIGHT_COUNT],
#endif
                in float model,
                in vec3 subsurfaceColor,
                in float opacity,
                in float cloth,
#ifdef GUCEF_PBR_ANISOTROPY
                in float anisotropy,
                in vec3 anisotropicT,
                in vec3 anisotropicB,
#endif
                inout PixelParams pixel,
                inout vec3 vOutColour)
{
    pixel.energyCompensation = 1.0 + pixel.f0 * (1.0 / pixel.dfg.y - 1.0);

    for(int n = 0; n < CURRENT_LIGHT_COUNT; n++)
    {
        int i = GET_LIGHT_INDEX(n);
        vec3 lightVal = GUCEF_PBR_EvaluateLight(model, vNormal, viewPos, lightPos[i], lightColor[i].xyz, pointParams[i], vLightDirView[i], spotParams[i],
                                                pixel, subsurfaceColor, opacity,
#ifdef GUCEF_PBR_ANISOTROPY
                                                anisotropy, anisotropicT, anisotropicB,
#endif
                                                cloth);
#ifdef SHADOWLIGHT_COUNT
        if(i < SHADOWLIGHT_COUNT)
            lightVal *= shadowFactor[i];
#endif
#ifdef GUCEF_PBR_LIGHT_PROFILES
        // the profile of light i: (row, R, N, scale), its forward axis and its horizontal axis
        vec3 toLight = lightPos[i].w != 0.0 ? normalize(lightPos[i].xyz - viewPos) : normalize(lightPos[i].xyz);
        lightVal *= GUCEF_PBR_LightProfile(profileAtlas, profileAtlasSize, profiles[3 * i], profiles[3 * i + 1], profiles[3 * i + 2], toLight);
#endif
        vOutColour += lightVal;
    }
    vOutColour += pixel.diffuseColor * ambient.rgb * pixel.ambientOcclusion;
}
#endif

#endif
