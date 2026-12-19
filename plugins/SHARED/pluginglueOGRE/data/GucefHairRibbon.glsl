// The shader library of the sub render state GucefHairRibbon (CHairRibbonSubRenderState): the camera facing ribbon of a hair
// strand. Every strand point is two vertices at the same position; the vertex attribute 'strand' holds (side, half width) with
// side -1 or +1. The vertex is moved by the half width along the unit vector perpendicular to both the tangent of the
// strand and the vector to the camera, so the ribbon is seen from its flat side. The position and the camera are in the
// space of the object (ACT_CAMERA_POSITION_OBJECT_SPACE). The program that the shader generator writes includes
// OgreUnifiedShader.h before its libraries.

void GUCEF_Hair_Expand(in vec3 tangent, in vec4 strand, in vec3 cameraPosition, inout vec4 position)
{
    vec3 toCamera = cameraPosition - position.xyz;
    vec3 side = cross(tangent, toCamera);
    float len = length(side);
    if (len < 1.0e-12)
    {
        // a strand that points at the camera has no flat side: any direction perpendicular to the tangent
        side = abs(tangent.y) < 0.99 ? cross(tangent, vec3(0.0, 1.0, 0.0)) : cross(tangent, vec3(1.0, 0.0, 0.0));
        len = length(side);
    }
    if (len > 0.0)
        position = vec4(position.xyz + side * (strand.x * strand.y / len), 1.0);
}
