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

#ifndef GUCEF_SFX_CINSTANCEBATCHFILE_H
#include "gucefSFX_CInstanceBatchFile.h"
#define GUCEF_SFX_CINSTANCEBATCHFILE_H
#endif /* GUCEF_SFX_CINSTANCEBATCHFILE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CINSTANCECELLPARTITION_H
#include "pluginglueOGRE_CInstanceCellPartition.h"
#define GUCEF_PLUGINGLUE_OGRE_CINSTANCECELLPARTITION_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CINSTANCECELLPARTITION_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_MACROS_H
#include "pluginglueOGRE_macros.h"
#define GUCEF_PLUGINGLUE_OGRE_MACROS_H
#endif /* GUCEF_PLUGINGLUE_OGRE_MACROS_H ? */

#include "OgreMesh.h"
#include "OgreMaterial.h"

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
 *  Draws instance batches (SFX::CInstanceBatchFile) in an Ogre scene: the instances of a batch are sorted in the cells of a grid,
 *  and every cell gets a scene node at its centre with one CInstancedCellRenderable for each entity of the cooked scene
 *  that the batch names as its mesh. The cells are children of the node the batch is built under, so the transform of that
 *  node places the batch, and the positions of the instances are relative to the origin of the batch.
 *
 *  The materials of the meshes are cloned once as "<name>/instanced<n>" (n is the texture coordinate with the instance
 *  matrix; "<name>/instanced<n>/dither" with the level of detail dither) with the sub render state GUCEF_Transform
 *  (CTransformSubRenderState, instanced on n) in place of the transform stage, so the run time shader system must run. The
 *  settings of a GUCEF_Transform of the source material are kept. Every clone gets a shadow caster material
 *  "<clone>/caster" with the same transform, so the instances cast their shadows where they are drawn.
 *  The scripts of the materials and the mesh resources must be available in the resource group when Build() is called.
 *
 *  A batch of objects that are single things of the scene ("instanceBatchStatic" of its node, what the cooker writes for the objects that
 *  repeat a mesh) must be seen on every hardware: Build() with 'canUseEntities' makes an entity per instance where instances cannot be
 *  drawn: the render system draws none, or the mesh has a transparent material (drawn from far to near, object by object), a skeleton or
 *  too many texture coordinates.
 *
 *  Levels of detail that are meshes of their own (manual levels, impostors) are drawn with instanced clones of their own materials and
 *  always cross-fade with a dither ("/dither"). A mesh with such levels whose first level has cut out materials is a tree: its
 *  materials bend in the wind of CWindSettings ("/sway") and every instance casts the shadow of the last level that is no impostor.
 *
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
     *  @param canUseEntities whether the instances are drawn as entities when they cannot be drawn as instances
     */
    bool Build( Ogre::SceneManager& scene, Ogre::SceneNode& parent, const SFX::CInstanceBatchFile::SBatch& batch,
                const CORE::CString& resourceGroup, CORE::CString& problem, bool canUseEntities = false );

    /** False: batches with 'canUseEntities' are drawn as entities whatever the hardware can do. True until set */
    void SetInstancingWanted( bool wanted );

    bool IsInstancingWanted( void ) const;

    /** The entities made for batches that are not drawn as instances */
    UInt32 GetPlacedEntityCount( void ) const;

    /**
     *  Builds the batches that nodes of a loaded DotScene name: for every node below 'root' (root included) with the user
     *  data "instanceBatchFile" (the resource name of a ".gupinst" file) and "instanceBatch" (the index of the batch in
     *  it, 0 when absent) the batch is built under that node, with entities allowed when "instanceBatchStatic" is true. Every file is read once; 'prepare' (when set) is called for the mesh
     *  of each batch before it is built. Returns the number of batches built;
     *  a batch that fails is logged and skipped, the text of the first failure goes in 'problem'.
     */
    UInt32 BuildFromSceneNodes( Ogre::SceneManager& scene, Ogre::SceneNode& root, const CORE::CString& resourceGroup, CORE::CString& problem,
                              TPrepareResourceCallback prepare = GUCEF_NULL, void* userData = GUCEF_NULL );

    /** Reads a ".gupinst" file from a resource group of Ogre */
    static bool LoadBatchFile( const CORE::CString& resourceGroup, const CORE::CString& resourceName, SFX::CInstanceBatchFile& file, CORE::CString& problem );

    /**
     *  The dither band of the level of detail crossfade of the batches built from now on, as a fraction of a level value
     *  (CInstancedCellRenderable::DefaultLodDitherBand is that of Unreal's dithered transition); 0 (the default): the
     *  instanced materials get no dither, except those whose source material has a GUCEF_Transform with 'lod_dither',
     *  whose objects get the default band, and those of a mesh with levels that are meshes of their own, which always
     *  cross-fade (CInstancedCellRenderable::DefaultLevelMeshDitherBand)
     */
    void SetLodDitherBand( Float32 band );
    Float32 GetLodDitherBand( void ) const;

    /** The index of the built batch with a name (SFX::CInstanceBatchFile::SBatch::name); -1 when there is none */
    Int32 FindBuiltBatch( const CORE::CString& name ) const;

    /** The objects of a built batch: one per entity of its mesh for every cell */
    UInt32 GetBuiltObjectCount( UInt32 batchIndex ) const;

    /**
     *  An object of a built batch; 'instances' gets the indices (in the batch) of the instances it draws, in the order of the
     *  instances of the object. NULL for an index out of range. The objects stay valid until Clear().
     */
    CInstancedCellRenderable* GetBuiltObject( UInt32 batchIndex, UInt32 objectIndex, const CInstanceCellPartition::TIndexVector*& instances ) const;

    /**
     *  Takes the cells of one built batch out of the scene (the objects and the cell nodes). The materials stay for the batches that
     *  follow; the index becomes free and the next Build() uses it again, the indices of the other batches do not change. False for an
     *  index that is no built batch.
     */
    bool ReleaseBatch( UInt32 batchIndex );

    /** Takes everything made out of the scene: the objects, the cell nodes and the cloned materials */
    void Clear( void );

    UInt32 GetBatchCount( void ) const;

    UInt32 GetCellCount( void ) const;

    /** The instances of all batches, counted once per batch (not per entity of the mesh) */
    UInt32 GetInstanceCount( void ) const;

    /** The objects made: one per entity of the mesh of the batch for every cell */
    UInt32 GetObjectCount( void ) const;

    /** The indices of the batches built since the last Clear(), for the decals that project onto their instances; GetBuiltBatch() is false for an index that was released */
    UInt32 GetBuiltBatchCount( void ) const;

    /**
     *  A built batch: the node it was built under and the batch with its instance transforms. The world transform of
     *  instance i is that of 'parent' times the translation by the origin of the batch times the transform of the instance
     *  (CInstanceCellPartition::MakeRows of its position, rotation and scale).
     */
    bool GetBuiltBatch( UInt32 batchIndex, Ogre::SceneNode*& parent, const SFX::CInstanceBatchFile::SBatch*& batch ) const;

    /** The entities of the mesh of a built batch */
    UInt32 GetBuiltEntityCount( UInt32 batchIndex ) const;

    /**
     *  An entity of a built batch: its mesh, the matrix that places it in the space of an instance (3 x 4, rows) and the
     *  materials it is drawn with, one per submesh
     */
    bool GetBuiltEntity( UInt32 batchIndex, UInt32 entityIndex, Ogre::MeshPtr& mesh, Float32 rows[ 12 ], GUCEF::vector< Ogre::MaterialPtr >& materials ) const;

    private:

    static const UInt32 NoBatch = 0xFFFFFFFF;

    struct SCell
    {
        Ogre::SceneNode* node;
        GUCEF::vector< CInstancedCellRenderable* > objects;
        bool hasEntities;                                   /**< the node has a node with entities per instance below it, and no objects */
        UInt32 batch;                                       /**< the built batch; NoBatch for a batch that failed */
        CInstanceCellPartition::TIndexVector instances;     /**< the instances of the batch in the cell */
    };
    typedef GUCEF::vector< SCell > TCellVector;

    class SBuiltBatch
    {
        public:

        SBuiltBatch( void ) : parent( GUCEF_NULL ) {}

        Ogre::SceneNode* parent;                                            /**< NULL for an index that was released */
        SFX::CInstanceBatchFile::SBatch batch;
        GUCEF::vector< Ogre::MeshPtr > meshes;
        GUCEF::vector< Float32 > rows;                                      /**< 12 per entity */
        GUCEF::vector< GUCEF::vector< Ogre::MaterialPtr > > materials;      /**< per entity, per submesh */
    };
    typedef GUCEF::vector< SBuiltBatch > TBuiltBatchVector;

    CInstanceBatchBuilder( const CInstanceBatchBuilder& src );
    CInstanceBatchBuilder& operator=( const CInstanceBatchBuilder& src );

    void ForgetCells( size_t firstCell );

    void DestroyCell( SCell& cell );

    /** The instanced clone of a material, noted for Clear() when it is new; NULL with a text in 'problem' when it cannot be made */
    Ogre::MaterialPtr MakeInstanced( const Ogre::String& name, const Ogre::String& group, UInt32 texCoord, bool isDithered, bool isSwaying, CORE::CString& problem );

    /** Keeps a batch that was built; its index */
    UInt32 AddBuiltBatch( SBuiltBatch& built, Ogre::SceneNode& parent, const SFX::CInstanceBatchFile::SBatch& batch );

    Float32 m_cellSize;
    Ogre::SceneManager* m_scene;
    TCellVector m_cells;
    TBuiltBatchVector m_builtBatches;
    GUCEF::vector< UInt32 > m_freeBatchSlots;           /**< indices of m_builtBatches that were released */
    CORE::CString::StringVector m_materialNames;        /**< the cloned materials and shadow casters made here, "name|group" */
    Float32 m_lodDitherBand;
    bool m_isInstancingWanted;
    UInt32 m_placedEntityCount;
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
