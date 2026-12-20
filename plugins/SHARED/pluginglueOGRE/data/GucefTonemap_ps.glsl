OGRE_NATIVE_GLSL_VERSION_DIRECTIVE
// The tonemap pass of the scene look (CSceneLook): the scene colour (linear, already multiplied by the exposure) gets the
// vignette, then goes through the shaper (log2 of the value over 0.18, between the EV limits of lutParams.yz, mapped
// to 0..1) into the grading lookup table that CColourGradingLut bakes. The table is a strip of 'size' slices of size x
// size texels side by side (red along a slice, green down it, blue from slice to slice) holding the sRGB encoded
// display colour; bilinear filtering blends red and green, the shader blends the two nearest slices. When the target
// does not encode sRGB itself (lutParams.w 1) the encoded colour is written; otherwise it is decoded to linear first.
// The vignette is the one of Unity's post processing: the colour is multiplied by mix( vignetteColour, 1, f ) with
// f = saturate( 1 - |d|^2 )^smoothness, d = |uv - 0.5| x intensity, intensity and smoothness scaled by 3 and 5.
#include <OgreUnifiedShader.h>

SAMPLER2D(sceneTex, 0);
SAMPLER2D(lutTex, 1);

OGRE_UNIFORMS(
uniform vec4 lutParams;
uniform vec4 vignetteParams;
uniform vec4 vignetteColour;
)

vec3 GUCEF_srgbToLinear(vec3 c)
{
    vec3 low = c / 12.92;
    vec3 high = pow((c + vec3_splat(0.055)) / 1.055, vec3_splat(2.4));
    return mix(low, high, step(vec3_splat(0.04045), c));
}

MAIN_PARAMETERS
IN(vec2 oUv0, TEXCOORD0)
MAIN_DECLARATION
{
    vec3 hdr = texture2D(sceneTex, oUv0).rgb;

    if (vignetteParams.x > 0.0)
    {
        vec2 d = abs(oUv0 - vec2_splat(0.5)) * vignetteParams.x;
        float f = pow(saturate(1.0 - dot(d, d)), vignetteParams.y);
        hdr *= mix(vignetteColour.rgb, vec3_splat(1.0), f);
    }

    float size = lutParams.x;
    vec3 ev = log2(max(hdr, vec3_splat(1.0e-12)) / 0.18);
    vec3 encoded = saturate((ev - vec3_splat(lutParams.y)) / (lutParams.z - lutParams.y));
    vec3 scaled = encoded * (size - 1.0);
    float slice = min(floor(scaled.b), size - 2.0);
    float blend = scaled.b - slice;
    vec2 uv = vec2((slice * size + scaled.r + 0.5) / (size * size), (scaled.g + 0.5) / size);
    vec3 low = texture2D(lutTex, uv).rgb;
    vec3 high = texture2D(lutTex, uv + vec2(1.0 / size, 0.0)).rgb;
    vec3 display = mix(low, high, blend);

    if (lutParams.w < 0.5)
        display = GUCEF_srgbToLinear(display);
    gl_FragColor = vec4(display, 1.0);
}
