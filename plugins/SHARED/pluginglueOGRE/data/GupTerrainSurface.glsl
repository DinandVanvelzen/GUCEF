// The shader library of the sub render state GupTerrainSurface (CGupTerrainSurface): the surface of a terrain page of a
// ".gupterrain" definition. The layers are sampled in the local space of the terrain grid (continuous over the page
// borders) with an offset, a rotation and a repeat length along x and z per layer; their weights come from the sequential
// blend maps of the Ogre terrain and are modified by the height of the layers (the rule of Unreal or of Unity) before the
// layers are summed; alpha layers are lerped over that sum in layer order; the normals are blended by their partial
// derivatives; the surface texture of a layer gives metallic, roughness and occlusion. A hole picture per page discards
// fragments. The layer pictures are slices of 2D texture arrays (one per kind) or, where the render system has no
// texture arrays, 2D textures of their own. A layer with a material graph takes its surface from the pixel stage of the
// graph (GUP_graphLayer).
// The library does not include OgreUnifiedShader.h: the program that the shader generator writes includes it once before
// its libraries, and the header has no include guard.

#define GUP_MIN_WEIGHT 0.0000001

// The position in the local space of the terrain grid (x, z in metres) of a fragment at the texture coordinate 'uv' of
// its page: page = (smallest x, smallest z, size along x, size along z) of the page in that space
void GUP_terrainLocalPosition(in f32vec2 uv, in vec4 page, out f32vec2 localXZ)
{
    localXZ = page.xy + uv * page.zw;
}

// Discards the fragment when the hole picture of the page holds a hole at 'uv': holeUV = (scale, bias, threshold) with the
// scale and bias of the texture coordinate of the picture (per quad: 1, 0 with nearest filtering; per vertex: Q / (Q + 1),
// 0.5 / (Q + 1)) and the value from which the (filtered) picture is a hole
void GUP_terrainHoles(in sampler2D holes, in f32vec2 uv, in vec3 holeUV)
{
    if (texture2D(holes, uv * holeUV.x + vec2(holeUV.y, holeUV.y)).r >= holeUV.z)
        discard;
}

// The weight of the layer below the ones peeled so far: w = blend * rest, rest *= 1 - blend (the sequential blend of
// the Ogre terrain from the top layer down)
void GUP_peelWeight(in float blend, inout float rest, out float weight)
{
    weight = blend * rest;
    rest = rest * (1.0 - blend);
}

// The texture coordinate of a layer: uvParams = (1 / repeat x, 1 / repeat z, offset x, offset z), rotation = (cos, sin)
void GUP_layerUV(in f32vec2 localXZ, in vec4 uvParams, in vec2 rotation, out f32vec2 uv)
{
    f32vec2 p = localXZ + uvParams.zw;
    uv = f32vec2(rotation.x * p.x - rotation.y * p.y, rotation.y * p.x + rotation.x * p.y) * uvParams.xy;
}

void GUP_sampleAlbedo(in sampler2D albedoTex, in f32vec2 uv, out vec4 albedoSpecular)
{
    albedoSpecular = texture2D(albedoTex, uv);
#ifdef USE_LINEAR_COLOURS
    albedoSpecular.rgb = pow(albedoSpecular.rgb, vec3(2.2, 2.2, 2.2));
#endif
}

// The tangent space normal (xyz) and the height (w) of a layer
void GUP_sampleNormal(in sampler2D normalTex, in f32vec2 uv, out vec4 normalHeight)
{
    vec4 texel = texture2D(normalTex, uv);
    normalHeight = vec4(texel.xyz * 2.0 - 1.0, texel.w);
}

// A layer without a normal texture: flat, height 1
void GUP_flatNormal(out vec4 normalHeight)
{
    normalHeight = vec4(0.0, 0.0, 1.0, 1.0);
}

// The same from the slices of the texture arrays: slice = (slice, 1 when the layer has a surface texture, 0, 0)
void GUP_sampleAlbedoArray(in sampler2DArray albedoTex, in f32vec2 uv, in vec4 slice, out vec4 albedoSpecular)
{
    albedoSpecular = texture2DArray(albedoTex, vec3(uv, slice.x));
#ifdef USE_LINEAR_COLOURS
    albedoSpecular.rgb = pow(albedoSpecular.rgb, vec3(2.2, 2.2, 2.2));
#endif
}

