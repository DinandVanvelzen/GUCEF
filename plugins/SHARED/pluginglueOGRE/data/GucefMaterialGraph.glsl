// The shader library of the material graph (MATERIAL::CMaterialGraph, ".gupmatgraph"): the functions behind the ops that
// CMaterialGraphCompiler turns into calls. Every function computes what CMaterialGraphEvaluator and
// CMaterialGraphIntrinsics compute on the CPU (the same formulas, Float32 arithmetic), so a graph gives the same numbers
// on both. The program that the shader generator writes includes OgreUnifiedShader.h before its libraries: this library
// does not include it again. The lattice hash of the noise works on unsigned integers: GLSL 1.30, GLSL ES 3.0 or HLSL 4.
// A function of a componentwise op exists for float, vec2, vec3 and vec4 (one line per width: a macro of several lines
// needs GLSL 4.20).

#ifdef OGRE_HLSL
#define GUCEF_MG_ATAN2(y, x) atan2(y, x)
#else
#define GUCEF_MG_ATAN2(y, x) atan(y, x)
#endif

#define GUCEF_MG_UNARY(NAME, EXPR) float NAME(in float a) { return EXPR; } vec2 NAME(in vec2 a) { return EXPR; } vec3 NAME(in vec3 a) { return EXPR; } vec4 NAME(in vec4 a) { return EXPR; }
#define GUCEF_MG_BINARY(NAME, EXPR) float NAME(in float a, in float b) { return EXPR; } vec2 NAME(in vec2 a, in vec2 b) { return EXPR; } vec3 NAME(in vec3 a, in vec3 b) { return EXPR; } vec4 NAME(in vec4 a, in vec4 b) { return EXPR; }
#define GUCEF_MG_TERNARY(NAME, EXPR) float NAME(in float a, in float b, in float c) { return EXPR; } vec2 NAME(in vec2 a, in vec2 b, in vec2 c) { return EXPR; } vec3 NAME(in vec3 a, in vec3 b, in vec3 c) { return EXPR; } vec4 NAME(in vec4 a, in vec4 b, in vec4 c) { return EXPR; }

// pow of max( x, 0 ); fmod as the C function (the sign of x); sqrt and rsqrt of max( x, 0 ); log of max( x, FLT_MIN )
GUCEF_MG_BINARY(GUCEF_MG_Pow, pow(max(a, 0.0), b))
GUCEF_MG_BINARY(GUCEF_MG_Fmod, a - b * trunc(a / b))
GUCEF_MG_BINARY(GUCEF_MG_Atan2, GUCEF_MG_ATAN2(a, b))
GUCEF_MG_UNARY(GUCEF_MG_Round, floor(a + 0.5))
GUCEF_MG_UNARY(GUCEF_MG_Frac, a - floor(a))
GUCEF_MG_UNARY(GUCEF_MG_Sqrt, sqrt(max(a, 0.0)))
GUCEF_MG_UNARY(GUCEF_MG_Rsqrt, 1.0 / sqrt(max(a, 0.0)))
GUCEF_MG_UNARY(GUCEF_MG_Log, log(max(a, 1.17549435e-38)))
GUCEF_MG_UNARY(GUCEF_MG_Log2, log2(max(a, 1.17549435e-38)))
GUCEF_MG_UNARY(GUCEF_MG_Asin, asin(clamp(a, -1.0, 1.0)))
GUCEF_MG_UNARY(GUCEF_MG_Acos, acos(clamp(a, -1.0, 1.0)))
GUCEF_MG_UNARY(GUCEF_MG_Saturate, min(max(a, 0.0), 1.0))
// clamp as max then min (no undefined result when min > max), lerp, remap
GUCEF_MG_TERNARY(GUCEF_MG_Clamp, min(max(a, b), c))
GUCEF_MG_TERNARY(GUCEF_MG_Lerp, a + (b - a) * c)

// the fade of an output of a decal from 'none' to its value
float GUCEF_MG_Fade(in float none, in float value, in float amount) { return none + (value - none) * amount; }
vec3 GUCEF_MG_Fade(in vec3 none, in vec3 value, in float amount) { return none + (value - none) * amount; }

float GUCEF_MG_SmoothStepScalar(in float e0, in float e1, in float x)
{
    if (e1 == e0)
        return x >= e0 ? 1.0 : 0.0;
    float t = min(max((x - e0) / (e1 - e0), 0.0), 1.0);
    return t * t * (3.0 - 2.0 * t);
}
float GUCEF_MG_SmoothStep(in float a, in float b, in float c) { return GUCEF_MG_SmoothStepScalar(a, b, c); }
vec2 GUCEF_MG_SmoothStep(in vec2 a, in vec2 b, in vec2 c) { return vec2(GUCEF_MG_SmoothStepScalar(a.x, b.x, c.x), GUCEF_MG_SmoothStepScalar(a.y, b.y, c.y)); }
vec3 GUCEF_MG_SmoothStep(in vec3 a, in vec3 b, in vec3 c) { return vec3(GUCEF_MG_SmoothStepScalar(a.x, b.x, c.x), GUCEF_MG_SmoothStepScalar(a.y, b.y, c.y), GUCEF_MG_SmoothStepScalar(a.z, b.z, c.z)); }
vec4 GUCEF_MG_SmoothStep(in vec4 a, in vec4 b, in vec4 c) { return vec4(GUCEF_MG_SmoothStepScalar(a.x, b.x, c.x), GUCEF_MG_SmoothStepScalar(a.y, b.y, c.y), GUCEF_MG_SmoothStepScalar(a.z, b.z, c.z), GUCEF_MG_SmoothStepScalar(a.w, b.w, c.w)); }

float GUCEF_MG_Remap(in float x, in float i0, in float i1, in float o0, in float o1) { return o0 + (x - i0) * (o1 - o0) / (i1 - i0); }
vec2 GUCEF_MG_Remap(in vec2 x, in vec2 i0, in vec2 i1, in vec2 o0, in vec2 o1) { return o0 + (x - i0) * (o1 - o0) / (i1 - i0); }
vec3 GUCEF_MG_Remap(in vec3 x, in vec3 i0, in vec3 i1, in vec3 o0, in vec3 o1) { return o0 + (x - i0) * (o1 - o0) / (i1 - i0); }
vec4 GUCEF_MG_Remap(in vec4 x, in vec4 i0, in vec4 i1, in vec4 o0, in vec4 o1) { return o0 + (x - i0) * (o1 - o0) / (i1 - i0); }

// 'if': the equal branch when |a - b| <= threshold, else the greater or the less branch
float GUCEF_MG_If(in float a, in float b, in float t, in float gt, in float eq, in float lt) { return abs(a - b) <= t ? eq : (a > b ? gt : lt); }
vec2 GUCEF_MG_If(in float a, in float b, in float t, in vec2 gt, in vec2 eq, in vec2 lt) { return abs(a - b) <= t ? eq : (a > b ? gt : lt); }
vec3 GUCEF_MG_If(in float a, in float b, in float t, in vec3 gt, in vec3 eq, in vec3 lt) { return abs(a - b) <= t ? eq : (a > b ? gt : lt); }
vec4 GUCEF_MG_If(in float a, in float b, in float t, in vec4 gt, in vec4 eq, in vec4 lt) { return abs(a - b) <= t ? eq : (a > b ? gt : lt); }

// normalize; a vector of length 0 stays 0
GUCEF_MG_UNARY(GUCEF_MG_Normalize, length(a) > 0.0 ? a / length(a) : a * 0.0)

// The offset of the rotation of 'position' about the axis through 'pivot' (the axis is normalised first) by 'angle' radians
vec3 GUCEF_MG_RotateAboutAxis(in vec3 axisIn, in float angle, in vec3 pivot, in vec3 position)
{
    vec3 axis = GUCEF_MG_Normalize(axisIn);
    vec3 rel = position - pivot;
    vec3 u = rel - axis * dot(axis, rel);
    vec3 w = cross(axis, u);
    return u * cos(angle) + w * sin(angle) - u;
}

