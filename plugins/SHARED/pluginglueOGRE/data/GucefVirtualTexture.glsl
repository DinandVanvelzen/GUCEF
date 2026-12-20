// The shader library of the runtime virtual textures (CRuntimeVirtualTexture), read by the sub render state
// GucefVirtualTextureSample (CVirtualTextureSampleSubRenderState). A volume maps a world position to the volume
// coordinates ( u, h, v ), 0..1 inside it. The surface clipmap has GUCEF_VT_LEVELS levels (a define of the program):
//   rectangles[ l ]: ( u, v ) of the smallest corner of level l and 1 / its width along u and v
//   atlas[ l ]: offset (xy) and scale (zw) of level l in the albedo and normal atlases
//   params: x the edge of a level in its half width (1 texel), y the band before it in which the next level is blended in,
//           z half a texel of a level, w the smallest mipmap of the atlases, 0 for the full size only
// The albedo atlas holds the base colour (rgb) and the coverage (a); the normal atlas the world normal x and z as
// 0.5 + 0.5 n (rg), the roughness (b) and the metallic (a). Texels where nothing was drawn are 0 in all channels, so the
// coverage takes their share out of the mean that a filter or a mipmap makes. CRuntimeVirtualTexture::SelectLevel() is the level choice on
// the CPU. The program that the shader generator writes includes OgreUnifiedShader.h before its libraries.

void GUCEF_VT_VolumeCoordinates(in mat4 worldToVolume, in vec3 worldPosition, out vec3 volume)
{
    volume = mul(worldToVolume, vec4(worldPosition, 1.0)).xyz;
}

// The texture coordinate of the atlas for the volume coordinates uv in a level, kept half a texel of the mipmaps of 'lod' inside
// the level
vec2 GUCEF_VT_AtlasUV(in vec4 rectangle, in vec4 atlas, in vec2 uv, in float halfTexel, in float lod)
{
    vec2 local = (uv - rectangle.xy) * rectangle.zw;
    float inside = min(halfTexel * exp2(ceil(lod)), 0.5);
    local = clamp(local, vec2_splat(inside), vec2_splat(1.0 - inside));
    return atlas.xy + local * atlas.zw;
}

// The surface of the clipmap at the volume coordinates 'volume': base colour and coverage (0 outside the volume and where
// nothing was drawn), world normal, roughness and metallic
void GUCEF_VT_SampleSurface(in sampler2D albedoAtlas, in sampler2D normalAtlas, in vec4 rectangles[GUCEF_VT_LEVELS],
                            in vec4 atlas[GUCEF_VT_LEVELS], in vec4 params, in vec3 volume,
                            out vec4 baseColour, out vec3 worldNormal, out vec2 roughnessMetallic)
{
    baseColour = vec4(0.0, 0.0, 0.0, 0.0);
    worldNormal = vec3(0.0, 1.0, 0.0);
    roughnessMetallic = vec2(1.0, 0.0);

    // the pixel on the volume in texels of the first level: the longer side counts half, a compromise between blur and flicker
    vec2 texels = rectangles[0].zw * (0.5 / params.z);
    float sideX = length(dFdx(volume.xz) * texels);
    float sideY = length(dFdy(volume.xz) * texels);
    float footprint = max(min(sideX, sideY), 0.5 * max(sideX, sideY));
    if (volume.x < 0.0 || volume.z < 0.0 || volume.x > 1.0 || volume.z > 1.0)
        return;

    int level = GUCEF_VT_LEVELS;
    float blend = 0.0;
    float reach = exp2(params.w);
    for (int l = 0; l < GUCEF_VT_LEVELS; ++l)
    {
        vec2 local = (volume.xz - rectangles[l].xy) * rectangles[l].zw;
        vec2 distance = abs(local - vec2_splat(0.5)) * 2.0;
        float edge = max(distance.x, distance.y);
        // with mipmaps the finest level that has one of the size of the pixel; the last level reaches the border of the volume: the
        // sample is kept inside it
        bool isLast = l + 1 == GUCEF_VT_LEVELS;
        float border = params.x * (params.w > 0.0 ? max(footprint, 1.0) : 1.0);
        if (isLast ? edge <= 1.0 : (edge <= 1.0 - border && (params.w <= 0.0 || footprint <= reach)))
        {
            level = l;
            if (!isLast && params.y > 0.0)
                blend = clamp((edge - (1.0 - border - params.y)) / params.y, 0.0, 1.0);
            break;
        }
        footprint *= 0.5;
    }
    if (level >= GUCEF_VT_LEVELS)
        return;

    float lod = clamp(log2(max(footprint, 1.0)), 0.0, params.w);
    vec2 uv = GUCEF_VT_AtlasUV(rectangles[level], atlas[level], volume.xz, params.z, lod);
    vec4 albedo = texture2DLod(albedoAtlas, uv, lod);
    vec4 normal = texture2DLod(normalAtlas, uv, lod);
    if (blend > 0.0)
    {
        float nextLod = max(lod - 1.0, 0.0);
        vec2 next = GUCEF_VT_AtlasUV(rectangles[level + 1], atlas[level + 1], volume.xz, params.z, nextLod);
        albedo = mix(albedo, texture2DLod(albedoAtlas, next, nextLod), blend);
        normal = mix(normal, texture2DLod(normalAtlas, next, nextLod), blend);
    }
    if (albedo.a <= 0.0)
        return;
    albedo.rgb /= albedo.a;
    normal /= albedo.a;
    baseColour = albedo;
    vec2 nxz = normal.xy * 2.0 - vec2_splat(1.0);
    worldNormal = normalize(vec3(nxz.x, sqrt(max(0.0, 1.0 - dot(nxz, nxz))), nxz.y));
    roughnessMetallic = normal.zw;
}

// The world height of the terrain beneath 'volume': the height texture (h of the surface, 0..1) at ( u, v ) through its
// transform (scale xy, offset zw), into world y with the y row of the volume to world matrix
void GUCEF_VT_SampleWorldHeight(in sampler2D heightTexture, in vec4 heightTransform, in vec4 volumeToWorldY, in vec3 volume,
                                out float worldHeight)
{
    vec2 uv = clamp(volume.xz, vec2_splat(0.0), vec2_splat(1.0)) * heightTransform.xy + heightTransform.zw;
    float h = texture2DLod(heightTexture, uv, 0.0).x;
    worldHeight = dot(volumeToWorldY, vec4(volume.x, h, volume.z, 1.0));
}

// The base colour of the virtual texture times the colour 'colour', where it covers the surface
void GUCEF_VT_ApplyBaseColour(in vec4 baseColour, inout vec4 colour)
{
    colour.rgb = mix(colour.rgb, colour.rgb * baseColour.rgb, clamp(baseColour.a, 0.0, 1.0));
}

// The world normal of the virtual texture as the view space normal of the lighting, where it covers the surface
void GUCEF_VT_ApplyNormal(in vec4 baseColour, in vec3 worldNormal, in mat4 view, inout vec3 normal)
{
    vec3 viewNormal = normalize(mul(view, vec4(worldNormal, 0.0)).xyz);
    normal = normalize(mix(normalize(normal), viewNormal, clamp(baseColour.a, 0.0, 1.0)));
}

// The roughness and metallic of the virtual texture as the occlusion, roughness, metallic parameters of the Cook Torrance
// lighting, where it covers the surface
void GUCEF_VT_ApplyRoughnessMetallic(in vec4 baseColour, in vec2 roughnessMetallic, inout vec3 orm)
{
    orm.yz = mix(orm.yz, roughnessMetallic, clamp(baseColour.a, 0.0, 1.0));
}