void GUP_sampleNormalArray(in sampler2DArray normalTex, in f32vec2 uv, in vec4 slice, out vec4 normalHeight)
{
    vec4 texel = texture2DArray(normalTex, vec3(uv, slice.x));
    normalHeight = vec4(texel.xyz * 2.0 - 1.0, texel.w);
}

// A layer without a surface texture takes the surface of GUP_defaultSurface
void GUP_sampleSurfaceArray(in sampler2DArray surfaceTex, in f32vec2 uv, in vec4 slice, in vec4 albedoSpecular, out vec3 orm)
{
    vec4 texel = texture2DArray(surfaceTex, vec3(uv, slice.x));
    orm = slice.y > 0.5 ? vec3(texel.b, texel.g, texel.r) : vec3(1.0, 1.0 - albedoSpecular.a, 0.0);
}

// Occlusion, roughness, metallic of a surface texture (R metallic, G roughness, B occlusion)
void GUP_sampleSurface(in sampler2D surfaceTex, in f32vec2 uv, out vec3 orm)
{
    vec4 texel = texture2D(surfaceTex, uv);
    orm = vec3(texel.b, texel.g, texel.r);
}

// Occlusion, roughness, metallic of a layer without a surface texture: the specular in the alpha of the albedo is 1 - roughness
void GUP_defaultSurface(in vec4 albedoSpecular, out vec3 orm)
{
    orm = vec3(1.0, 1.0 - albedoSpecular.a, 0.0);
}

// The tangent of the terrain grid at the normal n: +X made orthogonal to n (the frame of GUP_terrainWorldNormal)
void GUP_terrainTangent(in vec3 n, out vec3 tangent)
{
    vec3 unit = normalize(n);
    tangent = normalize(cross(unit, cross(vec3(1.0, 0.0, 0.0), unit)));
}

// The surface of a layer from the outputs of its material graph (linear colours): the albedo (in gamma space where the
// program does not use linear colours, as the layer pictures are) with the specular of the per pixel lighting 1 - roughness
// in alpha, the tangent space normal in the frame of the terrain grid (a world space normal, tangentSpace 0, is taken
// into that frame: the inverse of GUP_terrainWorldNormal) and the occlusion, roughness and metallic. The height (w) of
// 'normalHeight' is left as it is.
void GUP_graphLayer(in vec3 baseColor, in float metallic, in float roughness, in float ao, in vec3 normal, in float tangentSpace,
                    in vec3 terrainNormal, inout vec4 albedoSpecular, inout vec4 normalHeight, out vec3 orm)
{
    vec3 colour = baseColor;
#ifndef USE_LINEAR_COLOURS
    colour = pow(max(colour, vec3(0.0, 0.0, 0.0)), vec3(1.0 / 2.2, 1.0 / 2.2, 1.0 / 2.2));
#endif
    albedoSpecular = vec4(colour, 1.0 - roughness);
    vec3 ts = normal;
    if (tangentSpace < 0.5)
    {
        vec3 n = normalize(terrainNormal);
        vec3 binormal = cross(vec3(1.0, 0.0, 0.0), n);
        vec3 tangent = cross(n, binormal);
        float s = max(dot(binormal, binormal), 1e-8);
        ts = vec3(dot(normal, tangent) / s, dot(normal, binormal) / s, dot(normal, n));
    }
    normalHeight.xyz = normalize(ts);
    orm = vec3(ao, roughness, metallic);
}

// The height of a layer from the output layerHeight of its material graph
void GUP_graphLayerHeight(in float height, inout vec4 normalHeight)
{
    normalHeight.w = height;
}

// The largest height times weight of the layers that blend by the rule of Unity
void GUP_maxHeightWeight(in float weight, in float height, inout float largest)
{
    largest = max(largest, height * weight);
}

// The rule of Unreal (height blend): clamp(lerp(-1, 1, weight) + height, 0.0001, 1) for a painted layer
void GUP_weightHeightUnreal(in float weight, in float height, out float result)
{
    result = weight > 0.0 ? clamp(weight * 2.0 - 1.0 + height, 0.0001, 1.0) : 0.0;
}

