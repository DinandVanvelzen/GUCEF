// The shader library of the cloud shadow of the scene look: the sub render state GucefCloudShadow
// (CCloudShadowSubRenderState), the terrain surface (CGupTerrainSurface) and the fog (CHeightFogSubRenderState) read the
// cloud shadow map (CCloudShadowMap) with it. The constants are those of the shared parameter set GucefSceneLook:
//   cloudShadow: on (x > 0.5), the bottom altitude of the clouds (metres), 1 / the extent of the map (per metre)
//   cloudShadowCentre: the centre of the map in x and z (metres), sun.x / sun.y and sun.z / sun.y
// A point at the world position W takes the texel where its ray to the sun meets the bottom of the layer:
// B = W.xz + ( sun.xz / sun.y ) ( bottom - W.y ). The program that the shader generator writes includes
// OgreUnifiedShader.h before its libraries: this library does not include it again.

void GUCEF_cloudShadowWorldPosition(in mat4 invViewProj, in vec4 clipPosition, out vec3 worldPosition)
{
    vec4 p = mul(invViewProj, clipPosition);
    worldPosition = p.xyz / p.w;
}

// The share of the sun light that the clouds let through to 'worldPosition'
float GUCEF_cloudShadowAt(in sampler2D shadowMap, in vec4 cloudShadow, in vec4 cloudShadowCentre, in vec3 worldPosition)
{
    if (cloudShadow.x < 0.5)
        return 1.0;
    vec2 place = worldPosition.xz + cloudShadowCentre.zw * (cloudShadow.y - worldPosition.y);
    return texture2D(shadowMap, (place - cloudShadowCentre.xy) * cloudShadow.z + vec2_splat(0.5)).x;
}

// The shadow factor of the first light (the sun) times the cloud shadow
void GUCEF_applyCloudShadow(in sampler2D shadowMap, in vec4 cloudShadow, in vec4 cloudShadowCentre, in vec3 worldPosition, inout float shadowFactor)
{
    shadowFactor *= GUCEF_cloudShadowAt(shadowMap, cloudShadow, cloudShadowCentre, worldPosition);
}

// The sun constant of the fog with the share of the sun light through the clouds (w) as the mean of the cloud shadow at
// 4 points along the part of the view ray beyond the start distance of the fog (fog1.x); unchanged while the map is off
void GUCEF_cloudShadowFogSun(in sampler2D shadowMap, in vec4 cloudShadow, in vec4 cloudShadowCentre, in vec3 worldPosition,
                             in vec3 cameraPosition, in vec4 sun, in vec4 fog1, out vec4 fogSun)
{
    fogSun = sun;
    if (cloudShadow.x < 0.5)
        return;
    vec3 ray = worldPosition - cameraPosition;
    float rayLength = length(ray);
    vec3 direction = ray / max(rayLength, 1.0e-4);
    float start = min(fog1.x, rayLength);
    float mean = 0.0;
    for (int i = 0; i < 4; ++i)
    {
        float distance = start + (float(i) + 0.5) * 0.25 * (rayLength - start);
        mean += GUCEF_cloudShadowAt(shadowMap, cloudShadow, cloudShadowCentre, cameraPosition + direction * distance);
    }
    fogSun.w = 0.25 * mean;
}
