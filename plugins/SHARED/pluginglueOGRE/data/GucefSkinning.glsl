// The shader library of the skinning with up to 16 influences per vertex (sub render state GUCEF_Skinning,
// CGucefSkinningSubRenderState). The palette is the float texture of CSkinningPaletteTexture: the affine 3x4 matrix of the
// slot s is in the texels t, t + 1, t + 2 with t = 3 * s, as the rows of the matrix; texel t is at ( t mod width, t div
// width ). A slot is the base of the palette block of the entity plus the global bone handle of the vertex influence. The
// base is -1 for an entity without a block: the vertex is not moved then. The program that the shader generator writes
// includes OgreUnifiedShader.h before its libraries.

// The base of the palette block of an instance: x of its first instance attribute (-1: not skinned)
void GUCEF_Skin_InstanceBase(in vec4 instanceData, out float base)
{
    base = instanceData.x;
}

// The weighted sum of the matrices, to start with
void GUCEF_Skin_Reset(out vec4 row0, out vec4 row1, out vec4 row2)
{
    row0 = vec4(0.0, 0.0, 0.0, 0.0);
    row1 = vec4(0.0, 0.0, 0.0, 0.0);
    row2 = vec4(0.0, 0.0, 0.0, 0.0);
}

// The matrix of a slot
void GUCEF_Skin_Fetch(in sampler2D palette, in float width, in float slot, out vec4 row0, out vec4 row1, out vec4 row2)
{
    int w = int(width + 0.5);
    int t = int(slot + 0.5) * 3;
    row0 = texelFetch(palette, ivec2(t % w, t / w), 0);
    t = t + 1;
    row1 = texelFetch(palette, ivec2(t % w, t / w), 0);
    t = t + 1;
    row2 = texelFetch(palette, ivec2(t % w, t / w), 0);
}

// Adds the four influences of a group: the handles and the weights of four bones; a slot with weight 0 is not read
void GUCEF_Skin_Accumulate(in sampler2D palette, in float width, in float base, in vec4 handles, in vec4 weights,
                           inout vec4 row0, inout vec4 row1, inout vec4 row2)
{
    if (base < 0.0)
        return;
    for (int i = 0; i < 4; ++i)
    {
        float weight = weights[i];
        if (weight > 0.0)
        {
            vec4 m0;
            vec4 m1;
            vec4 m2;
            GUCEF_Skin_Fetch(palette, width, base + handles[i], m0, m1, m2);
            row0 += weight * m0;
            row1 += weight * m1;
            row2 += weight * m2;
        }
    }
}

// The position in the space of the mesh, moved by the weighted matrix
void GUCEF_Skin_ApplyPosition(in float base, in vec4 row0, in vec4 row1, in vec4 row2, inout vec4 position)
{
    if (base < 0.0)
        return;
    vec4 p = vec4(position.xyz, 1.0);
    position = vec4(dot(row0, p), dot(row1, p), dot(row2, p), 1.0);
}

// A direction (the normal) moved by the 3x3 part of the weighted matrix, normalised
void GUCEF_Skin_ApplyNormal(in float base, in vec4 row0, in vec4 row1, in vec4 row2, inout vec3 normal)
{
    if (base < 0.0)
        return;
    vec3 n = vec3(dot(row0.xyz, normal), dot(row1.xyz, normal), dot(row2.xyz, normal));
    float len = length(n);
    if (len > 0.0)
        normal = n / len;
}

// The tangent: the direction moved as the normal, the handedness in w stays
void GUCEF_Skin_ApplyTangent(in float base, in vec4 row0, in vec4 row1, in vec4 row2, inout vec4 tangent)
{
    if (base < 0.0)
        return;
    vec3 t = vec3(dot(row0.xyz, tangent.xyz), dot(row1.xyz, tangent.xyz), dot(row2.xyz, tangent.xyz));
    float len = length(t);
    if (len > 0.0)
        tangent = vec4(t / len, tangent.w);
}
