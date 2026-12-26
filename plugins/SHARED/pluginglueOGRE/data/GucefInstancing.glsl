// The shader library of the sub render state GUCEF_Transform (CTransformSRS): instanced drawing with a 3x4 world matrix per
// instance in three texture coordinates, the visible range and the level of detail region per instance, and the dithered
// crossfade between two levels of detail. Needs GucefCommon.glsl before it. The program that the shader generator writes
// includes OgreUnifiedShader.h before its libraries: this library does not include it again (the header has no include
// guard).
//
// The matrix of an instance is a mat3x4 (float3x4 in HLSL) whose rows are the three texture coordinates. GLSL takes the
// three as columns, so a vector multiplies it from the left there, as FFPLib_Transform does. GLSL ES 1.0 has no mat3x4:
// the shader generator does not make instanced programs for it.

#if defined(OGRE_HLSL) || !defined(OGRE_GLSLES) || OGRE_GLSLES > 100

#ifdef OGRE_HLSL
vec3 GUCEF_InstanceMul(in float3x4 m, in vec4 v)
{
    return mul(m, v);
}
#define GUCEF_INSTANCE_MATRIX float3x4
#else
vec3 GUCEF_InstanceMul(in mat3x4 m, in vec4 v)
{
    return v * m;
}
#define GUCEF_INSTANCE_MATRIX mat3x4
#endif

// The position of the vertex from the space of the mesh to the world
void GUCEF_InstanceTransform(in GUCEF_INSTANCE_MATRIX m, inout vec4 pos)
{
    pos = vec4(GUCEF_InstanceMul(m, vec4(pos.xyz, 1.0)), 1.0);
}

// The normal from the space of the mesh to the world, by the 3x3 part of the matrix as the fixed function transform does
// (the lighting normalises it)
void GUCEF_InstanceTransformNormal(in GUCEF_INSTANCE_MATRIX m, inout vec3 normal)
{
    normal = GUCEF_InstanceMul(m, vec4(normal, 0.0));
}

// The visibility (1 or 0), the fade and the random number of one instance.
//  range:    x visible from, y visible to (metres from the camera, 0: no limit)
//  lodRange: the region of the level of detail that the draw shows, in values of the screen ratio strategy of the mesh
//            v = w * s * s / d / d (s: the largest scale of the instance matrix, d: its distance to the camera):
//            x the upper value of the level (0: the most detailed level, no upper value), y the lower value (the level
//            is drawn for lower < v <= upper), z the dither band as a fraction of a value (0: no crossfade), w the factor
//            0.25 pi r r P00 P11 of the mesh radius r and the projection (0: every instance shows this level)
// An instance outside its range or region is not visible (GUCEF_InstanceCollapse puts all its vertices on one point, so it
// covers no pixel). 'fade' runs from 1 at
// 'visible from' to 0 at 'visible to' (1 when there is no such interval). 'lodFade' is 1 outside a dither band, t in
// the band above the lower value (this level fades out towards the coarser one, keeps a fragment when its dither threshold
// is below t) and -t in the band above the upper value (this level fades in, keeps a fragment when its threshold is at or
// above t), with t running from 0 at the boundary to 1 at the end of the band, so the two levels of an instance in a band
// cover complementary fragments. 'random' is a stable number in [0, 1) per instance.
void GUCEF_InstanceVisibility(in GUCEF_INSTANCE_MATRIX m, in vec3 cameraPos, in vec4 range, in vec4 lodRange,
                              out float visible, out float fade, out float lodFade, out float random)
{
    vec3 instancePos = GUCEF_InstanceMul(m, vec4(0.0, 0.0, 0.0, 1.0));
    vec3 delta = instancePos - cameraPos;
    float distanceSquared = dot(delta, delta);
    float d = sqrt(distanceSquared);
    visible = 1.0;
    if (range.x > 0.0 && d < range.x)
        visible = 0.0;
    if (range.y > 0.0 && d > range.y)
        visible = 0.0;
    fade = 1.0;
    if (range.y > range.x)
        fade = 1.0 - saturate((d - range.x) / (range.y - range.x));

    lodFade = 1.0;
    if (lodRange.w > 0.0)
    {
        vec3 sx = GUCEF_InstanceMul(m, vec4(1.0, 0.0, 0.0, 0.0));
        vec3 sy = GUCEF_InstanceMul(m, vec4(0.0, 1.0, 0.0, 0.0));
        vec3 sz = GUCEF_InstanceMul(m, vec4(0.0, 0.0, 1.0, 0.0));
        float scaleSquared = max(dot(sx, sx), max(dot(sy, sy), dot(sz, sz)));
        float v = lodRange.w * scaleSquared / max(distanceSquared, 1e-12);
        float upper = lodRange.x;
        float lower = lodRange.y;
        float band = lodRange.z;
        if (v <= lower)
            visible = 0.0;
        if (upper > 0.0 && v > upper * (1.0 + band))
            visible = 0.0;
        if (band > 0.0)
        {
            if (upper > 0.0 && v > upper)
                lodFade = -saturate((v - upper) / (upper * band));
            else if (lower > 0.0 && v <= lower * (1.0 + band))
                lodFade = saturate((v - lower) / (lower * band));
        }
    }
    random = GUCEF_HashToUnit(instancePos);
}

