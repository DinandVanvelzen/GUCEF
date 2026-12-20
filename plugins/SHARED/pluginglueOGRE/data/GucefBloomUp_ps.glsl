OGRE_NATIVE_GLSL_VERSION_DIRECTIVE
// An upsample of the bloom pyramid (CSceneLookBloom): the level of the downsample (input 0) blended with the 3 x 3 tent
// (1 2 1 / 2 4 2 / 1 2 1 over 16) of the coarser level (input 1): lerp( fine, tent( coarse ), scatter ). 'texelSize' is the inverse
// size of the coarser level (inverse_texture_size 1), bloomParams.x the scatter.
#include <OgreUnifiedShader.h>

SAMPLER2D(fineTex, 0);
SAMPLER2D(coarseTex, 1);

OGRE_UNIFORMS(
uniform vec4 texelSize;
uniform vec4 bloomParams;
)

MAIN_PARAMETERS
IN(vec2 oUv0, TEXCOORD0)
MAIN_DECLARATION
{
    vec2 d = texelSize.xy;
    vec3 tent = texture2D(coarseTex, oUv0 + d * vec2(-1.0, 1.0)).rgb;
    tent += texture2D(coarseTex, oUv0 + d * vec2(0.0, 1.0)).rgb * 2.0;
    tent += texture2D(coarseTex, oUv0 + d * vec2(1.0, 1.0)).rgb;
    tent += texture2D(coarseTex, oUv0 + d * vec2(-1.0, 0.0)).rgb * 2.0;
    tent += texture2D(coarseTex, oUv0).rgb * 4.0;
    tent += texture2D(coarseTex, oUv0 + d * vec2(1.0, 0.0)).rgb * 2.0;
    tent += texture2D(coarseTex, oUv0 + d * vec2(-1.0, -1.0)).rgb;
    tent += texture2D(coarseTex, oUv0 + d * vec2(0.0, -1.0)).rgb * 2.0;
    tent += texture2D(coarseTex, oUv0 + d * vec2(1.0, -1.0)).rgb;
    tent *= 0.0625;
    vec3 fine = texture2D(fineTex, oUv0).rgb;
    gl_FragColor = vec4(mix(fine, tent, bloomParams.x), 1.0);
}
