// The shader library of the sub render state GucefTwoSided (CTwoSidedSubRenderState): the normal of a back face turned to the
// side that is seen. The input of the face is read as SGX_Flip_Backface_Normal of the shader generator reads it: a bool in GLSL and
// GLSL ES, the signed area of the triangle in HLSL, whose sign depends on the flipping of the render target in shader model 3. The program
// that the shader generator writes includes OgreUnifiedShader.h before its libraries: this library does not include it again.

#ifdef OGRE_HLSL
void GUCEF_TwoSided_Normal(in float triArea, in float targetFlipped, inout vec3 normal)
{
#if OGRE_HLSL == 3
    triArea *= -targetFlipped;
#endif
    if (triArea < 0.0)
        normal = -normal;
}
#else
void GUCEF_TwoSided_Normal(in bool frontFacing, in float targetFlipped, inout vec3 normal)
{
    if (!frontFacing)
        normal = -normal;
}
#endif
