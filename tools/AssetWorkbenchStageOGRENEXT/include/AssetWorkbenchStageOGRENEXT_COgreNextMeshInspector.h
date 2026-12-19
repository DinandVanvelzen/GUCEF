/*
 *  AssetWorkbenchStageOGRENEXT: the mesh inspector of the cook target "ogrenext"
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

#ifndef ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTMESHINSPECTOR_H
#define ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTMESHINSPECTOR_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_GEOMETRY_CTAXISALIGNEDBOX3D_H
#include "gucefGEOMETRY_CTAxisAlignedBox3D.h"
#define GUCEF_GEOMETRY_CTAXISALIGNEDBOX3D_H
#endif /* GUCEF_GEOMETRY_CTAXISALIGNEDBOX3D_H ? */

#ifndef ASSETWORKBENCHLIB_SMESHSTATISTICS_H
#include "AssetWorkbenchLib_SMeshStatistics.h"
#define ASSETWORKBENCHLIB_SMESHSTATISTICS_H
#endif /* ASSETWORKBENCHLIB_SMESHSTATISTICS_H ? */

#ifndef ASSETWORKBENCHLIB_SSUBMESHGEOMETRY_H
#include "AssetWorkbenchLib_SSubMeshGeometry.h"
#define ASSETWORKBENCHLIB_SSUBMESHGEOMETRY_H
#endif /* ASSETWORKBENCHLIB_SSUBMESHGEOMETRY_H ? */

#ifndef ASSETWORKBENCHLIB_CSTAGEBONEASSIGNMENTS_H
#include "AssetWorkbenchLib_CStageBoneAssignments.h"
#define ASSETWORKBENCHLIB_CSTAGEBONEASSIGNMENTS_H
#endif /* ASSETWORKBENCHLIB_CSTAGEBONEASSIGNMENTS_H ? */

#ifndef ASSETWORKBENCHSTAGEOGRENEXT_MACROS_H
#include "AssetWorkbenchStageOGRENEXT_macros.h"
#define ASSETWORKBENCHSTAGEOGRENEXT_MACROS_H
#endif /* ASSETWORKBENCHSTAGEOGRENEXT_MACROS_H ? */

#include "OgrePrerequisites.h"   /* forward declares the classes of OgreNext in the namespace of the build */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCHSTAGEOGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Reads what a loaded v2 mesh of OgreNext holds. The vertex and index buffers are read from the copies in system memory that
 *  a mesh keeps when it is loaded with shadow buffers (every mesh of the stage is); a buffer without such a copy is not read,
 *  because a buffer read back from the GPU right after it was made can still be undefined. Positions, normals, tangents and
 *  texture coordinates are converted to floats from the element types a mesh has (float, half, normalised short and the
 *  QTangent of a short4 normal element).
 */
class ASSETWORKBENCHSTAGEOGRENEXT_PUBLIC_CPP COgreNextMeshInspector
{
    public:

    /** The counts, features, bounds and the materials of a mesh; the textures are those of the datablocks the sub meshes name */
    static void GetStatistics( const Ogre::MeshPtr& mesh, ASSETWORKBENCH::SMeshStatistics& statistics );

    /**
     *  The materials and textures of the statistics for the datablocks given by name (the textures of a datablock are those it
     *  has in its slots). A material or texture counts once however often it is given. The members materialNames,
     *  materialCount, textureNames, textureCount and textureMemory are set, the rest is left
     */
    static void GetMaterialStatistics( const CORE::CString::StringVector& materialNames, ASSETWORKBENCH::SMeshStatistics& statistics );

    /** The geometry of a sub mesh as plain arrays; false for a sub mesh that does not exist or buffers that cannot be read */
    static bool ReadSubMesh( const Ogre::MeshPtr& mesh, UInt32 subMeshIndex, ASSETWORKBENCH::SSubMeshGeometry& geometry );

    /**
     *  The bounds of the vertex positions of all sub meshes. Unlike the bounds of the mesh these have no padding (OgreNext pads the
     *  bounds it is given by its bounds padding factor): the size of the model as its file has it. 'partBounds' and 'partNames'
     *  receive one entry per sub mesh. False without readable positions
     */
    static bool GetGeometryBounds( const Ogre::MeshPtr& mesh, GEOMETRY::CTAxisAlignedBox3D< Float32 >& bounds,
                                   GUCEF::vector< GEOMETRY::CTAxisAlignedBox3D< Float32 > >* partBounds = GUCEF_NULL,
                                   CORE::CString::StringVector* partNames = GUCEF_NULL );

    /**
     *  The influences of the vertices of a sub mesh as the blend indices and weights of its vertex buffer hold them, from the copy of the
     *  buffer in system memory. The joints of the result are the bone indices of the skeleton definition of the mesh (the blend index
     *  translated through the index map of the sub mesh); a slot without weight is left at joint 0 and weight 0. False for a sub mesh that
     *  does not exist, has no blend streams or a buffer without a copy in memory
     */
    static bool ReadBoneAssignments( const Ogre::MeshPtr& mesh, UInt32 subMeshIndex, ASSETWORKBENCH::CStageBoneAssignments& assignments );

    /** The vertex array object a sub mesh draws with at its most detailed level of detail; NULL for a sub mesh without one */
    static const Ogre::VertexArrayObject* GetVao( const Ogre::MeshPtr& mesh, UInt32 subMeshIndex );

    /** The triangles an index count makes with an operation type (0 for lines and points) */
    static UInt32 CountTriangles( Ogre::OperationType operationType, UInt32 indexCount );

    private:

    COgreNextMeshInspector( void );
    COgreNextMeshInspector( const COgreNextMeshInspector& src );
    COgreNextMeshInspector& operator=( const COgreNextMeshInspector& src );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCHSTAGEOGRENEXT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTMESHINSPECTOR_H ? */
