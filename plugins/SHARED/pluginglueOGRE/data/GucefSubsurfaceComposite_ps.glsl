OGRE_NATIVE_GLSL_VERSION_DIRECTIVE
// The last pass of the compositor of CSubsurfaceCompositor: the scene colour where no subsurface scattering surface was
// drawn; where one was (alpha of the specular target above 0) the diffuse light after both blur passes plus the specular
// light, which the passes leave as it is.
#include <OgreUnifiedShader.h>

SAMPLER2D(sceneTex, 0);
SAMPLER2D(diffuseTex, 1);
SAMPLER2D(specularTex, 2);

MAIN_PARAMETERS
IN(vec2 oUv0, TEXCOORD0)
MAIN_DECLARATION
{
    vec4 scene = texture2D(sceneTex, oUv0);
    vec4 specular = texture2D(specularTex, oUv0);
    if(specular.a < 0.5)
    {
        gl_FragColor = scene;
        return;
    }
    gl_FragColor = vec4(texture2D(diffuseTex, oUv0).rgb + specular.rgb, scene.a);
}
