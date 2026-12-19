/*
 *  animpluginOGRE: the ribbon vertices and indices of the strands of a hair group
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

#ifndef GUCEF_ANIMPLUGIN_OGRE_COGREHAIRRIBBONGEOMETRY_H
#define GUCEF_ANIMPLUGIN_OGRE_COGREHAIRRIBBONGEOMETRY_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ANIMPLUGIN_OGRE_COGREHAIRATTACHER_H
#include "animpluginOGRE_COgreHairAttacher.h"
#define GUCEF_ANIMPLUGIN_OGRE_COGREHAIRATTACHER_H
#endif /* GUCEF_ANIMPLUGIN_OGRE_COGREHAIRATTACHER_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMPLUGINOGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Makes the ribbon vertices and triangles of the strands of one group (COgreHairAttacher::SGroupStrands): every point of every strand
 *  becomes two vertices at the position of the point, the side -1 first and then the side +1; the vertex program of
 *  PLUGINGLUE::OGRE::CHairRibbonSubRenderState moves them apart, facing the camera. No Ogre types are used: the data is written to a hardware
 *  buffer by COgreHairGroupRenderable.
 *
 *  The vertex of the point P of the kept strand k (strand 0 .. n-1 of the group, point i of its c points) of the side s (-1 or +1) holds
 *  VertexFloats floats in this order: position (3: the point), tangent (3: the unit vector from the root to the tip, the difference of the
 *  next and the previous point, of the point and the next or the previous and the point at the ends; the direction from the root to the tip of
 *  the strand when that vector has no length, (0, 1, 0) when that has none either), across and along (2: 0 for the side -1, 1 for +1, and
 *  i / ( c - 1 ), 0 for a strand of one point), root texture coordinates (2: those of the strand, 0 0 for a group without), strand data
 *  (4: s, the half width of the point (the width / 2), 0, 0) and colour (4: the colour of the point or 1 1 1, and 1). The triangles: for
 *  every segment i of a strand, vertices a = first + 2 i (side -1), b = a + 1, c = a + 2, d = a + 3 give the triangles ( a, b, c ) and ( b, d, c ).
 *  A strand of one point has vertices and no triangle.
 */
class GUCEF_ANIMPLUGIN_OGRE_EXPORT_CPP COgreHairRibbonGeometry
{
    public:

    typedef GUCEF::vector< Float32 > TFloat32Vector;
    typedef GUCEF::vector< UInt32 > TUInt32Vector;

    /** The floats of one vertex, 18: the offsets are in the order of the layout above */
    static const UInt32 VertexFloats = 18;
    static const UInt32 PositionOffset = 0;
    static const UInt32 TangentOffset = 3;
    static const UInt32 AcrossAlongOffset = 6;
    static const UInt32 RootUVOffset = 8;
    static const UInt32 StrandOffset = 10;
    static const UInt32 ColourOffset = 14;

    /** 2 per point */
    static UInt32 GetVertexCount( const COgreHairAttacher::SGroupStrands& strands );

    /** 6 per segment: 3 per triangle, 2 triangles */
    static UInt32 GetIndexCount( const COgreHairAttacher::SGroupStrands& strands );

    /** Writes GetVertexCount() * VertexFloats floats. 'minimum' and 'maximum' get the box of the points, enlarged by the largest half width in every direction; empty groups leave it unchanged */
    static void BuildVertices( const COgreHairAttacher::SGroupStrands& strands, TFloat32Vector& vertices, Float32 minimum[ 3 ], Float32 maximum[ 3 ] );

    /** Writes GetIndexCount() indices */
    static void BuildIndices( const COgreHairAttacher::SGroupStrands& strands, TUInt32Vector& indices );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMPLUGINOGRE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMPLUGIN_OGRE_COGREHAIRRIBBONGEOMETRY_H ? */
