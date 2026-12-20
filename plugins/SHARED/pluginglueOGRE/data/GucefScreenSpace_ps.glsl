OGRE_NATIVE_GLSL_VERSION_DIRECTIVE
// The passes of the screen space effects and of the froxel volumetric fog of the scene look (CScreenSpaceCompositor,
// CVolumetricFogCompositor), one source selected with GUCEF_SS_PASS. The textures hold the scene as the targets of the
// compositors store it: a texel row 0 is the top of the picture, the texture coordinate v runs down.
//
// Geometry of the camera: the view space looks down -z. depthParams holds ( P22, P23, a, b ) of the projection matrix of
// the camera and the mapping of the stored depth d to the normalised depth P of the projection ( P = a d + b ); the view
// depth of a texel is z = P23 / ( P + P22 ) metres (positive, in front of the camera); projXY holds ( P00, P11, P02, P12 ):
// the view x of a texel is ( oNdc x + P02 ) z / P00 and y ( oNdc y + P12 ) z / P11.
//
//  0 copy                     the scene as it is (the first compositor of the chain stores its depth, which later passes read)
//  1 ambient occlusion        ground truth ambient occlusion of Jimenez et al. 2016: visibility of the pixel in R, view depth in G
//  2 ambient occlusion blur   5 x 5 depth aware mean of the visibility
//  3 ambient occlusion apply  the scene colour times 1 - intensity ( 1 - visibility ^ power )
//  4 reflections              linear ray march against the depth, bisection refined
//  5 depth of field          thin lens circle of confusion, gather of the scene over a disk
//  6 motion blur             velocity from the previous view projection, the scene averaged along it
//  7 fog inject               the extinction and the in scattered light of every froxel (atlas of slices)
//  8 fog integrate            the front to back accumulation up to the start of every slice
//  9 fog composite            scene x transmittance + in scattered light, at the depth of the pixel
#include <OgreUnifiedShader.h>
#ifdef OGRE_GLSLES
// the distances and the noise need more than the medium precision that is the default there
precision highp float;
#endif

#ifndef GUCEF_SS_PASS
#define GUCEF_SS_PASS 0
#endif

#define GUCEF_SS_PI 3.14159265358979

SAMPLER2D(sceneTex, 0);
SAMPLER2D(depthTex, 1);
SAMPLER2D(auxTex, 2);
SAMPLER2D(auxTex2, 3);

OGRE_UNIFORMS(
uniform vec4 texSize;
uniform vec4 projXY;
uniform vec4 depthParams;
uniform vec4 effect0;
uniform vec4 effect1;
uniform vec4 effect2;
uniform mat4 reproject;
uniform vec4 fogGrid;
uniform vec4 fogScatter;
uniform vec4 fogAbsorb;
uniform vec4 fogAmbient;
uniform vec4 fogRange;
uniform vec4 cameraPosition;
uniform vec4 cameraAxes[3];
uniform vec4 lightPosition[32];
uniform vec4 lightColour[32];
uniform vec4 lightDirection[32];
uniform vec4 lightAtten[32];
uniform vec4 lightSpot[32];
)

// the view depth of the stored depth d, metres
float viewDepthOf(float d)
{
    return depthParams.y / (depthParams.z * d + depthParams.w + depthParams.x);
}

float viewDepthAt(vec2 uv)
{
    return viewDepthOf(texture2D(depthTex, uv).r);
}

// the view space position (z negative in front of the camera) of the texel uv at the view depth z
vec3 viewPositionOf(vec2 uv, float z)
{
    vec2 oNdc = vec2(2.0 * uv.x - 1.0, 1.0 - 2.0 * uv.y);
    return vec3((oNdc.x + projXY.z) * z / projXY.x, (oNdc.y + projXY.w) * z / projXY.y, -z);
}

vec3 viewPositionAt(vec2 uv)
{
    return viewPositionOf(uv, viewDepthAt(uv));
}

