// The shader library of the shadow caster pixel program of the sub render state GucefHairRibbon (CHairRibbonSubRenderState): pixel programs only (a
// vertex program cannot discard).

// The shadow caster of a hair group with a shadow density below 1: the texel of the shadow map is dropped when the density does not
// reach the threshold of the ordered dither matrix (4 by 4, Bayer) at its position, so the fraction of the texels that stay is the
// density in steps of 1/16, and the filtering of the receivers sees a shadow of that strength. The density is in the x of 'custom'
// (the custom parameter of the renderable); fragmentPosition is the position of the fragment in the target (xy in pixels).
void GUCEF_Hair_ShadowDither(in vec4 fragmentPosition, in vec4 custom)
{
    int x = int(mod(floor(fragmentPosition.x), 4.0));
    int y = int(mod(floor(fragmentPosition.y), 4.0));
    int bayer[16] = int[16](0, 8, 2, 10, 12, 4, 14, 6, 3, 11, 1, 9, 15, 7, 13, 5);
    float threshold = (float(bayer[y * 4 + x]) + 0.5) / 16.0;
    if (custom.x <= threshold)
        discard;
}
