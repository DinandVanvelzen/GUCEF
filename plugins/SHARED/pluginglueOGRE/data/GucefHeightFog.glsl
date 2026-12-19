// The shader library of the sub render state GucefHeightFog (CHeightFogSubRenderState). The vertex program gives the
// fragment program the world position of the vertex (from the clip space position and the inverse of the view
// projection matrix, so instanced and skinned geometry is covered too); the fragment program applies the aerial
// perspective of the atmosphere (when the scheme has its table) and then the fog, both in linear colour before the
// exposure. The parameters are the constants of the shared parameter set GucefSceneLook (CHeightFogSubRenderState):
//   fog0: density (per metre, natural exponent), height falloff (per metre, natural exponent), fog height (metres), mode
//         (0 none, 1 exponential height fog, 2 exp2, 3 linear)
//   fog1: start distance, end distance (linear), maximum opacity, cutoff distance (0: none), metres
//   fog2: start distance of the directional inscattering, density, height falloff and height of the second layer
//   fogColour: the inscattering luminance (rgb)
//   fogDirectional: the inscattering towards the sun (rgb) and the exponent of its lobe
//   sun: the unit vector towards the sun (xyz) and the share of the sun light that the clouds let through (w)
//   sunIlluminance: the illuminance of the sun above the atmosphere (rgb)
//   aerial: on (x > 0.5), the distance the table covers, the distance where it starts, the scale of the distances
// The program that the shader generator writes includes OgreUnifiedShader.h before its libraries: this library does
// not include it again (the header has no include guard).

void GUCEF_heightFogWorldPosition(in mat4 invViewProj, in vec4 clipPosition, out vec3 worldPosition)
{
    vec4 p = mul(invViewProj, clipPosition);
    worldPosition = p.xyz / p.w;
}

// The optical depth of one exponential height fog layer along a ray of 'rayLength' metres that starts at 'startHeight'
// and rises by 'deltaHeight': the density at the start times the mean of e^( -falloff x h ) over the rise. The exponent
// is limited so a camera far below the layer does not overflow.
float GUCEF_fogLayerDepth(float density, float falloff, float layerHeight, float startHeight, float deltaHeight, float rayLength)
{
    float atStart = density * exp(clamp(-falloff * (startHeight - layerHeight), -80.0, 80.0));
    float k = clamp(falloff * deltaHeight, -80.0, 80.0);
    float mean = 1.0 - 0.5 * k;
    if (abs(k) > 1.0e-4)
        mean = (1.0 - exp(-k)) / k;
    return atStart * mean * rayLength;
}

// The view direction (unit vector) and the distance in metres as a place in the aerial perspective table: 32 slices of
// 32 x 32 texels side by side (CAtmosphereLuts); u is the angle about the up axis between the view and the sun over pi,
// v the elevation of the view (0.5 + 0.5 sign( y ) sqrt( |y| ), so the horizon has the most texels), the slice s covers
// the distance ( s + 1 ) / 32 of the table. Returns the inscattering per unit of sun illuminance (rgb) and the
// transmittance (a); nearer than the first slice the values go to none (0, 1) at distance 0.
vec4 GUCEF_sampleAerialPerspective(in sampler2D atlas, vec3 direction, vec3 sunDirection, float viewDistance, float maxDistance)
{
    vec2 horizontal = vec2(direction.x, direction.z);
    vec2 sunHorizontal = vec2(sunDirection.x, sunDirection.z);
    float cosAzimuth = 1.0;
    float lengths = length(horizontal) * length(sunHorizontal);
    if (lengths > 1.0e-6)
        cosAzimuth = clamp(dot(horizontal, sunHorizontal) / lengths, -1.0, 1.0);
    float u = acos(cosAzimuth) / 3.14159265;
    float v = 0.5 + 0.5 * sign(direction.y) * sqrt(abs(direction.y));

    float slice = saturate(viewDistance / maxDistance) * 32.0 - 1.0;
    float lowSlice = floor(slice);
    float blend = slice - lowSlice;
    float x = u * 31.0 + 0.5;
    float y = (v * 31.0 + 0.5) / 32.0;
    vec4 none = vec4(0.0, 0.0, 0.0, 1.0);
    vec4 low = none;
    if (lowSlice >= 0.0)
        low = texture2D(atlas, vec2((lowSlice * 32.0 + x) / 1024.0, y));
    vec4 high = texture2D(atlas, vec2((min(lowSlice + 1.0, 31.0) * 32.0 + x) / 1024.0, y));
    return mix(low, high, blend);
}

