/*
 *  pluginglueOGRE: clips the triangles of a receiver to the box of a decal and makes the decal texture coordinates
 *
 *  Copyright (C) 1998 - 2026.  Dinand Vanvelzen
 *
 *  Licensed under the Apache License, Version 2.0 (the "License");
 *  you may not use this file except in compliance with the License.
 *  You may obtain a copy of the License at
 *
 *    http://www.apache.org/licenses/LICENSE-2.0
 *
 *  Unless required by applicable law or agreed to in writing, software
 *  distributed under the License is distributed on an "AS IS" BASIS,
 *  WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 *  See the License for the specific language governing permissions and
 *  limitations under the License.
 */

#ifndef GUCEF_PLUGINGLUE_OGRE_CDECALCLIPPER_H
#define GUCEF_PLUGINGLUE_OGRE_CDECALCLIPPER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_MACROS_H
#include "pluginglueOGRE_macros.h"
#define GUCEF_PLUGINGLUE_OGRE_MACROS_H
#endif /* GUCEF_PLUGINGLUE_OGRE_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Clips receiver triangles against the oriented box of a decal (Sutherland-Hodgman against the six planes) and gives the
 *  clipped triangles the texture coordinates of the decal projection, the receiver texture coordinates and the angle
 *  fade. The box is centred on 'centre' (the position of the node plus the offset along its axes); 'right' (texture
 *  u), 'up' (texture v) and 'forward' (the projection direction) are the unit axes of the node, the 'size' is the full
 *  size along them. The decal texture coordinate is ( x / size.x + 0.5, 0.5 - y / size.y ) with x along 'right' and
 *  y along 'up', so +up is v = 0 (v runs down as in glTF), times 'uvScale' plus 'uvOffset'. Pure geometry, without a
 *  render system.
 *
 *  The angle of the fade is that between the face normal (on the side of the vertex normals) and the direction back to
 *  the projector: 0 for a face that looks straight at the decal, 90 for a face parallel to the projection direction.
 */
class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP CDecalClipper
{
    public:

    /** A vertex of a receiver or of the clipped result */
    struct GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP SVertex
    {
        Float32 position[ 3 ];
        Float32 normal[ 3 ];
        Float32 tangent[ 4 ];                   /**< xyz and the handedness in w */
        Float32 uv0[ 2 ];                       /**< the first texture coordinate set of the receiver */
        Float32 decalUv[ 2 ];                   /**< the decal projection texture coordinate (set by Clip()) */
        Float32 alpha;                          /**< the angle fade times the opacity (set by Clip()) */
        SVertex( void );
    };
    typedef GUCEF::vector< SVertex > TVertexVector;
    typedef GUCEF::vector< UInt32 > TIndexVector;

    /** The projection of a decal in world space */
    struct GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP SDecalBox
    {
        Float32 centre[ 3 ];
        Float32 right[ 3 ];
        Float32 up[ 3 ];
        Float32 forward[ 3 ];
        Float32 size[ 3 ];                      /**< full size along right, up and forward */
        Float32 uvScale[ 2 ];
        Float32 uvOffset[ 2 ];
        Float32 opacity;
        Float32 startAngleFade;                 /**< degrees; 180: none */
        Float32 endAngleFade;
        SDecalBox( void );
    };

    /**
     *  Clips the triangle list ('indices' three per triangle into 'vertices') to the box and appends the result to the
     *  output (a triangle fan per clipped polygon). Triangles that face away from the projection by more than the end
     *  angle of the fade are dropped; 'alpha' of the output vertices is the angle fade of the triangle times 'opacity'.
     *  An empty result is a success.
     */
    static bool Clip( const SDecalBox& box, const TVertexVector& vertices, const TIndexVector& indices,
                      TVertexVector& outVertices, TIndexVector& outIndices, CORE::CString& problem );

    /**
     *  The fade of a surface by its angle: 1 up to 'startAngle', 0 from 'endAngle' (degrees between the projection
     *  direction and the surface normal, 180: none), linear between. 'cosAngle' is the cosine of that angle.
     */
    static Float32 AngleFade( Float32 cosAngle, Float32 startAngle, Float32 endAngle );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_OGRE_CDECALCLIPPER_H ? */
