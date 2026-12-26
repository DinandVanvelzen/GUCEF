/*
 *  AssetConverterLib: the triangles of a mesh that no view shows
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

#ifndef ASSETCONVERTERLIB_CHIDDENTRIANGLEFINDER_H
#define ASSETCONVERTERLIB_CHIDDENTRIANGLEFINDER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_ETYPES_H
#include "gucefCORE_ETypes.h"
#define GUCEF_CORE_ETYPES_H
#endif /* GUCEF_CORE_ETYPES_H ? */

#ifndef ASSETCONVERTERLIB_MACROS_H
#include "AssetConverterLib_macros.h"
#define ASSETCONVERTERLIB_MACROS_H
#endif /* ASSETCONVERTERLIB_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CAssetMesh;
class CAssetScene;

/**
 *  Finds the triangles of a mesh that cannot be seen from any direction at a lowest elevation or above it, such as the bottom of a box that
 *  stands on the ground, or what is inside a closed shell.
 *
 *  Rays go from points of a triangle to the eyes all around the mesh:
 *  - a side of a triangle counts when it is drawn: the back only when the material is two sided;
 *  - what is in between hides it when it is opaque and faces the eye. The back of a one sided triangle, cut-outs, blended surfaces and submeshes
 *    that a hidden face set can switch off hide nothing. Only the mesh itself counts, as other nodes can move or go;
 *  - a triangle also stays when light reaches its back past all others: it can throw a shadow, although it is not drawn from there.
 *  A mesh that several nodes show has to hide a triangle in all of them, a skinned mesh in its rest pose and in poses of its clips.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CHiddenTriangleFinder
{
    public:

    typedef GUCEF::vector< bool > TBoolVector;
    typedef GUCEF::vector< TBoolVector > TTrianglesVector;      /**< per submesh per triangle */

    /**
     *  @param mesh the index of the mesh in the scene
     *  @param lowestElevation in degrees above the horizon
     *  @param hidden per triangle whether it is hidden; all false when that cannot be told, or when nothing would be left. A submesh that is hidden as a whole
     *         keeps its first triangle, as a submesh without triangles cannot be cooked
     *  @param threadCount at most, with the calling one; 0 for one per logical processor
     *  @return the number of hidden triangles
     */
    static UInt32 Find( const CAssetScene& scene, UInt32 mesh, Float32 lowestElevation, TTrianglesVector& hidden, UInt32 threadCount = 0 );

    /**
     *  Whether hidden triangles can go for good: the mesh has no skin and no morph targets, no node above it moves in a clip, and nothing else uses its triangles:
     *  a collider, a cloth, a groom, particles or instances
     */
    static bool CanRemove( const CAssetScene& scene, UInt32 mesh );

    /** Takes the triangles and the vertices that only they use out of the mesh. The submeshes stay, also without triangles */
    static void Remove( CAssetMesh& mesh, const TTrianglesVector& hidden );

    private:

    CHiddenTriangleFinder( void );
    ~CHiddenTriangleFinder();
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CHIDDENTRIANGLEFINDER_H ? */