// the texture coordinate of a view space position
vec2 uvOfViewPosition(vec3 p)
{
    float z = -p.z;
    vec2 oNdc = vec2(projXY.x * p.x / z - projXY.z, projXY.y * p.y / z - projXY.w);
    return vec2(0.5 * oNdc.x + 0.5, 0.5 - 0.5 * oNdc.y);
}

// the normal of the surface at a texel rebuilt from the depth, facing the camera: on each axis the neighbour with the
// smaller depth step is taken, so that an edge does not bend the normal
vec3 viewNormalAt(vec2 uv, vec3 centre)
{
    vec2 d = texSize.zw;
    vec3 left = viewPositionAt(uv - vec2(d.x, 0.0));
    vec3 right = viewPositionAt(uv + vec2(d.x, 0.0));
    vec3 up = viewPositionAt(uv - vec2(0.0, d.y));
    vec3 down = viewPositionAt(uv + vec2(0.0, d.y));
    vec3 dx = abs(left.z - centre.z) < abs(right.z - centre.z) ? centre - left : right - centre;
    vec3 dy = abs(down.z - centre.z) < abs(up.z - centre.z) ? centre - down : up - centre;
    vec3 n = normalize(cross(dx, dy));
    return dot(n, centre) > 0.0 ? -n : n;
}

float interleavedGradientNoise(vec2 pixel)
{
    return fract(52.9829189 * fract(dot(pixel, vec2(0.06711056, 0.00583715))));
}

#if GUCEF_SS_PASS == 0
MAIN_PARAMETERS
IN(vec2 oUv0, TEXCOORD0)
MAIN_DECLARATION
{
    gl_FragColor = texture2D(sceneTex, oUv0);
}
#endif

