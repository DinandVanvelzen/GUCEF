// The atmosphere tables (Hillaire 2020): transmittance, multiple scattering, sky view and aerial perspective. The sub work
// package WS21e1 adds the integration; the shader writes zero until then.
#include <OgreUnifiedShader.h>

MAIN_PARAMETERS
IN(vec2 uv0, TEXCOORD0)
MAIN_DECLARATION
{
    gl_FragColor = vec4(0.0, 0.0, 0.0, 1.0);
}