// The offset of a vertex of a tree in the wind: CMaterialGraphIntrinsics::TreeWind() of gucefMATERIAL has the blocks and the formulas
float GUCEF_MG_TreeWindWave(in float cycles)
{
    float f = (cycles - floor(cycles)) * 6.283185307179586;
    return 0.7 * sin(f) + 0.3 * sin(f * 2.0 + 1.0);
}
vec3 GUCEF_MG_TreeWindTurn(in vec3 axis, in float angle, in vec3 pivot, in vec3 position)
{
    return position + GUCEF_MG_RotateAboutAxis(axis, min(max(angle, -1.5), 1.5), pivot, position);
}
float GUCEF_MG_TreeWindSwing(in vec4 swing, in float time)
{
    return swing.y + (1.0 - swing.y) * GUCEF_MG_TreeWindWave(swing.x * time + swing.z);
}
vec3 GUCEF_MG_TreeWind(in vec3 position, in vec3 normal, in vec4 wind, in float time, in vec4 trunk, in vec4 trunkSwing,
    in vec4 branch, in vec4 branchSwing, in vec4 twig, in vec4 twigSwing, in vec4 leaf, in vec4 air)
{
    float strength = max(wind.w, 0.0) * max(1.0 + air.z * GUCEF_MG_TreeWindWave(air.y * time), 0.0);
    if (air.x > 0.0)
        strength = air.x * (1.0 - exp(-strength / air.x));
    vec3 direction = GUCEF_MG_Normalize(wind.xyz);
    vec3 up = GUCEF_MG_Normalize(trunk.xyz);
    vec3 across = cross(up, direction);
    vec3 moved = position + normal * (leaf.x * strength * GUCEF_MG_TreeWindWave(leaf.y * time + leaf.z + leaf.w * dot(position, direction)));
    if (length(across) > 1e-5)
    {
        vec3 axis = GUCEF_MG_Normalize(across);
        moved = GUCEF_MG_TreeWindTurn(axis, twig.w * strength * GUCEF_MG_TreeWindSwing(twigSwing, time), twig.xyz, moved);
        moved = GUCEF_MG_TreeWindTurn(axis, branch.w * strength * GUCEF_MG_TreeWindSwing(branchSwing, time), branch.xyz, moved);
        float h = max(dot(moved, up) / length(trunk.xyz), 0.0);
        float bend = pow(h, trunkSwing.w > 0.0 ? trunkSwing.w : 2.0);
        moved = GUCEF_MG_TreeWindTurn(axis, trunk.w * strength * (1.0 - trunkSwing.y + trunkSwing.y * GUCEF_MG_TreeWindWave(trunkSwing.x * time + trunkSwing.z)) * bend, vec3(0.0, 0.0, 0.0), moved);
    }
    return moved - position;
}

// The conversions between the axes of the engine and those of the source of the graph: ax, ay and az are the axes of the
// source in engine axes (the columns of A); a position gets the scale (unitsPerMetre) as well
vec3 GUCEF_MG_ToSource(in vec3 p, in vec3 ax, in vec3 ay, in vec3 az, in float scale) { return vec3(dot(ax, p), dot(ay, p), dot(az, p)) * scale; }
vec3 GUCEF_MG_ToEngine(in vec3 s, in vec3 ax, in vec3 ay, in vec3 az, in float scale) { return (ax * s.x + ay * s.y + az * s.z) * scale; }
vec3 GUCEF_MG_BoundsToSource(in vec3 b, in vec3 ax, in vec3 ay, in vec3 az, in float scale) { return vec3(dot(abs(ax), b), dot(abs(ay), b), dot(abs(az), b)) * scale; }

// The 3x3 inverse of the evaluator (the matrix itself when it is singular)
mat3 GUCEF_MG_Inverse3(in mat3 m)
{
    vec3 c0 = mul(m, vec3(1.0, 0.0, 0.0));
    vec3 c1 = mul(m, vec3(0.0, 1.0, 0.0));
    vec3 c2 = mul(m, vec3(0.0, 0.0, 1.0));
    vec3 r0 = cross(c1, c2);
    vec3 r1 = cross(c2, c0);
    vec3 r2 = cross(c0, c1);
    float det = dot(c0, r0);
    if (abs(det) < 1e-20)
        return m;
    return mtxFromRows(r0 / det, r1 / det, r2 / det);
}

// The linear part of a 4x4 matrix
mat3 GUCEF_MG_Linear(in mat4 m)
{
    return mtxFromCols(mul(m, vec4(1.0, 0.0, 0.0, 0.0)).xyz, mul(m, vec4(0.0, 1.0, 0.0, 0.0)).xyz, mul(m, vec4(0.0, 0.0, 1.0, 0.0)).xyz);
}

// The 'transform' op in the space of the source, as CMaterialGraphEvaluator::EvaluateTransform. The frames: 0 tangent,
// 1 local, 2 world, 3 view, 4 camera, 5 instance. 'world' and 'view' are the matrices of the engine, 'camera' the camera
// position of the engine, t b n the tangent frame in the source, ax ay az the axes of the source, upm unitsPerMetre.
vec3 GUCEF_MG_Transform(in vec3 v, in float isPosition, in float from, in float to, in mat4 world, in mat4 view, in vec3 camera,
                        in vec3 t, in vec3 b, in vec3 n, in vec3 ax, in vec3 ay, in vec3 az, in float upm)
{
    mat3 L = GUCEF_MG_Linear(world);
    mat3 V = GUCEF_MG_Linear(view);
    // the matrices in the axes of the source: A^T L A, A^T t, V A
    mat3 Ls = mtxFromCols(GUCEF_MG_ToSource(mul(L, ax), ax, ay, az, 1.0), GUCEF_MG_ToSource(mul(L, ay), ax, ay, az, 1.0), GUCEF_MG_ToSource(mul(L, az), ax, ay, az, 1.0));
    vec3 ts = GUCEF_MG_ToSource(mul(world, vec4(0.0, 0.0, 0.0, 1.0)).xyz, ax, ay, az, 1.0) * upm;
    mat3 Vs = mtxFromCols(mul(V, ax), mul(V, ay), mul(V, az));
    vec3 vt = mul(view, vec4(0.0, 0.0, 0.0, 1.0)).xyz * upm;
    vec3 cs = GUCEF_MG_ToSource(camera, ax, ay, az, upm);
    float p = isPosition > 0.5 ? 1.0 : 0.0;

    vec3 w = v;
    if (from < 0.5)
        w = t * v.x + b * v.y + n * v.z;
    else if (from < 1.5 || from > 4.5)
        w = mul(Ls, v) + ts * p;
    else if (from > 2.5 && from < 3.5)
        w = mul(GUCEF_MG_Inverse3(Vs), v - vt * p);
    else if (from > 3.5 && p > 0.5)
        w = v + cs;

    vec3 o = w;
    if (to < 0.5)
        o = vec3(dot(w, t), dot(w, b), dot(w, n));
    else if (to < 1.5 || to > 4.5)
        o = mul(GUCEF_MG_Inverse3(Ls), w - ts * p);
    else if (to > 2.5 && to < 3.5)
        o = mul(Vs, w) + vt * p;
    else if (to > 3.5 && p > 0.5)
        o = w - cs;
    return o;
}

// The 3D PCG hash of Jarzynski and Olano
uvec3 GUCEF_MG_Pcg3d(in ivec3 c)
{
    uvec3 v = uvec3(uint(c.x), uint(c.y), uint(c.z)) * 1664525u + 1013904223u;
    v.x += v.y * v.z; v.y += v.z * v.x; v.z += v.x * v.y;
    v.x ^= v.x >> 16u; v.y ^= v.y >> 16u; v.z ^= v.z >> 16u;
    v.x += v.y * v.z; v.y += v.z * v.x; v.z += v.x * v.y;
    return v;
}

float GUCEF_MG_HashUnit(in uint h)
{
    return float(h >> 8u) * (1.0 / 16777216.0);
}

int GUCEF_MG_Wrap(in int i, in int period)
{
    if (period <= 0)
        return i;
    return i - period * int(floor(float(i) / float(period)));
}

ivec3 GUCEF_MG_WrapCell(in ivec3 c, in int period)
{
    return ivec3(GUCEF_MG_Wrap(c.x, period), GUCEF_MG_Wrap(c.y, period), GUCEF_MG_Wrap(c.z, period));
}

float GUCEF_MG_Fade(in float t, in bool quintic)
{
    return quintic ? t * t * t * (t * (t * 6.0 - 15.0) + 10.0) : t * t * (3.0 - 2.0 * t);
}

// One of the twelve edge gradients, or a unit vector over the sphere
vec3 GUCEF_MG_Gradient(in ivec3 c, in bool sphere)
{
    uvec3 h = GUCEF_MG_Pcg3d(c);
    if (!sphere)
    {
        uint k = h.x % 12u;
        if (k == 0u) return vec3(1.0, 1.0, 0.0);
        if (k == 1u) return vec3(-1.0, 1.0, 0.0);
        if (k == 2u) return vec3(1.0, -1.0, 0.0);
        if (k == 3u) return vec3(-1.0, -1.0, 0.0);
        if (k == 4u) return vec3(1.0, 0.0, 1.0);
        if (k == 5u) return vec3(-1.0, 0.0, 1.0);
        if (k == 6u) return vec3(1.0, 0.0, -1.0);
        if (k == 7u) return vec3(-1.0, 0.0, -1.0);
        if (k == 8u) return vec3(0.0, 1.0, 1.0);
        if (k == 9u) return vec3(0.0, -1.0, 1.0);
        if (k == 10u) return vec3(0.0, 1.0, -1.0);
        return vec3(0.0, -1.0, -1.0);
    }
    float z = GUCEF_MG_HashUnit(h.x) * 2.0 - 1.0;
    float phi = GUCEF_MG_HashUnit(h.y) * 2.0 * 3.14159265358979;
    float r = sqrt(1.0 - z * z);
    return vec3(r * cos(phi), r * sin(phi), z);
}

