// The shader library of the sub render state GucefHairBaked (CHairBakedSubRenderState): the colour of the pass, after its lighting, is
// blended with the baked texture of a groom by the alpha of the texel. The colour is linear when the program works in linear colour
// (the texture holds encoded colour, as the other textures of the pass).

#include "RTSLib_Colour.glsl"

void GUCEF_Hair_Baked(in sampler2D bakedTexture, in vec2 uv, inout vec4 colour)
{
    vec4 texel = texture2D(bakedTexture, uv);
    ENABLE_LINEAR_COLOUR(texel);
    colour.rgb = mix(colour.rgb, texel.rgb, texel.a);
}
