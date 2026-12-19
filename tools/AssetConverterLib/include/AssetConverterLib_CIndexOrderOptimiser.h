/*
 *  AssetConverterLib: the order of the triangles and vertices of meshes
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

#ifndef ASSETCONVERTERLIB_CINDEXORDEROPTIMISER_H
#define ASSETCONVERTERLIB_CINDEXORDEROPTIMISER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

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
 *  Puts the triangles and vertices of meshes in an order that graphics hardware draws fast. A GPU keeps the last vertices that it
 *  transformed: triangles that share vertices with the ones just before them cost fewer runs of the vertex shader. It fetches vertices
 *  in blocks of memory: vertices in the order of their first use cost fewer fetches. What is drawn stays the same.
 *
 *  The order of the triangles comes from scores of the vertices: high for those of the last triangles and for those with few triangles
 *  left (the linear speed method of Tom Forsyth). It is made for a cache of CacheSize vertices, and as each kind of vertex
 *  is worth less the longer ago its use is, it serves smaller caches and batches of vertices as well.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CIndexOrderOptimiser
{
    public:

    typedef CAssetSubMesh::TUInt32Vector TUInt32Vector;

    static const UInt32 CacheSize = 32;             /**< the vertices of the cache that the order is made for */
    static const UInt32 MeasuredCacheSize = 16;     /**< the vertices of the cache that GetCacheMisses() plays back by default */

    /** The vertices that a first in, first out cache of 'cacheSize' vertices does not have when the triangles are drawn in their order */
    static UInt32 GetCacheMisses( const TUInt32Vector& indices, UInt32 vertexCount, UInt32 cacheSize = MeasuredCacheSize );

    /**
     *  Orders the triangles for the vertex cache; each keeps its corners in their order. False, with nothing changed, when an index
     *  is beyond the vertices or when the triangles already have an order that is as good
     */
    static bool OrderTriangles( TUInt32Vector& indices, UInt32 vertexCount );

    /**
     *  Makes one vertex of those that are equal in every stream, influence and morph target, for the triangles to share. The vertices that
     *  go remain in the streams without a use, for OrderVertices() to remove. Vertices whose triangles run the other way
     *  around in the texture coordinates 'uvSet' (a mirrored texture) stay apart when a set is given, for tangents to be made. Returns
     *  the number of vertices that lost their use.
     */
    static UInt32 WeldVertices( CAssetSubMesh& subMesh, Int32 uvSet = -1 );

    /** The vertices in the order of their first use, without those that no triangle uses. False for a submesh with incomplete streams */
    static bool OrderVertices( CAssetSubMesh& subMesh );

    /**
     *  Welds and orders the submeshes of the prepared copy 'mesh' of the mesh 'meshIndex' of the scene and reports what it gained.
     *  Triangles of blended materials keep their order as it shows
     */
    static void OptimiseMesh( const CAssetScene& scene, UInt32 meshIndex, CAssetMesh& mesh, const CORE::CString& target, CConversionReport& report );

    /** False for a mesh that something addresses by the numbers of its vertices: the render mesh of a cloth */
    static bool CanRenumber( const CAssetScene& scene, UInt32 meshIndex );

    /** Whether every stream has a value for every vertex and every index a vertex */
    static bool IsComplete( const CAssetSubMesh& subMesh );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CINDEXORDEROPTIMISER_H ? */
