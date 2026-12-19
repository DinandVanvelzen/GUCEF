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
// The model clearCoat is Filament's clear coat layer on the standard model (Filament.md "Clear coat model": the coat lobe
// D_GGX with the roughness of the coat, V_Kelemen, F_Schlick with f0 0.04 times the strength, the base layer attenuated by
// 1 - Fcc, the f0 of the base seen through the coat f0ClearCoatToSurface and the roughness of the base at least that of
// the coat). The model subsurfaceProfile lights the surface with the dual specular lobes and the reflectance from the index
// of refraction of its subsurface profile and the thin transmission of the Burley profile; with GUCEF_PBR_SSS_SPLIT defined
// the loop writes the diffuse light and the specular light apart (the two targets of the screen space scattering pass).
// With GUCEF_PBR_SHADOW_THICKNESS defined the transmission of the model subsurfaceProfile takes the thickness of the object
// from the shadow maps of the lights as Jimenez et al. 2010 ("Real-Time Realistic Skin Translucency"): the depth of the
// shadow map at the position of the pixel is the depth of the surface that the light reaches first, the difference to the
// depth of the pixel is the thickness the light passes. The shadow maps are bound with a comparison sampler that returns
// no depth: GUCEF_PBR_StoredShadowDepth finds the depth by bisection against it (GUCEF_PBR_SHADOW_STEPS comparisons, the
// depth is known to within 2^-( steps + 1 ) of the depth range of the shadow camera). The transmission is not scaled by the
// shadow factor of the light: the pixel is in the shadow of the object it takes the light through.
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
#define GUCEF_PBR_MODEL_CLEAR_COAT 5.0
#define GUCEF_PBR_MODEL_SUBSURFACE_PROFILE 6.0

// The thickness of GUCEF_PBR_EvaluateLight: a value of 0 or more is the thickness through the object in metres, measured from
// the shadow map; GUCEF_PBR_THICKNESS_MATERIAL takes it from the thickness output of the material and the thickness range of
// the profile; GUCEF_PBR_THICKNESS_NONE (a light without a shadow map) gives no transmission
#define GUCEF_PBR_THICKNESS_MATERIAL -1.0
#define GUCEF_PBR_THICKNESS_NONE -2.0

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

// The reflectance at normal incidence of the base layer under a clear coat of index of refraction 1.5, from its reflectance
// in air: iorTof0( f0ToIor( f0 ), 1.5 ) = ( ( 1 - 5 sqrt( f0 ) ) / ( 5 - sqrt( f0 ) ) )^2
vec3 GUCEF_PBR_F0ClearCoatToSurface(in vec3 f0)
{
    vec3 s = sqrt(saturate(f0));
    vec3 r = (vec3_splat(1.0) - 5.0 * s) / (vec3_splat(5.0) - s);
    return saturate(r * r);
}

// The surface of the model clearCoat: the strength and the perceptual roughness of the coat change the base layer as
// Filament's prepareMaterial does (f0 through the coat, roughness at least that of the coat)
void GUCEF_PBR_ApplyClearCoat(in float clearCoat, in float clearCoatRoughness, inout PixelParams pixel)
{
    float cc = saturate(clearCoat);
    float coatPerceptual = clamp(clearCoatRoughness, MIN_PERCEPTUAL_ROUGHNESS, 1.0);
    pixel.f0 = mix(pixel.f0, GUCEF_PBR_F0ClearCoatToSurface(pixel.f0), cc);
    pixel.perceptualRoughness = mix(pixel.perceptualRoughness, max(pixel.perceptualRoughness, coatPerceptual), cc);
    pixel.roughness = perceptualRoughnessToRoughness(pixel.perceptualRoughness);
}

// The surface of the model subsurfaceProfile: a dielectric of the reflectance of the index of refraction of the profile
void GUCEF_PBR_ApplyProfileReflectance(in float f0, inout PixelParams pixel)
{
    pixel.f0 = vec3_splat(saturate(f0));
}

