// The shader library of the sky light for the metal roughness lighting of the shader generator (Ogre's Cook Torrance
// sub render state, the BRDF of Filament): the diffuse part of the sub render state GucefSkyAmbient and the specular
// part of the sub render state GucefSkyReflection. It uses the PixelParams of SGXLib_CookTorrance.glsl, GUCEF_skyIrradiance
// of GucefSkyLight.glsl and, for the reflection, the functions of Ogre's image based lighting library RTSLib_IBL.glsl
// (the prefiltered DFG table, the level of a roughness, the dominant direction): the programs include those first.
//
// The image based lighting of Filament splits the light of the environment into a specular layer E x prefiltered( r )
// and a diffuse layer diffuseColour x irradiance x ( 1 - E ), E the directional albedo of the specular lobe from the DFG
// table. GucefSkyReflection adds the specular layer from the prefiltered cube of the sky light capture; GucefSkyAmbient
// adds the diffuse layer from the spherical harmonics, with the ( 1 - E ) factor when the reflection is there (E is then
// known from pixel.dfg) and without it otherwise. Neither uses the ambient light of the scene, which the scene look
// sets to black while the sky light is on, so the sky is counted once.
// The program that the shader generator writes includes OgreUnifiedShader.h before its libraries: this library does not
// include it again (the header has no include guard).

// The diffuse layer; 'hasReflection' 1 when GucefSkyReflection filled pixel.dfg, 0 without it
// 'coat' ( Fresnel of the clear coat layer times its strength, its perceptual roughness ) attenuates the layer under the coat
void GUCEF_addSkyAmbientPbr(in PixelParams pixel, in vec3 worldNormal, in vec2 coat, in float hasReflection, in vec4 shAr, in vec4 shAg,
                            in vec4 shAb, in vec4 shBr, in vec4 shBg, in vec4 shBb, in vec4 shC, inout vec3 colour)
{
    vec3 directionalAlbedo = mix(pixel.dfg.xxx, pixel.dfg.yyy, pixel.f0);
    vec3 diffuseShare = mix(vec3(1.0, 1.0, 1.0), vec3(1.0, 1.0, 1.0) - directionalAlbedo, hasReflection);
    vec3 irradiance = GUCEF_skyIrradiance(worldNormal, shAr, shAg, shAb, shBr, shBg, shBb, shC);
    colour += pixel.diffuseColor * irradiance * diffuseShare * (pixel.ambientOcclusion * (1.0 - coat.x));
}

// The specular layer: 'skyLight' x is the luminance factor of the cube (the intensity of the sky light). The cube is in
// the texel space of Ogre's image based lighting (the world direction ( x, y, z ) at texel ( x, y, -z )) and its levels
// are prefiltered for the roughness mapping of perceptualRoughnessToLod with 'roughnessOneLevel' the last level.
// 'reflectNormal' gives the reflection vector of the base layer (the bent normal of Filament for an anisotropic surface,
// else the normal) and 'coat' ( Fresnel of the clear coat layer times its strength, its perceptual roughness ) the clear
// coat layer: the base layer is attenuated by 1 - Fcc and the coat reflects the cube at its roughness (Filament's
// evaluateClearCoatIBL); Fcc 0 is no coat.
void GUCEF_evaluateSkyReflection(inout PixelParams pixel, in vec3 viewNormal, in vec3 reflectNormal, in vec2 coat, in vec3 viewPos, in mat4 invViewMat,
                                 in sampler2D dfgTex, in samplerCube environment, in float roughnessOneLevel,
                                 in vec4 skyLight, inout vec3 colour)
{
    vec3 n = normalize(viewNormal);
    vec3 v = -normalize(viewPos);
    float NoV = clampNoV(abs(dot(n, v)));
    pixel.dfg = PrefilteredDFG_LUT(dfgTex, pixel.perceptualRoughness, NoV);
    vec3 E = specularDFG(pixel);
    vec3 rn = normalize(reflectNormal);
    vec3 r = getSpecularDominantDirection(rn, reflect(-v, rn), pixel.roughness);
    r = normalize(mul(invViewMat, vec4(r, 0.0)).xyz);
    r.z *= -1.0;
    vec3 Fr = E * prefilteredRadiance(environment, r, pixel.perceptualRoughness, roughnessOneLevel);
    if (coat.x > 0.0)
    {
        vec3 coatR = normalize(mul(invViewMat, vec4(reflect(-v, n), 0.0)).xyz);
        coatR.z *= -1.0;
        Fr = Fr * (1.0 - coat.x) + prefilteredRadiance(environment, coatR, coat.y, roughnessOneLevel) * coat.x;
    }
    // the Cook Torrance state always compiles its fragment programs with USE_LINEAR_COLOURS: 'colour' is linear
    colour += Fr * skyLight.x * pixel.ambientOcclusion;
}
