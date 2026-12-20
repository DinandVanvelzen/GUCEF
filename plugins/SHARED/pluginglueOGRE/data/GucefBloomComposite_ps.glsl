OGRE_NATIVE_GLSL_VERSION_DIRECTIVE
// The last pass of the bloom (CSceneLookBloom): the scene (input 0) plus the half size level of the pyramid (input 1) times the tint
// times the intensity (bloomTint.rgb); the scene is multiplied with bloomTint.w first (the exposure of an owner that has not applied it, 1 otherwise).
// The alpha of the scene stays.
#include <OgreUnifiedShader.h>

SAMPLER2D(sceneTex, 0);
SAMPLER2D(bloomTex, 1);

OGRE_UNIFORMS(
uniform vec4 bloomTint;
)

MAIN_PARAMETERS
IN(vec2 oUv0, TEXCOORD0)
MAIN_DECLARATION
{
    vec4 scene = texture2D(sceneTex, oUv0);
    vec3 bloom = texture2D(bloomTex, oUv0).rgb;
    gl_FragColor = vec4(scene.rgb * bloomTint.w + bloom * bloomTint.rgb, scene.a);
}
