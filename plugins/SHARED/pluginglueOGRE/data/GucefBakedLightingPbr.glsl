// The shader library of the sub render state GucefBakedLighting for the metal roughness lighting of the shader generator
// (Ogre's Cook Torrance sub render state): the baked diffuse light, the mixed lights masked by a channel of the baked shadow
// map and the reflection probes. It uses PixelParams and evaluateLight of SGXLib_CookTorrance.glsl and the functions of
// RTSLib_IBL.glsl: the programs include those first. The program that the shader generator writes includes
// OgreUnifiedShader.h before its libraries: this library does not include it again.

// 'coat' ( Fresnel of the clear coat layer times its strength, its perceptual roughness ) attenuates the layer under the coat
void GUCEF_addBakedDiffusePbr(in PixelParams pixel, in vec3 irradiance, in vec2 coat, inout vec3 colour)
{
    colour += pixel.diffuseColor * irradiance * (pixel.ambientOcclusion * (1.0 - coat.x));
}

// The specular light of the dominant direction of a lightmap ('flux' and 'dominant' of GucefBakedLighting.glsl, 'dominant' in the
// source axes): that of a directional light with the light and the direction of the texel. The less of the light comes from one
// side, the weaker and the wider it is. 'scale' is its factor
void GUCEF_addBakedSpecular(in PixelParams pixel, in vec3 viewNormal, in vec3 viewPos, in mat4 viewMat, in vec3 flux, in vec3 dominant,
                            in vec4 b0, in vec4 b1, in vec4 b2, in vec4 indirectScale, in vec2 coat, in float scale, inout vec3 colour)
{
    float len = length(dominant);
    if (len <= 1e-3)
        return;
    vec3 direction = (b0.xyz * dominant.x + b1.xyz * dominant.y + b2.xyz * dominant.z) / len;
    vec4 toLight = vec4(mul(viewMat, vec4(direction, 0.0)).xyz, 0.0);
    vec3 light = flux * indirectScale.rgb * (2.0 * M_PI * len * scale);
    float focus = sqrt(saturate(2.0 * len));
    vec4 unused = vec4(0.0, 0.0, 0.0, 0.0);
    PixelParams lit = pixel;
    lit.diffuseColor = vec3(0.0, 0.0, 0.0);
    lit.perceptualRoughness = 1.0 - (1.0 - pixel.perceptualRoughness) * focus;
    lit.roughness = perceptualRoughnessToRoughness(lit.perceptualRoughness);
    lit.energyCompensation = 1.0 + pixel.f0 * (1.0 / pixel.dfg.y - 1.0);
    vec3 specular = evaluateLight(viewNormal, viewPos, toLight, light, unused, unused, unused, lit) * (1.0 - coat.x);
    if (coat.x > 0.0)
    {
        lit.f0 = vec3(coat.x, coat.x, coat.x);
        lit.perceptualRoughness = 1.0 - (1.0 - coat.y) * focus;
        lit.roughness = perceptualRoughnessToRoughness(lit.perceptualRoughness);
        lit.energyCompensation = vec3(1.0, 1.0, 1.0);
        specular += evaluateLight(viewNormal, viewPos, toLight, light, unused, unused, unused, lit);
    }
    colour += specular * pixel.ambientOcclusion;
}

// The ambient occlusion mask of a lightmap (red) on what follows, the reflections and the specular light above: what of the cone of
// the reflection is free. That of a rough surface is like the diffuse light, a mirror seen from the front keeps its reflection
void GUCEF_bakedAmbientOcclusion(in sampler2D page, in vec2 coordinate, in vec3 viewNormal, in vec3 viewPos, inout PixelParams pixel)
{
    float free = saturate(texture2D(page, coordinate).r);
    float NoV = clampNoV(abs(dot(normalize(viewNormal), -normalize(viewPos))));
    pixel.ambientOcclusion *= saturate(pow(NoV + free, exp2(-16.0 * pixel.roughness - 1.0)) - 1.0 + free);
}

