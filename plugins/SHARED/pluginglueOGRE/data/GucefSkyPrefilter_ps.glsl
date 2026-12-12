// The GGX prefilter of the sky cube (CSkyLightCapture), one mip level per pass. The sub work package WS21e3 adds the
// importance sampling; the shader writes zero until then.
#include <OgreUnifiedShader.h>

MAIN_PARAMETERS
IN(vec2 uv0, TEXCOORD0)
MAIN_DECLARATION
{
    gl_FragColor = vec4(0.0, 0.0, 0.0, 1.0);
}
