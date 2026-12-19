// Functions that the shader libraries of the GUCEF sub render states share. The program that the shader generator writes
// includes OgreUnifiedShader.h before its libraries: this library does not include it again (the header has no include
// guard). The functions use only what OgreUnifiedShader.h maps for every shader language (no mod: HLSL has fmod with
// another sign rule).

// A stable number in [0, 1) for a position, the same for every vertex of an instance when 'p' is its translation
float GUCEF_HashToUnit(in vec3 p)
{
    return fract(sin(dot(p, vec3(12.9898, 78.233, 37.719))) * 43758.5453);
}

// The threshold of the 2 by 2 ordered dither for a cell coordinate of 0 or 1 per axis: 0, 2, 3, 1 (x 0 y 0, x 1 y 0,
// x 0 y 1, x 1 y 1)
float GUCEF_Bayer2(in vec2 c)
{
    return 2.0 * abs(c.x - c.y) + c.y;
}

// The threshold of the 4 by 4 ordered dither (Bayer matrix) of a fragment: (k + 0.5) / 16 for the rank k (0..15) of the
// fragment in its 4 by 4 block of the screen, so a fragment is kept for an opacity a when the threshold is below a: a = 1
// keeps all, a = 0 none, a = 0.5 half of every block
float GUCEF_Bayer4(in vec2 fragCoord)
{
    vec2 p = floor(fragCoord - 4.0 * floor(fragCoord * 0.25));
    vec2 low = p - 2.0 * floor(p * 0.5);
    vec2 high = floor(p * 0.5);
    return (4.0 * GUCEF_Bayer2(low) + GUCEF_Bayer2(high) + 0.5) / 16.0;
}