#if GUCEF_SS_PASS == 1
// effect0: radius (metres), falloff range, slice count, step count; effect1: final power, 0, 0, 0
MAIN_PARAMETERS
IN(vec2 oUv0, TEXCOORD0)
MAIN_DECLARATION
{
    float d = texture2D(depthTex, oUv0).r;
    if(d >= 1.0)
    {
        gl_FragColor = vec4(1.0, 0.0, 0.0, 1.0);
        return;
    }
    float z = viewDepthOf(d);
    vec3 p = viewPositionOf(oUv0, z);
    vec3 n = viewNormalAt(oUv0, p);
    vec3 v = normalize(-p);
    float radius = effect0.x;
    float radiusPixels = radius * 0.5 * texSize.x * projXY.x / z;
    vec2 pixel = oUv0 * texSize.xy;
    float noiseSlice = interleavedGradientNoise(pixel);
    float noiseStep = interleavedGradientNoise(pixel + vec2(5.0, 3.0));
    float falloffFrom = radius * (1.0 - effect0.y);
    float falloffMul = -1.0 / max(radius - falloffFrom, 0.0001);
    float falloffAdd = radius / max(radius - falloffFrom, 0.0001);
    int sliceCount = int(effect0.z + 0.5);
    int stepCount = int(effect0.w + 0.5);
    float visibility = 0.0;
    for(int s = 0; s < 16; s++)
    {
        if(s >= sliceCount)
            break;
        float phi = (float(s) + noiseSlice) / float(sliceCount) * GUCEF_SS_PI;
        vec2 omega = vec2(cos(phi), -sin(phi));
        vec3 directionVec = vec3(cos(phi), sin(phi), 0.0);
        vec3 orthoDirectionVec = directionVec - dot(directionVec, v) * v;
        vec3 axisVec = normalize(cross(orthoDirectionVec, v));
        vec3 projectedNormal = n - axisVec * dot(n, axisVec);
        float projectedLength = length(projectedNormal);
        float signNorm = sign(dot(orthoDirectionVec, projectedNormal));
        float cosNorm = clamp(dot(projectedNormal, v) / max(projectedLength, 0.0001), 0.0, 1.0);
        float nAngle = signNorm * acos(cosNorm);
        float lowHorizonCos0 = cos(nAngle + GUCEF_SS_PI * 0.5);
        float lowHorizonCos1 = cos(nAngle - GUCEF_SS_PI * 0.5);
        float horizonCos0 = lowHorizonCos0;
        float horizonCos1 = lowHorizonCos1;
        for(int k = 0; k < 16; k++)
        {
            if(k >= stepCount)
                break;
            float t = (float(k) + noiseStep) / float(stepCount);
            vec2 offset = max(t * t * radiusPixels, float(k) + 1.0) * omega;
            vec2 uvA = (floor(pixel + offset) + 0.5) * texSize.zw;
            vec2 uvB = (floor(pixel - offset) + 0.5) * texSize.zw;
            if(uvA.x > 0.0 && uvA.x < 1.0 && uvA.y > 0.0 && uvA.y < 1.0)
            {
                vec3 delta = viewPositionAt(uvA) - p;
                float len = length(delta);
                float shc = dot(delta / max(len, 0.0001), v);
                shc = mix(lowHorizonCos0, shc, clamp(len * falloffMul + falloffAdd, 0.0, 1.0));
                horizonCos0 = max(horizonCos0, shc);
            }
            if(uvB.x > 0.0 && uvB.x < 1.0 && uvB.y > 0.0 && uvB.y < 1.0)
            {
                vec3 delta = viewPositionAt(uvB) - p;
                float len = length(delta);
                float shc = dot(delta / max(len, 0.0001), v);
                shc = mix(lowHorizonCos1, shc, clamp(len * falloffMul + falloffAdd, 0.0, 1.0));
                horizonCos1 = max(horizonCos1, shc);
            }
        }
        float h0 = -acos(clamp(horizonCos1, -1.0, 1.0));
        float h1 = acos(clamp(horizonCos0, -1.0, 1.0));
        h0 = nAngle + clamp(h0 - nAngle, -GUCEF_SS_PI * 0.5, GUCEF_SS_PI * 0.5);
        h1 = nAngle + clamp(h1 - nAngle, -GUCEF_SS_PI * 0.5, GUCEF_SS_PI * 0.5);
        float iarc0 = (cosNorm + 2.0 * h0 * sin(nAngle) - cos(2.0 * h0 - nAngle)) * 0.25;
        float iarc1 = (cosNorm + 2.0 * h1 * sin(nAngle) - cos(2.0 * h1 - nAngle)) * 0.25;
        visibility += projectedLength * (iarc0 + iarc1);
    }
    visibility = clamp(visibility / float(sliceCount), 0.0, 1.0);
    gl_FragColor = vec4(pow(visibility, effect1.x), z, 0.0, 1.0);
}
#endif

#if GUCEF_SS_PASS == 2
// the aoTex of the pass 1 in the unit 2; effect0.x: the depth tolerance of a neighbour, metres per metre of depth, effect0.y: absolute metres
MAIN_PARAMETERS
IN(vec2 oUv0, TEXCOORD0)
MAIN_DECLARATION
{
    vec4 centre = texture2D(auxTex, oUv0);
    if(centre.g <= 0.0)
    {
        gl_FragColor = centre;
        return;
    }
    float sum = 0.0;
    float weight = 0.0;
    for(int y = -2; y <= 2; y++)
    {
        for(int x = -2; x <= 2; x++)
        {
            vec4 s = texture2D(auxTex, oUv0 + vec2(float(x), float(y)) * texSize.zw);
            if(s.g > 0.0 && abs(s.g - centre.g) < effect0.x * centre.g + effect0.y)
            {
                sum += s.r;
                weight += 1.0;
            }
        }
    }
    gl_FragColor = vec4(sum / max(weight, 1.0), centre.g, 0.0, 1.0);
}
#endif