float GUCEF_MG_GradientNoise(in vec3 p, in bool sphere, in bool quintic, in int period)
{
    vec3 f = floor(p);
    ivec3 i = ivec3(int(f.x), int(f.y), int(f.z));
    vec3 x = p - f;
    vec3 u = vec3(GUCEF_MG_Fade(x.x, quintic), GUCEF_MG_Fade(x.y, quintic), GUCEF_MG_Fade(x.z, quintic));
    float corner[8];
    for (int c = 0; c < 8; ++c)
    {
        ivec3 d = ivec3(c - 2 * (c / 2), (c / 2) - 2 * (c / 4), c / 4);
        vec3 g = GUCEF_MG_Gradient(GUCEF_MG_WrapCell(i + d, period), sphere);
        corner[c] = dot(g, x - vec3(float(d.x), float(d.y), float(d.z)));
    }
    float x00 = mix(corner[0], corner[1], u.x), x10 = mix(corner[2], corner[3], u.x);
    float x01 = mix(corner[4], corner[5], u.x), x11 = mix(corner[6], corner[7], u.x);
    float r = mix(mix(x00, x10, u.y), mix(x01, x11, u.y), u.z);
    return clamp(r / (sphere ? 0.8660254 : 1.0), -1.0, 1.0);
}

float GUCEF_MG_ValueNoise(in vec3 p, in bool quintic, in int period)
{
    vec3 f = floor(p);
    ivec3 i = ivec3(int(f.x), int(f.y), int(f.z));
    vec3 x = p - f;
    vec3 u = vec3(GUCEF_MG_Fade(x.x, quintic), GUCEF_MG_Fade(x.y, quintic), GUCEF_MG_Fade(x.z, quintic));
    float corner[8];
    for (int c = 0; c < 8; ++c)
    {
        ivec3 d = ivec3(c - 2 * (c / 2), (c / 2) - 2 * (c / 4), c / 4);
        corner[c] = GUCEF_MG_HashUnit(GUCEF_MG_Pcg3d(GUCEF_MG_WrapCell(i + d, period)).x) * 2.0 - 1.0;
    }
    float x00 = mix(corner[0], corner[1], u.x), x10 = mix(corner[2], corner[3], u.x);
    float x01 = mix(corner[4], corner[5], u.x), x11 = mix(corner[6], corner[7], u.x);
    return mix(mix(x00, x10, u.y), mix(x01, x11, u.y), u.z);
}

float GUCEF_MG_VoronoiNoise(in vec3 p, in int period)
{
    vec3 f = floor(p);
    ivec3 i = ivec3(int(f.x), int(f.y), int(f.z));
    vec3 x = p - f;
    float best = 8.0;
    for (int dz = -1; dz <= 1; ++dz)
        for (int dy = -1; dy <= 1; ++dy)
            for (int dx = -1; dx <= 1; ++dx)
            {
                uvec3 h = GUCEF_MG_Pcg3d(GUCEF_MG_WrapCell(i + ivec3(dx, dy, dz), period));
                vec3 o = vec3(float(dx), float(dy), float(dz)) + vec3(GUCEF_MG_HashUnit(h.x), GUCEF_MG_HashUnit(h.y), GUCEF_MG_HashUnit(h.z)) - x;
                best = min(best, dot(o, o));
            }
    return 1.0 - 2.0 * min(max(sqrt(best), 0.0), 1.0);
}

float GUCEF_MG_SimplexNoise(in vec3 p)
{
    const float F3 = 1.0 / 3.0;
    const float G3 = 1.0 / 6.0;
    float s = (p.x + p.y + p.z) * F3;
    ivec3 i = ivec3(int(floor(p.x + s)), int(floor(p.y + s)), int(floor(p.z + s)));
    float t = float(i.x + i.y + i.z) * G3;
    vec3 x0 = p - (vec3(float(i.x), float(i.y), float(i.z)) - t);
    ivec3 i1, i2;
    if (x0.x >= x0.y)
    {
        if (x0.y >= x0.z)      { i1 = ivec3(1, 0, 0); i2 = ivec3(1, 1, 0); }
        else if (x0.x >= x0.z) { i1 = ivec3(1, 0, 0); i2 = ivec3(1, 0, 1); }
        else                   { i1 = ivec3(0, 0, 1); i2 = ivec3(1, 0, 1); }
    }
    else
    {
        if (x0.y < x0.z)       { i1 = ivec3(0, 0, 1); i2 = ivec3(0, 1, 1); }
        else if (x0.x < x0.z)  { i1 = ivec3(0, 1, 0); i2 = ivec3(0, 1, 1); }
        else                   { i1 = ivec3(0, 1, 0); i2 = ivec3(1, 1, 0); }
    }
    vec3 d[4];
    d[0] = x0;
    d[1] = x0 - vec3(float(i1.x), float(i1.y), float(i1.z)) + G3;
    d[2] = x0 - vec3(float(i2.x), float(i2.y), float(i2.z)) + 2.0 * G3;
    d[3] = x0 - 1.0 + 3.0 * G3;
    ivec3 o[4];
    o[0] = ivec3(0, 0, 0); o[1] = i1; o[2] = i2; o[3] = ivec3(1, 1, 1);
    float sum = 0.0;
    for (int c = 0; c < 4; ++c)
    {
        float a = 0.6 - dot(d[c], d[c]);
        if (a > 0.0)
        {
            vec3 g = GUCEF_MG_Gradient(i + o[c], false);
            a *= a;
            sum += a * a * dot(g, d[c]);
        }
    }
    return clamp(32.0 * sum, -1.0, 1.0);
}

// The 'noise' op: f.x function (0 simplex, 1 perlinGradient, 2 fastGradient, 3 gradient, 4 value, 5 voronoi), f.y quality,
// f.z levels, f.w turbulence (0 or 1); g.x scale, g.y outputMin, g.z outputMax, g.w levelScale; h.x tiling (0 or 1), h.y repeatSize
float GUCEF_MG_Noise(in vec3 position, in vec4 f, in vec4 g, in vec4 h)
{
    int function = int(f.x + 0.5);
    int levels = max(int(f.z + 0.5), 1);
    bool quintic = f.y > 0.5 && function != 2;
    bool turbulence = f.w > 0.5;
    int period = 0;
    if (h.x > 0.5 && h.y >= 1.0)
        period = int(h.y + 0.5);
    float sum = 0.0;
    float amplitude = 1.0;
    float amplitudeSum = 0.0;
    float frequency = g.x;
    for (int level = 0; level < levels; ++level)
    {
        vec3 p = position * frequency;
        float n = 0.0;
        if (function == 0) n = GUCEF_MG_SimplexNoise(p);
        else if (function == 1) n = GUCEF_MG_GradientNoise(p, true, quintic, period);
        else if (function == 2) n = GUCEF_MG_GradientNoise(p, false, false, period);
        else if (function == 3) n = GUCEF_MG_GradientNoise(p, false, quintic, period);
        else if (function == 4) n = GUCEF_MG_ValueNoise(p, quintic, period);
        else n = GUCEF_MG_VoronoiNoise(p, period);
        if (turbulence)
            n = abs(n);
        sum += n * amplitude;
        amplitudeSum += amplitude;
        amplitude *= 0.5;
        frequency *= g.w;
    }
    sum /= amplitudeSum;
    float t = turbulence ? sum : sum * 0.5 + 0.5;
    return g.y + t * (g.z - g.y);
}

// Unity Shader Graph noises (CMaterialGraphIntrinsics::UnityGradientNoise, UnitySimpleNoise, UnityVoronoi)
vec2 GUCEF_MG_UnityGradientDirection(in vec2 p)
{
    p = GUCEF_MG_Fmod(p, vec2(289.0, 289.0));
    float x = GUCEF_MG_Fmod((34.0 * p.x + 1.0) * p.x, 289.0) + p.y;
    x = GUCEF_MG_Fmod((34.0 * x + 1.0) * x, 289.0);
    x = GUCEF_MG_Frac(x / 41.0) * 2.0 - 1.0;
    vec2 d = vec2(x - floor(x + 0.5), abs(x) - 0.5);
    float l = length(d);
    return l > 0.0 ? d / l : d;
}

