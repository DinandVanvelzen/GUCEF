// The shader library of the impostors (sub render state GUCEF_Impostor, CImpostorSubRenderState). Every function here is a
// line for line copy of the engine neutral rules of CImpostorMath (frames, frame space, atlas layout, blend), which the
// baker follows and the tests use as the reference. Directions are in the space of the mesh, +Y up, from the centre
// towards the viewer. params: centre (xyz) and radius (w); frames: frames per side (x), mapping (y: 0 hemi-octahedral,
// 1 octahedral), alpha cutoff (z), atlas texels per unit of length (w). The program that the shader generator writes includes OgreUnifiedShader.h before
// its libraries.

float GUCEF_Impostor_FoldSign(in float v)
{
    return v < 0.0 ? -1.0 : 1.0;
}

// The unit direction of the grid point g ([-1, 1]^2)
vec3 GUCEF_Impostor_GridToDirection(in float mapping, in vec2 g)
{
    g = clamp(g, vec2_splat(-1.0), vec2_splat(1.0));
    if (mapping > 0.5)
    {
        // MATH::COctahedralEncoding with its z axis as +Y
        vec3 o = vec3(g.x, g.y, 1.0 - abs(g.x) - abs(g.y));
        if (o.z < 0.0)
            o.xy = vec2((1.0 - abs(g.y)) * GUCEF_Impostor_FoldSign(g.x), (1.0 - abs(g.x)) * GUCEF_Impostor_FoldSign(g.y));
        return normalize(vec3(o.x, o.z, o.y));
    }
    float px = 0.5 * (g.x + g.y);
    float pz = 0.5 * (g.x - g.y);
    return normalize(vec3(px, 1.0 - abs(px) - abs(pz), pz));
}

// The grid point of a direction (need not be normalised)
vec2 GUCEF_Impostor_DirectionToGrid(in float mapping, in vec3 d)
{
    if (mapping > 0.5)
    {
        float sum = abs(d.x) + abs(d.y) + abs(d.z);
        if (!(sum > 0.0))
            return vec2_splat(0.0);
        vec2 p = vec2(d.x, d.z) / sum;
        if (d.y < 0.0)
            p = vec2((1.0 - abs(p.y)) * GUCEF_Impostor_FoldSign(p.x), (1.0 - abs(p.x)) * GUCEF_Impostor_FoldSign(p.y));
        return clamp(p, vec2_splat(-1.0), vec2_splat(1.0));
    }
    float y = max(d.y, 0.0);
    float total = abs(d.x) + y + abs(d.z);
    if (!(total > 0.0))
        return vec2_splat(0.0);
    float px = d.x / total;
    float pz = d.z / total;
    return vec2(px + pz, px - pz);
}

vec3 GUCEF_Impostor_FrameDirection(in float mapping, in vec2 frame, in float framesPerSide)
{
    if (framesPerSide < 1.5)
        return GUCEF_Impostor_GridToDirection(mapping, vec2_splat(0.0));
    return GUCEF_Impostor_GridToDirection(mapping, 2.0 * frame / (framesPerSide - 1.0) - vec2_splat(1.0));
}

void GUCEF_Impostor_FrameBasis(in vec3 d, out vec3 right, out vec3 up)
{
    vec3 side = cross(vec3(0.0, 1.0, 0.0), d);
    if (length(side) < 1.0e-4)
        right = vec3(1.0, 0.0, 0.0);
    else
        right = normalize(side);
    up = cross(d, right);
}

// The three frames (xy, zw of f01 and xy of f2) and their weights for a view direction
void GUCEF_Impostor_SelectFrames(in vec4 frames, in vec3 viewDirection, out vec4 f01, out vec2 f2, out vec3 weight)
{
    if (frames.x < 1.5)
    {
        f01 = vec4_splat(0.0);
        f2 = vec2_splat(0.0);
        weight = vec3(1.0, 0.0, 0.0);
        return;
    }
    float last = frames.x - 1.0;
    vec2 c = clamp(0.5 * (GUCEF_Impostor_DirectionToGrid(frames.y, viewDirection) + vec2_splat(1.0)) * last, vec2_splat(0.0), vec2_splat(last));
    vec2 b = min(floor(c), vec2_splat(last - 1.0));
    vec2 f = c - b;
    if (f.x + f.y <= 1.0)
    {
        f01 = vec4(b, b.x + 1.0, b.y);
        f2 = vec2(b.x, b.y + 1.0);
        weight = vec3(1.0 - f.x - f.y, f.x, f.y);
    }
    else
    {
        f01 = vec4(b + vec2_splat(1.0), b.x + 1.0, b.y);
        f2 = vec2(b.x, b.y + 1.0);
        weight = vec3(f.x + f.y - 1.0, 1.0 - f.y, 1.0 - f.x);
    }
}

