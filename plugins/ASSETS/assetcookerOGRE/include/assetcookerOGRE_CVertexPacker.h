/*
 *  assetcookerOGRE: GUCEF asset converter plugin: the cooker of the intermediate into Ogre 1.x runtime files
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

#ifndef GUCEF_ASSETCOOKER_OGRE_CVERTEXPACKER_H
#define GUCEF_ASSETCOOKER_OGRE_CVERTEXPACKER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgreMesh.h"

#ifndef GUCEF_ASSETCOOKER_OGRE_MACROS_H
#include "assetcookerOGRE_macros.h"
#define GUCEF_ASSETCOOKER_OGRE_MACROS_H
#endif /* GUCEF_ASSETCOOKER_OGRE_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Gives the vertices of a mesh the smallest types that keep what is drawn:
 *
 *  - a normal and a tangent become 10 bits per component (VET_INT_10_10_10_2_NORM, 4 bytes for 12 and for 16), the handedness of
 *    the tangent the 2 bits that remain. Ogre turns them back into floats at load for a render system without the type. Meshes with a
 *    skeleton or morph targets keep their floats: Ogre reads them when it skins or blends on the CPU;
 *  - texture coordinates from 0 to 1 become 16 bits of that range, others from -1 to 1 those of that range (4 bytes for 8): an
 *    eighth and a quarter of a texel of a texture of 8192. Coordinates beyond, those of repeated textures, keep their floats.
 *
 *  Positions keep their floats: a half float has steps of a millimetre from a metre on, and stencil shadows, ray queries and the
 *  levels of detail read floats.
 */
class GUCEF_ASSETCOOKER_OGRE_EXPORT_CPP CVertexPacker
{
    public:

    /** Packs the vertices of every submesh. 'bytesBefore' and 'bytesAfter' get the sizes of a vertex times the vertices */
    static void Pack( Ogre::Mesh& mesh, size_t& bytesBefore, size_t& bytesAfter );

    /** A unit vector and a handedness (1 or -1) as VET_INT_10_10_10_2_NORM */
    static UInt32 PackUnitVector( const Float32 vector[ 3 ], Float32 handedness );

    private:

    static void PackBuffer( Ogre::VertexData& data, unsigned short source, bool packsFrame, size_t& bytesAfter );

    CVertexPacker( void );      /**< not implemented */
    ~CVertexPacker();           /**< not implemented */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETCOOKER_OGRE_CVERTEXPACKER_H ? */
