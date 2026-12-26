/*
 *  AssetConverterLib: the meshes of a scene as they were before their reduction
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

#ifndef ASSETCONVERTERLIB_CSURFACETRANSFERSOURCE_H
#define ASSETCONVERTERLIB_CSURFACETRANSFERSOURCE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETCONVERTERLIB_CASSETMESH_H
#include "AssetConverterLib_CAssetMesh.h"
#define ASSETCONVERTERLIB_CASSETMESH_H
#endif /* ASSETCONVERTERLIB_CASSETMESH_H ? */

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
 *  The meshes of a scene as they were before their reduction, by the index of the mesh that is left of them. What reduces a mesh keeps the
 *  original here when a later step takes its surface from it, and that step clears this when it is done: a source can have a million triangles.
 *
 *  The materials and joints of a source mesh are those of the scene. CAssetScene keeps the indices right when it removes meshes, materials or
 *  nodes. A step that moves the vertices of the meshes in between has to move those of the sources too.
 *
 *  It exists during a conversion only: no document and no intermediate holds it.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CSurfaceTransferSource
{
    public:

    typedef GUCEF::vector< Int32 > TInt32Vector;
    typedef GUCEF::vector< GUCEF::vector< bool > > TTrianglesVector;    /**< per submesh per triangle */

    CSurfaceTransferSource( void );

    ~CSurfaceTransferSource();

    bool IsEmpty( void ) const;

    /** The number of meshes with a source */
    UInt32 GetCount( void ) const;

    /**
     *  Keeps a copy of 'source' as the source of the mesh of the scene with the index 'meshIndex'. A mesh that has a source keeps
     *  the first one, as that is the most detailed: false then
     */
    bool AddMesh( UInt32 meshIndex, const CAssetMesh& source );

    /** The source of a mesh of the scene, GUCEF_NULL when it has none */
    const CAssetMesh* FindMesh( UInt32 meshIndex ) const;
    CAssetMesh* FindMesh( UInt32 meshIndex );

    /** Says which triangles of the source of the mesh no view shows, which the mesh has none of (CHiddenTriangleFinder). Without a source nothing happens */
    void SetHiddenTriangles( UInt32 meshIndex, const TTrianglesVector& hidden );

    /** GUCEF_NULL when the mesh has no source; empty when nothing is hidden */
    const TTrianglesVector* FindHiddenTriangles( UInt32 meshIndex ) const;

    /**
     *  Says that the mesh has lost its texture coordinates, as its vertices were moved: it can only be used with a new layout. 'targetTriangles' is what its
     *  reduction was asked for, to make another one from the source when there is no layout
     */
    void SetNeedsLayout( UInt32 meshIndex, UInt32 targetTriangles );

    bool NeedsLayout( UInt32 meshIndex, UInt32& targetTriangles ) const;

    void Clear( void );

    /** For the changes of a scene. 'map' has the new index for every old one, -1 for what is gone: the source of a removed mesh goes too */
    void RemapMeshes( const TInt32Vector& map );

    /** The same for the materials: a submesh whose material is gone has none */
    void RemapMaterials( const TInt32Vector& map );

    void ReplaceMaterial( UInt32 from, UInt32 to );

    private:

    /** The source of a mesh with what its reduction did */
    class ASSETCONVERTERLIB_PUBLIC_CPP CEntry
    {
        public:

        CAssetMesh mesh;
        TTrianglesVector hidden;
        bool needsLayout;
        UInt32 targetTriangles;

        CEntry( void );
    };

    typedef GUCEF::map< UInt32, CEntry > TMeshMap;

    TMeshMap m_meshes;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CSURFACETRANSFERSOURCE_H ? */
