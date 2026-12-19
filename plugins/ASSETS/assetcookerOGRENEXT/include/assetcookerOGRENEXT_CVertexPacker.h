/*
 *  assetcookerOGRENEXT: Asset converter plugin: the cooker for OgreNext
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

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_CVERTEXPACKER_H
#define GUCEF_ASSETCOOKER_OGRENEXT_CVERTEXPACKER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <OgreMesh2.h>

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_MACROS_H
#include "assetcookerOGRENEXT_macros.h"
#define GUCEF_ASSETCOOKER_OGRENEXT_MACROS_H
#endif /* GUCEF_ASSETCOOKER_OGRENEXT_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Gives the vertices of a v2 mesh the smallest types that keep what is drawn:
 *
 *  - a normal and a tangent become one QTangent of 16 bits per component (VET_SHORT4_SNORM, 8 bytes for 28), which the HLMS
 *    decode. The tangent is brought at a right angle to the normal first, which the shaders do otherwise. A submesh
 *    whose morph targets move normals keeps its normals and tangents, and one without tangents its normals;
 *  - texture coordinates from 0 to 1 become 16 bits of that range, others from -1 to 1 those of that range (4 bytes for 8): an
 *    eighth and a quarter of a texel of a texture of 8192. Coordinates beyond, those of repeated textures, keep their floats;
 *  - bone weights become 16 bits each with a sum of exactly 1 (8 bytes for 12 or 16).
 *
 *  Positions keep their floats: a half float has steps of a millimetre from a metre on.
 */
class GUCEF_ASSETCOOKER_OGRENEXT_EXPORT_CPP CVertexPacker
{
    public:

    /**
     *  Packs the vertices of every submesh. 'bytesBefore' and 'bytesAfter' get the sizes of the vertex buffers. Ogre::Exception when a buffer cannot be
     *  made
     */
    static void Pack( Ogre::Mesh& mesh, size_t& bytesBefore, size_t& bytesAfter );

    private:

    static void PackSubMesh( Ogre::SubMesh& subMesh, Ogre::VaoManager& vaoManager, size_t& bytesBefore, size_t& bytesAfter );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRENEXT */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETCOOKER_OGRENEXT_CVERTEXPACKER_H ? */
