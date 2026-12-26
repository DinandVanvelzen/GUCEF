/*
 *  AssetConverterLib: the triangles of a reduced level of a mesh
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

#ifndef ASSETCONVERTERLIB_CMESHSIMPLIFYLEVEL_H
#define ASSETCONVERTERLIB_CMESHSIMPLIFYLEVEL_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETCONVERTERLIB_CASSETSUBMESH_H
#include "AssetConverterLib_CAssetSubMesh.h"
#define ASSETCONVERTERLIB_CASSETSUBMESH_H
#endif /* ASSETCONVERTERLIB_CASSETSUBMESH_H ? */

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

/** A reduced level of a mesh: its triangles, by the vertices of the submeshes, and what the reduction did */
class ASSETCONVERTERLIB_PUBLIC_CPP CMeshSimplifyLevel
{
    public:

    typedef GUCEF::vector< CAssetSubMesh::TUInt32Vector > TIndicesVector;

    TIndicesVector indices;         /**< per submesh the vertices of its triangles; empty when none of them stay */
    UInt32 sourceTriangles;         /**< the triangles of the full detail */
    UInt32 targetTriangles;         /**< what was asked for; 0: only the deviation ended the reduction */
    UInt32 triangles;               /**< the triangles of the level */
    Float32 deviation;              /**< the largest distance from a vertex of the full detail to the level, in the units of the mesh, without the submeshes of foliage; negative: not measured */
    UInt32 sourceCards;             /**< the cards of foliage of the full detail, 0: it has none */
    UInt32 cards;                   /**< those of the level */
    UInt32 addedVertices;           /**< the vertices that the level needed behind those of the submeshes */
    bool crossedSeams;              /**< hard edges or seams of the texture went */
    UInt32 movedVertices;           /**< the vertices that are not at the place of one of the full detail */

    CMeshSimplifyLevel( void );

    ~CMeshSimplifyLevel();

    void Clear( void );

    /** The numbers in a line of text */
    CORE::CString ToString( void ) const;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CMESHSIMPLIFYLEVEL_H ? */