#if GUCEF_SS_PASS == 3
// effect0.x: the intensity
MAIN_PARAMETERS
IN(vec2 oUv0, TEXCOORD0)
MAIN_DECLARATION
{
    vec4 scene = texture2D(sceneTex, oUv0);
    float visibility = texture2D(auxTex, oUv0).r;
    gl_FragColor = vec4(scene.rgb * (1.0 - effect0.x * (1.0 - visibility)), scene.a);
}
#endif

#if GUCEF_SS_PASS == 4
// effect0: intensity, reflectance F0, maximum distance, thickness; effect1.x: steps
MAIN_PARAMETERS
IN(vec2 oUv0, TEXCOORD0)
MAIN_DECLARATION
{
    vec4 scene = texture2D(sceneTex, oUv0);
    float d = texture2D(depthTex, oUv0).r;
    if(d >= 1.0)
    {
        gl_FragColor = scene;
        return;
    }
    vec3 p = viewPositionOf(oUv0, viewDepthOf(d));
    vec3 n = viewNormalAt(oUv0, p);
    vec3 incident = normalize(p);
    vec3 r = reflect(incident, n);
    float nov = clamp(dot(n, -incident), 0.0, 1.0);
    float fresnel = effect0.y + (1.0 - effect0.y) * pow(1.0 - nov, 5.0);
    // the march goes along the ray of the reflection, as far as the near plane allows
    float marchLength = effect0.z;
    if(r.z > 0.0)
        marchLength = min(marchLength, (-0.001 - p.z) / r.z);
    int steps = int(effect1.x + 0.5);
    float previousT = 0.0;
    float previousDiff = -effect0.w;
    float hitT = -1.0;
    for(int i = 1; i <= 512; i++)
    {
        if(i > steps || marchLength <= 0.0)
            break;
        float t = float(i) / float(steps);
        vec3 q = p + r * (marchLength * t);
        vec2 uv = uvOfViewPosition(q);
        if(uv.x < 0.0 || uv.x > 1.0 || uv.y < 0.0 || uv.y > 1.0)
            break;
        float sceneDepth = viewDepthAt(uv);
        float diff = -q.z - sceneDepth;
        if(diff > 0.0 && diff < effect0.w)
        {
            float lo = previousT;
            float hi = t;
            for(int b = 0; b < 8; b++)
            {
                float mid = 0.5 * (lo + hi);
                vec3 m = p + r * (marchLength * mid);
                vec2 muv = uvOfViewPosition(m);
                if(-m.z - viewDepthAt(muv) > 0.0)
                    hi = mid;
                else
                    lo = mid;
            }
            hitT = hi;
            break;
        }
        previousT = t;
    }
    if(hitT < 0.0)
    {
        gl_FragColor = scene;
        return;
    }
    vec3 hit = p + r * (marchLength * hitT);
    vec3 reflected = texture2D(sceneTex, uvOfViewPosition(hit)).rgb;
    float share = clamp(effect0.x * fresnel, 0.0, 1.0);
    gl_FragColor = vec4(mix(scene.rgb, reflected, share), scene.a);
}
#endif

#if GUCEF_SS_PASS == 5
// effect0: focal length (mm), f number, focus distance (mm), pixels per millimetre of the sensor; effect1: largest radius (pixels), taps
float circleRadiusPixels(float z)
{
    float s2 = z * 1000.0;
    float s1 = effect0.z;
    float f = effect0.x;
    float c = (f / effect0.y) * f * abs(s2 - s1) / (s2 * (s1 - f));
    return min(0.5 * c * effect0.w, effect1.x);
}