// The layers of the image based lighting of a surface (Filament's getReflectedVector and evaluateClearCoatIBL): the normal
// of the reflection vector of the base layer (the bent normal for an anisotropic surface: the normal turned towards the
// normal of the anisotropic frame by | anisotropy |; the normal for an isotropic one) and 'coat' ( Fresnel of the clear coat
// layer at the angle of the view times its strength, the perceptual roughness of the coat )
void GUCEF_PBR_IblLayers(in vec3 viewNormal, in vec3 viewPos, in float clearCoat, in float clearCoatRoughness, in float anisotropy,
                         in vec3 anisotropicT, in vec3 anisotropicB, out vec3 reflectNormal, out vec2 coat)
{
    vec3 n = normalize(viewNormal);
    vec3 v = -normalize(viewPos);
    reflectNormal = n;
    if (anisotropy != 0.0)
    {
        vec3 anisotropyDirection = anisotropy >= 0.0 ? anisotropicB : anisotropicT;
        vec3 anisotropicTangent = cross(anisotropyDirection, v);
        vec3 anisotropicNormal = cross(anisotropicTangent, anisotropyDirection);
        reflectNormal = normalize(mix(n, anisotropicNormal, abs(clamp(anisotropy, -1.0, 1.0))));
    }
    float NoV = clampNoV(abs(dot(n, v)));
    coat = vec2((0.04 + (1.0 - 0.04) * pow5(1.0 - NoV)) * saturate(clearCoat), clamp(clearCoatRoughness, MIN_PERCEPTUAL_ROUGHNESS, 1.0));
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
                in float cloth,
                in float clearCoat,
                in float clearCoatRoughness,
                in float thickness,
                in float thicknessMetres,
                in vec4 sss0,
                in vec4 sss1,
                in vec4 sss2,
                inout vec3 transmissionOut,
                inout vec3 specularOut)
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
    vec3 specular = vec3_splat(0.0);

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

        if(model == GUCEF_PBR_MODEL_SUBSURFACE_PROFILE)
        {
            // the dual specular lobes: lerp( S( r0 ), S( r1 ), lobeMix ) with the roughness of the surface times the factor of the lobe
            float p0 = clamp(pixel.perceptualRoughness * sss0.x, MIN_PERCEPTUAL_ROUGHNESS, 1.0);
            float p1 = clamp(pixel.perceptualRoughness * sss0.y, MIN_PERCEPTUAL_ROUGHNESS, 1.0);
            float a0 = perceptualRoughnessToRoughness(p0);
            float a1 = perceptualRoughnessToRoughness(p1);
            float DV0 = D_GGX(a0, NoH, h, vNormalView) * V_SmithGGXCorrelated(a0, NoV, NoL);
            float DV1 = D_GGX(a1, NoH, h, vNormalView) * V_SmithGGXCorrelated(a1, NoV, NoL);
            Fr = mix(DV0, DV1, saturate(sss0.z)) * F * pixel.energyCompensation;
        }

        if(model == GUCEF_PBR_MODEL_CLEAR_COAT)
        {
            // clearCoatLobe of Filament: D_GGX of the coat, V_Kelemen, F_Schlick( 0.04 ) x strength; the base layer is attenuated by 1 - Fcc
            float cc = saturate(clearCoat);
            float coatAlpha = perceptualRoughnessToRoughness(clamp(clearCoatRoughness, MIN_PERCEPTUAL_ROUGHNESS, 1.0));
            float Dc = D_GGX(coatAlpha, NoH, h, vNormalView);
            float Vc = 0.25 / (LoH * LoH);
            float Fcc = (0.04 + (1.0 - 0.04) * pow5(1.0 - LoH)) * cc;
            Fr = Fr * (1.0 - Fcc) + vec3_splat(Dc * Vc * Fcc);
            color = NoL * (pixel.diffuseColor * Fd_Lambert()) * (1.0 - Fcc);
            specular = NoL * Fr;
        }
        else
        if(model == GUCEF_PBR_MODEL_CLOTH)
        {
            // ClothBxDF: asperity scattering, the inverse GGX layer with the fuzz colour, mixed with the specular by 'cloth'
            float a2 = pixel.roughness * pixel.roughness;
            float clothNoV = saturate(abs(dot(vNormalView, vView)) + 1e-5);
            vec3 spec2 = (GUCEF_PBR_D_InvGGX(a2, NoH) * GUCEF_PBR_Vis_Cloth(clothNoV, NoL)) * GUCEF_PBR_F_Schlick_UE(subsurfaceColor, LoH);
            Fr = mix(Fr, spec2, saturate(cloth));
        }
        if(model != GUCEF_PBR_MODEL_CLEAR_COAT)
        {
            color = NoL * (pixel.diffuseColor * Fd_Lambert());
            specular = NoL * Fr;
        }
    }

    if(model == GUCEF_PBR_MODEL_SUBSURFACE_PROFILE)
    {
        // the thin transmission of the Burley profile through the thickness of the surface, from the lit back side:
        // ( 1 / 4 exp( -t / d ) + 3 / 4 exp( -t / ( 3 d ) ) ) x transmission tint x diffuse colour / pi x saturate( -N.L ).
        // The light leaves the surface as diffuse light does: with its colour and spread over the hemisphere
        vec3 d = max(sss1.xyz, vec3_splat(1e-6));
        vec3 through = sss2.xyz * pixel.diffuseColor * Fd_Lambert();
        if(thicknessMetres >= 0.0)
        {
            // the thickness measured in the shadow map: kept apart, the shadow factor of the light does not scale it
            vec3 T = 0.25 * exp(-thicknessMetres / d) + 0.75 * exp(-thicknessMetres / (3.0 * d));
            transmissionOut += T * through * saturate(-dot(vNormalView, vLightView)) * lightColor * atten;
        }
        else if(thicknessMetres > GUCEF_PBR_THICKNESS_NONE)
        {
            float t = mix(sss1.w, sss2.w, saturate(thickness));
            vec3 T = 0.25 * exp(-t / d) + 0.75 * exp(-t / (3.0 * d));
            color += T * through * saturate(-dot(vNormalView, vLightView));
        }
    }
    else if(model == GUCEF_PBR_MODEL_SUBSURFACE)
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

    specularOut += specular * lightColor * atten;
    return color * lightColor * atten;
}

