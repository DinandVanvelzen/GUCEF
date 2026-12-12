// The tonemap pass: copies the scene colour. The shaper, the lookup table of the grading and the vignette follow in WS21c.
#include <OgreUnifiedShader.h>

SAMPLER2D(sceneTex, 0);

MAIN_PARAMETERS
IN(vec2 uv0, TEXCOORD0)
MAIN_DECLARATION
{
    gl_FragColor = texture2D(sceneTex, uv0);
}