// The atlas coordinates of the point where the ray (point, ray) meets the plane of a frame; z is 1 when it lies in the
// frame, 0 when it does not
vec3 GUCEF_Impostor_FrameUV(in vec4 params, in vec4 frames, in vec2 frame, in vec3 pointOS, in vec3 ray)
{
    vec3 d = GUCEF_Impostor_FrameDirection(frames.y, frame, frames.x);
    float crossing = dot(ray, d);
    if (abs(crossing) < 1.0e-6 || !(params.w > 0.0))
        return vec3_splat(0.0);
    float along = dot(params.xyz - pointOS, d) / crossing;
    vec3 local = pointOS + ray * along - params.xyz;
    vec3 right;
    vec3 up;
    GUCEF_Impostor_FrameBasis(d, right, up);
    float s = 0.5 + dot(local, right) / (2.0 * params.w);
    float t = 0.5 + dot(local, up) / (2.0 * params.w);
    if (s < 0.0 || s > 1.0 || t < 0.0 || t > 1.0)
        return vec3_splat(0.0);
    float n = max(frames.x, 1.0);
    return vec3((frame.x + s) / n, (frame.y + 1.0 - t) / n, 1.0);
}

// The level of the atlases for the pixel, from the atlas texels it spans: frames.w is the number of atlas texels per unit of
// length. The frames of the last level have 16 texels per side, as CImpostorBaker::GetLevelCount() makes them: below that the
// frames would run into each other, also when a texture has more levels than it should. Without derivatives: the atlas
float GUCEF_Impostor_Level(in vec4 params, in vec4 frames, in vec3 pointOS)
{
#if defined(OGRE_FRAGMENT_SHADER) && (defined(OGRE_HLSL) || !defined(OGRE_GLSLES) || OGRE_GLSLES > 100)
    float texels = frames.w * max(length(dFdx(pointOS)), length(dFdy(pointOS)));
    float last = floor(log2(max(0.125 * frames.w * params.w, 1.0)) + 0.001);
    return clamp(log2(max(texels, 1.0)), 0.0, last);
#else
    return 0.0;
#endif
}

// The blended colour (rgb) and coverage (a) of the impostor seen along the ray from the camera through pointOS
void GUCEF_Impostor_Albedo(in sampler2D albedoAtlas, in vec4 params, in vec4 frames, in vec3 pointOS, in vec3 cameraOS, out vec4 colour)
{
    vec4 f01;
    vec2 f2;
    vec3 weight;
    GUCEF_Impostor_SelectFrames(frames, cameraOS - params.xyz, f01, f2, weight);
    vec3 ray = pointOS - cameraOS;
    vec3 uv0 = GUCEF_Impostor_FrameUV(params, frames, f01.xy, pointOS, ray);
    vec3 uv1 = GUCEF_Impostor_FrameUV(params, frames, f01.zw, pointOS, ray);
    vec3 uv2 = GUCEF_Impostor_FrameUV(params, frames, f2, pointOS, ray);
    float level = GUCEF_Impostor_Level(params, frames, pointOS);
    vec4 a0 = texture2DLod(albedoAtlas, uv0.xy, level);
    vec4 a1 = texture2DLod(albedoAtlas, uv1.xy, level);
    vec4 a2 = texture2DLod(albedoAtlas, uv2.xy, level);
    vec3 share = weight * vec3(uv0.z * a0.a, uv1.z * a1.a, uv2.z * a2.a);
    float coverage = share.x + share.y + share.z;
    vec3 sum = a0.rgb * share.x + a1.rgb * share.y + a2.rgb * share.z;
    colour = coverage > 0.0 ? vec4(sum / coverage, coverage) : vec4_splat(0.0);
}

