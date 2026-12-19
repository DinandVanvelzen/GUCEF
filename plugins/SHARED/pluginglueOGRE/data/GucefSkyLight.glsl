// The shader library of the sub render state GucefSkyAmbient (CSkyAmbientSubRenderState): the diffuse light of the sky
// per surface normal. The irradiance of the sky divided by pi (the spherical harmonics up to band 2 of the sky light
// capture convolved with the cosine lobe, gucefMATH CSphericalHarmonicsL2::EvaluateIrradiance) is a quadratic
// polynomial of the world normal n:
//   E( n ) = A + Bx x + By y + Bz z + Cxy x y + Cyz y z + Czz z z + Czx z x + D ( x x - y y )
// with per colour channel shAr/shAg/shAb = ( Bx, By, Bz, A ) and shBr/shBg/shBb = ( Cxy, Cyz, Czz, Czx ), shC = ( D red,
// D green, D blue, 0 ): the constants of the shared parameter set GucefSceneLook. A uniform sky of radiance L gives L.
// The ringing of the truncated series can make the polynomial negative for skies with a sharp edge: those directions
// get no light. The program that the shader generator writes includes OgreUnifiedShader.h before its libraries: this
// library does not include it again (the header has no include guard).

vec3 GUCEF_skyIrradiance(in vec3 n, in vec4 shAr, in vec4 shAg, in vec4 shAb, in vec4 shBr, in vec4 shBg, in vec4 shBb, in vec4 shC)
{
    vec4 linear = vec4(n, 1.0);
    vec4 quadratic = vec4(n.x * n.y, n.y * n.z, n.z * n.z, n.z * n.x);
    vec3 e;
    e.r = dot(shAr, linear) + dot(shBr, quadratic);
    e.g = dot(shAg, linear) + dot(shBg, quadratic);
    e.b = dot(shAb, linear) + dot(shBb, quadratic);
    e += shC.rgb * (n.x * n.x - n.y * n.y);
    return max(e, vec3(0.0, 0.0, 0.0));
}

// The world normal from the normal in view space
void GUCEF_skyWorldNormal(in vec3 viewNormal, in mat4 invView, out vec3 worldNormal)
{
    worldNormal = normalize(mul(invView, vec4(viewNormal, 0.0)).xyz);
}

// The fixed function lighting: the sky light times the ambient colour of the material (or of the vertex when the pass
// tracks the vertex colour as its ambient colour) is added to the lit colour, as the ambient light of the scene is
void GUCEF_addSkyAmbient(in vec3 worldNormal, in vec4 ambientColour, in vec4 shAr, in vec4 shAg, in vec4 shAb, in vec4 shBr,
                         in vec4 shBg, in vec4 shBb, in vec4 shC, inout vec4 colour)
{
    colour.rgb += ambientColour.rgb * GUCEF_skyIrradiance(worldNormal, shAr, shAg, shAb, shBr, shBg, shBb, shC);
}
