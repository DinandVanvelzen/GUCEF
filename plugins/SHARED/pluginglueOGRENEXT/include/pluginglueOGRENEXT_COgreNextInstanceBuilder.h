/*
 *  pluginglueOGRENEXT: Support library of the OgreNext plugin set: OgreNext Root setup, log, plugin loading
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

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTINSTANCEBUILDER_H
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTINSTANCEBUILDER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_SFX_CINSTANCEBATCHFILE_H
#include "gucefSFX_CInstanceBatchFile.h"
#define GUCEF_SFX_CINSTANCEBATCHFILE_H
#endif /* GUCEF_SFX_CINSTANCEBATCHFILE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H
#include "pluginglueOGRENEXT_macros.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H ? */

#include "OgrePrerequisites.h"
#include "OgreMatrix4.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CIOgreNextSceneImporter;
class COgreNextInstanceField;

/**
 *  Places the instance batches of a scene (SFX::CInstanceBatchFile, the files .gupinst): one static Item per instance and per item of the mesh
 *  of the batch. OgreNext draws equal Items in one instanced draw and culls them on its worker threads. A batch of many instances (SetFieldThreshold()) is a
 *  COgreNextInstanceField instead, which needs much less for each of them. It is not when a mesh or a material of it cannot be in a field, or when its
 *  instances need Items (KeepItems()): baked light gives each one a place of its own.
 *
 *  The mesh of a batch is a mesh resource, or a scene of the SceneFormat of OgreNext whose items an instance shows all. A scene needs an
 *  importer. The materials of a batch replace those of the mesh by the index of the sub item, counted over all items of the scene.
 *
 *  The instances are drawn up to the distance "visibleTo" of the batch and fade out before it (SetFadeFraction()). Their pixels
 *  nearer than "visibleFrom" are left out; that needs materials of the PBS of GUCEF. The wind distance is not used.
 *
 *  A batch is static: its instances stay where the parent was when it was made. Use from the thread that renders
 */
class GUCEF_PLUGINGLUE_OGRENEXT_EXPORT_CPP COgreNextInstanceBuilder
{
    public:

    /** 'importer' reads the scenes among the meshes and stays the caller's, NULL for none */
    explicit COgreNextInstanceBuilder( CIOgreNextSceneImporter* importer = GUCEF_NULL );

    ~COgreNextInstanceBuilder();

    enum EDefaults
    {
        DefaultFieldThreshold = 2048
    };

    /** The number of instances from which on a batch is a field, 0 for never. For the batches that come */
    void SetFieldThreshold( UInt32 instanceCount );
    UInt32 GetFieldThreshold( void ) const;

    /** The part of "visibleTo" over which the instances fade, 0.1 at first, 0 for none. For the batches that come; needs the PBS of GUCEF */
    void SetFadeFraction( Float32 fraction );
    Float32 GetFadeFraction( void ) const;

    /** The batch of that name gets Items, and a record of the object data for each of them. Before Build() */
    void KeepItems( const CORE::CString& batch );

    /** Adds a batch under the transform that 'parent' has now, or that of the scene when it is NULL. False with the reason; nothing of the
     *  batch is left behind then. A batch without instances succeeds and has none */
    bool Build( Ogre::SceneManager& sceneManager, const Ogre::SceneNode* parent, const SFX::CInstanceBatchFile::SBatch& batch, const CORE::CString& resourceGroup, CORE::CString& problem );

    /** Destroys the instances of all batches. The scene manager has to be there */
    void Clear( void );

    /** Shows or hides the instances of all batches that there are */
    void SetVisible( bool visible ) const;

    UInt32 GetBatchCount( void ) const;

    /** The index of a batch by its name, -1 when there is none */
    Int32 FindBatch( const CORE::CString& name ) const;

    UInt32 GetInstanceCount( UInt32 batch ) const;

    /** The number of items that each instance of a batch has */
    UInt32 GetItemsPerInstance( UInt32 batch ) const;

    /** NULL for a batch of Items and when the index is out of range */
    const COgreNextInstanceField* GetField( UInt32 batch ) const;

    /** NULL when an index is out of range or the batch is a field */
    Ogre::Item* GetItem( UInt32 batch, UInt32 instance, UInt32 item ) const;

    private:

    /** An item of the mesh of a batch: what it shows and where, relative to the instance */
    class CPart
    {
        public:

        CPart( void );

        Ogre::MeshPtr mesh;
        Ogre::Matrix4 transform;
        GUCEF::vector< Ogre::HlmsDatablock* > datablocks;    /**< one per sub item */
    };
    typedef GUCEF::vector< CPart > TPartVector;

    class CBuiltBatch
    {
        public:

        CBuiltBatch( void );

        CORE::CString name;
        Ogre::SceneManager* sceneManager;
        UInt32 itemsPerInstance;
        UInt32 instanceCount;
        COgreNextInstanceField* field;                       /**< NULL for a batch of items */
        GUCEF::vector< UInt32 > records;                     /**< the records of the object data with the fade range */
        GUCEF::vector< Ogre::Item* > items;                  /**< each on a node of its own */
    };
    typedef GUCEF::vector< CBuiltBatch > TBuiltBatchVector;

    bool FindParts( Ogre::SceneManager& sceneManager, const CORE::CString& mesh, const CORE::CString& resourceGroup, TPartVector& parts, CORE::CString& problem ) const;

    static void CollectParts( Ogre::SceneNode& node, TPartVector& parts );

    static void DestroyNode( Ogre::SceneManager& sceneManager, Ogre::SceneNode& node );

    static void Destroy( CBuiltBatch& batch );

    COgreNextInstanceBuilder( const COgreNextInstanceBuilder& src );              /**< not implemented */
    COgreNextInstanceBuilder& operator=( const COgreNextInstanceBuilder& src );   /**< not implemented */

    private:

    CIOgreNextSceneImporter* m_importer;
    UInt32 m_fieldThreshold;
    Float32 m_fadeFraction;
    CORE::CString::StringVector m_itemBatches;               /**< the names of KeepItems() */
    TBuiltBatchVector m_batches;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRENEXT */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTINSTANCEBUILDER_H ? */