// As GUCEF_Impostor_Albedo, with the blended unit normal in the space of the mesh
void GUCEF_Impostor_AlbedoNormal(in sampler2D albedoAtlas, in sampler2D normalAtlas, in vec4 params, in vec4 frames, in vec3 pointOS,
                                 in vec3 cameraOS, out vec4 colour, out vec3 normalOS)
{
    vec4 f01;
    vec2 f2;
    vec3 weight;
    GUCEF_Impostor_SelectFrames(frames, cameraOS - params.xyz, f01, f2, weight);
    vec3 ray = pointOS - cameraOS;
    vec3 uv0 = GUCEF_Impostor_FrameUV(params, frames, f01.xy, pointOS, ray);
    vec3 uv1 = GUCEF_Impostor_FrameUV(params, frames, f01.zw, pointOS, ray);
    vec3 uv2 = GUCEF_Impostor_FrameUV(params, frames, f2, pointOS, ray);
    float level = GUCEF_Impostor_Level(params, frames, pointOS);
    vec4 a0 = texture2DLod(albedoAtlas, uv0.xy, level);
    vec4 a1 = texture2DLod(albedoAtlas, uv1.xy, level);
    vec4 a2 = texture2DLod(albedoAtlas, uv2.xy, level);
    vec3 share = weight * vec3(uv0.z * a0.a, uv1.z * a1.a, uv2.z * a2.a);
    float coverage = share.x + share.y + share.z;
    vec3 sum = a0.rgb * share.x + a1.rgb * share.y + a2.rgb * share.z;
    colour = coverage > 0.0 ? vec4(sum / coverage, coverage) : vec4_splat(0.0);
    vec3 n = (2.0 * texture2DLod(normalAtlas, uv0.xy, level).rgb - vec3_splat(1.0)) * share.x +
             (2.0 * texture2DLod(normalAtlas, uv1.xy, level).rgb - vec3_splat(1.0)) * share.y +
             (2.0 * texture2DLod(normalAtlas, uv2.xy, level).rgb - vec3_splat(1.0)) * share.z;
    normalOS = dot(n, n) > 0.0 ? normalize(n) : normalize(cameraOS - params.xyz);
}

// The camera position in the space of the mesh: the inverse of the affine object to world matrix by its cofactors
vec3 GUCEF_Impostor_CameraToObject(in mat4 world, in vec3 cameraWorld)
{
    vec3 a = mul(world, vec4(1.0, 0.0, 0.0, 0.0)).xyz;
    vec3 b = mul(world, vec4(0.0, 1.0, 0.0, 0.0)).xyz;
    vec3 c = mul(world, vec4(0.0, 0.0, 1.0, 0.0)).xyz;
    vec3 v = cameraWorld - mul(world, vec4(0.0, 0.0, 0.0, 1.0)).xyz;
    vec3 bc = cross(b, c);
    float det = dot(a, bc);
    return vec3(dot(bc, v), dot(cross(c, a), v), dot(cross(a, b), v)) / det;
}

// The vertex of the camera facing square: uv of the quad mesh (u to the right, v = 0 at the top) -> the point in the
// space of the mesh, written to the object space position, and the camera position in the space of the mesh
void GUCEF_Impostor_Billboard(in mat4 world, in vec3 cameraWorld, in vec4 params, in vec2 uv, inout vec4 position,
                              out vec3 pointOS, out vec3 cameraOS)
{
    cameraOS = GUCEF_Impostor_CameraToObject(world, cameraWorld);
    vec3 toCamera = cameraOS - params.xyz;
    float dist = length(toCamera);
    vec3 d = dist > 0.0 ? toCamera / dist : vec3(0.0, 0.0, 1.0);
    float ratio = dist > 0.0 ? params.w / dist : 10.0;
    float halfSize = params.w / sqrt(max(1.0 - ratio * ratio, 1.0e-4));
    vec3 right;
    vec3 up;
    GUCEF_Impostor_FrameBasis(d, right, up);
    pointOS = params.xyz + right * ((2.0 * uv.x - 1.0) * halfSize) + up * ((1.0 - 2.0 * uv.y) * halfSize);
    position = vec4(pointOS, 1.0);
}

// The columns of the matrix that takes a normal in the space of the mesh to the view: the view times the cofactor
// matrix of the object to world matrix (its inverse transpose up to a positive factor)
void GUCEF_Impostor_NormalMatrix(in mat4 world, in mat4 view, out vec3 c0, out vec3 c1, out vec3 c2)
{
    vec3 a = mul(world, vec4(1.0, 0.0, 0.0, 0.0)).xyz;
    vec3 b = mul(world, vec4(0.0, 1.0, 0.0, 0.0)).xyz;
    vec3 c = mul(world, vec4(0.0, 0.0, 1.0, 0.0)).xyz;
    float s = dot(a, cross(b, c)) < 0.0 ? -1.0 : 1.0;
    c0 = mul(view, vec4(cross(b, c) * s, 0.0)).xyz;
    c1 = mul(view, vec4(cross(c, a) * s, 0.0)).xyz;
    c2 = mul(view, vec4(cross(a, b) * s, 0.0)).xyz;
}

void GUCEF_Impostor_ViewNormal(in vec3 normalOS, in vec3 c0, in vec3 c1, in vec3 c2, inout vec3 viewNormal)
{
    viewNormal = normalize(c0 * normalOS.x + c1 * normalOS.y + c2 * normalOS.z);
}

// The colour of the pass times the impostor colour and coverage; discards below the cutoff (frames.z > 0)
void GUCEF_Impostor_Apply(in vec4 colour, in vec4 frames, inout vec4 diffuse)
{
#ifdef OGRE_FRAGMENT_SHADER
    if (frames.z > 0.0 && colour.a < frames.z)
        discard;
#endif
    diffuse *= colour;
}
