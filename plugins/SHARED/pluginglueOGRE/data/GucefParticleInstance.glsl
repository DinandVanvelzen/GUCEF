// The shader library of the sub render state GucefParticleInstance (CParticleInstanceSubRenderState): the per instance record
// of a mesh particle. The record holds the rectangle of the frame of the texture sheet (u0, v0, du, dv), the colour of the particle
// as the 8 bit colour of the particle system (HDR encoded when the scale is above 0, see GucefHdrColour.glsl) and, with the
// blend of frames, the origin of the next frame and the blend fraction. The program that the shader generator writes includes
// OgreUnifiedShader.h before its libraries.

void GUCEF_particleInstanceUv(in vec4 rect, inout vec2 uv)
{
    uv = uv * rect.zw + rect.xy;
}

void GUCEF_particleInstanceUvBlend(in vec4 rect, in vec4 next, inout vec2 uv, out vec3 uv2)
{
    uv2 = vec3(uv * rect.zw + next.xy, next.z);
    uv = uv * rect.zw + rect.xy;
}

// The colour of the particle; an HDR encoded colour (scale above 0) is decoded and, for a target that holds no colours above 1,
// folded into the alpha. A linear target gets the colour raised to the power 2.2.
void GUCEF_particleInstanceColour(in vec4 instance, in float scale, in float hdrOutput, out vec4 diffuseOut)
{
    vec4 c = instance;
    if (scale > 0.0)
    {
        c = vec4(pow(c.rgb, vec3_splat(2.2)) * scale, c.a);
        if (hdrOutput < 0.5)
        {
            float k = max(max(c.r, c.g), c.b);
            if (k > 1.0)
            {
                c.rgb = c.rgb / k;
                c.a = min(1.0, c.a * k);
            }
        }
    }
#ifdef USE_LINEAR_COLOURS
    c.rgb = pow(c.rgb, vec3_splat(2.2));
#endif
    diffuseOut = c;
}

// The same, times the colour of the vertices that the colour stage of the fixed function has put in the vertex colour
void GUCEF_particleInstanceColourTracked(in vec4 instance, in float scale, in float hdrOutput, in vec4 diffuseIn, out vec4 diffuseOut)
{
    vec4 c;
    GUCEF_particleInstanceColour(instance, scale, hdrOutput, c);
    diffuseOut = diffuseIn * c;
}

// The texel of the first texture unit blended with the texel of the next frame
void GUCEF_particleBlendTexel(in sampler2D tex, in vec3 uv2, inout vec4 texel)
{
    texel = mix(texel, texture2D(tex, uv2.xy), uv2.z);
}

void GUCEF_particleBlendTexelLinear(in sampler2D tex, in vec3 uv2, inout vec4 texel)
{
    vec4 next = texture2D(tex, uv2.xy);
#ifdef USE_LINEAR_COLOURS
    next.rgb = pow(next.rgb, vec3_splat(2.2));
#endif
    texel = mix(texel, next, uv2.z);
}
