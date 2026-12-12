// The shader library of the clouds of the sky pass: the ray march of the volumetric layer and the 2D layer. The sub work
// package WS21e2 adds them; 'cloudCoverage' is the share of the sky that the layer hides.
#include <OgreUnifiedShader.h>

void GUCEF_applyClouds(in vec4 skyIn, in float cloudCoverage, in vec3 cloudColour, out vec4 skyOut)
{
    skyOut = vec4(mix(skyIn.rgb, cloudColour, saturate(cloudCoverage)), skyIn.a);
}
