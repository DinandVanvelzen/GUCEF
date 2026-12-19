// The shader library of the sub render state GucefHdrColour (CHdrColourSubRenderState) and of the HDR colour of
// GucefParticleInstance. The 8 bit colour of a particle holds pow( rgb / K, 1 / 2.2 ) (the colour affector GucefColourCurve with
// hdr_scale K). The program that the shader generator writes includes OgreUnifiedShader.h before its libraries.

// Folds a colour above 1: the brightest channel becomes 1 and the alpha is multiplied with it, so an additive blend keeps its light.
vec4 GUCEF_hdrFold(in vec4 c)
{
    float k = max(max(c.r, c.g), c.b);
    if (k > 1.0)
    {
        c.rgb = c.rgb / k;
        c.a = min(1.0, c.a * k);
    }
    return c;
}

// colourIn is the vertex colour as the fixed function colour stage left it: raised to the power 2.2 already when the target is
// linear (USE_LINEAR_COLOURS), as stored otherwise. hdrOutput is 1 for a target that keeps colours above 1.
void GUCEF_hdrColourDecode(in vec4 colourIn, in float scale, in float hdrOutput, out vec4 colourOut)
{
#ifdef USE_LINEAR_COLOURS
    vec3 c = colourIn.rgb * scale;
#else
    vec3 c = pow(colourIn.rgb, vec3_splat(2.2)) * scale;
#endif
    vec4 decoded = vec4(c, colourIn.a);
    if (hdrOutput < 0.5)
        decoded = GUCEF_hdrFold(decoded);
#ifdef USE_LINEAR_COLOURS
    decoded.rgb = pow(decoded.rgb, vec3_splat(2.2));
#endif
    colourOut = decoded;
}
