OGRE_NATIVE_GLSL_VERSION_DIRECTIVE
// The prefilter of the bloom of the scene look (CSceneLookBloom): the bright part of the scene at half size. Every target texel is
// the mean of the four scene texels under it, each one weighted by saturate( ( luminance - threshold ) x 0.5 ) with the luminance
// 0.3 r + 0.59 g + 0.11 b; a threshold of -1 or less keeps everything. 'texelSize' is the inverse size of the scene
// (inverse_texture_size 0), bloomParams.x the threshold and bloomParams.y a factor of the scene (the exposure of an owner that has not
// applied it to the colours: 1 when the scene is exposed already).
#include <OgreUnifiedShader.h>

SAMPLER2D(sceneTex, 0);

OGRE_UNIFORMS(
uniform vec4 texelSize;
uniform vec4 bloomParams;
)

vec3 GUCEF_bloomSetup(vec3 c)
{
    c *= bloomParams.y;
    float luminance = dot(c, vec3(0.3, 0.59, 0.11));
    float amount = bloomParams.x <= -1.0 ? 1.0 : saturate((luminance - bloomParams.x) * 0.5);
    return c * amount;
}

MAIN_PARAMETERS
IN(vec2 oUv0, TEXCOORD0)
MAIN_DECLARATION
{
    vec2 h = texelSize.xy * 0.5;
    vec3 sum = GUCEF_bloomSetup(texture2D(sceneTex, oUv0 + vec2(-h.x, -h.y)).rgb);
    sum += GUCEF_bloomSetup(texture2D(sceneTex, oUv0 + vec2(h.x, -h.y)).rgb);
    sum += GUCEF_bloomSetup(texture2D(sceneTex, oUv0 + vec2(-h.x, h.y)).rgb);
    sum += GUCEF_bloomSetup(texture2D(sceneTex, oUv0 + vec2(h.x, h.y)).rgb);
    gl_FragColor = vec4(sum * 0.25, 1.0);
}
