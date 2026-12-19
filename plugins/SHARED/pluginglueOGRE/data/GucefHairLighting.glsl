// The shader library of the lighting state GucefHairLighting (CHairLightingSubRenderState): the shading of hair strands. The
// vertex normal of a strand vertex is the tangent of the strand (root to tip), in the view space here. Two models:
//
// marschner: the model of Unreal Engine's HairShading (Karis, "Physically Based Hair Shading in Unreal", SIGGRAPH 2016: the
// Marschner et al. 2003 lobes R, TT and TRT with the longitudinal Gaussian M_p and the azimuthal terms N_p of the paper
// fitted to closed forms, the Fresnel of a fibre of index of refraction 1.55, the cuticle tilt alpha = shift x (-2, 1, 4)
// and the roughness widths beta = roughness^2 x (1, 1/2, 2), the transmitted lobes tinted by baseColour^(path length)) and a
// multiple scattering diffuse term. N of the paper is the direction of the strand that points to the root, so the tangent
// of this library (root to tip) is negated. specular scales the R lobe, backlit the TT lobe, scatter the diffuse term.
//
// kajiyaKay: Kajiya and Kay 1989 with the shifted highlights of Scheuermann 2004 ("Hair Rendering and Shading"): a white
// primary highlight on the tangent shifted by shift along the normal of the ribbon (the part of the view vector that
// is perpendicular to the strand), a baseColour tinted secondary highlight shifted by -2 shift, both of the exponent
// 2 / roughness^2 - 2 (the secondary of half of it), the Kajiya-Kay diffuse sqrt( 1 - ( T.L )^2 ) / pi times scatter.
//
// The shadow density of the group (the x of the custom parameter of the renderable, see CHairRibbonSubRenderState::GetShadowDensityCustomIndex())
// blends the shadow factor of a light with 1: lerp( 1, factor, density ).
//
// Rect (area) lights (GUCEF_HAIR_AREA_LIGHTS, spot parameter w = 2: the centre in the light position, the half width vector in the
// spot parameters, the half height vector in the attenuation parameters, all in the view space, the colour is the radiance; the same
// uniforms as GucefPbr.glsl reads): the light of a rect on a fibre is the integral over the solid angle of the rect of the
// per direction function of the model, 'S( L ) dOmega', without the cosine of a surface (the hair terms have none), times the
// radiance. It is evaluated by the midpoint rule on the rect: nu x nv samples on a regular grid, the sample at the centre of
// its cell, each weighted by cos( theta_e ) dA / r^2 with the cosine at the emitter. A rect radiates to the side that the
// product half width x half height turns away from, as in GucefPbr.glsl. The error of the rule: the integrand is the model
// function times the smooth weight cos( theta_e ) / r^2; the model function is a sum of Gaussian lobes in sin( theta_L ) + sin( theta_V )
// of the widths sigma (marschner: roughness^2 x 0.5 for TT when backlit is above 0, else roughness^2 for R; kajiyaKay: 2 / sqrt( exponent )
// in the angle of the light, the highlight follows half the angle of the light) with sin( theta_L ) changing at most as fast as the
// angle of the light. The grid spacing h seen from the shaded point is at most GUCEF_HAIR_AREA_SPACING x sigma (nu and nv follow
// from the extent of the rect and its nearest distance, at most GUCEF_HAIR_AREA_MAX_SAMPLES each). For a single Gaussian lobe cut by an
// edge of the rect the Euler-Maclaurin error of the midpoint rule is at most h^2 / 24 x max |f'| = 0.0101 ( h / sigma )^2 = 0.6 % of
// the integral of the whole lobe; a lobe inside the rect is integrated to below exp( -2 pi^2 sigma^2 / h^2 ) < 1e-15 relative. The
// model adds lobes of larger widths and a smooth term, and the weight cos( theta_e ) / r^2 and the map of sin( theta_L ) are
// not constant over the rect, so the stated error bound is the one that is tested (TestHairRenderer, 192 rects of 0.1 to 2 m at 0.6 to 6 m
// in any direction and tilt, for both models, against a 256 x 256 rule; worst 1.8 %): the error of the rule is at most 2 % of the
// integral of the function of the model over the whole sphere of directions, for every rect for which the cap is not reached. The cap is
// reached for rects nearer than extent / ( MAX_SAMPLES x 0.75 x sigma ) to the fibre; there the spacing is the larger h of MAX_SAMPLES
// samples per edge and the error grows with ( h / sigma )^2.
//
// The light loop is that of SGXLib_CookTorrance (the attenuation of point and spot lights, the shadow factors, the
// ambient light), without the cosine of the surface: the hair terms do not have one. The program that the shader generator
// writes includes OgreUnifiedShader.h before its libraries and defines LIGHT_COUNT: this library does not define them.

