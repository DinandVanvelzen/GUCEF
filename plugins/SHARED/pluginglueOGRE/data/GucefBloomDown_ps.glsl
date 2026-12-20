OGRE_NATIVE_GLSL_VERSION_DIRECTIVE
// A downsample of the bloom pyramid (CSceneLookBloom): the 13 tap filter of Jimenez (Call of Duty: Advanced Warfare, 2014) over the
// previous level; the taps sit on the corners of the texels of the input, so each one is the mean of 2 x 2 texels.
// 'texelSize' is the inverse size of the input (inverse_texture_size 0).
#include <OgreUnifiedShader.h>

SAMPLER2D(inputTex, 0);

OGRE_UNIFORMS(
uniform vec4 texelSize;
)

MAIN_PARAMETERS
IN(vec2 oUv0, TEXCOORD0)
MAIN_DECLARATION
{
    vec2 d = texelSize.xy;
    vec3 a = texture2D(inputTex, oUv0 + d * vec2(-2.0, 2.0)).rgb;
    vec3 b = texture2D(inputTex, oUv0 + d * vec2(0.0, 2.0)).rgb;
    vec3 c = texture2D(inputTex, oUv0 + d * vec2(2.0, 2.0)).rgb;
    vec3 e = texture2D(inputTex, oUv0 + d * vec2(-2.0, 0.0)).rgb;
    vec3 f = texture2D(inputTex, oUv0).rgb;
    vec3 g = texture2D(inputTex, oUv0 + d * vec2(2.0, 0.0)).rgb;
    vec3 h = texture2D(inputTex, oUv0 + d * vec2(-2.0, -2.0)).rgb;
    vec3 i = texture2D(inputTex, oUv0 + d * vec2(0.0, -2.0)).rgb;
    vec3 j = texture2D(inputTex, oUv0 + d * vec2(2.0, -2.0)).rgb;
    vec3 k = texture2D(inputTex, oUv0 + d * vec2(-1.0, 1.0)).rgb;
    vec3 l = texture2D(inputTex, oUv0 + d * vec2(1.0, 1.0)).rgb;
    vec3 m = texture2D(inputTex, oUv0 + d * vec2(-1.0, -1.0)).rgb;
    vec3 n = texture2D(inputTex, oUv0 + d * vec2(1.0, -1.0)).rgb;
    vec3 result = f * 0.125 + (a + c + h + j) * 0.03125 + (b + e + g + i) * 0.0625 + (k + l + m + n) * 0.125;
    gl_FragColor = vec4(result, 1.0);
}
