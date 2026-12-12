// The first pass of the luminance chain: the log2 of the luminance (Rec.709 weights) of the scene colour in the red channel.
#include <OgreUnifiedShader.h>

SAMPLER2D(sceneTex, 0);

MAIN_PARAMETERS
IN(vec2 uv0, TEXCOORD0)
MAIN_DECLARATION
{
    vec3 colour = texture2D(sceneTex, uv0).rgb;
    float luminance = dot(colour, vec3(0.2126, 0.7152, 0.0722));
    gl_FragColor = vec4(log2(max(luminance, 0.0001)), 0.0, 0.0, 1.0);
}