#ifndef GUCEF_HAIR_GLSL
#define GUCEF_HAIR_GLSL

#include "SGXLib_CookTorrance.glsl"

#define GUCEF_HAIR_MODEL_MARSCHNER 0.0
#define GUCEF_HAIR_MODEL_KAJIYA_KAY 1.0
#define GUCEF_HAIR_FIBRE_F0 0.04652

// Gaussian of the width b at the angle theta (Marschner 2003 g)
float GUCEF_HAIR_G(float b, float theta)
{
    return exp(-0.5 * theta * theta / (b * b)) / (sqrt(2.0 * M_PI) * b);
}

// Fresnel of a fibre of the index of refraction 1.55
float GUCEF_HAIR_F(float cosTheta)
{
    return GUCEF_HAIR_FIBRE_F0 + (1.0 - GUCEF_HAIR_FIBRE_F0) * pow5(1.0 - cosTheta);
}

// The model marschner for the light direction L, the view direction V and the strand direction N (to the root), all unit
// vectors in the view space: the sum of the R, TT and TRT lobes and the multiple scattering diffuse term
vec3 GUCEF_HAIR_Marschner(vec3 L, vec3 V, vec3 N, vec3 baseColor, float roughness, float specular, float backlit, float scatter, float shift, float shadow)
{
    float VoL = dot(V, L);
    float SinThetaL = clamp(dot(N, L), -1.0, 1.0);
    float SinThetaV = clamp(dot(N, V), -1.0, 1.0);
    float CosThetaD = cos(0.5 * abs(asin(SinThetaV) - asin(SinThetaL)));

    vec3 Lp = L - SinThetaL * N;
    vec3 Vp = V - SinThetaV * N;
    float CosPhi = dot(Lp, Vp) * inversesqrt(dot(Lp, Lp) * dot(Vp, Vp) + 1.0e-4);
    float CosHalfPhi = sqrt(saturate(0.5 + 0.5 * CosPhi));

    float n_prime = 1.19 / CosThetaD + 0.36 * CosThetaD;
    float Alpha0 = -shift * 2.0;
    float Alpha1 = shift;
    float Alpha2 = shift * 4.0;
    float r2 = roughness * roughness;

    vec3 S = vec3(0.0, 0.0, 0.0);

    // R
    {
        float Mp = GUCEF_HAIR_G(r2 * sqrt(2.0) * CosHalfPhi, SinThetaL + SinThetaV - Alpha0);
        float Np = 0.25 * CosHalfPhi;
        float Fp = GUCEF_HAIR_F(sqrt(saturate(0.5 + 0.5 * VoL)));
        S += vec3(Mp * Np * Fp * (specular * 2.0));
    }

    // TT
    {
        float Mp = GUCEF_HAIR_G(r2 * 0.5, SinThetaL + SinThetaV - Alpha1);
        float a = 1.0 / n_prime;
        float h = CosHalfPhi * (1.0 + a * (0.6 - 0.8 * CosPhi));
        float f = GUCEF_HAIR_F(CosThetaD * sqrt(saturate(1.0 - h * h)));
        float Fp = (1.0 - f) * (1.0 - f);
        vec3 Tp = pow(baseColor, vec3(0.5 * sqrt(1.0 - (h * a) * (h * a)) / CosThetaD));
        float Np = exp(-3.65 * CosPhi - 3.98);
        S += Mp * Np * Fp * Tp * backlit;
    }

    // TRT
    {
        float Mp = GUCEF_HAIR_G(r2 * 2.0, SinThetaL + SinThetaV - Alpha2);
        float f = GUCEF_HAIR_F(CosThetaD * 0.5);
        float Fp = (1.0 - f) * (1.0 - f) * f;
        vec3 Tp = pow(baseColor, vec3(0.8 / CosThetaD));
        float Np = exp(17.0 * CosPhi - 16.78);
        S += Mp * Np * Fp * Tp;
    }

    // multiple scattering: the diffuse of a normal that faces the viewer, tinted by the colour of the hair
    {
        vec3 FakeNormal = normalize(V - N * dot(V, N));
        float NoL = saturate((dot(FakeNormal, L) + 1.0) / 4.0);
        float DiffuseScatter = (1.0 / M_PI) * NoL * scatter;
        float Luma = dot(baseColor, vec3(0.2126, 0.7152, 0.0722));
        vec3 ScatterTint = pow(baseColor / max(Luma, 1.0e-4), vec3(1.0 - shadow));
        S += sqrt(baseColor) * DiffuseScatter * ScatterTint;
    }
    return max(S, vec3(0.0, 0.0, 0.0));
}

