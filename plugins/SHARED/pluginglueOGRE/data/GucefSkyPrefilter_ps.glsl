OGRE_NATIVE_GLSL_VERSION_DIRECTIVE
// The GGX prefilter of the sky cube (CSkyLightCapture), one face of one mip level per pass. The direction of the texel
// comes from the clip space position through invProjection and invView as in GucefSky_ps.glsl; it is the direction in
// the cube texture (texel space), the same space the source cube is sampled in. prefilterParams: x the GGX alpha (the
// square of the perceptual roughness of the level; 0 copies the source), y the sample count (at most 64).
// lowerHemisphere: rgb the radiance below the horizon, w 1 when it replaces the sky there; the horizon is y = 0 of
// texel space, which is y = 0 of the world.
// GLSL before 1.30 has the texture functions with an explicit level in a fragment program from an extension only
#if defined(OGRE_GLSL) && __VERSION__ < 130
#extension GL_ARB_shader_texture_lod : require
#endif
#include <OgreUnifiedShader.h>
#ifdef OGRE_GLSLES
// the distances and the noise need more than the medium precision that is the default there
precision highp float;
#endif

SAMPLERCUBE(sourceCube, 0);

OGRE_UNIFORMS(
uniform mat4 invProjection;
uniform mat4 invView;
uniform vec4 prefilterParams;
uniform vec4 lowerHemisphere;
)

#define GUCEF_PREFILTER_PI 3.14159265358979

vec3 GUCEF_source(vec3 direction)
{
    if (lowerHemisphere.w > 0.5 && direction.y < 0.0)
        return lowerHemisphere.rgb;
    return textureCubeLod(sourceCube, direction, 0.0).rgb;
}

// The radical inverse of i in base 2 for i below 64
float GUCEF_radicalInverse(int i)
{
    float result = 0.0;
    float f = 0.5;
    int n = i;
    for (int bit = 0; bit < 6; ++bit)
    {
        int half_n = n / 2;
        if (n - half_n * 2 == 1)
            result += f;
        f *= 0.5;
        n = half_n;
    }
    return result;
}

MAIN_PARAMETERS
IN(vec2 oNdc, TEXCOORD0)
MAIN_DECLARATION
{
    vec4 viewPoint = mul(invProjection, vec4(oNdc, 1.0, 1.0));
    vec3 n = normalize(mul(invView, vec4(viewPoint.xyz / viewPoint.w, 0.0)).xyz);
    float alpha = prefilterParams.x;
    if (alpha <= 0.0)
    {
        gl_FragColor = vec4(GUCEF_source(n), 1.0);
        return;
    }

    vec3 up = abs(n.y) < 0.999 ? vec3(0.0, 1.0, 0.0) : vec3(1.0, 0.0, 0.0);
    vec3 tangent = normalize(cross(up, n));
    vec3 bitangent = cross(n, tangent);
    int count = int(prefilterParams.y);
    vec3 sum = vec3_splat(0.0);
    float weight = 0.0;
    for (int i = 0; i < 64; ++i)
    {
        if (i >= count)
            break;
        // GGX importance sampling of the half vector with N = V = R (Karis 2013)
        vec2 xi = vec2((float(i) + 0.5) / float(count), GUCEF_radicalInverse(i));
        float phi = 2.0 * GUCEF_PREFILTER_PI * xi.x;
        float cosTheta = sqrt((1.0 - xi.y) / (1.0 + (alpha * alpha - 1.0) * xi.y));
        float sinTheta = sqrt(saturate(1.0 - cosTheta * cosTheta));
        vec3 h = tangent * (sinTheta * cos(phi)) + bitangent * (sinTheta * sin(phi)) + n * cosTheta;
        vec3 l = 2.0 * dot(n, h) * h - n;
        float nDotL = dot(n, l);
        if (nDotL > 0.0)
        {
            sum += GUCEF_source(l) * nDotL;
            weight += nDotL;
        }
    }
    gl_FragColor = vec4(sum / max(weight, 1.0e-6), 1.0);
}
