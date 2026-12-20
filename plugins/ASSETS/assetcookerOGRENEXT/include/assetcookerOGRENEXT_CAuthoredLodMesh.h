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

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_CAUTHOREDLODMESH_H
#define GUCEF_ASSETCOOKER_OGRENEXT_CAUTHOREDLODMESH_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef ASSETCONVERTERLIB_CASSETMESH_H
#include "AssetConverterLib_CAssetMesh.h"
#define ASSETCONVERTERLIB_CASSETMESH_H
#endif /* ASSETCONVERTERLIB_CASSETMESH_H ? */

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
 *  A mesh with its authored levels of detail in it: the form that a v2 mesh of OgreNext has them in, whose levels are index buffers
 *  of the same submeshes. (OgreNext has no levels that are meshes of their own.)
 *
 *  The vertices of a level are behind those of the first level in the submesh with the same material and hidden face sets, by their
 *  order when there are several. A stream, an influence or a morph target that one of the two has and the other not is filled in
 *  with a value that changes nothing. A submesh that is not in a level has a triangle without a surface there: OgreNext draws every
 *  submesh at every level.
 */
class GUCEF_ASSETCOOKER_OGRENEXT_EXPORT_CPP CAuthoredLodMesh
{
    public:

    typedef GUCEF::vector< UInt32 > TUInt32Vector;

    /** 'firstLevel' is a mesh whose submeshes are prepared for OgreNext (CMeshCooker) */
    explicit CAuthoredLodMesh( const ASSETCONVERTER::CAssetMesh& firstLevel );

    ~CAuthoredLodMesh();

    /**
     *  Adds the next level, prepared like the first.
     *  @return false with the reason in 'problem' when it cannot be part of the mesh; the object is of no use then
     */
    bool AddLevel( const ASSETCONVERTER::CAssetMesh& level, CORE::CString& problem );

    /** Gives a submesh its levels behind the first, whose triangles use the vertices that the submesh has; every submesh gets the same number of them */
    void SetSubMeshLevels( UInt32 subMesh, const GUCEF::vector< TUInt32Vector >& levels );

    /** The mesh: the vertices of all levels and the triangles of the first */
    const ASSETCONVERTER::CAssetMesh& GetMesh( void ) const;

    /** The number of levels that were added */
    UInt32 GetLevelCount( void ) const;

    /** The triangles of a submesh of GetMesh() at a level, 0 for the first that was added */
    const TUInt32Vector& GetIndices( UInt32 subMesh, UInt32 level ) const;

    private:

    typedef GUCEF::vector< TUInt32Vector > TIndicesVector;

    /** The submesh of the mesh that takes a submesh of a level: the 'occurrence'-th with its material and hidden face sets; the number of submeshes when there is none */
    size_t FindSubMesh( const ASSETCONVERTER::CAssetSubMesh& subMesh, UInt32 occurrence ) const;

    /** Gives the morph targets of the level the order of those of the mesh, by name, and the submeshes of the mesh the targets that only the level has */
    void MatchMorphTargets( ASSETCONVERTER::CAssetMesh& level );

    CAuthoredLodMesh( const CAuthoredLodMesh& src );              /**< not implemented */
    CAuthoredLodMesh& operator=( const CAuthoredLodMesh& src );   /**< not implemented */

    private:

    ASSETCONVERTER::CAssetMesh m_mesh;
    UInt32 m_levelCount;
    GUCEF::vector< TIndicesVector > m_indices;  /**< per submesh of the mesh and level */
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

#endif /* GUCEF_ASSETCOOKER_OGRENEXT_CAUTHOREDLODMESH_H ? */