float GUCEF_MG_UnityGradientNoise(in vec2 uv, in float scale)
{
    vec2 p = uv * scale;
    vec2 ip = floor(p);
    vec2 fp = p - ip;
    float d00 = dot(GUCEF_MG_UnityGradientDirection(ip), fp);
    float d01 = dot(GUCEF_MG_UnityGradientDirection(ip + vec2(0.0, 1.0)), fp - vec2(0.0, 1.0));
    float d10 = dot(GUCEF_MG_UnityGradientDirection(ip + vec2(1.0, 0.0)), fp - vec2(1.0, 0.0));
    float d11 = dot(GUCEF_MG_UnityGradientDirection(ip + vec2(1.0, 1.0)), fp - vec2(1.0, 1.0));
    fp = fp * fp * fp * (fp * (fp * 6.0 - 15.0) + 10.0);
    return mix(mix(d00, d01, fp.y), mix(d10, d11, fp.y), fp.x) + 0.5;
}

float GUCEF_MG_UnityRandom(in vec2 uv)
{
    return GUCEF_MG_Frac(sin(uv.x * 12.9898 + uv.y * 78.233) * 43758.5453);
}

float GUCEF_MG_UnityValueNoise(in vec2 uv)
{
    vec2 i = floor(uv);
    vec2 f = GUCEF_MG_Frac(uv);
    f = f * f * (3.0 - 2.0 * f);
    float r0 = GUCEF_MG_UnityRandom(i);
    float r1 = GUCEF_MG_UnityRandom(i + vec2(1.0, 0.0));
    float r2 = GUCEF_MG_UnityRandom(i + vec2(0.0, 1.0));
    float r3 = GUCEF_MG_UnityRandom(i + vec2(1.0, 1.0));
    float bottom = (1.0 - f.x) * r0 + f.x * r1;
    float top = (1.0 - f.x) * r2 + f.x * r3;
    return (1.0 - f.y) * bottom + f.y * top;
}

float GUCEF_MG_UnitySimpleNoise(in vec2 uv, in float scale)
{
    float t = 0.0;
    float frequency = 1.0;
    float amplitude = 0.125;
    for (int i = 0; i < 3; ++i)
    {
        t += GUCEF_MG_UnityValueNoise(uv * scale / frequency) * amplitude;
        frequency *= 2.0;
        amplitude *= 2.0;
    }
    return t;
}

// The deterministic hash of the Unity noise nodes (Hash_Tchou_2_1 of the Core RP library; CMaterialGraphIntrinsics::UnityGradientNoiseDeterministic, UnitySimpleNoiseDeterministic)
float GUCEF_MG_UnityIntegerHash(in vec2 cell)
{
    uint x = uint(int(floor(cell.x + 0.5)));
    uint y = uint(int(floor(cell.y + 0.5)));
    y ^= 1103515245u;
    x += y;
    x *= y;
    x ^= x >> 5u;
    x *= 0x27d4eb2du;
    return float(x >> 8u) * (1.0 / 16777215.0);
}

vec2 GUCEF_MG_UnityIntegerGradientDirection(in vec2 cell)
{
    float x = GUCEF_MG_UnityIntegerHash(cell);
    return normalize(vec2(x - floor(x + 0.5), abs(x) - 0.5));
}

float GUCEF_MG_UnityGradientNoiseDeterministic(in vec2 uv, in float scale)
{
    vec2 p = uv * scale;
    vec2 ip = floor(p);
    vec2 fp = p - ip;
    float d00 = dot(GUCEF_MG_UnityIntegerGradientDirection(ip), fp);
    float d01 = dot(GUCEF_MG_UnityIntegerGradientDirection(ip + vec2(0.0, 1.0)), fp - vec2(0.0, 1.0));
    float d10 = dot(GUCEF_MG_UnityIntegerGradientDirection(ip + vec2(1.0, 0.0)), fp - vec2(1.0, 0.0));
    float d11 = dot(GUCEF_MG_UnityIntegerGradientDirection(ip + vec2(1.0, 1.0)), fp - vec2(1.0, 1.0));
    fp = fp * fp * fp * (fp * (fp * 6.0 - 15.0) + 10.0);
    return mix(mix(d00, d01, fp.y), mix(d10, d11, fp.y), fp.x) + 0.5;
}

float GUCEF_MG_UnityIntegerValueNoise(in vec2 uv)
{
    vec2 i = floor(uv);
    vec2 f = GUCEF_MG_Frac(uv);
    f = f * f * (3.0 - 2.0 * f);
    float r0 = GUCEF_MG_UnityIntegerHash(i);
    float r1 = GUCEF_MG_UnityIntegerHash(i + vec2(1.0, 0.0));
    float r2 = GUCEF_MG_UnityIntegerHash(i + vec2(0.0, 1.0));
    float r3 = GUCEF_MG_UnityIntegerHash(i + vec2(1.0, 1.0));
    float bottom = mix(r0, r1, f.x);
    float top = mix(r2, r3, f.x);
    return mix(bottom, top, f.y);
}

float GUCEF_MG_UnitySimpleNoiseDeterministic(in vec2 uv, in float scale)
{
    float t = 0.0;
    float frequency = 1.0;
    float amplitude = 0.125;
    for (int i = 0; i < 3; ++i)
    {
        t += GUCEF_MG_UnityIntegerValueNoise(uv * (scale / frequency)) * amplitude;
        frequency *= 2.0;
        amplitude *= 2.0;
    }
    return t;
}

vec2 GUCEF_MG_UnityVoronoi(in vec2 uv, in float angleOffset, in float cellDensity)
{
    vec2 p = uv * cellDensity;
    vec2 g = floor(p);
    vec2 f = p - g;
    float best = 8.0;
    vec2 result = vec2(8.0, 0.0);
    for (int y = -1; y <= 1; ++y)
        for (int x = -1; x <= 1; ++x)
        {
            vec2 c = vec2(float(x), float(y)) + g;
            float s0 = GUCEF_MG_Frac(sin(c.x * 15.27 + c.y * 99.41) * 46839.32);
            float s1 = GUCEF_MG_Frac(sin(c.x * 47.63 + c.y * 89.98) * 46839.32);
            vec2 o = vec2(sin(s1 * angleOffset) * 0.5 + 0.5, cos(s0 * angleOffset) * 0.5 + 0.5);
            float d = length(vec2(float(x), float(y)) + o - f);
            if (d < best)
            {
                best = d;
                result = vec2(d, o.x);
            }
        }
    return result;
}

// Black body colour (Krystek), linear sRGB at luminance 1
vec3 GUCEF_MG_BlackBody(in float kelvin)
{
    float T = clamp(kelvin, 1000.0, 15000.0);
    float u = (0.860117757 + 1.54118254e-4 * T + 1.28641212e-7 * T * T) / (1.0 + 8.42420235e-4 * T + 7.08145163e-7 * T * T);
    float v = (0.317398726 + 4.22806245e-5 * T + 4.20481691e-8 * T * T) / (1.0 - 2.89741816e-5 * T + 1.61456053e-7 * T * T);
    float d = 2.0 * u - 8.0 * v + 4.0;
    float x = 3.0 * u / d;
    float y = 2.0 * v / d;
    float X = x / y;
    float Z = (1.0 - x - y) / y;
    vec3 rgb = vec3(3.2404542 * X - 1.5371385 - 0.4985314 * Z, -0.9692660 * X + 1.8760108 + 0.0415560 * Z, 0.0556434 * X - 0.2040259 + 1.0572252 * Z);
    return max(rgb, 0.0);
}

float GUCEF_MG_SphereMaskScalar(in float distance, in float radius, in float hardness)
{
    return min(max((1.0 - distance / radius) / max(1.0 - hardness, 1e-5), 0.0), 1.0);
}
float GUCEF_MG_SphereMask(in float a, in float b, in float r, in float h) { return GUCEF_MG_SphereMaskScalar(abs(a - b), r, h); }
float GUCEF_MG_SphereMask(in vec2 a, in vec2 b, in float r, in float h) { return GUCEF_MG_SphereMaskScalar(distance(a, b), r, h); }
float GUCEF_MG_SphereMask(in vec3 a, in vec3 b, in float r, in float h) { return GUCEF_MG_SphereMaskScalar(distance(a, b), r, h); }
float GUCEF_MG_SphereMask(in vec4 a, in vec4 b, in float r, in float h) { return GUCEF_MG_SphereMaskScalar(distance(a, b), r, h); }