#ifdef GUCEF_PBR_SHADOW_THICKNESS
#ifndef GUCEF_PBR_SHADOW_STEPS
#define GUCEF_PBR_SHADOW_STEPS 16
#endif

// The depth that a shadow map holds at a position (0 to 1): the largest reference depth that the comparison of the map still
// accepts, found by bisection; 1 where nothing was drawn
float GUCEF_PBR_StoredShadowDepth(in SAMPLER_TYPE shadowMap, PSSM_LAYER_ARG(in float layer) vec2 uv)
{
    if(sampleDepth(shadowMap, uv, PSSM_LAYER_ARG(layer) 1.0) > 0.5)
        return 1.0;
    float lo = 0.0;
    float hi = 1.0;
    for(int i = 0; i < GUCEF_PBR_SHADOW_STEPS; ++i)
    {
        float mid = 0.5 * (lo + hi);
        if(sampleDepth(shadowMap, uv, PSSM_LAYER_ARG(layer) mid) > 0.5)
            lo = mid;
        else
            hi = mid;
    }
    return 0.5 * (lo + hi);
}

// The thickness that the light of one shadow map passes at the pixel, from the position of the pixel in the light space
// ('lightPos', as the shadow state takes it) and the terms of the projection of the shadow camera ('terms', see
// CPbrLightingSubRenderState::MakeShadowDepthTerms): x 0 is an orthographic camera, whose depth is linear ( y is the depth per
// metre ), x 1 is a perspective camera with the projection terms y and z, x 2 a camera that has no thickness (a warped one). result.x is the thickness along the axis of the shadow
// camera in metres (0 where the map holds nothing nearer than the pixel), result.y the distance of the pixel along that axis
// for a perspective camera and 0 for an orthographic one. The map is read at the centre of the texel of the pixel, so the
// comparison is not filtered.
void GUCEF_PBR_ShadowThickness(in SAMPLER_TYPE shadowMap, in vec2 invTexSize, in f32vec4 lightPos, in vec4 terms,
                               PSSM_LAYER_ARG(in float layer) out vec2 result)
{
    result = vec2(0.0, 0.0);
    if(lightPos.w <= 0.0 || terms.x > 1.5)
        return;
    vec3 p = lightPos.xyz / lightPos.w;
    vec2 uv = (floor(p.xy / invTexSize) + vec2(0.5, 0.5)) * invTexSize;
    float zPixel = p.z;
    float reference = zPixel;
#if !defined(OGRE_REVERSED_Z) && !defined(OGRE_HLSL) && !defined(VULKAN)
    reference = zPixel * 0.5 + 0.5; // convert -1..1 to 0..1
#endif
    float stored = GUCEF_PBR_StoredShadowDepth(shadowMap, PSSM_LAYER_ARG(layer) uv);
    if(stored >= 1.0 || clamp(reference, 0.0, 1.0) <= stored)
        return;
    float zStored = stored;
#if !defined(OGRE_REVERSED_Z) && !defined(OGRE_HLSL) && !defined(VULKAN)
    zStored = stored * 2.0 - 1.0;
#endif
    if(terms.x < 0.5)
    {
        result.x = max(zPixel - zStored, 0.0) / max(terms.y, 1e-12);
    }
    else
    {
        float eStored = terms.z / (zStored + terms.y);
        result.x = max(lightPos.w - eStored, 0.0);
        result.y = lightPos.w;
    }
}

