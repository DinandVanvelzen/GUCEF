OGRE_NATIVE_GLSL_VERSION_DIRECTIVE
// The first pass of the luminance chain of the scene look (CSceneLook). Every texel of the 64 x 64 target meters its
// 1/64 x 1/64 share of the scene colour (exposed, linear) with 4 x 4 bilinear samples at the centres of the cells of that
// share, takes the luminance of each (Rec.709 weights) as log2, between -24 (the smallest 16 bit float) and 16, and writes
// ( weight x mean log2 luminance, weight ). The downsample passes average both channels, so red / green of the last
// texel is the weighted mean of the log2 luminance (the log of the geometric mean). The weight is 1, or with centre
// weighting 1 - 0.75 r^2 with r the distance from the centre of the image, 1 in the corners.
#include <OgreUnifiedShader.h>
#ifdef OGRE_GLSLES
// the distances and the noise need more than the medium precision that is the default there
precision highp float;
#endif

SAMPLER2D(sceneTex, 0);

OGRE_UNIFORMS(
uniform vec4 meterParams;
)

MAIN_PARAMETERS
IN(vec2 oUv0, TEXCOORD0)
MAIN_DECLARATION
{
    float logSum = 0.0;
    for (int y = 0; y < 4; ++y)
    {
        for (int x = 0; x < 4; ++x)
        {
            vec2 offset = (vec2(float(x), float(y)) - vec2_splat(1.5)) * (1.0 / 256.0);
            vec3 colour = texture2D(sceneTex, oUv0 + offset).rgb;
            float luminance = dot(colour, vec3(0.2126, 0.7152, 0.0722));
            logSum += clamp(log2(max(luminance, 5.9604645e-8)), -24.0, 16.0);
        }
    }
    float weight = 1.0;
    if (meterParams.x > 0.5)
    {
        vec2 fromCentre = (oUv0 - vec2_splat(0.5)) * 2.0;
        weight = 1.0 - 0.375 * dot(fromCentre, fromCentre);
    }
    gl_FragColor = vec4(weight * logSum / 16.0, weight, 0.0, 1.0);
}