MAIN_PARAMETERS
IN(vec2 oUv0, TEXCOORD0)
MAIN_DECLARATION
{
    vec4 scene = texture2D(sceneTex, oUv0);
    float d = texture2D(depthTex, oUv0).r;
    float zc = d >= 1.0 ? 1.0e6 : viewDepthOf(d);
    float rc = d >= 1.0 ? effect1.x : circleRadiusPixels(zc);
    int taps = int(effect1.y + 0.5);
    // the centre pixel stands for the area of a pixel
    float wc = 1.0 / (GUCEF_SS_PI * max(rc, 0.5) * max(rc, 0.5));
    vec3 sum = scene.rgb * wc;
    float weight = wc;
    for(int i = 0; i < 128; i++)
    {
        if(i >= taps)
            break;
        // the Vogel disk of the largest radius
        float rr = sqrt((float(i) + 0.5) / float(taps));
        float theta = float(i) * 2.39996322972865;
        vec2 offset = effect1.x * rr * vec2(cos(theta), sin(theta));
        vec2 uv = oUv0 + offset * texSize.zw;
        float ds = texture2D(depthTex, uv).r;
        float zs = ds >= 1.0 ? 1.0e6 : viewDepthOf(ds);
        float rs = ds >= 1.0 ? effect1.x : circleRadiusPixels(zs);
        // a surface behind the pixel cannot blur over it by more than the pixel is blurred itself
        if(zs > zc)
            rs = min(rs, rc);
        float cover = clamp(rs - length(offset) + 0.5, 0.0, 1.0);
        float w = cover / (GUCEF_SS_PI * max(rs, 0.5) * max(rs, 0.5));
        sum += texture2D(sceneTex, uv).rgb * w;
        weight += w;
    }
    gl_FragColor = vec4(sum / weight, scene.a);
}
#endif

#if GUCEF_SS_PASS == 6
// reproject: the clip space of this frame to the clip space of the previous frame; effect0: shutter fraction, samples, largest blur (pixels, 0: none)
MAIN_PARAMETERS
IN(vec2 oUv0, TEXCOORD0)
MAIN_DECLARATION
{
    vec4 scene = texture2D(sceneTex, oUv0);
    float d = texture2D(depthTex, oUv0).r;
    vec4 current = vec4(2.0 * oUv0.x - 1.0, 1.0 - 2.0 * oUv0.y, depthParams.z * d + depthParams.w, 1.0);
    vec4 previous = mul(reproject, current);
    vec2 previousNdc = previous.xy / previous.w;
    // from the position of the pixel in the previous frame to the position now, in texture coordinates (v runs down)
    vec2 velocity = vec2(current.x - previousNdc.x, -(current.y - previousNdc.y)) * 0.5;
    vec2 blur = velocity * effect0.x;
    float pixels = length(blur * texSize.xy);
    if(effect0.z > 0.0 && pixels > effect0.z)
        blur *= effect0.z / pixels;
    int samples = int(effect0.y + 0.5);
    vec3 sum = vec3(0.0, 0.0, 0.0);
    for(int i = 0; i < 128; i++)
    {
        if(i >= samples)
            break;
        float t = (float(i) + 0.5) / float(samples);
        sum += texture2D(sceneTex, oUv0 - blur * t).rgb;
    }
    gl_FragColor = vec4(sum / float(samples), scene.a);
}
#endif

#if GUCEF_SS_PASS >= 7
// ---- froxel volumetric fog ----
// fogGrid: width, height, depth of the grid, slices per row of the atlas; fogRange: start, range, gridDepth, 0; fogScatter: scattering rgb, g;
// fogAbsorb: absorption rgb, height falloff; fogAmbient: ambient radiance rgb (exposed), height; effect0.x: the number of lights
// cameraPosition: the world position of the camera; cameraAxes: the world right, up and forward axes of the camera
float sliceStartOf(float k)
{
    if(k < 0.5)
        return 0.0;
    return fogRange.x * pow(fogRange.y / fogRange.x, k / fogRange.z);
}