// Fresnel with a normal operand (the vertex stage has no pixel normal); 'view' is the camera vector
float GUCEF_MG_Fresnel(in float exponent, in float baseReflect, in vec3 normal, in vec3 view)
{
    float d = dot(GUCEF_MG_Normalize(normal), view);
    return baseReflect + (1.0 - baseReflect) * pow(1.0 - min(max(d, 0.0), 1.0), max(exponent, 0.0));
}

vec3 GUCEF_MG_HueShift(in vec3 rgb, in float turns)
{
    float angle = turns * 2.0 * 3.14159265358979;
    float c = cos(angle);
    float s = sin(angle);
    float k = 0.57735027;
    float d = k * (rgb.x + rgb.y + rgb.z);
    vec3 kx = k * vec3(rgb.z - rgb.y, rgb.x - rgb.z, rgb.y - rgb.x);
    return rgb * c + kx * s + k * d * (1.0 - c);
}

// Unity Colorspace Conversion: from and to are 0 rgb, 1 linear, 2 hsv
vec3 GUCEF_MG_ColourSpace(in vec3 cIn, in float from, in float to)
{
    vec3 c = cIn;
    if (abs(from - to) < 0.5)
        return c;
    if (from > 0.5 && from < 1.5)
    {
        vec3 lo = c * 12.92;
        vec3 hi = pow(max(abs(c), 1.192e-7), vec3(1.0 / 2.4, 1.0 / 2.4, 1.0 / 2.4)) * 1.055 - 0.055;
        c = vec3(c.x <= 0.0031308 ? lo.x : hi.x, c.y <= 0.0031308 ? lo.y : hi.y, c.z <= 0.0031308 ? lo.z : hi.z);
    }
    else if (from > 1.5)
    {
        vec3 K = vec3(1.0, 2.0 / 3.0, 1.0 / 3.0);
        vec3 P = abs(GUCEF_MG_Frac(c.xxx + K) * 6.0 - 3.0);
        c = c.z * mix(vec3(1.0, 1.0, 1.0), min(max(P - 1.0, 0.0), 1.0), c.y);
    }
    if (to > 0.5 && to < 1.5)
    {
        vec3 lo = c / 12.92;
        vec3 hi = pow(max(abs((c + 0.055) / 1.055), 1.192e-7), vec3(2.4, 2.4, 2.4));
        c = vec3(c.x <= 0.04045 ? lo.x : hi.x, c.y <= 0.04045 ? lo.y : hi.y, c.z <= 0.04045 ? lo.z : hi.z);
    }
    else if (to > 1.5)
    {
        bool gb = c.y >= c.z;
        vec4 P = gb ? vec4(c.y, c.z, 0.0, -1.0 / 3.0) : vec4(c.z, c.y, -1.0, 2.0 / 3.0);
        bool rp = c.x >= P.x;
        vec4 Q = rp ? vec4(c.x, P.y, P.z, P.x) : vec4(P.x, P.y, P.w, c.x);
        float D = Q.x - min(Q.w, Q.y);
        float E = 1e-10;
        c = vec3(abs(Q.z + (Q.w - Q.y) / (6.0 * D + E)), D / (Q.x + E), Q.x);
    }
    return c;
}

// The world position offset of a graph applied to the vertex: 'factor' is 0 beyond the wind disable distance
void GUCEF_MG_ApplyOffset(in vec3 offset, in float factor, inout vec4 worldPos)
{
    worldPos.xyz = worldPos.xyz + offset * factor;
}

// 1 within the wind disable distance (or without one), else 0
float GUCEF_MG_WindFactor(in vec3 pivot, in vec3 camera, in float disableDistance)
{
    return disableDistance > 0.0 ? step(distance(pivot, camera), disableDistance) : 1.0;
}

// The size in the world of the bounds of the object: |L| * size, L the linear part of the world matrix
vec3 GUCEF_MG_WorldBoundsSize(in mat4 world, in vec3 size)
{
    return abs(mul(world, vec4(size.x, 0.0, 0.0, 0.0)).xyz) + abs(mul(world, vec4(0.0, size.y, 0.0, 0.0)).xyz) + abs(mul(world, vec4(0.0, 0.0, size.z, 0.0)).xyz);
}

// The radius in the world of the bounding sphere: the radius times the largest scale of the world matrix
float GUCEF_MG_WorldRadius(in mat4 world, in float radius)
{
    vec3 sx = mul(world, vec4(1.0, 0.0, 0.0, 0.0)).xyz;
    vec3 sy = mul(world, vec4(0.0, 1.0, 0.0, 0.0)).xyz;
    vec3 sz = mul(world, vec4(0.0, 0.0, 1.0, 0.0)).xyz;
    return radius * sqrt(max(dot(sx, sx), max(dot(sy, sy), dot(sz, sz))));
}

// The bitangent of the tangent frame in the source: cross( n, t ), flipped for mirrored axes ('mirror' -1)
vec3 GUCEF_MG_Bitangent(in vec3 n, in vec3 t, in float mirror)
{
    return cross(GUCEF_MG_Normalize(n), GUCEF_MG_Normalize(t)) * mirror;
}

// sample2d and sampleCube with an explicit level (the vertex stage has no derivatives)
vec4 GUCEF_MG_Sample2dLevel(in sampler2D s, in vec2 uv, in float level)
{
#ifdef OGRE_HLSL
    return texture2DLod(s, uv, level);
#else
    return textureLod(s, uv, level);
#endif
}

vec4 GUCEF_MG_SampleCubeLevel(in samplerCube s, in vec3 direction, in float level)
{
#ifdef OGRE_HLSL
    return texCUBElod(s, vec4(direction, level));
#else
    return textureLod(s, direction, level);
#endif
}

// The texel of an sRGB texture as a linear colour: gamma 2.2, as ENABLE_LINEAR_COLOUR of the shader generator converts
// the texels of a texture unit without hardware gamma
vec4 GUCEF_MG_GammaToLinear(in vec4 texel) { return vec4(pow(max(texel.rgb, vec3_splat(0.0)), vec3_splat(2.2)), texel.a); }

// A direction through the linear part of a 4x4 matrix
vec3 GUCEF_MG_TransformDirection(in mat4 m, in vec3 v)
{
    return mul(m, vec4(v, 0.0)).xyz;
}

// The translation of a 4x4 matrix
vec3 GUCEF_MG_Translation(in mat4 m)
{
    return mul(m, vec4(0.0, 0.0, 0.0, 1.0)).xyz;
}

#ifdef OGRE_FRAGMENT_SHADER
// Sampling in the pixel stage: the mip level from the derivatives of the coordinate, with a bias, or from given derivatives
vec4 GUCEF_MG_Sample2d(in sampler2D s, in vec2 uv)
{
    return texture2D(s, uv);
}

vec4 GUCEF_MG_Sample2dBias(in sampler2D s, in vec2 uv, in float bias)
{
#ifdef OGRE_HLSL
    return tex2Dbias(s, vec4(uv, 0.0, bias));
#else
    return texture(s, uv, bias);
#endif
}

vec4 GUCEF_MG_Sample2dGrad(in sampler2D s, in vec2 uv, in vec2 dx, in vec2 dy)
{
#ifdef OGRE_HLSL
    return tex2Dgrad(s, uv, dx, dy);
#else
    return textureGrad(s, uv, dx, dy);
#endif
}

vec4 GUCEF_MG_SampleCube(in samplerCube s, in vec3 direction)
{
    return textureCube(s, direction);
}

vec4 GUCEF_MG_SampleCubeBias(in samplerCube s, in vec3 direction, in float bias)
{
#ifdef OGRE_HLSL
    return texCUBEbias(s, vec4(direction, bias));
#else
    return texture(s, direction, bias);
#endif
}

vec4 GUCEF_MG_SampleCubeGrad(in samplerCube s, in vec3 direction, in vec3 dx, in vec3 dy)
{
#ifdef OGRE_HLSL
    return texCUBEgrad(s, direction, dx, dy);
#else
    return textureGrad(s, direction, dx, dy);
#endif
}

