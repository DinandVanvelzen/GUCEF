/*
 *  pluginglueOGRE: Puts the instance batches of a scene in the Ogre scene as instanced cells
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CINSTANCEBATCHBUILDER_H
#define GUCEF_PLUGINGLUE_OGRE_CINSTANCEBATCHBUILDER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PLUGINGLUE_OGRE_CINSTANCEBATCHFILE_H
#include "pluginglueOGRE_CInstanceBatchFile.h"
#define GUCEF_PLUGINGLUE_OGRE_CINSTANCEBATCHFILE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CINSTANCEBATCHFILE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      FORWARD DECLARATIONS                                               //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace Ogre {
class SceneManager;
class SceneNode;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRE {

class CInstancedCellRenderable;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Draws instance batches (CInstanceBatchFile) in an Ogre scene: the instances of a batch are sorted in the cells of a grid,
 *  and every cell gets a scene node at its centre with one CInstancedCellRenderable for each entity of the cooked scene
 *  that the batch names as its mesh. The cells are children of the node the batch is built under, so the transform of that
 *  node places the batch, and the positions of the instances are relative to the origin of the batch.
 *
 *  The materials of the meshes are cloned once as "<name>/instanced<n>" (n is the texture coordinate with the instance
 *  matrix) with the 'instanced' transform stage of the run time shader system, so the run time shader system must run.
 *  The scripts of the materials and the mesh resources must be available in the resource group when Build() is called.
 *  Everything made is taken out again by Clear(), which has to run before the scene nodes the batches hang under are destroyed.
 */
class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP CInstanceBatchBuilder
{
    public:

    static const Float32 DefaultCellSize;               /**< 64 metres */

    /** Called before the batch with the mesh resource is built, to make what the mesh needs available (for example parse the material scripts next to it) */
    typedef void ( *TPrepareResourceCallback )( const CORE::CString& resourceGroup, const CORE::CString& meshResource, void* userData );

    CInstanceBatchBuilder( void );

    ~CInstanceBatchBuilder();

    /** The edge of the cubes in metres that the instances are sorted in; takes effect for the next Build(); values not above 0 are ignored */
    void SetCellSize( Float32 cellSize );

    Float32 GetCellSize( void ) const;

    /**
     *  Builds one batch under 'parent'. The mesh of the batch is a cooked scene (".scene") or a mesh (".mesh") of the resource
     *  group; its entities with their transform in the scene are drawn once for every instance. A batch without instances
     *  succeeds and makes nothing. False with a text in 'problem' when the mesh cannot be loaded, the run time shader system
     *  does not run or a mesh does not fit; what was made for the batch up to then stays until Clear().
     */
    bool Build( Ogre::SceneManager& scene, Ogre::SceneNode& parent, const CInstanceBatchFile::SBatch& batch,
                const CORE::CString& resourceGroup, CORE::CString& problem );

    /**
     *  Builds the batches that nodes of a loaded DotScene name: for every node below 'root' (root included) with the user
     *  data "instanceBatchFile" (the resource name of a ".gupinst" file) and "instanceBatch" (the index of the batch in
     *  it, 0 when absent) the batch is built under that node. Every file is read once; 'prepare' (when set) is called for the mesh
     *  of each batch before it is built. Returns the number of batches built;
     *  a batch that fails is logged and skipped, the text of the first failure goes in 'problem'.
     */
    UInt32 BuildFromSceneNodes( Ogre::SceneManager& scene, Ogre::SceneNode& root, const CORE::CString& resourceGroup, CORE::CString& problem,
                              TPrepareResourceCallback prepare = GUCEF_NULL, void* userData = GUCEF_NULL );

    /** Reads a ".gupinst" file from a resource group of Ogre */
    static bool LoadBatchFile( const CORE::CString& resourceGroup, const CORE::CString& resourceName, CInstanceBatchFile& file, CORE::CString& problem );

    /** Takes everything made out of the scene: the objects, the cell nodes and the cloned materials */
    void Clear( void );

    UInt32 GetBatchCount( void ) const;

    UInt32 GetCellCount( void ) const;

    /** The instances of all batches, counted once per batch (not per entity of the mesh) */
    UInt32 GetInstanceCount( void ) const;

    /** The objects made: one per entity of the mesh of the batch for every cell */
    UInt32 GetObjectCount( void ) const;

    private:

    struct SCell
    {
        Ogre::SceneNode* node;
        GUCEF::vector< CInstancedCellRenderable* > objects;
    };
    typedef GUCEF::vector< SCell > TCellVector;

    CInstanceBatchBuilder( const CInstanceBatchBuilder& src );
    CInstanceBatchBuilder& operator=( const CInstanceBatchBuilder& src );

    Float32 m_cellSize;
    Ogre::SceneManager* m_scene;
    TCellVector m_cells;
    CORE::CString::StringVector m_materialNames;        /**< the cloned materials made here, "name|group" */
    UInt32 m_batchCount;
    UInt32 m_instanceCount;
    UInt32 m_objectCount;
    UInt32 m_serial;
};

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_OGRE_CINSTANCEBATCHBUILDER_H ? */