// The same for the shadow state that selects one of its shadow maps by the depth of the pixel from the camera (PSSM): the
// selection of SGX_ComputeShadowFactor_PSSM3
void GUCEF_PBR_ShadowThickness_PSSM3(in float32_t fDepth,
                            in vec4 vSplitPoints,
                            in vec4 lightPosition0,
                            in SAMPLER_TYPE shadowMap0,
                            in vec2 invShadowMapSize0,
                            in vec4 terms0,
                            #if PSSM_NUM_SPLITS > 2
                            in vec4 lightPosition1,
                            in SAMPLER_TYPE shadowMap1,
                            in vec2 invShadowMapSize1,
                            in vec4 terms1,
                            #endif
                            #if PSSM_NUM_SPLITS > 3
                            in vec4 lightPosition2,
                            in SAMPLER_TYPE shadowMap2,
                            in vec2 invShadowMapSize2,
                            in vec4 terms2,
                            #endif
                            in vec4 lightPosition3,
                            in SAMPLER_TYPE shadowMap3,
                            in vec2 invShadowMapSize3,
                            in vec4 terms3,
                            out vec2 result)
{
#if !defined(OGRE_REVERSED_Z) && !defined(OGRE_HLSL) && !defined(VULKAN)
    vSplitPoints = vSplitPoints * 0.5 + 0.5; // convert -1..1 to 0..1
#endif
#ifdef OGRE_REVERSED_Z
    vSplitPoints = vec4_splat(1.0) - vSplitPoints;
    fDepth = 1.0 - fDepth;
#endif
    result = vec2(0.0, 0.0);
    if(fDepth <= vSplitPoints.x)
    {
        GUCEF_PBR_ShadowThickness(shadowMap0, invShadowMapSize0, lightPosition0, terms0, PSSM_LAYER_ARG(0.0) result);
    }
#if PSSM_NUM_SPLITS > 2
    else if(fDepth <= vSplitPoints.y)
    {
        GUCEF_PBR_ShadowThickness(shadowMap1, invShadowMapSize1, lightPosition1, terms1, PSSM_LAYER_ARG(1.0) result);
    }
#endif
#if PSSM_NUM_SPLITS > 3
    else if(fDepth <= vSplitPoints.z)
    {
        GUCEF_PBR_ShadowThickness(shadowMap2, invShadowMapSize2, lightPosition2, terms2, PSSM_LAYER_ARG(2.0) result);
    }
#endif
    else if(fDepth <= vSplitPoints.w)
    {
        GUCEF_PBR_ShadowThickness(shadowMap3, invShadowMapSize3, lightPosition3, terms3, PSSM_LAYER_ARG(float(PSSM_NUM_SPLITS - 1)) result);
    }
}
#endif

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