// Parallax occlusion mapping: the ray of the view through a volume below the surface of the vertices, 'ratio' deep in the
// unit of the texture coordinates, meets the height of the texture ('channel' selects its component; 1 is the top). 'plane' is the height that
// lies in the surface. The frame of the surface is that of the vertices: the tangent and the sign of the bitangent in 'tangentWS'.
// xy: the texture coordinate of the point, z: the way from the surface to the point along the view ray, w: with 'hasShadow' the
// light of the direction 'light' that reaches the point, else 1. The ray takes from 'minSteps' (seen from above) to 'maxSteps' steps, the
// point lies between two of them where the line between their heights meets the ray
vec4 GUCEF_MG_Pom(in sampler2D s, in vec2 uv, in float ratio, in float minSteps, in float maxSteps, in float plane, in vec4 channel, in vec3 camera,
                  in vec3 position, in vec3 normalWS, in vec4 tangentWS, in vec3 light, in float hasShadow)
{
    vec4 result = vec4(uv, 0.0, 1.0);
    vec2 dx = dFdx(uv);
    vec2 dy = dFdy(uv);
    vec3 n = normalize(normalWS);
    vec3 t = GUCEF_MG_Normalize(tangentWS.xyz - n * dot(n, tangentWS.xyz));
    vec3 b = cross(n, t) * (tangentWS.w < 0.0 ? -1.0 : 1.0);
    vec3 v = GUCEF_MG_Normalize(camera - position);
    vec3 vt = vec3(dot(v, t), dot(v, b), dot(v, n));
    if (vt.z <= 1e-4)
        return result;
    int steps = int(maxSteps + (minSteps - maxSteps) * clamp(vt.z, 0.0, 1.0) + 0.5);
    steps = steps < 1 ? 1 : steps;
    vec2 direction = vt.xy * (-ratio / vt.z);
    float base = 1.0 - plane;
    float s0 = 0.0;
    float h0 = 0.0;
    float hit = 1.0;
    for (int i = 0; i <= steps; ++i)
    {
        float at = float(i) / float(steps);
        float h = dot(GUCEF_MG_Sample2dGrad(s, uv + direction * (at - base), dx, dy), channel);
        if (i > 0 && at >= 1.0 - h)
        {
            float d0 = s0 - (1.0 - h0);
            float d = d0 - (at - (1.0 - h));
            hit = s0 + (at - s0) * (abs(d) > 1e-8 ? d0 / d : 1.0);
            break;
        }
        s0 = at;
        h0 = h;
    }
    result.xy = uv + direction * (hit - base);
    result.z = (hit - base) * ratio / vt.z;
    if (hasShadow < 0.5)
        return result;
    vec3 l = GUCEF_MG_Normalize(light);
    l = vec3(dot(l, t), dot(l, b), dot(l, n));
    if (l.z <= 1e-4)
    {
        result.w = 0.0;
        return result;
    }
    float start = 1.0 - hit;
    float occlusion = 0.0;
    for (int j = 1; j <= steps; ++j)
    {
        float f = float(j) / float(steps);
        float rise = (1.0 - start) * f;
        float h = dot(GUCEF_MG_Sample2dGrad(s, result.xy + l.xy * (ratio * rise / l.z), dx, dy), channel);
        occlusion = max(occlusion, (h - (start + rise)) * (1.0 - f));
    }
    result.w = 1.0 - clamp(occlusion * 8.0, 0.0, 1.0);
    return result;
}
#endif

// The direction in which the surface mirrors the direction 'view' towards the camera
vec3 GUCEF_MG_ReflectionVector(in vec3 normal, in vec3 view)
{
    return normal * (2.0 * dot(normal, view)) - view;
}

// The rows of the linear part and translation of an object to world matrix (as the vertex program passes them on) as a matrix
mat4 GUCEF_MG_MatrixFromRows(in vec4 r0, in vec4 r1, in vec4 r2)
{
    return mtxFromRows(r0, r1, r2, vec4(0.0, 0.0, 0.0, 1.0));
}

// The rows of an object to world matrix, for the pixel stage
void GUCEF_MG_MatrixRows(in mat4 m, out vec4 r0, out vec4 r1, out vec4 r2)
{
    r0 = mul(vec4(1.0, 0.0, 0.0, 0.0), m);
    r1 = mul(vec4(0.0, 1.0, 0.0, 0.0), m);
    r2 = mul(vec4(0.0, 0.0, 1.0, 0.0), m);
}

// The normal of the surface in the world: the normal output in tangent space through the frame of the vertex (the
// bitangent is cross( normal, tangent ) times the handedness of the tangent), or the normal output in the world; a back
// face of a two sided material takes the other side (twoSided 1, sign -1 for a back face)
vec3 GUCEF_MG_SurfaceNormal(in vec3 normalOut, in vec3 normalWS, in vec4 tangentWS, in float isTangentSpace, in float twoSided, in float faceSign)
{
    vec3 n = normalize(normalWS);
    float flip = (twoSided > 0.5 && faceSign < 0.0) ? -1.0 : 1.0;
    if (isTangentSpace < 0.5)
        return normalize(normalOut) * flip;
    n = n * flip;
    vec3 t = tangentWS.xyz - n * dot(n, tangentWS.xyz);
    float tl = length(t);
    if (tl < 1e-6)
        return n;
    t = t / tl;
    vec3 b = cross(n, t) * (tangentWS.w < 0.0 ? -1.0 : 1.0) * flip;
    return normalize(t * normalOut.x + b * normalOut.y + n * normalOut.z);
}

// The frame of the anisotropy of the surface in the world, as Filament makes it: 'anisoT' the tangent output through the
// frame of the vertex of GUCEF_MG_SurfaceNormal (tangent space) or the world space tangent output, normalised;
// 'anisoB' = normalize(cross(n, anisoT)) with n the vertex normal of the side of the face (the geometric normal)
void GUCEF_MG_SurfaceAnisotropyFrame(in vec3 tangentOut, in vec3 normalWS, in vec4 tangentWS, in float isTangentSpace, in float twoSided, in float faceSign,
                                     out vec3 anisoT, out vec3 anisoB)
{
    float flip = (twoSided > 0.5 && faceSign < 0.0) ? -1.0 : 1.0;
    vec3 n = normalize(normalWS) * flip;
    anisoT = normalize(tangentOut);
    if (isTangentSpace > 0.5)
    {
        vec3 t = tangentWS.xyz - n * dot(n, tangentWS.xyz);
        float tl = length(t);
        if (tl < 1e-6)
        {
            // a vertex without a tangent has no frame: the world X axis (Y when the normal is near X) orthogonal to n
            vec3 axis = abs(n.x) < 0.9 ? vec3(1.0, 0.0, 0.0) : vec3(0.0, 1.0, 0.0);
            t = normalize(axis - n * dot(n, axis));
        }
        else
            t = t / tl;
        vec3 b = cross(n, t) * (tangentWS.w < 0.0 ? -1.0 : 1.0) * flip;
        anisoT = normalize(t * tangentOut.x + b * tangentOut.y + n * tangentOut.z);
    }
    anisoB = normalize(cross(n, anisoT));
}

// The normal scale of glTF (normalTexture.scale) on a tangent space normal: normalize(n * (scale, scale, 1))
vec3 GUCEF_MG_ScaleNormal(in vec3 normalOut, in float scale)
{
    return normalize(normalOut * vec3(scale, scale, 1.0));
}

// The surface outputs as colour for buffer views: 0 base colour, 1 metallic, 2 specular, 3 roughness, 4 emissive,
// 5 opacity, 6 opacity mask, 7 normal output, 8 ambient occlusion, 9 subsurface colour, 10 custom data 0, 11 anisotropy,
// 12 tangent output (t * 0.5 + 0.5), 13 clear coat, 14 clear coat roughness, 15 thickness, 16 the normal of the surface in
// the world (n * 0.5 + 0.5)
vec4 GUCEF_MG_SurfaceView(in float view, in vec3 baseColor, in float metallic, in float specular, in float roughness,
                          in vec3 emissive, in float opacity, in float opacityMask, in vec3 normalOut, in float ao, in vec3 subsurfaceColor,
                          in float customData0, in float anisotropy, in vec3 tangentOut, in float clearCoat, in float clearCoatRoughness,
                          in float thickness, in vec3 normalWS)
{
    if (view < 0.5) return vec4(baseColor, 1.0);
    if (view < 1.5) return vec4(vec3_splat(metallic), 1.0);
    if (view < 2.5) return vec4(vec3_splat(specular), 1.0);
    if (view < 3.5) return vec4(vec3_splat(roughness), 1.0);
    if (view < 4.5) return vec4(emissive, 1.0);
    if (view < 5.5) return vec4(vec3_splat(opacity), 1.0);
    if (view < 6.5) return vec4(vec3_splat(opacityMask), 1.0);
    if (view < 7.5) return vec4(normalOut * 0.5 + 0.5, 1.0);
    if (view < 8.5) return vec4(vec3_splat(ao), 1.0);
    if (view < 9.5) return vec4(subsurfaceColor, 1.0);
    if (view < 10.5) return vec4(vec3_splat(customData0), 1.0);
    if (view < 11.5) return vec4(vec3_splat(anisotropy), 1.0);
    if (view < 12.5) return vec4(tangentOut * 0.5 + 0.5, 1.0);
    if (view < 13.5) return vec4(vec3_splat(clearCoat), 1.0);
    if (view < 14.5) return vec4(vec3_splat(clearCoatRoughness), 1.0);
    if (view < 15.5) return vec4(vec3_splat(thickness), 1.0);
    return vec4(normalWS * 0.5 + 0.5, 1.0);
}