// A mixed light: p0 ( world position or direction to the light, w 1 or 0 ), p1 ( colour, shadow channel or -1 ),
// p2 attenuation, p3 ( spot direction, 0 ), p4 spot parameters, as Ogre's lights give them
void GUCEF_addBakedLight(in PixelParams pixel, in vec3 viewNormal, in vec3 viewPos, in mat4 viewMat, in vec4 shadowMask,
                         in vec4 p0, in vec4 p1, in vec4 p2, in vec4 p3, in vec4 p4, inout vec3 colour)
{
    PixelParams lit = pixel;
    lit.energyCompensation = 1.0 + pixel.f0 * (1.0 / pixel.dfg.y - 1.0);
    vec4 lightPos = mul(viewMat, p0);
    vec4 lightDir = vec4(normalize(mul(viewMat, vec4(p3.xyz, 0.0)).xyz), 0.0);
    float visibility = 1.0;
    if (p1.w >= 0.0)
    {
        vec4 channels = vec4(abs(p1.w - 0.0) < 0.5 ? 1.0 : 0.0, abs(p1.w - 1.0) < 0.5 ? 1.0 : 0.0,
                           abs(p1.w - 2.0) < 0.5 ? 1.0 : 0.0, abs(p1.w - 3.0) < 0.5 ? 1.0 : 0.0);
        visibility = dot(shadowMask, channels);
    }
    // the colour as Ogre's Cook Torrance lighting takes it (light_diffuse_colour_power_scaled_array as it is)
    colour += evaluateLight(viewNormal, viewPos, lightPos, p1.rgb, p2, lightDir, p4, lit) * visibility;
}

// The DFG term for the reflections; it is what GucefSkyReflection computes too
void GUCEF_bakedReflectionDfg(inout PixelParams pixel, in vec3 viewNormal, in vec3 viewPos, in sampler2D dfgTex)
{
    vec3 n = normalize(viewNormal);
    vec3 v = -normalize(viewPos);
    float NoV = clampNoV(abs(dot(n, v)));
    pixel.dfg = PrefilteredDFG_LUT(dfgTex, pixel.perceptualRoughness, NoV);
}

// The direction of a reflection towards a probe: the projection of the influence volume of the probe (p0 ( capture position,
// weight ), p1 ( box minimum or sphere centre, projection: 0 none, 1 box, 2 sphere ), p2 ( box maximum or ( sphere radius, 0, 0 ),
// intensity )), in the world
vec3 GUCEF_projectBakedDirection(in vec3 r, in vec3 worldPos, in vec4 p0, in vec4 p1, in vec4 p2)
{
    if (p1.w > 1.5)
    {
        // Unreal's sphere parallax: the far intersection with the influence sphere, seen from the capture position
        vec3 local = worldPos - p1.xyz;
        float b = dot(r, local);
        float determinant = b * b - (dot(local, local) - p2.x * p2.x);
        if (determinant >= 0.0)
            r = worldPos + r * (sqrt(determinant) - b) - p0.xyz;
    }
    else if (p1.w > 0.5)
    {
        // Unity's box projection
        vec3 toMax = (p2.xyz - worldPos) / r;
        vec3 toMin = (p1.xyz - worldPos) / r;
        vec3 hit = vec3(r.x > 0.0 ? toMax.x : toMin.x, r.y > 0.0 ? toMax.y : toMin.y, r.z > 0.0 ? toMax.z : toMin.z);
        float t = min(min(hit.x, hit.y), hit.z);
        r = worldPos + r * t - p0.xyz;
    }
    return r;
}

// The level of a perceptual roughness in the cube of a probe, by the convention of its mip chain
float GUCEF_bakedReflectionLod(in float pr, in float levels, in float mips)
{
    float lod;
    if (mips < 0.5)
        lod = levels - 1.0 + 1.2 * log2(max(pr, 0.001));
    else if (mips < 1.5)
        lod = pr * (1.7 - 0.7 * pr) * 6.0;
    else
        lod = perceptualRoughnessToLod(levels, pr);
    return clamp(lod, 0.0, levels);
}