#ifdef GUCEF_PBR_AREA_LIGHTS
// Rect (area) lights by the linearly transformed cosines of Heitz, Dupuy, Hill and Neubelt 2016 ("Real-Time Polygonal-Light
// Shading with Linearly Transformed Cosines"), the CPU reference is MATERIAL::CLtcAreaLight and the table that the three
// samplers hold is MATERIAL::CLtcTable (a fit of the GGX BRDF of this library, made in code at the first use). The matrix
// table holds ( a, b, c, d ) of the matrix [ a 0 b; 0 1 0; c 0 d ] that the clamped cosine is transformed by, the BRDF table
// ( magnitude, Fresnel term, total variation distance of the fit ) of Hill's separation of the Schlick Fresnel, both at
// ( ( perceptual roughness - 0.045 ) / 0.955, sqrt( ( 1 - N.V ) / 0.98 ) ) with N.V clamped to 0.02, 32 x 32 texels,
// bilinear filtered; the sphere table holds the form factor of the horizon clipped sphere
// divided by the length of the vector form factor, at ( z * 0.5 + 0.5, length ), 64 x 64 texels. The colour of a rect light is
// its radiance. A rect light radiates to the side its half width x half height product turns away from. The specular term
// uses the Schlick Fresnel with 1 at grazing incidence and no energy compensation (the magnitude of the table is the
// directional albedo of the BRDF). The fits of the table have a total variation distance of at most 0.3 except for the
// smoothest surfaces and the roughness near 0.3 at N.V <= 0.04: where the interpolated distance is over 0.30 the specular term
// fades out linearly to 0 at 0.40 (MATERIAL::CLtcTable::GetSpecularReliability) instead of being shaded with a lobe whose shape
// differs from the BRDF. Rect lights are the only area light shape: Ogre has no tube (line) light type, so a tube light
// is not rendered by this library (a converter refuses it by name or keeps its source length as an extra).
#define GUCEF_LTC_SIZE 32.0
#define GUCEF_LTC_MIN_NOV 0.02
#define GUCEF_LTC_MAX_ERROR 0.30
#define GUCEF_LTC_ERROR_RANGE 0.10
#define GUCEF_LTC_SPHERE_SIZE 64.0
#define GUCEF_LTC_MIN_ROUGHNESS 0.045

// The edge integral of the polygon on the sphere divided by 2 pi: cross( v1, v2 ) angle / sin( angle ) / ( 2 pi ), with the
// rational approximation of angle / sin( angle ) / ( 2 pi ) of the published code (1 / ( 2 pi ) = 0.159 is its value at
// x = 1, so the sum over the edges is the vector form factor)
vec3 GUCEF_LTC_IntegrateEdge(vec3 v1, vec3 v2)
{
    float x = dot(v1, v2);
    float y = abs(x);
    float a = 0.8543985 + (0.4965155 + 0.0145206 * y) * y;
    float b = 3.4175940 + (4.1616724 + y) * y;
    float v = a / b;
    float thetaOverSine = (x > 0.0) ? v : 0.5 * inversesqrt(max(1.0 - x * x, 1e-7)) - v;
    return cross(v1, v2) * thetaOverSine;
}

// The fraction of the distribution of the transform 'minv' ( a, b, c, d; the cosine for ( 1, 0, 0, 1 ) ) that the rect covers
float GUCEF_LTC_Evaluate(in sampler2D sphereTable, vec3 N, vec3 V, vec3 P, vec4 minv, vec3 p0, vec3 p1, vec3 p2, vec3 p3)
{
    if (dot(p0 - P, cross(p1 - p0, p3 - p0)) < 0.0)
        return 0.0;
    vec3 T1 = V - N * dot(V, N);
    float t1Length = length(T1);
    if (t1Length > 1e-5)
        T1 /= t1Length;
    else
    {
        vec3 axis = abs(N.x) < 0.9 ? vec3(1.0, 0.0, 0.0) : vec3(0.0, 1.0, 0.0);
        T1 = normalize(axis - N * dot(axis, N));
    }
    vec3 T2 = cross(N, T1);
    vec3 d0 = p0 - P;
    vec3 d1 = p1 - P;
    vec3 d2 = p2 - P;
    vec3 d3 = p3 - P;
    vec3 l0 = vec3(dot(T1, d0), dot(T2, d0), dot(N, d0));
    vec3 l1 = vec3(dot(T1, d1), dot(T2, d1), dot(N, d1));
    vec3 l2 = vec3(dot(T1, d2), dot(T2, d2), dot(N, d2));
    vec3 l3 = vec3(dot(T1, d3), dot(T2, d3), dot(N, d3));
    l0 = normalize(vec3(minv.x * l0.x + minv.y * l0.z, l0.y, minv.z * l0.x + minv.w * l0.z));
    l1 = normalize(vec3(minv.x * l1.x + minv.y * l1.z, l1.y, minv.z * l1.x + minv.w * l1.z));
    l2 = normalize(vec3(minv.x * l2.x + minv.y * l2.z, l2.y, minv.z * l2.x + minv.w * l2.z));
    l3 = normalize(vec3(minv.x * l3.x + minv.y * l3.z, l3.y, minv.z * l3.x + minv.w * l3.z));
    vec3 vsum = GUCEF_LTC_IntegrateEdge(l0, l1) + GUCEF_LTC_IntegrateEdge(l1, l2) + GUCEF_LTC_IntegrateEdge(l2, l3) + GUCEF_LTC_IntegrateEdge(l3, l0);
    float len = length(vsum);
    if (len < 1e-9)
        return 0.0;
    float z = vsum.z / len;
    vec2 uv = vec2(z * 0.5 + 0.5, min(len, 1.0)) * ((GUCEF_LTC_SPHERE_SIZE - 1.0) / GUCEF_LTC_SPHERE_SIZE) + 0.5 / GUCEF_LTC_SPHERE_SIZE;
    return len * texture2D(sphereTable, uv).r;
}