// The identity matrix times s
mat4 GUCEF_MG_IdentityMatrix(in float s)
{
    return mtxFromRows(vec4(s, 0.0, 0.0, 0.0), vec4(0.0, s, 0.0, 0.0), vec4(0.0, 0.0, s, 0.0), vec4(0.0, 0.0, 0.0, 1.0));
}

// The sign of the face of the pixel: 1 for a front face, -1 for a back face (as SGX_Flip_Backface_Normal of the shader
// generator reads the input of the face)
#ifdef OGRE_HLSL
float GUCEF_MG_FaceSign(in float triArea, in float targetFlipped)
{
#if OGRE_HLSL == 3
    triArea *= -1.0;
    triArea *= targetFlipped;
#endif
    return triArea < 0.0 ? -1.0 : 1.0;
}
#else
float GUCEF_MG_FaceSign(in bool frontFacing, in float targetFlipped)
{
    return frontFacing ? 1.0 : -1.0;
}
#endif

// The position of the pixel in the viewport, the origin at the lower left corner and y up whatever the flipping of the render
// target (a flipped render target, 'targetFlipped' -1, has the first row of the target at the top of the picture): the centre of
// the pixel in pixels ('isPixel' 1) or in 0 .. 1 of the viewport
vec2 GUCEF_MG_ScreenPosition(in vec4 fragCoord, in vec4 viewport, in float targetFlipped, in float isPixel)
{
    vec2 p = vec2(fragCoord.x, targetFlipped < 0.0 ? viewport.y - fragCoord.y : fragCoord.y);
    return isPixel > 0.5 ? p : p / viewport.xy;
}

// The thresholds of the Dither node of Shader Graph (Unity_Dither): index = ( x mod 4 ) * 4 + ( y mod 4 ) of the pixel x, y
float GUCEF_MG_DitherThreshold(in vec2 pixel)
{
    float x = floor(max(pixel.x, 0.0));
    float y = floor(max(pixel.y, 0.0));
    float index = (x - 4.0 * floor(x * 0.25)) * 4.0 + (y - 4.0 * floor(y * 0.25));
    float n;
    if (index < 8.0)
    {
        if (index < 4.0)
            n = index < 2.0 ? (index < 1.0 ? 1.0 : 9.0) : (index < 3.0 ? 3.0 : 11.0);
        else
            n = index < 6.0 ? (index < 5.0 ? 13.0 : 5.0) : (index < 7.0 ? 15.0 : 7.0);
    }
    else
    {
        if (index < 12.0)
            n = index < 10.0 ? (index < 9.0 ? 4.0 : 12.0) : (index < 11.0 ? 2.0 : 10.0);
        else
            n = index < 14.0 ? (index < 13.0 ? 16.0 : 8.0) : (index < 15.0 ? 14.0 : 6.0);
    }
    return n / 17.0;
}

float GUCEF_MG_Dither(in float v, in vec2 pixel) { return v - GUCEF_MG_DitherThreshold(pixel); }
vec2 GUCEF_MG_Dither(in vec2 v, in vec2 pixel) { return v - vec2_splat(GUCEF_MG_DitherThreshold(pixel)); }
vec3 GUCEF_MG_Dither(in vec3 v, in vec2 pixel) { return v - vec3_splat(GUCEF_MG_DitherThreshold(pixel)); }
vec4 GUCEF_MG_Dither(in vec4 v, in vec2 pixel) { return v - vec4_splat(GUCEF_MG_DitherThreshold(pixel)); }

#ifdef OGRE_FRAGMENT_SHADER
// The masked blend mode: the pixel is not drawn when the opacity mask is below the clip value
void GUCEF_MG_Clip(in float opacityMask, in float clipValue)
{
    if (opacityMask < clipValue)
        discard;
}
#endif

// ---- Scene textures (CSceneTextureCompositor) ----
// The depth of a point in the view, in metres along the view axis, scaled by 'unitsPerMetre' (pixelDepth)
float GUCEF_MG_PixelDepth(in vec3 worldPosition, in mat4 view, in float unitsPerMetre)
{
    return -mul(view, vec4(worldPosition, 1.0)).z * unitsPerMetre;
}

// The texture coordinate of a position in the viewport (the origin at the lower left corner, y up, 0 .. 1) in a target of the
// compositor, which stores the top row of the picture first
vec2 GUCEF_MG_SceneUv(in vec2 viewportUv)
{
    return vec2(viewportUv.x, 1.0 - viewportUv.y);
}

// The depth along the view axis, in metres, of the value of a depth buffer (0 .. 1 over the clip range of -1 .. 1 of the
// projection); the perspective and the orthographic projection of the render system of OpenGL
float GUCEF_MG_LinearDepth(in float stored, in mat4 projection)
{
    float ndc = stored * 2.0 - 1.0;
    if (projection[3][3] > 0.5)
        return -(ndc - projection[3][2]) / projection[2][2];
    return projection[3][2] / (ndc + projection[2][2]);
}

vec3 GUCEF_MG_ViewPosition(in vec3 worldPosition, in mat4 view)
{
    return mul(view, vec4(worldPosition, 1.0)).xyz;
}

// sceneDepth: the depth of the opaque scene at a position of the viewport, scaled by 'unitsPerMetre'
float GUCEF_MG_SceneDepth(in sampler2D depthTexture, in vec2 viewportUv, in mat4 projection, in float unitsPerMetre)
{
    return GUCEF_MG_LinearDepth(GUCEF_MG_Sample2dLevel(depthTexture, GUCEF_MG_SceneUv(viewportUv), 0.0).r, projection) * unitsPerMetre;
}

// sceneColor: the colour of the opaque scene at a position of the viewport, in the colour space of the shading of the
// program: a program that gamma encodes its output (USE_LINEAR_COLOURS without TARGET_CONSUMES_LINEAR, the transfer of the
// post process stage) draws into a target that holds encoded colours, so the scene colour is made linear for that transfer.
// The scene is drawn with the exposure of the scene look; 'exposure' is that factor, 1 for a program that does not apply it
// to its own colour (the refraction composes the exposed scene) and the exposure for a graph that reads the scene as a value,
// which the exposure of the program multiplies again
vec3 GUCEF_MG_SceneColour(in sampler2D colourTexture, in vec2 viewportUv, in float exposure)
{
    vec3 colour = GUCEF_MG_Sample2dLevel(colourTexture, GUCEF_MG_SceneUv(viewportUv), 0.0).rgb;
#if defined(USE_LINEAR_COLOURS) && !defined(TARGET_CONSUMES_LINEAR)
    colour = pow(max(colour, vec3_splat(0.0)), vec3_splat(2.2));
#endif
    return colour / max(exposure, 1.0e-30);
}

// depthFade: opacity * saturate( ( sceneDepth - pixelDepth ) / distance ), all depths in the unit of the graph
float GUCEF_MG_DepthFade(in float opacity, in float distance, in float sceneDepth, in float pixelDepth)
{
    return clamp((sceneDepth - pixelDepth) / max(distance, 1e-5), 0.0, 1.0) * opacity;
}

// The position in the viewport (y up, 0 .. 1) that a point of the surface shows of the opaque scene behind it when the
// surface is a boundary to a medium of the index of refraction 'ior' (air outside, index 1): the view ray refracts at the
// normal (Snell's law) and the refracted ray is followed to the depth of the opaque scene at the position of the point without
// refraction. 'viewPosition' and 'viewNormal' are in the view space (the camera looks down -Z), the normal faces the
// camera. Without a refracted ray (an index of 1 or below, total internal reflection, a ray that does not go into the
// depth) the position of the point itself. The projection matrix of a flipped render target ('targetFlipped' -1) has the y axis
// turned over: the result is y up in every case.
vec2 GUCEF_MG_ProjectToViewport(in vec3 viewPosition, in mat4 projection, in float targetFlipped)
{
    vec4 clip = mul(projection, vec4(viewPosition, 1.0));
    vec2 p = clip.xy / clip.w * 0.5 + 0.5;
    return vec2(p.x, targetFlipped < 0.0 ? 1.0 - p.y : p.y);
}