void GUCEF_applyAerialPerspective(in vec4 colourIn, in vec3 worldPosition, in vec3 cameraPosition, in vec4 sun, in vec4 sunIlluminance,
                                  in vec4 aerial, in sampler2D atlas, out vec4 colourOut)
{
    colourOut = colourIn;
    if (aerial.x < 0.5)
        return;
    vec3 ray = worldPosition - cameraPosition;
    float rayLength = length(ray);
    if (rayLength < 1.0e-4)
        return;
    float viewDistance = max(rayLength - aerial.z, 0.0) * aerial.w;
    vec4 scattering = GUCEF_sampleAerialPerspective(atlas, ray / rayLength, sun.xyz, viewDistance, aerial.y);
    colourOut = vec4(colourIn.rgb * scattering.a + scattering.rgb * sunIlluminance.rgb * sun.w, colourIn.a);
}

void GUCEF_applyHeightFog(in vec4 colourIn, in vec3 worldPosition, in vec3 cameraPosition, in vec4 fog0, in vec4 fog1, in vec4 fog2,
                          in vec4 fogColour, in vec4 fogDirectional, in vec4 sun, out vec4 colourOut)
{
    colourOut = colourIn;
    vec3 ray = worldPosition - cameraPosition;
    float rayLength = length(ray);
    if (fog0.w < 0.5 || rayLength < 1.0e-4)
        return;
    if (fog1.w > 0.0 && rayLength > fog1.w)
        return;
    vec3 direction = ray / rayLength;

    // the transmittance of the fog along the ray
    float transmittance = 1.0;
    float depthPerMetre = 0.0;
    float fogLength = max(rayLength - fog1.x, 0.0);
    if (fog0.w < 1.5)
    {
        // exponential height fog: the part of the ray beyond the start distance, one or two layers
        float startHeight = cameraPosition.y + direction.y * min(fog1.x, rayLength);
        float rise = direction.y * fogLength;
        float depth = GUCEF_fogLayerDepth(fog0.x, fog0.y, fog0.z, startHeight, rise, fogLength);
        if (fog2.y > 0.0)
            depth += GUCEF_fogLayerDepth(fog2.y, fog2.z, fog2.w, startHeight, rise, fogLength);
        transmittance = exp(-depth);
        if (fogLength > 0.0)
            depthPerMetre = depth / fogLength;
    }
    else if (fog0.w < 2.5)
    {
        float d = fog0.x * rayLength;
        transmittance = exp(-d * d);
    }
    else
    {
        transmittance = 1.0 - saturate((rayLength - fog1.x) / max(fog1.y - fog1.x, 1.0e-4));
    }
    float minTransmittance = 1.0 - saturate(fog1.z);
    transmittance = max(transmittance, minTransmittance);

    vec3 inscattering = fogColour.rgb * (1.0 - transmittance);

    // the inscattering towards the sun over the part of the ray beyond its own start distance, through the clouds
    if (dot(fogDirectional.rgb, fogDirectional.rgb) > 0.0 && depthPerMetre > 0.0)
    {
        float lobe = pow(saturate(dot(direction, sun.xyz)), fogDirectional.w);
        float directionalTransmittance = max(exp(-depthPerMetre * max(rayLength - fog2.x, 0.0)), minTransmittance);
        inscattering += fogDirectional.rgb * lobe * (1.0 - directionalTransmittance) * sun.w;
    }
    colourOut = vec4(colourIn.rgb * transmittance + inscattering, colourIn.a);
}
