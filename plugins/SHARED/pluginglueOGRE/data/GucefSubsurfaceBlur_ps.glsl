OGRE_NATIVE_GLSL_VERSION_DIRECTIVE
// One pass of the separable screen space subsurface scattering of the compositor of CSubsurfaceCompositor (Jimenez,
// Zsolnai, Jarabo, Freude, Auzinger, Wu, der Pahlen, Wimmer and Gutierrez 2015, "Separable Subsurface Scattering"): the
// diffuse light of a covered pixel is the sum of the diffuse light of the pixels along one screen axis, weighted by the
// kernel of the subsurface profile of the pixel. Run once along each axis.
//
// colourTex: the light to blur (the diffuse target, or the result of the first pass)
// depthTex:  the diffuse target of the scene pass, alpha = the view depth in metres
// coverTex:  the specular target of the scene pass, alpha = 0 not covered, else 1 + the slot of the subsurface profile
//
// direction.xy is the axis (1, 0) or (0, 1). projection holds ( P00 / 2, P11 / 2, P32, P33 ) of the projection matrix of the
// camera: a distance d in metres at the view depth z is d P00 / ( 2 w ) of the width of the target, w = P33 - P32 z, the
// w of the clip space (z for a perspective projection, 1 for an orthographic one). kernel holds per profile slot the
// KERNEL_SAMPLES samples ( weights of the three colour channels, offset in metres ): the centre, then the positive
// offsets in ascending order, then the negative ones.
//
// The sample of a neighbour that is not covered, has another profile or lies at another depth is replaced by the centre
// pixel by s = saturate( 300 P11 R | z - z' | ), R the largest offset of the profile (the reference implementation of
// the paper): no light flows across a depth discontinuity beyond that rule or in from the background.
#include <OgreUnifiedShader.h>

#define KERNEL_PROFILES 8
#define KERNEL_SAMPLES 13

SAMPLER2D(colourTex, 0);
SAMPLER2D(depthTex, 1);
SAMPLER2D(coverTex, 2);

OGRE_UNIFORMS(
uniform vec4 direction;
uniform vec4 projection;
uniform vec4 kernel[KERNEL_PROFILES * KERNEL_SAMPLES];
)

MAIN_PARAMETERS
IN(vec2 oUv0, TEXCOORD0)
MAIN_DECLARATION
{
    vec4 centre = texture2D(colourTex, oUv0);
    float cover = texture2D(coverTex, oUv0).a;
    if(cover < 0.5)
    {
        gl_FragColor = centre;
        return;
    }
    int base = (int(cover + 0.5) - 1) * KERNEL_SAMPLES;
    float depth = texture2D(depthTex, oUv0).a;
    float w = projection.w - projection.z * depth;
    vec2 scale = direction.xy * projection.xy / w;
    float reach = kernel[base + (KERNEL_SAMPLES + 1) / 2 - 1].w;
    float depthRule = 300.0 * 2.0 * projection.y * reach;

    vec3 sum = centre.rgb * kernel[base].rgb;
    for(int i = 1; i < KERNEL_SAMPLES; i++)
    {
        vec4 k = kernel[base + i];
        vec2 uv = oUv0 + scale * k.w;
        vec3 colour = texture2D(colourTex, uv).rgb;
        float s = 1.0;
        if(abs(texture2D(coverTex, uv).a - cover) < 0.5)
            s = clamp(depthRule * abs(depth - texture2D(depthTex, uv).a), 0.0, 1.0);
        sum += k.rgb * mix(colour, centre.rgb, s);
    }
    gl_FragColor = vec4(sum, centre.a);
}
