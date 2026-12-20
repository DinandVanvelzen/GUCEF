// The shader library of the sub render state GucefBakedLighting (CBakedLightingSubRenderState): the diffuse light of baked
// lightmaps and light probes. The lightmap coordinate is uv x scaleBias.xy + scaleBias.zw. Directions for the decode are
// in the axes of the engine that baked the map: 'sourceNormal' is the world normal rotated by the rows b0, b1, b2.
// The directional encodings also give the light as 'flux' and 'dominant': the light along a source normal n is
// flux x ( dot( n, dominant ) + 0.5 ), so light from one side alone has a dominant direction of the length 0.5 or more.
// The irradiance of a probe is the polynomial of GUCEF_skyIrradiance (GucefSkyLight.glsl). The program that the shader
// generator writes includes OgreUnifiedShader.h before its libraries: this library does not include it again.

void GUCEF_bakedSourceNormal(in vec3 worldNormal, in vec4 b0, in vec4 b1, in vec4 b2, out vec3 sourceNormal)
{
    sourceNormal = vec3(dot(b0.xyz, worldNormal), dot(b1.xyz, worldNormal), dot(b2.xyz, worldNormal));
}

void GUCEF_bakedCoordinate(in vec2 uv, in vec4 scaleBias, out vec2 coordinate)
{
    coordinate = uv * scaleBias.xy + scaleBias.zw;
}

// 'sh' as ( y, z, x, constant ) of the source axes, with 'colour' the light along n is colour x ( dot( sh.zxy, n ) + sh.w )
void GUCEF_bakedDominantLight(in vec3 colour, in vec4 sh, out vec3 flux, out vec3 dominant)
{
    flux = vec3(0.0, 0.0, 0.0);
    dominant = vec3(0.0, 0.0, 0.0);
    if (sh.w > 1e-4)
    {
        flux = max(vec3(0.0, 0.0, 0.0), colour) * (2.0 * sh.w);
        dominant = sh.zxy / (2.0 * sh.w);
    }
}

// Unreal high quality: two coefficient textures stacked vertically, the log luminance in the alpha of both
void GUCEF_bakedLightmapUnrealHq(in sampler2D page, in vec2 coordinate, in vec4 scale0, in vec4 add0, in vec4 scale1,
                                 in vec4 add1, in vec3 sourceNormal, out vec3 irradiance, out vec3 flux, out vec3 dominant)
{
    vec2 uv0 = coordinate * vec2(1.0, 0.5);
    vec4 l0 = texture2D(page, uv0);
    vec4 l1 = texture2D(page, uv0 + vec2(0.0, 0.5));
    float logL = l0.a + l1.a * (1.0 / 255.0) - (0.5 / 255.0);
    logL = logL * scale0.w + add0.w;
    vec3 uvw = l0.rgb * l0.rgb * scale0.rgb + add0.rgb;
    float luminance = exp2(logL) - 0.01858136;
    vec4 sh = l1 * scale1 + add1;
    float directionality = max(0.0, dot(sh, vec4(sourceNormal.yzx, 1.0)));
    irradiance = max(vec3(0.0, 0.0, 0.0), uvw * (luminance * directionality));
    GUCEF_bakedDominantLight(uvw * luminance, sh, flux, dominant);
}

// Unreal low quality: the colour as log RGB in the first texture, the directionality in the second
void GUCEF_bakedLightmapUnrealLq(in sampler2D page, in vec2 coordinate, in vec4 scale0, in vec4 add0, in vec4 scale1,
                                 in vec4 add1, in vec3 sourceNormal, out vec3 irradiance, out vec3 flux, out vec3 dominant)
{
    vec2 uv0 = coordinate * vec2(1.0, 0.5);
    vec4 l0 = texture2D(page, uv0);
    vec4 l1 = texture2D(page, uv0 + vec2(0.0, 0.5));
    vec3 uvw = exp2(l0.rgb * scale0.rgb + add0.rgb) - vec3(0.00390625, 0.00390625, 0.00390625);
    vec4 sh = l1 * scale1 + add1;
    float directionality = max(0.0, dot(sh, vec4(sourceNormal.yzx, 1.0)));
    irradiance = max(vec3(0.0, 0.0, 0.0), uvw * directionality);
    GUCEF_bakedDominantLight(uvw, sh, flux, dominant);
}

void GUCEF_bakedLightmapLinear(in sampler2D page, in vec2 coordinate, out vec3 irradiance)
{
    irradiance = texture2D(page, coordinate).rgb;
}

// The dominant direction in rgb ( ( rgb - 0.5 ) x directionScale, 1 for the maps of Unity ) and the balance to it in alpha
void GUCEF_bakedLightmapLinearDirectional(in sampler2D page, in sampler2D direction, in vec2 coordinate, in float directionScale,
                                          in vec3 sourceNormal, out vec3 irradiance, out vec3 flux, out vec3 dominant)
{
    vec4 d = texture2D(direction, coordinate);
    dominant = (d.xyz - 0.5) * directionScale;
    flux = texture2D(page, coordinate).rgb / max(1e-4, d.w);
    irradiance = flux * max(dot(sourceNormal, dominant) + 0.5, 0.0);
}

