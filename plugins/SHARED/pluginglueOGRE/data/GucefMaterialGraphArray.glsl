// The shader library of the material graph for textures of the kind 2dArray, which a program has only when its graph samples one: not
// every shading language has their samplers. z of the coordinate is the slice, the nearest whole one from 0 on.

vec3 GUCEF_MG_ArrayPlace(in vec3 uv) { return vec3(uv.xy, max(floor(uv.z + 0.5), 0.0)); }

vec4 GUCEF_MG_SampleArrayLevel(in sampler2DArray s, in vec3 uv, in float level)
{
#ifdef OGRE_HLSL
    return s.t.SampleLevel(s.s, GUCEF_MG_ArrayPlace(uv), level);
#else
    return textureLod(s, GUCEF_MG_ArrayPlace(uv), level);
#endif
}

#ifdef OGRE_FRAGMENT_SHADER
vec4 GUCEF_MG_SampleArray(in sampler2DArray s, in vec3 uv)
{
    return texture2DArray(s, GUCEF_MG_ArrayPlace(uv));
}

vec4 GUCEF_MG_SampleArrayBias(in sampler2DArray s, in vec3 uv, in float bias)
{
#ifdef OGRE_HLSL
    return s.t.SampleBias(s.s, GUCEF_MG_ArrayPlace(uv), bias);
#else
    return texture(s, GUCEF_MG_ArrayPlace(uv), bias);
#endif
}

vec4 GUCEF_MG_SampleArrayGrad(in sampler2DArray s, in vec3 uv, in vec2 dx, in vec2 dy)
{
#ifdef OGRE_HLSL
    return s.t.SampleGrad(s.s, GUCEF_MG_ArrayPlace(uv), dx, dy);
#else
    return textureGrad(s, GUCEF_MG_ArrayPlace(uv), dx, dy);
#endif
}
#endif