// the texture coordinate in the atlas of the slice k at the position ( ux, uy ) in 0..1 of the slice, kept inside the slice
vec2 atlasUv(float k, vec2 u)
{
    float rowSlices = fogGrid.w;
    vec2 inner = clamp(u, 0.5 / fogGrid.xy, 1.0 - 0.5 / fogGrid.xy);
    vec2 tile = vec2(mod(k, rowSlices), floor(k / rowSlices));
    vec2 tiles = vec2(rowSlices, ceil(fogGrid.z / rowSlices));
    return (tile + inner) / tiles;
}

// the length of the view ray of a texel for one metre of view depth
float rayScale(vec2 uv)
{
    vec2 oNdc = vec2(2.0 * uv.x - 1.0, 1.0 - 2.0 * uv.y);
    vec3 r = vec3((oNdc.x + projXY.z) / projXY.x, (oNdc.y + projXY.w) / projXY.y, -1.0);
    return length(r);
}
#endif

#if GUCEF_SS_PASS == 7
// effect0: lights, 0, 0, 0. The output: rgb the in scattered radiance per metre (scattering x phase x light), a the extinction per metre
float henyeyGreenstein(float cosTheta, float g)
{
    float g2 = g * g;
    return (1.0 - g2) / (4.0 * GUCEF_SS_PI * pow(max(1.0 + g2 - 2.0 * g * cosTheta, 0.0001), 1.5));
}

MAIN_PARAMETERS
IN(vec2 oUv0, TEXCOORD0)
MAIN_DECLARATION
{
    float rowSlices = fogGrid.w;
    vec2 tiles = vec2(rowSlices, ceil(fogGrid.z / rowSlices));
    vec2 scaled = oUv0 * tiles;
    vec2 tile = floor(scaled);
    float k = tile.y * rowSlices + tile.x;
    if(k >= fogGrid.z)
    {
        gl_FragColor = vec4(0.0, 0.0, 0.0, 0.0);
        return;
    }
    vec2 u = scaled - tile;
    // the position of the froxel centre: the middle of the slice along the view depth, at the ray of the cell centre
    float z0 = sliceStartOf(k);
    float z1 = sliceStartOf(k + 1.0);
    float zm = 0.5 * (z0 + z1);
    vec2 uvScreen = u;
    vec3 viewPos = viewPositionOf(uvScreen, zm);
    vec3 world = cameraPosition.xyz + cameraAxes[0].xyz * viewPos.x + cameraAxes[1].xyz * viewPos.y + cameraAxes[2].xyz * (-viewPos.z);
    float densityScale = 1.0;
    if(fogAbsorb.w > 0.0)
        densityScale = exp(-fogAbsorb.w * (world.y - fogAmbient.w));
    vec3 scatter = fogScatter.rgb * densityScale;
    vec3 extinction = scatter + fogAbsorb.rgb * densityScale;
    vec3 toCamera = normalize(cameraPosition.xyz - world);
    vec3 light = fogAmbient.rgb;
    int lights = int(effect0.x + 0.5);
    for(int i = 0; i < 32; i++)
    {
        if(i >= lights)
            break;
        vec3 toLight;
        float atten = 1.0;
        if(lightPosition[i].w < 0.5)
        {
            // directional: lightDirection is the direction the light shines in
            toLight = -lightDirection[i].xyz;
        }
        else
        {
            vec3 delta = lightPosition[i].xyz - world;
            float dist = length(delta);
            toLight = delta / max(dist, 0.0001);
            float range = lightAtten[i].x;
            float factor = dist / range;
            float factor4 = factor * factor * factor * factor;
            atten = (1.0 / (lightAtten[i].y + lightAtten[i].z * dist + lightAtten[i].w * dist * dist)) * clamp(1.0 - factor4 * factor4, 0.0, 1.0);
            if(lightPosition[i].w > 1.5)
            {
                float rho = dot(-lightDirection[i].xyz, toLight);
                atten *= pow(clamp((rho - lightSpot[i].y) / (lightSpot[i].x - lightSpot[i].y), 0.0, 1.0), lightSpot[i].z);
            }
        }
        // the phase function of the angle between the direction the light travels and the direction to the camera
        float cosTheta = dot(-toLight, toCamera);
        light += lightColour[i].rgb * atten * henyeyGreenstein(cosTheta, fogScatter.w);
    }
    // the in scattered radiance per metre of path; a is the density scale, the extinction per metre is a x ( scattering + absorption )
    gl_FragColor = vec4(scatter * light, densityScale);
}
#endif