void GUCEF_bakedProbeIrradiance(in vec3 worldNormal, in vec4 shAr, in vec4 shAg, in vec4 shAb, in vec4 shBr, in vec4 shBg,
                                in vec4 shBb, in vec4 shC, out vec3 irradiance)
{
    irradiance = GUCEF_skyIrradiance(worldNormal, shAr, shAg, shAb, shBr, shBg, shBb, shC);
}

// The visibility per channel of a baked shadow map: 'isDistanceField' 1 for an Unreal distance field, 0 for a shadow mask
void GUCEF_bakedShadowMask(in sampler2D page, in vec2 coordinate, in vec4 invPenumbra, in float isDistanceField, out vec4 mask)
{
    vec4 t = texture2D(page, coordinate);
    mask = mix(t, clamp((t - 0.5) * invPenumbra + 0.5, 0.0, 1.0), isDistanceField);
}

// The fixed function lighting: diffuse colour x irradiance added to the lit colour
void GUCEF_addBakedDiffuse(in vec4 diffuseColour, in vec3 irradiance, inout vec4 colour)
{
    colour.rgb += diffuseColour.rgb * irradiance;
}

// Unreal's stationary sky light on a lightmapped surface: the sky irradiance along the bent normal of the sky occlusion map
// (rgb x 2 - 1 in the source axes, turned to the world by the transposed rows b0, b1, b2) times the visibility (alpha)
void GUCEF_bakedSkyOcclusion(in sampler2D page, in vec2 coordinate, in vec4 b0, in vec4 b1, in vec4 b2, in vec4 shAr,
                             in vec4 shAg, in vec4 shAb, in vec4 shBr, in vec4 shBg, in vec4 shBb, in vec4 shC,
                             inout vec3 irradiance)
{
    vec4 t = texture2D(page, coordinate);
    vec3 s = t.xyz * 2.0 - 1.0;
    vec3 bent = b0.xyz * s.x + b1.xyz * s.y + b2.xyz * s.z;
    float len = length(bent);
    if (len > 1e-4)
        irradiance += GUCEF_skyIrradiance(bent / len, shAr, shAg, shAb, shBr, shBg, shBb, shC) * t.w;
}

// The indirect light scale of the scene look: the colour times the intensity
void GUCEF_bakedScaleIrradiance(in vec4 indirectScale, inout vec3 irradiance)
{
    irradiance *= indirectScale.rgb;
}

// A mixed light for the fixed function lighting: Ogre's diffuse term (Lambert, attenuation 1 / ( c + l d + q d d ) within
// the range, the spot cone of the fixed function pipeline) times the channel of the shadow map; the parameters as for
// GUCEF_addBakedLight
void GUCEF_addBakedLightFfp(in vec4 diffuseColour, in vec3 viewNormal, in vec3 viewPos, in mat4 viewMat, in vec4 shadowMask,
                            in vec4 p0, in vec4 p1, in vec4 p2, in vec4 p3, in vec4 p4, inout vec4 colour)
{
    vec4 lightPos = mul(viewMat, p0);
    vec3 toLight = lightPos.xyz - viewPos * lightPos.w;
    float distance = length(toLight);
    float attenuation = 1.0;
    if (lightPos.w != 0.0)
    {
        if (distance > p2.x)
            return;
        attenuation = 1.0 / max(p2.y + p2.z * distance + p2.w * distance * distance, 1e-6);
    }
    vec3 l = toLight / max(distance, 1e-6);
    if (p4.w != 0.0)
    {
        vec3 spotDir = normalize(mul(viewMat, vec4(p3.xyz, 0.0)).xyz);
        float rho = dot(-l, spotDir);
        attenuation *= pow(clamp((rho - p4.y) / max(p4.x - p4.y, 1e-6), 0.0, 1.0), p4.z);
    }
    float visibility = 1.0;
    if (p1.w >= 0.0)
    {
        vec4 channels = vec4(abs(p1.w - 0.0) < 0.5 ? 1.0 : 0.0, abs(p1.w - 1.0) < 0.5 ? 1.0 : 0.0,
                             abs(p1.w - 2.0) < 0.5 ? 1.0 : 0.0, abs(p1.w - 3.0) < 0.5 ? 1.0 : 0.0);
        visibility = dot(shadowMask, channels);
    }
    vec3 lightColour = p1.rgb;
#ifdef USE_LINEAR_COLOURS
    // as Ogre hands light colours to programs that use linear colours
    lightColour = pow(lightColour, vec3(2.2, 2.2, 2.2));
#endif
    colour.rgb += diffuseColour.rgb * lightColour * (max(dot(normalize(viewNormal), l), 0.0) * attenuation * visibility);
}