// One reflection cube: p0 ( capture position, weight ), p1 ( box minimum or sphere centre, projection: 0 none, 1 box, 2 sphere ),
// p2 ( box maximum or ( sphere radius, 0, 0 ), intensity ), p3 ( average brightness of the capture, 0, 0, 0 ); 'levels' the
// number of levels below the first, 'mips' the convention (0 Unreal, 1 Unity, 2 Filament), 'mixing' the factor of Unreal's
// lightmap mixing (GUCEF_bakedReflectionMixing; 1 without), 'scale' the reflection intensity of the scene look. The cube is in
// the texel space of Ogre's image based lighting (world ( x, y, z ) at texel ( x, y, -z )). 'reflectNormal' gives the
// reflection vector of the base layer (the bent normal of Filament for an anisotropic surface, else the normal) and 'coat'
// ( Fresnel of the clear coat layer times its strength, its perceptual roughness ) the clear coat layer: the base layer is
// attenuated by 1 - Fcc and the coat reflects the probe at its roughness; Fcc 0 is no coat.
void GUCEF_addBakedReflection(in PixelParams pixel, in vec3 viewNormal, in vec3 reflectNormal, in vec2 coat, in vec3 viewPos, in mat4 invViewMat,
                              in samplerCube cube, in float levels, in float mips, in vec4 p0, in vec4 p1, in vec4 p2,
                              in float mixing, in float scale, inout float weightSum, inout vec3 colour)
{
    vec3 n = normalize(viewNormal);
    vec3 v = -normalize(viewPos);
    vec3 rn = normalize(reflectNormal);
    vec3 r = getSpecularDominantDirection(rn, reflect(-v, rn), pixel.roughness);
    r = normalize(mul(invViewMat, vec4(r, 0.0)).xyz);
    vec3 coatR = normalize(mul(invViewMat, vec4(reflect(-v, n), 0.0)).xyz);
    vec3 worldPos = mul(invViewMat, vec4(viewPos, 1.0)).xyz;
    r = GUCEF_projectBakedDirection(r, worldPos, p0, p1, p2);
    coatR = GUCEF_projectBakedDirection(coatR, worldPos, p0, p1, p2);
    r.z *= -1.0;
    coatR.z *= -1.0;
    float lod = GUCEF_bakedReflectionLod(pixel.perceptualRoughness, levels, mips);
    vec3 E = specularDFG(pixel);
    vec3 Fr = E * decodeDataForIBL(textureCubeLod(cube, r, lod));
    if (coat.x > 0.0)
        Fr = Fr * (1.0 - coat.x) + decodeDataForIBL(textureCubeLod(cube, coatR, GUCEF_bakedReflectionLod(coat.y, levels, mips))) * coat.x;
    colour += Fr * (p0.w * p2.w * mixing * scale * pixel.ambientOcclusion);
    weightSum += p0.w;
}

// Unreal's mixing of the reflection captures with the lightmap (ReflectionEnvironmentShared.ush ComputeMixingWeight): rough
// surfaces take the low frequencies of the capture from the lightmap, the luminance of the baked irradiance over the average
// brightness of the capture, at most 10000; the roughness range 0.1 .. 0.3 blends from 1 to that
void GUCEF_bakedReflectionMixing(in PixelParams pixel, in vec3 irradiance, in vec4 p3, out float mixing)
{
    float alpha = smoothstep(0.0, 1.0, clamp(pixel.perceptualRoughness * 5.0 - 0.5, 0.0, 1.0));
    float weight = min(dot(irradiance, vec3(0.3, 0.59, 0.11)) / max(p3.x, 0.0001), 10000.0);
    mixing = mix(1.0, weight, alpha);
}