// One rect light of radiance 1: the diffuse and the specular radiance of the surface. 'centre', 'halfWidth' and 'halfHeight'
// are the centre of the light and its half width and half height vectors in the view
void GUCEF_PBR_RectLight(in sampler2D ltcMatrix, in sampler2D ltcBrdf, in sampler2D ltcSphere, in vec3 vNormal, in vec3 viewPos,
                         in vec3 centre, in vec3 halfWidth, in vec3 halfHeight, in PixelParams pixel, out vec3 diffuseOut, out vec3 specularOut)
{
    vec3 N = normalize(vNormal);
    vec3 V = -normalize(viewPos);
    vec3 p0 = centre - halfWidth - halfHeight;
    vec3 p1 = centre + halfWidth - halfHeight;
    vec3 p2 = centre + halfWidth + halfHeight;
    vec3 p3 = centre - halfWidth + halfHeight;
    float NoV = clamp(dot(N, V), GUCEF_LTC_MIN_NOV, 1.0);
    vec2 uv = vec2(saturate((pixel.perceptualRoughness - GUCEF_LTC_MIN_ROUGHNESS) / (1.0 - GUCEF_LTC_MIN_ROUGHNESS)), sqrt((1.0 - NoV) / (1.0 - GUCEF_LTC_MIN_NOV)));
    uv = uv * ((GUCEF_LTC_SIZE - 1.0) / GUCEF_LTC_SIZE) + 0.5 / GUCEF_LTC_SIZE;
    vec4 minv = texture2D(ltcMatrix, uv);
    vec4 brdf = texture2D(ltcBrdf, uv);
    float ltc = GUCEF_LTC_Evaluate(ltcSphere, N, V, viewPos, minv, p0, p1, p2, p3);
    float cosine = GUCEF_LTC_Evaluate(ltcSphere, N, V, viewPos, vec4(1.0, 0.0, 0.0, 1.0), p0, p1, p2, p3);
    diffuseOut = pixel.diffuseColor * cosine;
    float reliability = saturate(1.0 - (brdf.z - GUCEF_LTC_MAX_ERROR) / GUCEF_LTC_ERROR_RANGE);
    specularOut = (pixel.f0 * (brdf.x - brdf.y) + vec3_splat(brdf.y)) * ltc * reliability;
}
#endif

