/*
 *  AssetWorkbenchStageOGRE: what a mesh holds: statistics and the geometry read back for overlays and the UV layout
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

#ifndef ASSETWORKBENCHSTAGEOGRE_COGREMESHINSPECTOR_H
#define ASSETWORKBENCHSTAGEOGRE_COGREMESHINSPECTOR_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <OgreMesh.h>
#include <OgreRenderOperation.h>

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef ASSETWORKBENCHLIB_SMESHSTATISTICS_H
#include "AssetWorkbenchLib_SMeshStatistics.h"
#define ASSETWORKBENCHLIB_SMESHSTATISTICS_H
#endif /* ASSETWORKBENCHLIB_SMESHSTATISTICS_H ? */

#ifndef ASSETWORKBENCHLIB_SSUBMESHGEOMETRY_H
#include "AssetWorkbenchLib_SSubMeshGeometry.h"
#define ASSETWORKBENCHLIB_SSUBMESHGEOMETRY_H
#endif /* ASSETWORKBENCHLIB_SSUBMESHGEOMETRY_H ? */

#ifndef ASSETWORKBENCHSTAGEOGRE_MACROS_H
#include "AssetWorkbenchStageOGRE_macros.h"
#define ASSETWORKBENCHSTAGEOGRE_MACROS_H
#endif /* ASSETWORKBENCHSTAGEOGRE_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCHSTAGEOGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Reads what a loaded Ogre mesh holds. The vertex and index buffers are read back from the render system with readData(), which
 *  the buffers of every render system of Ogre allow (also the ones made as write only for the GPU).
 */
class ASSETWORKBENCHSTAGEOGRE_PUBLIC_CPP COgreMeshInspector
{
    public:

    /** The counts, features, bounds and the materials and textures of a mesh; loads the textures of its materials to know their size */
    static void GetStatistics( const Ogre::MeshPtr& mesh, ASSETWORKBENCH::SMeshStatistics& statistics );

    /**
     *  The materials and textures of the statistics for materials given by name and the resource group each is in (two
     *  lists of the same length): the materials and textures members are set, the rest is left. A material or texture
     *  counts once however often it is given or used; loads the textures to know their size
     */
    static void GetMaterialStatistics( const CORE::CString::StringVector& materialNames, const CORE::CString::StringVector& groupNames, ASSETWORKBENCH::SMeshStatistics& statistics );

    /** The geometry of a sub mesh; false for a sub mesh that does not exist or buffers that cannot be read */
    static bool ReadSubMesh( const Ogre::MeshPtr& mesh, UInt32 subMeshIndex, ASSETWORKBENCH::SSubMeshGeometry& geometry );

    /**
     *  The bounds of the vertex positions of all sub meshes. Unlike the bounds of the mesh these have no padding (Ogre pads the
     *  bounds it is given by its bounds padding factor): the size of the model as its file has it. Read from the shadow buffers
     *  of a mesh loaded with them (COgreStageModel loads meshes so); false without positions or for a mesh without shadow buffers
     */
    static bool GetGeometryBounds( const Ogre::MeshPtr& mesh, Ogre::AxisAlignedBox& bounds, GUCEF::vector< Ogre::AxisAlignedBox >* partBounds = GUCEF_NULL, CORE::CString::StringVector* partNames = GUCEF_NULL );

    /** The vertex data a sub mesh draws from (its own or the shared data of the mesh) */
    static Ogre::VertexData* GetVertexData( const Ogre::MeshPtr& mesh, UInt32 subMeshIndex );

    /** The triangles an index count makes with the operation type of the sub mesh (0 for lines and points) */
    static UInt32 CountTriangles( Ogre::RenderOperation::OperationType operationType, UInt32 indexCount );

    private:

    COgreMeshInspector( void );
    COgreMeshInspector( const COgreMeshInspector& src );
    COgreMeshInspector& operator=( const COgreMeshInspector& src );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCHSTAGEOGRE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHSTAGEOGRE_COGREMESHINSPECTOR_H ? */
