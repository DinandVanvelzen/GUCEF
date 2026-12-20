OGRE_NATIVE_GLSL_VERSION_DIRECTIVE
// The copy of a target by CSceneTextureCompositor: the opaque scene as the colour texture that translucent surfaces read, and
// the scene as the output of the compositor.
#include <OgreUnifiedShader.h>

SAMPLER2D(sourceTex, 0);

MAIN_PARAMETERS
IN(vec2 oUv0, TEXCOORD0)
MAIN_DECLARATION
{
    gl_FragColor = texture2D(sourceTex, oUv0);
}
