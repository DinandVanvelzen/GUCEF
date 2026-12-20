// The clouds of the sky pass (CSkyRenderable): a volumetric layer ray marched between two spheres around the ground sphere
// centre, and a thin 2D layer on the bottom sphere. The including source includes OgreUnifiedShader.h and
// GucefAtmosphereCommon.glsl first, declares the samplers cloudShapeVolume and cloudDetailVolume (CCloudNoise volumes,
// tileable) and the uniforms:
//
//   cloudLayer: kind (0 none, 1 volumetric, 2 2D layer), bottom altitude (km), thickness (km), coverage (0..1)
//   cloudShape: extinction per km where the cloud density is 1, the size of one tile of the shape volume (km), erosion
//               (0..1), opacity of the 2D layer (0..1)
//   cloudWind: the noise origin in the horizontal plane (km: the camera position plus the wind offset of the time), the
//              size of one tile of the detail volume (km), the largest distance that is marched (km)
//   cloudAlbedo: single scattering albedo (rgb), the anisotropy g of the forward lobe of the phase function (w)
//   cloudCamera: altitude of the camera (km), ground sphere radius (km)
//
// The density of a point: the Perlin-Worley value of the shape volume (red) shaped by its Worley octaves (green, blue,
// alpha), times the height profile of the layer, covered by base + 2 coverage - 1 (coverage 0: no cloud, 1: everywhere
// cloud), eroded by the detail volume at the edges. The light: the sun illuminance through the atmosphere to the point
// (the transmittance table) and through the cloud towards the sun (Beer's law with the powder term), the two lobe
// Henyey-Greenstein phase, three octaves of multiple scattering (Wrenninge et al. 2013), plus the light that diffuses
// through the cloud: the two stream transmittance 1 / ( 1 + 3/4 ( 1 - g ) tau ) of the optical depth tau towards the sun
// (isotropic in the cloud) and of the optical depth to the top of the layer for the ambient radiance of the sky above
// (the density of the point taken for the whole column). The integration over a step is the energy conserving form of
// Hillaire 2016 ("Physically Based Sky, Atmosphere and Cloud Rendering in Frostbite").

#define GUCEF_CLOUD_STEPS 48
#define GUCEF_CLOUD_LIGHT_STEPS 6

// The distances along a ray from 'origin' (relative to the ground sphere centre) where it is inside the sphere of 'radius';
// false when it misses the sphere or the sphere lies behind
bool GUCEF_raySphereSpan(vec3 origin, vec3 direction, float radius, out float near, out float far)
{
    float r = length(origin);
    float b = dot(origin, direction);
    float c = (r - radius) * (r + radius);
    float discriminant = b * b - c;
    near = 0.0;
    far = 0.0;
    if (discriminant < 0.0)
        return false;
    float root = sqrt(discriminant);
    far = root - b;
    near = -b - root;
    if (far <= 0.0)
        return false;
    near = max(near, 0.0);
    return true;
}

float GUCEF_cloudRemap(float value, float low, float high, float newLow, float newHigh)
{
    return newLow + (value - low) / max(high - low, 1.0e-5) * (newHigh - newLow);
}

// The share of the layer height at a height fraction: rounded at the bottom, thinning towards the top
float GUCEF_cloudHeightProfile(float fraction)
{
    return saturate(fraction / 0.1) * saturate((1.0 - fraction) / 0.3);
}

// The cloud density (0..1) at 'position' relative to the camera (km), at the height fraction of the layer
float GUCEF_cloudDensity(vec3 position, float fraction, bool withDetail)
{
    vec3 world = vec3(position.x + cloudWind.x, position.y + cloudCamera.x, position.z + cloudWind.y);
    vec4 shape = texture3D(cloudShapeVolume, world / max(cloudShape.y, 1.0e-3));
    float worley = shape.g * 0.625 + shape.b * 0.25 + shape.a * 0.125;
    float base = saturate(GUCEF_cloudRemap(shape.r, worley - 1.0, 1.0, 0.0, 1.0));
    float coverage = cloudLayer.w;
    float cloud = saturate(base * GUCEF_cloudHeightProfile(fraction) + 2.0 * coverage - 1.0);
    if (withDetail && cloud > 0.0 && cloudShape.z > 0.0)
    {
        vec4 detail = texture3D(cloudDetailVolume, world / max(cloudWind.z, 1.0e-3));
        float erosion = detail.r * 0.625 + detail.g * 0.25 + detail.b * 0.125;
        cloud = saturate(GUCEF_cloudRemap(cloud, erosion * cloudShape.z * (1.0 - cloud), 1.0, 0.0, 1.0));
    }
    return cloud;
}

float GUCEF_cloudPhase(float cosAngle, float g)
{
    float gg = g * g;
    return (1.0 - gg) / (4.0 * GUCEF_PI * pow(max(1.0 + gg - 2.0 * g * cosAngle, 1.0e-4), 1.5));
}