// An instance that is not visible gets all its vertices on one point
void GUCEF_InstanceCollapse(in float visible, inout vec4 pos)
{
    if (visible < 0.5)
        pos = vec4(0.0, 0.0, 0.0, 1.0);
}

// GUCEF_InstanceVisibility and GUCEF_InstanceCollapse in one
void GUCEF_InstanceCull(in GUCEF_INSTANCE_MATRIX m, in vec3 cameraPos, in vec4 range, in vec4 lodRange,
                        inout vec4 pos, out float fade, out float lodFade, out float random)
{
    float visible;
    GUCEF_InstanceVisibility(m, cameraPos, range, lodRange, visible, fade, lodFade, random);
    GUCEF_InstanceCollapse(visible, pos);
}

// The instance matrix as a 4x4 matrix (the last row 0 0 0 1)
void GUCEF_InstanceToMatrix(in GUCEF_INSTANCE_MATRIX m, out mat4 world)
{
    vec3 c0 = GUCEF_InstanceMul(m, vec4(1.0, 0.0, 0.0, 0.0));
    vec3 c1 = GUCEF_InstanceMul(m, vec4(0.0, 1.0, 0.0, 0.0));
    vec3 c2 = GUCEF_InstanceMul(m, vec4(0.0, 0.0, 1.0, 0.0));
    vec3 c3 = GUCEF_InstanceMul(m, vec4(0.0, 0.0, 0.0, 1.0));
    world = mtxFromRows(vec4(c0.x, c1.x, c2.x, c3.x), vec4(c0.y, c1.y, c2.y, c3.y), vec4(c0.z, c1.z, c2.z, c3.z), vec4(0.0, 0.0, 0.0, 1.0));
}

// The bend of an instance in the wind, for a vertex that is in the world. It goes by the place in the world alone, so the levels of
// detail of an instance bend alike.
//  shape: x the height of the foot of the mesh and y the height above it (in the space of the mesh), z the way of the top as a part of
//         its height in a wind of strength 1 (0: no bend), w 1 for a square that leans to the camera (an impostor), else 0
//  wind:  xy the level direction the wind blows to (x and z of the world), z the strength, w the time times the speed
void GUCEF_InstanceSway(in GUCEF_INSTANCE_MATRIX m, in vec3 cameraPos, in vec4 shape, in vec4 wind, inout vec4 pos)
{
    if (shape.z > 0.0 && wind.z > 0.0)
    {
        vec3 foot = GUCEF_InstanceMul(m, vec4(0.0, shape.x, 0.0, 1.0));
        vec3 top = GUCEF_InstanceMul(m, vec4(0.0, shape.x + shape.y, 0.0, 1.0));
        float height = max(top.y - foot.y, 1e-4);
        float y = pos.y;
        if (shape.w > 0.5)
        {
            // the square leans to the camera: the height of what it shows, for a tree around its axis
            vec3 centre = 0.5 * (foot + top);
            vec3 view = normalize(cameraPos - centre);
            y = centre.y + (y - centre.y) / max(1.0 - view.y * view.y, 0.12);
        }
        float part = clamp((y - foot.y) / height, 0.0, 1.2);
        float way = shape.z * height * wind.z * part * part;
        float phase = mod(abs(foot.x * 0.37 + foot.z * 0.73), 6.2831853);
        float along = way * (0.55 + 0.3 * sin(wind.w * 1.1 + phase) + 0.15 * sin(wind.w * 2.7 + phase * 1.7));
        float across = way * 0.2 * sin(wind.w * 1.9 + phase * 2.3);
        pos.x += wind.x * along - wind.y * across;
        pos.z += wind.y * along + wind.x * across;
    }
}

// The optional per instance data: x a random value that replaces the hash when it is 0 or more, yzw the tint
void GUCEF_InstanceData(in vec4 data, inout float random, out vec3 tint)
{
    if (data.x >= 0.0)
        random = data.x;
    tint = data.yzw;
}

#endif

#ifdef OGRE_FRAGMENT_SHADER
// The dithered crossfade of a level of detail: 'lodFade' as GUCEF_InstanceCull gives it
void GUCEF_LodDither(in vec2 fragCoord, in float lodFade)
{
    // a pattern with as many thresholds as pixels: the levels change a few pixels at a time
    float threshold = fract(52.9829189 * fract(dot(floor(fragCoord), vec2(0.06711056, 0.00583715))));
    if (lodFade >= 0.0)
    {
        if (threshold >= lodFade)
            discard;
    }
    else if (threshold < -lodFade)
        discard;
}

// The tint of the per instance data on the colour
void GUCEF_InstanceTint(in vec3 tint, inout vec4 colour)
{
    colour.rgb = colour.rgb * tint;
}
#endif

// The world position of a vertex that is not instanced
void GUCEF_ObjectToWorld(in mat4 world, in vec4 pos, out vec4 worldPos)
{
    worldPos = mul(world, pos);
}