// One Kajiya-Kay highlight of the tangent t
float GUCEF_HAIR_KajiyaKaySpecular(vec3 t, vec3 H, float exponent)
{
    float TdotH = dot(t, H);
    float sinTH = sqrt(max(1.0 - TdotH * TdotH, 0.0));
    float dirAtten = smoothstep(-1.0, 0.0, TdotH);
    return dirAtten * pow(sinTH, exponent);
}

vec3 GUCEF_HAIR_KajiyaKay(vec3 L, vec3 V, vec3 T, vec3 baseColor, float roughness, float specular, float scatter, float shift)
{
    float r2 = max(roughness * roughness, 1.0e-3);
    float exponent = max(2.0 / r2 - 2.0, 1.0);
    vec3 N = normalize(V - T * dot(V, T));
    vec3 H = normalize(L + V);
    vec3 t1 = normalize(T + N * shift);
    vec3 t2 = normalize(T - N * (2.0 * shift));
    vec3 S = vec3(specular * GUCEF_HAIR_KajiyaKaySpecular(t1, H, exponent));
    S += baseColor * (specular * GUCEF_HAIR_KajiyaKaySpecular(t2, H, 0.5 * exponent));
    float TdotL = dot(T, L);
    S += baseColor * (scatter * sqrt(max(1.0 - TdotL * TdotL, 0.0)) / M_PI);
    return S;
}

// The model for the light direction L, the view direction V and the tangent T of the strand (root to tip): the per direction
// function that a point light scales and a rect light integrates
vec3 GUCEF_HAIR_Direction(in float model, in vec3 L, in vec3 V, in vec3 T, in vec3 baseColor, in vec4 params0, in vec4 params1)
{
    if (model == GUCEF_HAIR_MODEL_KAJIYA_KAY)
        return GUCEF_HAIR_KajiyaKay(L, V, T, baseColor, params0.x, params0.y, params0.z, params1.x);
    return GUCEF_HAIR_Marschner(L, V, -T, baseColor, params0.x, params0.y, params0.w, params0.z, params1.x, 0.0);
}

#ifdef GUCEF_HAIR_AREA_LIGHTS
#define GUCEF_HAIR_AREA_MAX_SAMPLES 32.0
#define GUCEF_HAIR_AREA_SPACING 0.75

// The width sigma of the narrowest lobe of the model, in radians of the angle of the light
float GUCEF_HAIR_LobeWidth(in float model, in vec4 params0)
{
    if (model == GUCEF_HAIR_MODEL_KAJIYA_KAY)
    {
        float r2 = max(params0.x * params0.x, 1.0e-3);
        return 2.0 / sqrt(max(2.0 / r2 - 2.0, 1.0));
    }
    float r2 = params0.x * params0.x;
    return params0.w > 0.0 ? 0.5 * r2 : r2;
}

// The light of a rect light of radiance 1 on a hair fibre: the midpoint rule of the class comment over the rect with the centre
// 'centre', the half width vector 'halfWidth' and the half height vector 'halfHeight' (the view space)
vec3 GUCEF_HAIR_RectLight(in float model, in vec3 tangent, in f32vec3 viewPos, in vec3 centre, in vec3 halfWidth, in vec3 halfHeight,
                          in vec3 baseColor, in vec4 params0, in vec4 params1)
{
    vec3 areaVector = cross(halfWidth, halfHeight);
    float areaLength = length(areaVector);
    float widthSq = dot(halfWidth, halfWidth);
    float heightSq = dot(halfHeight, halfHeight);
    if (areaLength < 1.0e-12 || widthSq < 1.0e-12 || heightSq < 1.0e-12)
        return vec3(0.0, 0.0, 0.0);
    vec3 emitterNormal = areaVector / areaLength;      // the rect radiates against this normal
    vec3 toPoint = viewPos - centre;
    if (dot(toPoint, emitterNormal) >= 0.0)
        return vec3(0.0, 0.0, 0.0);

    // the nearest point of the rect to the shaded point and the number of samples per edge
    vec3 nearest = centre + halfWidth * clamp(dot(toPoint, halfWidth) / widthSq, -1.0, 1.0) + halfHeight * clamp(dot(toPoint, halfHeight) / heightSq, -1.0, 1.0);
    float nearestDistance = max(length(nearest - viewPos), 1.0e-4);
    float spacing = GUCEF_HAIR_AREA_SPACING * GUCEF_HAIR_LobeWidth(model, params0) * nearestDistance;
    float countU = clamp(ceil(2.0 * sqrt(widthSq) / spacing), 2.0, GUCEF_HAIR_AREA_MAX_SAMPLES);
    float countV = clamp(ceil(2.0 * sqrt(heightSq) / spacing), 2.0, GUCEF_HAIR_AREA_MAX_SAMPLES);

    vec3 V = -normalize(viewPos);
    vec3 T = normalize(tangent);
    vec3 sum = vec3(0.0, 0.0, 0.0);
    for (float i = 0.0; i < countU; i += 1.0)
    {
        vec3 rowPoint = centre + halfWidth * ((i + 0.5) * (2.0 / countU) - 1.0);
        for (float j = 0.0; j < countV; j += 1.0)
        {
            vec3 toSample = rowPoint + halfHeight * ((j + 0.5) * (2.0 / countV) - 1.0) - viewPos;
            float distanceSq = dot(toSample, toSample);
            float inverseDistance = inversesqrt(distanceSq);
            vec3 L = toSample * inverseDistance;
            float emitterCosine = dot(L, emitterNormal);
            if (emitterCosine > 0.0)
                sum += GUCEF_HAIR_Direction(model, L, V, T, baseColor, params0, params1) * (emitterCosine / distanceSq);
        }
    }
    // the area of the rect 4 |hw x hh| over the number of samples
    return sum * (4.0 * areaLength / (countU * countV));
}
#endif

