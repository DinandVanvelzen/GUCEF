// The atmosphere model of the sky (CAtmosphereLuts, CSkyRenderable): a ground sphere with an exponential Rayleigh layer, an
// exponential Mie layer and a tent shaped absorbing (ozone) layer, after Hillaire 2020, "A Scalable and Production Ready
// Sky and Atmosphere Rendering Technique". Lengths are kilometres, the ground sphere centre is below the camera, up is +Y. The
// look up table parameterisations are those of the paper: the transmittance table of Bruneton and Neyret (distance to
// the top of the atmosphere and height), the multiple scattering table (cosine of the sun zenith angle, height), the
// sky view table (angle to the sun about the up axis with more texels towards the sun, view zenith angle with more texels
// at the horizon). The including source defines the uniforms below and includes OgreUnifiedShader.h first.
//
//   atmoRadii: ground sphere radius, top radius, Rayleigh scale height, Mie scale height
//   atmoRayleigh: Rayleigh scattering per kilometre (rgb)
//   atmoMieScattering: Mie scattering per kilometre (rgb), Mie anisotropy (w)
//   atmoMieExtinction: Mie scattering plus absorption per kilometre (rgb)
//   atmoOzone: ozone absorption per kilometre (rgb), multiple scattering factor (w)
//   atmoOzoneShape: altitude of the tip, half width of the tent
//   atmoGround: albedo of the ground (rgb)

#define GUCEF_PI 3.14159265358979

// The distance along a ray from 'origin' (relative to the ground sphere centre) to a sphere of 'radius', the nearest hit in
// front of the origin; -1 without one. The squared distance to the sphere is ( r - radius ) ( r + radius ), which keeps
// its precision close to the ground sphere surface (r * r - radius * radius loses it all in 32 bit floats within metres of it),
// and the near hit is c / ( -b + root ), which does not cancel. An origin on or outside of the sphere has no hit when the
// ray points away from its centre.
float GUCEF_raySphere(vec3 origin, vec3 direction, float radius)
{
    float r = length(origin);
    float b = dot(origin, direction);
    float c = (r - radius) * (r + radius);
    float discriminant = b * b - c;
    if (discriminant < 0.0)
        return -1.0;
    float root = sqrt(discriminant);
    if (c >= 0.0)
    {
        if (b >= 0.0)
            return -1.0;
        return c / (root - b);
    }
    return root - b;
}

// The distance from radius r along the cosine mu of the zenith angle to the top of the atmosphere
float GUCEF_distanceToTop(float r, float mu, float topRadius)
{
    float discriminant = r * r * (mu * mu - 1.0) + topRadius * topRadius;
    return max(-r * mu + sqrt(max(discriminant, 0.0)), 0.0);
}

vec3 GUCEF_rayleighScattering(float height)
{
    return atmoRayleigh.rgb * exp(-height / atmoRadii.z);
}

vec3 GUCEF_mieScattering(float height)
{
    return atmoMieScattering.rgb * exp(-height / atmoRadii.w);
}

vec3 GUCEF_extinction(float height)
{
    float ozone = max(0.0, 1.0 - abs(height - atmoOzoneShape.x) / atmoOzoneShape.y);
    return atmoRayleigh.rgb * exp(-height / atmoRadii.z) + atmoMieExtinction.rgb * exp(-height / atmoRadii.w) + atmoOzone.rgb * ozone;
}

float GUCEF_rayleighPhase(float cosAngle)
{
    return 3.0 / (16.0 * GUCEF_PI) * (1.0 + cosAngle * cosAngle);
}

// The phase function of Henyey and Greenstein
float GUCEF_miePhase(float g, float cosAngle)
{
    float denominator = 1.0 + g * g - 2.0 * g * cosAngle;
    return (1.0 - g * g) / (4.0 * GUCEF_PI * denominator * sqrt(max(denominator, 1.0e-6)));
}

// A value in 0..1 from the centre of a texel of a table of 'size' texels, and back
float GUCEF_unitFromTexel(float u, float size)
{
    return (u * size - 0.5) / (size - 1.0);
}

float GUCEF_texelFromUnit(float x, float size)
{
    return (x * (size - 1.0) + 0.5) / size;
}

// The coordinate in the transmittance table (256 x 64) of radius r and the cosine mu of the view zenith angle
vec2 GUCEF_transmittanceUv(float r, float mu)
{
    float bottom = atmoRadii.x;
    float top = atmoRadii.y;
    float H = sqrt(top * top - bottom * bottom);
    float rho = sqrt(max(r * r - bottom * bottom, 0.0));
    float d = GUCEF_distanceToTop(r, mu, top);
    float dMin = top - r;
    float dMax = rho + H;
    float xMu = (d - dMin) / max(dMax - dMin, 1.0e-6);
    float xR = rho / H;
    return vec2(GUCEF_texelFromUnit(saturate(xMu), 256.0), GUCEF_texelFromUnit(saturate(xR), 64.0));
}

// The transmittance from radius r along mu to the top of the atmosphere, 0 when the ray hits the ground sphere
vec3 GUCEF_transmittanceToTop(in sampler2D transmittanceLut, float r, float mu)
{
    float bottom = atmoRadii.x;
    float sinHorizon = bottom / max(r, bottom);
    float muHorizon = -sqrt(max(1.0 - sinHorizon * sinHorizon, 0.0));
    if (mu < muHorizon)
        return vec3_splat(0.0);
    return texture2DLod(transmittanceLut, GUCEF_transmittanceUv(r, mu), 0.0).rgb;
}

// The coordinate in the multiple scattering table (32 x 32) of the cosine of the sun zenith angle and the height
vec2 GUCEF_multiScatteringUv(float cosSunZenith, float height)
{
    float x = saturate(cosSunZenith * 0.5 + 0.5);
    float y = saturate(height / (atmoRadii.y - atmoRadii.x));
    return vec2(GUCEF_texelFromUnit(x, 32.0), GUCEF_texelFromUnit(y, 32.0));
}

vec3 GUCEF_multiScattering(in sampler2D multiScatteringLut, float cosSunZenith, float height)
{
    return texture2DLod(multiScatteringLut, GUCEF_multiScatteringUv(cosSunZenith, height), 0.0).rgb * atmoOzone.w;
}

// The angle between the zenith and the horizon of the ground sphere seen from radius r (pi / 2 on the ground, more above it)
float GUCEF_zenithHorizonAngle(float r)
{
    float bottom = atmoRadii.x;
    float cosBeta = sqrt(max(r * r - bottom * bottom, 0.0)) / r;
    return GUCEF_PI - acos(clamp(cosBeta, -1.0, 1.0));
}

// The coordinate in the sky view table (192 x 108) of a view zenith angle and the cosine of the angle about the up axis
// between the view and the sun, for a camera at radius r
vec2 GUCEF_skyViewUv(float r, float viewZenith, float cosAzimuth)
{
    float zenithHorizon = GUCEF_zenithHorizonAngle(r);
    float beta = GUCEF_PI - zenithHorizon;
    float v = 0.0;
    if (viewZenith < zenithHorizon)
    {
        float c = 1.0 - saturate(viewZenith / zenithHorizon);
        v = (1.0 - sqrt(c)) * 0.5;
    }
    else
    {
        float c = saturate((viewZenith - zenithHorizon) / max(beta, 1.0e-6));
        v = sqrt(c) * 0.5 + 0.5;
    }
    float u = sqrt(saturate(-cosAzimuth * 0.5 + 0.5));
    return vec2(GUCEF_texelFromUnit(u, 192.0), GUCEF_texelFromUnit(v, 108.0));
}