vec2 GUCEF_MG_RefractedUv(in vec3 viewPosition, in vec3 viewNormal, in float ior, in float sceneDepthMetres, in mat4 projection, in float targetFlipped)
{
    vec2 own = GUCEF_MG_ProjectToViewport(viewPosition, projection, targetFlipped);
    if (ior <= 1.0)
        return own;
    vec3 incident = normalize(viewPosition);
    vec3 faced = normalize(dot(viewNormal, incident) < 0.0 ? viewNormal : -viewNormal);
    vec3 refracted = refract(incident, faced, 1.0 / ior);
    float along = -refracted.z;
    if (dot(refracted, refracted) < 0.5 || along <= 1e-4)
        return own;
    float t = (sceneDepthMetres + viewPosition.z) / along;
    if (t < 0.0)
        return own;
    return GUCEF_MG_ProjectToViewport(viewPosition + refracted * t, projection, targetFlipped);
}

// The colour of a surface with a refraction: the lit colour over the refracted opaque scene by the opacity
vec4 GUCEF_MG_Refraction(in vec4 lit, in vec3 sceneColour)
{
    return vec4(mix(sceneColour, lit.rgb, lit.a), 1.0);
}

// The view position (the camera looks down -Z) of the opaque scene at a position of the viewport (y up, 0 .. 1) of the depth 'z' in metres
vec3 GUCEF_MG_SceneViewPositionOf(in vec2 viewportUv, in float z, in mat4 projection, in float targetFlipped)
{
    vec2 ndc = viewportUv * 2.0 - 1.0;
    ndc.y = targetFlipped < 0.0 ? -ndc.y : ndc.y;
    float w = projection[3][3] > 0.5 ? 1.0 : z;
    return vec3((ndc.x * w + projection[2][0] * z - projection[3][0]) / projection[0][0], (ndc.y * w + projection[2][1] * z - projection[3][1]) / projection[1][1], -z);
}

vec3 GUCEF_MG_SceneViewPosition(in sampler2D depthTexture, in vec2 viewportUv, in mat4 projection, in float targetFlipped)
{
    return GUCEF_MG_SceneViewPositionOf(viewportUv, GUCEF_MG_SceneDepth(depthTexture, viewportUv, projection, 1.0), projection, targetFlipped);
}

// The normal of the opaque scene in the view space from the depth, towards the camera: on each axis the neighbour with the smaller step of the depth
// counts, so that an edge does not bend the normal
vec3 GUCEF_MG_SceneViewNormal(in sampler2D depthTexture, in vec2 at, in vec3 centre, in mat4 projection, in vec2 size, in float targetFlipped)
{
    vec2 d = 1.0 / size;
    vec3 left = GUCEF_MG_SceneViewPosition(depthTexture, at - vec2(d.x, 0.0), projection, targetFlipped);
    vec3 right = GUCEF_MG_SceneViewPosition(depthTexture, at + vec2(d.x, 0.0), projection, targetFlipped);
    vec3 down = GUCEF_MG_SceneViewPosition(depthTexture, at - vec2(0.0, d.y), projection, targetFlipped);
    vec3 up = GUCEF_MG_SceneViewPosition(depthTexture, at + vec2(0.0, d.y), projection, targetFlipped);
    vec3 dx = abs(left.z - centre.z) < abs(right.z - centre.z) ? centre - left : right - centre;
    vec3 dy = abs(down.z - centre.z) < abs(up.z - centre.z) ? centre - down : up - centre;
    vec3 n = GUCEF_MG_Normalize(cross(dx, dy));
    vec3 view = projection[3][3] > 0.5 ? vec3(0.0, 0.0, -1.0) : centre;
    return dot(n, view) > 0.0 ? -n : n;
}

// The normal of the opaque scene in the world; where nothing is drawn the direction towards the camera
vec3 GUCEF_MG_SceneNormal(in sampler2D depthTexture, in vec2 viewportUv, in mat4 projection, in vec4 viewport, in float targetFlipped, in mat4 inverseView)
{
    vec2 at = (floor(viewportUv * viewport.xy) + 0.5) / viewport.xy;
    vec3 n = vec3(0.0, 0.0, 1.0);
    if (GUCEF_MG_Sample2dLevel(depthTexture, GUCEF_MG_SceneUv(at), 0.0).r < 1.0)
        n = GUCEF_MG_SceneViewNormal(depthTexture, at, GUCEF_MG_SceneViewPosition(depthTexture, at, projection, targetFlipped), projection, viewport.xy, targetFlipped);
    return GUCEF_MG_Normalize(mul(inverseView, vec4(n, 0.0)).xyz);
}

// The ambient occlusion of the opaque scene: the visibility of the pass "ambient occlusion" of GucefScreenSpace_ps.glsl with 3 slices of 4 steps, without its
// blur, as that effect darkens the picture. 'settings': the radius in metres, the share of it over which a sample fades out, the exponent
// on the visibility and the intensity; an intensity of 0 gives 1
float GUCEF_MG_SceneOcclusion(in sampler2D depthTexture, in vec2 viewportUv, in mat4 projection, in vec4 viewport, in float targetFlipped, in vec4 settings)
{
    vec2 size = viewport.xy;
    vec2 pixel = floor(viewportUv * size) + 0.5;
    vec2 at = pixel / size;
    if (settings.w <= 0.0 || GUCEF_MG_Sample2dLevel(depthTexture, GUCEF_MG_SceneUv(at), 0.0).r >= 1.0)
        return 1.0;
    const float halfPi = 1.57079632679490;
    vec3 p = GUCEF_MG_SceneViewPosition(depthTexture, at, projection, targetFlipped);
    vec3 n = GUCEF_MG_SceneViewNormal(depthTexture, at, p, projection, size, targetFlipped);
    vec3 v = projection[3][3] > 0.5 ? vec3(0.0, 0.0, 1.0) : normalize(-p);
    float radiusPixels = settings.x * 0.5 * size.x * abs(projection[0][0]) / (projection[3][3] > 0.5 ? 1.0 : -p.z);
    float noise = fract(52.9829189 * fract(dot(pixel, vec2(0.06711056, 0.00583715))));
    float noiseStep = fract(52.9829189 * fract(dot(pixel + vec2(5.0, 3.0), vec2(0.06711056, 0.00583715))));
    float fade = max(settings.x * settings.y, 0.0001);
    float visibility = 0.0;
    for (int slice = 0; slice < 3; ++slice)
    {
        float phi = (float(slice) + noise) / 3.0 * 2.0 * halfPi;
        vec2 omega = vec2(cos(phi), sin(phi));
        vec3 along = vec3(omega, 0.0) - dot(vec3(omega, 0.0), v) * v;
        vec3 axis = normalize(cross(along, v));
        vec3 projected = n - axis * dot(n, axis);
        float projectedLength = length(projected);
        float cosNormal = clamp(dot(projected, v) / max(projectedLength, 0.0001), 0.0, 1.0);
        float normalAngle = sign(dot(along, projected)) * acos(cosNormal);
        vec2 lowest = vec2(cos(normalAngle + halfPi), cos(normalAngle - halfPi));
        vec2 horizon = lowest;
        for (int k = 0; k < 4; ++k)
        {
            float t = (float(k) + noiseStep) / 4.0;
            vec2 offset = max(t * t * radiusPixels, float(k) + 1.0) * omega;
            for (int side = 0; side < 2; ++side)
            {
                vec2 there = (floor(side < 1 ? pixel + offset : pixel - offset) + 0.5) / size;
                if (there.x <= 0.0 || there.x >= 1.0 || there.y <= 0.0 || there.y >= 1.0)
                    continue;
                vec3 delta = GUCEF_MG_SceneViewPosition(depthTexture, there, projection, targetFlipped) - p;
                float far = length(delta);
                float share = clamp((settings.x - far) / fade, 0.0, 1.0);
                float cosine = dot(delta / max(far, 0.0001), v);
                if (side < 1)
                    horizon.x = max(horizon.x, mix(lowest.x, cosine, share));
                else
                    horizon.y = max(horizon.y, mix(lowest.y, cosine, share));
            }
        }
        float h0 = normalAngle + clamp(-acos(clamp(horizon.y, -1.0, 1.0)) - normalAngle, -halfPi, halfPi);
        float h1 = normalAngle + clamp(acos(clamp(horizon.x, -1.0, 1.0)) - normalAngle, -halfPi, halfPi);
        visibility += projectedLength * (2.0 * cosNormal + 2.0 * (h0 + h1) * sin(normalAngle) - cos(2.0 * h0 - normalAngle) - cos(2.0 * h1 - normalAngle)) * 0.25;
    }
    visibility = pow(clamp(visibility / 3.0, 0.0, 1.0), settings.z);
    return 1.0 - clamp(settings.w, 0.0, 1.0) * (1.0 - visibility);
}
