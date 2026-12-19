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


#ifndef GUCEF_ASSETCOOKER_OGRE_CMESHDEVIATION_H
#define GUCEF_ASSETCOOKER_OGRE_CMESHDEVIATION_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgreMesh.h"

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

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
 *  The geometric deviation of a level of detail from the level it is made from: the largest distance from a vertex of the
 *  reference level to the nearest point of the triangles of the other level. The distance is measured in the units of the
 *  positions. The nearest triangle comes from the bounding volume hierarchy of gucefGEOMETRY.
 *
 *  Only the vertices that the triangles of the reference level use are measured; a level without triangles has no deviation
 *  that can be measured and gives -1.
 */
class GUCEF_ASSETCOOKER_OGRE_EXPORT_CPP CMeshDeviation
{
    public:

    /**
     *  The deviation of the surface 'indices' over 'positions' from the vertices of the reference.
     *  @param referencePositions 3 floats per vertex
     *  @param surfacePositions 3 floats per vertex
     *  @param surfaceIndices triangles, three vertex indices each
     *  @return the largest distance, -1 when the surface has no valid triangle or the reference no vertex
     */
    static Float32 Compute( const Float32* referencePositions, UInt32 referenceVertexCount,
                            const Float32* surfacePositions, UInt32 surfaceVertexCount, const UInt32* surfaceIndices, UInt32 surfaceIndexCount );

    /** The deviation of level 'lodB' of the mesh from the vertices of level 'lodA' (0 is the first level) */
    static Float32 Compute( const Ogre::Mesh& mesh, UInt32 lodA, UInt32 lodB );

    /** The deviation of level 'lodB' of 'surface' from the vertices of level 'lodA' of 'reference' */
    static Float32 Compute( const Ogre::Mesh& reference, UInt32 lodA, const Ogre::Mesh& surface, UInt32 lodB );

    /**
     *  The positions and triangles of a level of a mesh: the vertices of the level are the positions that its triangles
     *  use, renumbered in the order of first use. A manual level reads the triangles of its own mesh (which must be loaded).
     *  False when the level does not exist or has no triangles.
     */
    static bool CollectLevel( const Ogre::Mesh& mesh, UInt32 lod, GUCEF::vector< Float32 >& positions, GUCEF::vector< UInt32 >& indices );

    private:

    CMeshDeviation( void );
    ~CMeshDeviation();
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

#endif /* GUCEF_ASSETCOOKER_OGRE_CMESHDEVIATION_H ? */