// The light of one light source on a hair fibre
vec3 GUCEF_HAIR_EvaluateLight(in float model, in vec3 tangent, in f32vec3 viewPos, in f32vec4 lightPos, in vec3 lightColor, in vec4 pointParams,
                              in vec4 vLightDirView, in vec4 spotParams, in vec3 baseColor, in vec4 params0, in vec4 params1)
{
#ifdef GUCEF_HAIR_AREA_LIGHTS
    if (spotParams.w == 2.0)
        return GUCEF_HAIR_RectLight(model, tangent, viewPos, lightPos.xyz, spotParams.xyz, pointParams.xyz, baseColor, params0, params1) * lightColor;
#endif
    f32vec3 vLightView = lightPos.xyz;
    float atten = 1.0;

    if (lightPos.w != 0.0)
    {
        vLightView -= viewPos;
        float fLightD = length(vLightView);
        if (fLightD > pointParams.x)
            return vec3_splat(0.0);
        atten *= getDistanceAttenuation(pointParams, fLightD);
    }
    vLightView = normalize(vLightView);
    if (spotParams.w != 0.0)
        atten *= getAngleAttenuation(spotParams.xyz, vLightDirView.xyz, vLightView);

    vec3 V = -normalize(viewPos);
    vec3 T = normalize(tangent);
    return GUCEF_HAIR_Direction(model, vLightView, V, T, baseColor, params0, params1) * lightColor * atten;
}

#if LIGHT_COUNT > 0
void GUCEF_HAIR_Lights(
#ifdef SHADOWLIGHT_COUNT
                in float shadowFactor[SHADOWLIGHT_COUNT],
#endif
                in vec3 tangent,
                in f32vec3 viewPos,
                in f32vec4 lightPos[LIGHT_COUNT],
                in f32vec4 lightColor[LIGHT_COUNT],
                in f32vec4 pointParams[LIGHT_COUNT],
                in f32vec4 vLightDirView[LIGHT_COUNT],
                in f32vec4 spotParams[LIGHT_COUNT],
                in float model,
                in vec3 baseColor,
                in vec4 params0,
                in vec4 params1,
                in vec4 shadowDensity,
                inout vec3 vOutColour)
{
    for (int n = 0; n < CURRENT_LIGHT_COUNT; n++)
    {
        int i = GET_LIGHT_INDEX(n);
        vec3 lightVal = GUCEF_HAIR_EvaluateLight(model, tangent, viewPos, lightPos[i], lightColor[i].xyz, pointParams[i], vLightDirView[i], spotParams[i],
                                                 baseColor, params0, params1);
#ifdef SHADOWLIGHT_COUNT
        if (i < SHADOWLIGHT_COUNT)
            lightVal *= mix(1.0, shadowFactor[i], clamp(shadowDensity.x, 0.0, 1.0));
#endif
        vOutColour += lightVal;
    }
}
#endif

// The ambient light on the hair
void GUCEF_HAIR_Ambient(in vec4 ambient, in vec3 baseColor, in float occlusion, inout vec3 vOutColour)
{
    vOutColour += baseColor * ambient.rgb * occlusion;
}

#endif
