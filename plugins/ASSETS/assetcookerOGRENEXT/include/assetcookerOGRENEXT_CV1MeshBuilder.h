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

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_CV1MESHBUILDER_H
#define GUCEF_ASSETCOOKER_OGRENEXT_CV1MESHBUILDER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgreMesh.h"
#include "OgreAxisAlignedBox.h"

#ifndef ASSETCONVERTERLIB_CASSETSUBMESH_H
#include "AssetConverterLib_CAssetSubMesh.h"
#define ASSETCONVERTERLIB_CASSETSUBMESH_H
#endif /* ASSETCONVERTERLIB_CASSETSUBMESH_H ? */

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
 *  Builds a v1 mesh of OgreNext from submeshes that are prepared for it: the input of Mesh::importV1(), which makes the v2 mesh.
 *
 *  - Every submesh has vertex data of its own, interleaved in one buffer in the order the v2 import keeps: position, normal,
 *    tangent (four components, the handedness in w), vertex colour (VES_DIFFUSE) and masks (VES_SPECULAR), both as four
 *    normalised bytes, and the UV sets. The bone weights are bone assignments, from which OgreNext makes its blend elements.
 *  - The indices have 16 bits up to 65535 vertices, else 32.
 *  - Authored levels of detail are index buffers of the submeshes, morph targets are poses with positions and normals.
 *  - The buffers come from the buffer manager of the mesh, which the caller sets before it adds submeshes.
 *
 *  Called under the line lock (COgreNextLineLockScope); the exceptions of OgreNext pass through.
 */
class GUCEF_ASSETCOOKER_OGRENEXT_EXPORT_CPP CV1MeshBuilder
{
    public:

    static const UInt32 MaxInfluences = 4;          /**< the bone weights per vertex that the skinning of OgreNext reads */
    static const UInt32 MaxBonesPerSubMesh = 255;   /**< the v2 mesh file counts the bones of a submesh in 8 bits */
    static const UInt32 MaxPosesPerSubMesh = 16;    /**< the pose weights that the HLMS of OgreNext has room for (OGRE_MAX_POSES) */

    typedef GUCEF::vector< Float32 > TFloatVector;
    typedef GUCEF::vector< UInt32 > TUInt32Vector;

    explicit CV1MeshBuilder( const Ogre::v1::MeshPtr& mesh );

    /**
     *  Adds a submesh
     *  @param skinned whether the influences of the submesh are written
     *  @return false with the reason in 'problem', and nothing added, when the submesh has no triangles or an index beyond its vertices
     */
    bool AddSubMesh( const ASSETCONVERTER::CAssetSubMesh& source, const CORE::CString& materialName, bool skinned, CORE::CString& problem );

    /** Whether the target moves a vertex of the submesh or turns a normal that it has, by more than what a pose of OgreNext keeps */
    static bool IsPose( const ASSETCONVERTER::CAssetSubMesh& source, UInt32 morphTarget );

    /**
     *  Adds morph targets of the submesh that was added last as poses, which the names tell apart.
     *  @param source the submesh as it was given to AddSubMesh()
     *  @param morphTargets the indices of its targets, MaxPosesPerSubMesh at most, each one IsPose()
     *  @param names a name per morph target of the submesh
     */
    void AddPoses( const ASSETCONVERTER::CAssetSubMesh& source, const TUInt32Vector& morphTargets, const CORE::CString::StringVector& names );

    /**
     *  Sets the number of levels of detail behind the first and the values of the screen ratio pixel count strategy at which they
     *  start. Every submesh gets the triangles of each with SetLevelIndices()
     */
    void SetLevels( const TFloatVector& strategyValues );

    /** The triangles of a submesh of the mesh at a level, 0 for the first behind the mesh itself */
    void SetLevelIndices( UInt32 subMesh, UInt32 level, const TUInt32Vector& indices );

    /**
     *  Sets the bounds of the mesh and prepares it for the import. The sphere has its centre at that of the box, as OgreNext
     *  reads it
     */
    void Finish( void );

    private:

    void AddVertices( Ogre::v1::SubMesh& subMesh, const ASSETCONVERTER::CAssetSubMesh& source );

    /** Gives the index data the triangles, with 16 bits per index when the vertices of the submesh allow it */
    void WriteIndices( Ogre::v1::IndexData& data, const TUInt32Vector& indices, size_t vertexCount );

    void AddBoneAssignments( Ogre::v1::SubMesh& subMesh, const ASSETCONVERTER::CAssetSubMesh& source );

    CV1MeshBuilder( const CV1MeshBuilder& src );              /**< not implemented */
    CV1MeshBuilder& operator=( const CV1MeshBuilder& src );   /**< not implemented */

    private:

    Ogre::v1::MeshPtr m_mesh;
    Ogre::AxisAlignedBox m_bounds;
    TFloatVector m_positions;   /**< of all submeshes and of their morph targets, for the sphere */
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

#endif /* GUCEF_ASSETCOOKER_OGRENEXT_CV1MESHBUILDER_H ? */
