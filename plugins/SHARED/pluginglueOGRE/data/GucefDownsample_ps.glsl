OGRE_NATIVE_GLSL_VERSION_DIRECTIVE
// A downsample pass of the luminance chain of the scene look (CSceneLook): every texel of the target is the mean of the
// 4 x 4 texels of the input under it. Each of the 4 bilinear samples sits on the corner shared by 2 x 2 input texels and
// so averages them exactly; 'texelSize' is the inverse size of the input (inverse_texture_size 0).
#include <OgreUnifiedShader.h>

SAMPLER2D(inputTex, 0);

OGRE_UNIFORMS(
uniform vec4 texelSize;
)

MAIN_PARAMETERS
IN(vec2 oUv0, TEXCOORD0)
MAIN_DECLARATION
{
    vec2 delta = texelSize.xy;
    vec4 sum = texture2D(inputTex, oUv0 + vec2(-delta.x, -delta.y));
    sum += texture2D(inputTex, oUv0 + vec2(delta.x, -delta.y));
    sum += texture2D(inputTex, oUv0 + vec2(-delta.x, delta.y));
    sum += texture2D(inputTex, oUv0 + vec2(delta.x, delta.y));
    gl_FragColor = sum * 0.25;
}
