OGRE_NATIVE_GLSL_VERSION_DIRECTIVE
// The cloud shadow map of the scene look (CCloudShadowMap): per texel the share of the sun light that the clouds of the
// sky (CSkyRenderable) let through towards a point below the cloud layer whose ray to the sun enters the bottom of the
// layer at the place B of the texel. B = the centre of the map + ( ( texel + 0.5 ) / size - 0.5 ) x extent in x and z,
// at the bottom altitude. The value is that of CCloudField::GetTransmittance() on the CPU, which for a point
// below the layer depends on B only: the volumetric layer exp( -optical depth ) of the cloud density without the detail
// erosion over 64 steps from B along the sun ray to the top of the layer, the 2D layer 1 - density x opacity at B.
// The density is that of CCloudField::GetDensity(): the height above the ground sphere surface is measured from the
// ground sphere centre below the camera, so the layer curves away from the camera as in the sky.
//
//   shadowLayer: kind (0 none, 1 volumetric, 2 2D layer), bottom altitude, thickness (metres), coverage
//   shadowShape: extinction per metre where the density is 1, the size of one tile of the shape volume (metres),
//                opacity of the 2D layer
//   shadowCamera: the camera position with its height at least 1 m (metres), the ground sphere radius (metres)
//   shadowSun: the unit vector towards the sun, the height of the camera as given (metres)
//   shadowMap: the centre of the map in x and z, its extent (metres), its size in texels
//   shadowWind: the offset of the wind in x and z (metres)
#include <OgreUnifiedShader.h>
#ifdef OGRE_GLSLES
// the distances and the noise need more than the medium precision that is the default there
precision highp float;
#endif

SAMPLER3D(cloudShapeVolume, 0);

OGRE_UNIFORMS(
uniform vec4 shadowLayer;
uniform vec4 shadowShape;
uniform vec4 shadowCamera;
uniform vec4 shadowSun;
uniform vec4 shadowMap;
uniform vec4 shadowWind;
)

// The cloud density (0..1) of the shape volume at the world position 'p' (metres), as CCloudField::GetDensity()
float GUCEF_shadowDensity(vec3 p, bool isLayer)
{
    float dx = p.x - shadowCamera.x;
    float dz = p.z - shadowCamera.z;
    // the height above the ground sphere surface: sqrt( d^2 + up^2 ) - groundRadius in a form that keeps the precision of the small terms
    float above = shadowCamera.y + (p.y - shadowSun.w);
    float up = shadowCamera.w + above;
    float d2 = dx * dx + dz * dz;
    float height = above + d2 / (sqrt(d2 + up * up) + up);
    float fraction = 0.5;
    if (!isLayer)
        fraction = (height - shadowLayer.y) / max(shadowLayer.z, 1.0);
    vec4 shape = texture3D(cloudShapeVolume, vec3(p.x + shadowWind.x, p.y, p.z + shadowWind.y) / shadowShape.y);
    float worley = shape.g * 0.625 + shape.b * 0.25 + shape.a * 0.125;
    float low = worley - 1.0;
    float base = saturate((shape.r - low) / max(1.0 - low, 1.0e-5));
    float profile = saturate(fraction / 0.1) * saturate((1.0 - fraction) / 0.3);
    return saturate(base * profile + 2.0 * shadowLayer.w - 1.0);
}

MAIN_PARAMETERS
IN(vec2 oUv0, TEXCOORD0)
MAIN_DECLARATION
{
    vec2 texel = floor(gl_FragCoord.xy);
    vec2 place = shadowMap.xy + ((texel + vec2_splat(0.5)) / shadowMap.w - vec2_splat(0.5)) * shadowMap.z;
    vec3 entry = vec3(place.x, shadowLayer.y, place.y);
    float transmittance = 1.0;
    if (shadowLayer.x > 0.5 && shadowLayer.w > 0.0 && shadowSun.y > 0.0)
    {
        if (shadowLayer.x > 1.5)
        {
            transmittance = 1.0 - GUCEF_shadowDensity(entry, true) * saturate(shadowShape.z);
        }
        else if (shadowLayer.z > 0.0)
        {
            float stepLength = shadowLayer.z / shadowSun.y / 64.0;
            float depth = 0.0;
            for (int i = 0; i < 64; ++i)
            {
                vec3 p = entry + shadowSun.xyz * ((float(i) + 0.5) * stepLength);
                depth += GUCEF_shadowDensity(p, false) * shadowShape.x * stepLength;
            }
            transmittance = exp(-depth);
        }
    }
    gl_FragColor = vec4(transmittance, transmittance, transmittance, 1.0);
}