// The rule of Unity (height transition): (max(0, h w + t - m) + 1e-6) w with m the largest h w of those layers
void GUP_weightHeightTransition(in float weight, in float height, in float transition, in float largest, out float result)
{
    float t = max(transition, 0.00001);
    result = (max(0.0, height * weight + t - largest) + 0.000001) * weight;
}

// Adds a layer with its weight to the sums of the albedo, the normal derivatives and the surface
void GUP_accumulateLayer(in float weight, in vec4 albedoSpecular, in vec4 normalHeight, in vec3 orm,
                         inout vec4 sumAlbedo, inout vec3 sumDerivative, inout vec3 sumOrm, inout float sumWeight)
{
    sumAlbedo += albedoSpecular * weight;
    sumDerivative += vec3(normalHeight.xy / max(normalHeight.z, 0.001), 0.0) * weight;
    sumOrm += orm * weight;
    sumWeight += weight;
}

// The blended albedo, normal derivatives and surface of the layers that are not alpha layers
void GUP_resolveLayers(in vec4 sumAlbedo, in vec3 sumDerivative, in vec3 sumOrm, in float sumWeight,
                       out vec4 albedoSpecular, out vec3 derivative, out vec3 orm)
{
    float total = max(sumWeight, GUP_MIN_WEIGHT);
    albedoSpecular = sumAlbedo / total;
    derivative = sumDerivative / total;
    orm = sumOrm / total;
}

// An alpha layer lerped over the blend so far with its opacity 'alpha'
void GUP_alphaLayer(in float alpha, in vec4 layerAlbedo, in vec4 layerNormal, in vec3 layerOrm,
                    inout vec4 albedoSpecular, inout vec3 derivative, inout vec3 orm)
{
    albedoSpecular = mix(albedoSpecular, layerAlbedo, alpha);
    derivative = mix(derivative, vec3(layerNormal.xy / max(layerNormal.z, 0.001), 0.0), alpha);
    orm = mix(orm, layerOrm, alpha);
}

// The tangent space normal of blended partial derivatives
void GUP_derivativeNormal(in vec3 derivative, out vec3 tsNormal)
{
    tsNormal = normalize(vec3(derivative.xy, 1.0));
}

// The view space normal of the terrain from its normal map and a tangent space normal: the tangent is +x in object space
void GUP_terrainNormal(in vec3 tsNormal, in mat3 normalMatrix, inout vec3 normal)
{
    vec3 n = normalize(normal);
    vec3 tangent = normalize(mul(normalMatrix, vec3(1.0, 0.0, 0.0)));
    vec3 binormal = cross(tangent, n);
    tangent = cross(n, binormal);
    mat3 TBN = mtxFromCols(tangent, binormal, n);
    normal = mul(TBN, tsNormal);
}

// The normal of the terrain normal map in the object space of the terrain, which is world space: terrains are only moved
void GUP_terrainObjectNormal(in sampler2D normalMap, in f32vec2 uv, out vec3 normal)
{
    normal = normalize(texture2D(normalMap, uv).xyz * 2.0 - 1.0);
}

// The normal of the layers ( tsNormal, in the tangent frame of the terrain grid: tangent along x ) in world space
void GUP_terrainWorldNormal(in vec3 tsNormal, inout vec3 normal)
{
    vec3 n = normalize(normal);
    vec3 binormal = cross(vec3(1.0, 0.0, 0.0), n);
    vec3 tangent = cross(n, binormal);
    normal = normalize(mul(mtxFromCols(tangent, binormal, n), tsNormal));
}

// The two render targets of a runtime virtual texture: the albedo and the coverage 1; the world normal x and z as
// 0.5 + 0.5 n, the roughness and the metallic (orm: occlusion, roughness, metallic)
void GUP_virtualTextureOutput(in vec4 albedo, in vec3 worldNormal, in vec3 orm, out vec4 target0, out vec4 target1)
{
    vec3 n = normalize(worldNormal);
    target0 = vec4(albedo.rgb, 1.0);
    target1 = vec4(n.x * 0.5 + 0.5, n.z * 0.5 + 0.5, orm.y, orm.z);
}

void GUP_terrainShadowFactor(in sampler2D lightmap, in f32vec2 uv, inout float shadowFactor)
{
    float lmShadow = texture2D(lightmap, uv).x;
    shadowFactor = min(shadowFactor, lmShadow);
}