#if GUCEF_SS_PASS == 8 || GUCEF_SS_PASS == 10
// 8: the in scattered radiance accumulated front to back from the camera to the start of the slice (Hillaire 2015: per slice
// L += T ( S - S exp( -sigma dz ) ) / sigma, T *= exp( -sigma dz ), exact for a medium that is constant over the slice); 10: the
// transmittance T to the start of the slice. The input is the inject atlas in auxTex.
MAIN_PARAMETERS
IN(vec2 oUv0, TEXCOORD0)
MAIN_DECLARATION
{
    float rowSlices = fogGrid.w;
    vec2 tiles = vec2(rowSlices, ceil(fogGrid.z / rowSlices));
    vec2 scaled = oUv0 * tiles;
    vec2 tile = floor(scaled);
    float k = tile.y * rowSlices + tile.x;
    vec2 u = scaled - tile;
    vec3 transmittance = vec3(1.0, 1.0, 1.0);
    vec3 radiance = vec3(0.0, 0.0, 0.0);
    float scale = rayScale(u);
    vec3 sigma = fogScatter.rgb + fogAbsorb.rgb;
    for(int j = 0; j < 256; j++)
    {
        if(float(j) >= k)
            break;
        float dz = (sliceStartOf(float(j) + 1.0) - sliceStartOf(float(j))) * scale;
        vec4 injected = texture2D(auxTex, atlasUv(float(j), u));
        vec3 st = max(injected.a * sigma, vec3(1.0e-6, 1.0e-6, 1.0e-6));
        vec3 stepT = exp(-st * dz);
        radiance += transmittance * (injected.rgb - injected.rgb * stepT) / st;
        transmittance *= stepT;
    }
#if GUCEF_SS_PASS == 8
    gl_FragColor = vec4(radiance, 1.0);
#else
    gl_FragColor = vec4(transmittance, 1.0);
#endif
}
#endif

#if GUCEF_SS_PASS == 9
// the scene, the depth, the radiance atlas (auxTex), the transmittance atlas (auxTex2) and the inject atlas (injectTex)
SAMPLER2D(injectTex, 4);

MAIN_PARAMETERS
IN(vec2 oUv0, TEXCOORD0)
MAIN_DECLARATION
{
    vec4 scene = texture2D(sceneTex, oUv0);
    float d = texture2D(depthTex, oUv0).r;
    float z = d >= 1.0 ? fogRange.y : min(viewDepthOf(d), fogRange.y);
    float k = 0.0;
    float first = sliceStartOf(1.0);
    if(z >= first)
        k = min(floor(fogRange.z * log(z / fogRange.x) / log(fogRange.y / fogRange.x)), fogRange.z - 1.0);
    vec2 uv = atlasUv(k, oUv0);
    vec3 radiance = texture2D(auxTex, uv).rgb;
    vec3 transmittance = texture2D(auxTex2, uv).rgb;
    vec4 injected = texture2D(injectTex, uv);
    vec3 st = max(injected.a * (fogScatter.rgb + fogAbsorb.rgb), vec3(1.0e-6, 1.0e-6, 1.0e-6));
    float dz = (z - sliceStartOf(k)) * rayScale(oUv0);
    vec3 stepT = exp(-st * dz);
    radiance += transmittance * (injected.rgb - injected.rgb * stepT) / st;
    transmittance *= stepT;
    gl_FragColor = vec4(scene.rgb * transmittance + radiance, scene.a);
}
#endif