// The volumetric layer along 'direction': the light scattered towards the camera (rgb) and the transmittance (a)
vec4 GUCEF_volumetricClouds(vec3 direction, vec3 sunDirection, vec3 sunIlluminance, vec3 ambientTop, in sampler2D transmittance, bool hasTransmittance)
{
    float groundRadius = cloudCamera.y;
    vec3 origin = vec3(0.0, groundRadius + max(cloudCamera.x, 1.0e-3), 0.0);
    float bottom = groundRadius + cloudLayer.y;
    float top = bottom + cloudLayer.z;

    float outerNear, outerFar;
    if (!GUCEF_raySphereSpan(origin, direction, top, outerNear, outerFar))
        return vec4(0.0, 0.0, 0.0, 1.0);
    float start = outerNear;
    float end = outerFar;
    float innerNear, innerFar;
    if (GUCEF_raySphereSpan(origin, direction, bottom, innerNear, innerFar))
    {
        if (innerNear <= 0.0)
            start = max(start, innerFar);   // below the layer: from the bottom sphere up
        else
            end = innerNear;                // above the layer: down to the bottom sphere
    }
    // the ground sphere hides what lies below the horizon
    float ground = GUCEF_raySphere(origin, direction, groundRadius);
    if (ground > 0.0)
        end = min(end, ground);
    end = min(end, start + cloudWind.w);
    if (end <= start)
        return vec4(0.0, 0.0, 0.0, 1.0);

    float cosAngle = dot(direction, sunDirection);
    float stepLength = (end - start) / float(GUCEF_CLOUD_STEPS);
    float lightStep = 0.5 * cloudLayer.z / float(GUCEF_CLOUD_LIGHT_STEPS);
    vec3 inscatter = vec3_splat(0.0);
    vec3 throughput = vec3_splat(1.0);
    for (int i = 0; i < GUCEF_CLOUD_STEPS; ++i)
    {
        float t = start + (float(i) + 0.5) * stepLength;
        vec3 position = direction * t;
        vec3 fromCentre = origin + position;
        float radius = length(fromCentre);
        float fraction = (radius - bottom) / max(cloudLayer.z, 1.0e-3);
        float density = GUCEF_cloudDensity(position, fraction, true);
        if (density <= 0.0)
            continue;
        float extinction = density * cloudShape.x;
        vec3 scattering = cloudAlbedo.rgb * extinction;

        // the optical depth towards the sun through the cloud
        float sunDepth = 0.0;
        for (int j = 0; j < GUCEF_CLOUD_LIGHT_STEPS; ++j)
        {
            vec3 lightPosition = position + sunDirection * ((float(j) + 0.5) * lightStep);
            float lightFraction = (length(origin + lightPosition) - bottom) / max(cloudLayer.z, 1.0e-3);
            if (lightFraction > 1.0)
                break;
            sunDepth += GUCEF_cloudDensity(lightPosition, lightFraction, false) * cloudShape.x * lightStep;
        }
        vec3 sunAtPoint = sunIlluminance;
        if (hasTransmittance)
            sunAtPoint *= GUCEF_transmittanceToTop(transmittance, radius, dot(fromCentre / radius, sunDirection));
        float powder = 1.0 - exp(-2.0 * extinction * stepLength);
        // three octaves: extinction, scattering and phase each halved per octave
        float sunScatter = 0.0;
        float a = 1.0;
        float b = 1.0;
        float c = 1.0;
        for (int octave = 0; octave < 3; ++octave)
        {
            float octavePhase = mix(GUCEF_cloudPhase(cosAngle, -0.3 * c), GUCEF_cloudPhase(cosAngle, cloudAlbedo.w * c), 0.7);
            sunScatter += a * exp(-b * sunDepth) * octavePhase;
            a *= 0.5;
            b *= 0.5;
            c *= 0.5;
        }
        float diffuseOut = 0.75 * (1.0 - cloudAlbedo.w);
        sunScatter += 1.0 / ((1.0 + diffuseOut * sunDepth) * 4.0 * GUCEF_PI);
        float depthAbove = extinction * max(1.0 - fraction, 0.0) * cloudLayer.z;
        vec3 ambient = ambientTop / (1.0 + diffuseOut * depthAbove);
        vec3 source = scattering * (sunAtPoint * sunScatter * mix(1.0, powder, 0.5) + ambient);
        vec3 stepTransmittance = vec3_splat(exp(-extinction * stepLength));
        inscatter += throughput * (source - source * stepTransmittance) / max(extinction, 1.0e-6);
        throughput *= stepTransmittance;
        if (throughput.g < 0.001)
            break;
    }
    return vec4(inscatter, throughput.g);
}

// The 2D layer on the bottom sphere along 'direction': the colour of the layer (rgb) and the share of the sky behind it
// that it hides (a); lit as a diffuse sheet by the sun and the sky above
vec4 GUCEF_layerClouds(vec3 direction, vec3 sunDirection, vec3 sunIlluminance, vec3 ambientTop)
{
    float groundRadius = cloudCamera.y;
    vec3 origin = vec3(0.0, groundRadius + max(cloudCamera.x, 1.0e-3), 0.0);
    float bottom = groundRadius + cloudLayer.y;
    float near, far;
    if (!GUCEF_raySphereSpan(origin, direction, bottom, near, far))
        return vec4_splat(0.0);
    float t = near > 0.0 ? near : far;
    float ground = GUCEF_raySphere(origin, direction, groundRadius);
    if (ground > 0.0 && ground < t)
        return vec4_splat(0.0);
    vec3 position = direction * t;
    float cover = GUCEF_cloudDensity(position, 0.5, true) * saturate(cloudShape.w);
    vec3 normal = normalize(origin + position);
    vec3 lit = cloudAlbedo.rgb * (sunIlluminance * saturate(dot(normal, sunDirection)) / GUCEF_PI + ambientTop);
    return vec4(lit, cover);
}