#if LIGHT_COUNT > 0
// The light loop of PBR_Lights of SGXLib_CookTorrance for the models of GUCEF_PBR_EvaluateLight; with GUCEF_PBR_AREA_LIGHTS the
// rect lights (spot parameter w = 2) are lit by GUCEF_PBR_RectLight, which only the model defaultLit has; with
// GUCEF_PBR_SKIP_AREA_LIGHTS they add nothing (the surfaces without that term)
void GUCEF_PBR_Lights(
#ifdef SHADOWLIGHT_COUNT
                in float shadowFactor[SHADOWLIGHT_COUNT],
#ifdef GUCEF_PBR_SHADOW_THICKNESS
                in vec2 shadowThickness[SHADOWLIGHT_COUNT],
#endif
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
#ifdef GUCEF_PBR_AREA_LIGHTS
                in sampler2D ltcMatrix,
                in sampler2D ltcBrdf,
                in sampler2D ltcSphere,
#endif
                in float model,
                in vec3 subsurfaceColor,
                in float opacity,
                in float cloth,
                in float clearCoat,
                in float clearCoatRoughness,
                in float thickness,
                in vec4 sss0,
                in vec4 sss1,
                in vec4 sss2,
#ifdef GUCEF_PBR_ANISOTROPY
                in float anisotropy,
                in vec3 anisotropicT,
                in vec3 anisotropicB,
#endif
                inout PixelParams pixel,
#ifdef GUCEF_PBR_SSS_SPLIT
                inout vec3 vOutSpecular,
#endif
                inout vec3 vOutColour)
{
    pixel.energyCompensation = 1.0 + pixel.f0 * (1.0 / pixel.dfg.y - 1.0);

    for(int n = 0; n < CURRENT_LIGHT_COUNT; n++)
    {
        int i = GET_LIGHT_INDEX(n);
#ifdef GUCEF_PBR_AREA_LIGHTS
        if(spotParams[i].w == 2.0)
        {
            // a rect light: the centre, the half width (spot parameters) and the half height (attenuation parameters) in the view
            vec3 areaDiffuse;
            vec3 areaSpecular;
            GUCEF_PBR_RectLight(ltcMatrix, ltcBrdf, ltcSphere, vNormal, viewPos, lightPos[i].xyz, spotParams[i].xyz, pointParams[i].xyz, pixel, areaDiffuse, areaSpecular);
            float areaShadow = 1.0;
#ifdef SHADOWLIGHT_COUNT
            if(i < SHADOWLIGHT_COUNT)
                areaShadow = shadowFactor[i];
#endif
            vOutColour += lightColor[i].xyz * (areaDiffuse + areaSpecular) * areaShadow;
            continue;
        }
#elif defined(GUCEF_PBR_SKIP_AREA_LIGHTS)
        // a surface without a rect light term: the rect light adds nothing, it is not lit as a point light
        if(spotParams[i].w == 2.0)
            continue;
#endif
        vec3 lightSpec = vec3_splat(0.0);
        vec3 lightTransmission = vec3_splat(0.0);
        float thicknessMetres = GUCEF_PBR_THICKNESS_MATERIAL;
#ifdef GUCEF_PBR_SHADOW_THICKNESS
        thicknessMetres = GUCEF_PBR_THICKNESS_NONE;
#ifdef SHADOWLIGHT_COUNT
        if(i < SHADOWLIGHT_COUNT)
        {
            // along the axis of the shadow camera; a perspective camera (spot light) measures along the ray of the pixel
            thicknessMetres = shadowThickness[i].x;
            if(lightPos[i].w != 0.0 && shadowThickness[i].y > 0.0)
                thicknessMetres *= length(lightPos[i].xyz - viewPos) / shadowThickness[i].y;
        }
#endif
#endif
        vec3 lightVal = GUCEF_PBR_EvaluateLight(model, vNormal, viewPos, lightPos[i], lightColor[i].xyz, pointParams[i], vLightDirView[i], spotParams[i],
                                                pixel, subsurfaceColor, opacity,
#ifdef GUCEF_PBR_ANISOTROPY
                                                anisotropy, anisotropicT, anisotropicB,
#endif
                                                cloth, clearCoat, clearCoatRoughness, thickness, thicknessMetres, sss0, sss1, sss2, lightTransmission, lightSpec);
#ifdef SHADOWLIGHT_COUNT
        if(i < SHADOWLIGHT_COUNT)
        {
            lightVal *= shadowFactor[i];
            lightSpec *= shadowFactor[i];
        }
#endif
#ifdef GUCEF_PBR_LIGHT_PROFILES
        // the profile of light i: (row, R, N, scale), its forward axis and its horizontal axis
        vec3 toLight = lightPos[i].w != 0.0 ? normalize(lightPos[i].xyz - viewPos) : normalize(lightPos[i].xyz);
        float profileScale = GUCEF_PBR_LightProfile(profileAtlas, profileAtlasSize, profiles[3 * i], profiles[3 * i + 1], profiles[3 * i + 2], toLight);
        lightVal *= profileScale;
        lightSpec *= profileScale;
        lightTransmission *= profileScale;
#endif
        vOutColour += lightVal + lightTransmission;
#ifdef GUCEF_PBR_SSS_SPLIT
        vOutSpecular += lightSpec;
#else
        vOutColour += lightSpec;
#endif
    }
    float ambientShare = 1.0;
    if(model == GUCEF_PBR_MODEL_CLEAR_COAT)
    {
        // the ambient light reaches the base layer through the clear coat: attenuated by 1 - Fcc at the angle of the view
        float NoV = clampNoV(abs(dot(normalize(vNormal), -normalize(viewPos))));
        ambientShare = 1.0 - (0.04 + (1.0 - 0.04) * pow5(1.0 - NoV)) * saturate(clearCoat);
    }
    vOutColour += pixel.diffuseColor * ambient.rgb * (pixel.ambientOcclusion * ambientShare);
}
#endif

#endif
