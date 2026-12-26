/*
 *  AssetConverterLib: the vertices of a mesh that its outline goes through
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

#ifndef ASSETCONVERTERLIB_CSILHOUETTEFINDER_H
#define ASSETCONVERTERLIB_CSILHOUETTEFINDER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETCONVERTERLIB_CHIDDENTRIANGLEFINDER_H
#include "AssetConverterLib_CHiddenTriangleFinder.h"
#define ASSETCONVERTERLIB_CHIDDENTRIANGLEFINDER_H
#endif /* ASSETCONVERTERLIB_CHIDDENTRIANGLEFINDER_H ? */

#ifndef ASSETCONVERTERLIB_CMESHSIMPLIFYGUIDE_H
#include "AssetConverterLib_CMeshSimplifyGuide.h"
#define ASSETCONVERTERLIB_CMESHSIMPLIFYGUIDE_H
#endif /* ASSETCONVERTERLIB_CMESHSIMPLIFYGUIDE_H ? */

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

/**
 *  Finds the vertices that a reduction has to keep for the outline of a mesh, as it is seen from a lowest elevation and above it: a normal map gives the shading
 *  of lost triangles back, but nothing gives an outline back.
 *
 *  An edge is on the outline from a direction when one of its triangles faces the eye and the other does not. An edge that bends outwards, is not between two
 *  hidden triangles and is on the outline from LeastPart of the directions counts, the more the longer it is; an open border counts as one that is
 *  there from half of them. Smooth round surfaces have none: their outline is everywhere and the shape itself keeps it.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CSilhouetteFinder
{
    public:

    static const Float32 LeastPart;     /**< 0.125 */
    static const Float32 MostVertices;  /**< 0.25: the part of the vertices of the mesh that is marked at most */

    /**
     *  @param mesh the index of the mesh in the scene, for the nodes that show it and its poses
     *  @param shown what is reduced: the mesh, or what is left of its triangles
     *  @param hidden per submesh per triangle of 'shown' whether no view shows it; empty for none
     *  @param mostPlaces the places that are marked at most, those that count most; 0 for the limit of MostVertices alone
     *  @param isImportant receives 1 for all vertices at a marked place, and keeps the values there are for the others
     *  @return the number of marked places
     */
    static UInt32 Find( const CAssetScene& scene, UInt32 mesh, const CAssetMesh& shown, const CHiddenTriangleFinder::TTrianglesVector& hidden, Float32 lowestElevation, UInt32 mostPlaces, CMeshSimplifyGuide::TVertexFlagsVector& isImportant );

    private:

    CSilhouetteFinder( void );
    ~CSilhouetteFinder();
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CSILHOUETTEFINDER_H ? */
