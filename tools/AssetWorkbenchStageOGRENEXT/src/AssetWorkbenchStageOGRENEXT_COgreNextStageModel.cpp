/*
 *  AssetWorkbenchStageOGRENEXT: the model of a stage of the cook target "ogrenext"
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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <math.h>
#include <string.h>

#include <OgreRoot.h>
#include <OgreException.h>
#include <OgreSceneManager.h>
#include <OgreSceneNode.h>
#include <OgreItem.h>
#include <OgreSubItem.h>
#include <OgreMeshManager.h>
#include <OgreMeshManager2.h>
#include <OgreMesh.h>
#include <OgreMesh2.h>
#include <OgreSubMesh2.h>
#include <OgreHlmsManager.h>
#include <OgreHlms.h>
#include <OgreHlmsDatablock.h>
#include <OgreOldSkeletonManager.h>
#include <OgreSkeleton.h>
#include <Animation/OgreSkeletonDef.h>
#include <Animation/OgreSkeletonInstance.h>
#include <Animation/OgreSkeletonManager.h>
#include <Animation/OgreBone.h>

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "pluginglueOGRENEXT_COgreNextRenderContextScope.h"

#ifndef GUCEF_ANIMPLUGIN_OGRE_COGRESKELETONIMPORTER_H
#include "animpluginOGRE_COgreSkeletonImporter.h"
#define GUCEF_ANIMPLUGIN_OGRE_COGRESKELETONIMPORTER_H
#endif /* GUCEF_ANIMPLUGIN_OGRE_COGRESKELETONIMPORTER_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRE_COGRECLIPIMPORTER_H
#include "animpluginOGRE_COgreClipImporter.h"
#define GUCEF_ANIMPLUGIN_OGRE_COGRECLIPIMPORTER_H
#endif /* GUCEF_ANIMPLUGIN_OGRE_COGRECLIPIMPORTER_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRE_OGREMATHFUNCTIONS_H
#include "animpluginOGRE_OgreMathFunctions.h"
#define GUCEF_ANIMPLUGIN_OGRE_OGREMATHFUNCTIONS_H
#endif /* GUCEF_ANIMPLUGIN_OGRE_OGREMATHFUNCTIONS_H ? */

#ifndef ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTWORKBENCHSTAGE_H
#include "AssetWorkbenchStageOGRENEXT_COgreNextWorkbenchStage.h"
#define ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTWORKBENCHSTAGE_H
#endif /* ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTWORKBENCHSTAGE_H ? */

#ifndef ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTSTAGEPREPAREDMODEL_H
#include "AssetWorkbenchStageOGRENEXT_COgreNextStagePreparedModel.h"
#define ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTSTAGEPREPAREDMODEL_H
#endif /* ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTSTAGEPREPAREDMODEL_H ? */

#ifndef ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTMESHINSPECTOR_H
#include "AssetWorkbenchStageOGRENEXT_COgreNextMeshInspector.h"
#define ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTMESHINSPECTOR_H
#endif /* ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTMESHINSPECTOR_H ? */

#ifndef ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTWORKBENCHDATABLOCKS_H
#include "AssetWorkbenchStageOGRENEXT_COgreNextWorkbenchDatablocks.h"
#define ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTWORKBENCHDATABLOCKS_H
#endif /* ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTWORKBENCHDATABLOCKS_H ? */

#include "AssetWorkbenchStageOGRENEXT_COgreNextStageModel.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCHSTAGEOGRENEXT {

using namespace ASSETWORKBENCH;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const UInt32 MaxMaterialChoices = 300;

typedef MATH::CTTransform3D< Float32 > TJointTransform;

template < class T >
CORE::CTSharedPtr< const T, MT::CMutex >
Share( T* object )
{
    // filled through a pointer to the mutable object, shared as immutable
    CORE::CTSharedPtr< T, MT::CMutex > owned( object );
    return CORE::CTSharedPtr< const T, MT::CMutex >( owned );
}

/** The skeleton that a mesh of a file names goes from its managers: a mesh of that name loaded later makes that skeleton again */
void
RemoveSkeleton( const Ogre::String& skeletonName )
{
    if ( skeletonName.empty() )
        return;
    if ( GUCEF_NULL != Ogre::SkeletonManager::getSingletonPtr() )
        Ogre::SkeletonManager::getSingleton().remove( Ogre::IdString( skeletonName ) );
    Ogre::v1::OldSkeletonManager* manager = Ogre::v1::OldSkeletonManager::getSingletonPtr();
    if ( GUCEF_NULL != manager && manager->resourceExists( skeletonName ) )
        manager->remove( skeletonName );
}

/** The meshes that a model of any stage shows, with the number of models: the last one to let go of a mesh takes it out of its manager */
typedef GUCEF::map< const void*, UInt32 > TShownMeshMap;

TShownMeshMap&
GetShownMeshes( void )
{
    static TShownMeshMap shown;
    return shown;
}

/** The v2 meshes that were made by importing a v1 mesh: they are loaded from a file like any other, whatever the manager says of them */
typedef GUCEF::set< const void* > TImportedMeshSet;

TImportedMeshSet&
GetImportedMeshes( void )
{
    static TImportedMeshSet imported;
    return imported;
}

bool
IsMeshShown( const Ogre::MeshPtr& mesh )
{
    return mesh && GetShownMeshes().find( mesh.get() ) != GetShownMeshes().end();
}

void
AddShown( const Ogre::MeshPtr& mesh )
{
    if ( mesh )
        ++GetShownMeshes()[ mesh.get() ];
}

void
RemoveShown( const Ogre::MeshPtr& mesh )
{
    if ( !mesh )
        return;
    TShownMeshMap::iterator i = GetShownMeshes().find( mesh.get() );
    if ( i == GetShownMeshes().end() )
        return;
    if ( i->second > 1 )
        --i->second;
    else
        GetShownMeshes().erase( i );
}

/** A mesh read from a file goes from its manager, with the v1 mesh it was imported from: a mesh of that name loaded later is read again */
void
RemoveMesh( const Ogre::MeshPtr& mesh, const Ogre::v1::MeshPtr& meshV1 )
{
    Ogre::String skeletonName;
    if ( mesh )
    {
        skeletonName = mesh->getSkeletonName();
        GetImportedMeshes().erase( mesh.get() );
        Ogre::MeshManager::getSingleton().remove( mesh );
    }
    if ( meshV1 )
        Ogre::v1::MeshManager::getSingleton().remove( meshV1 );
    RemoveSkeleton( skeletonName );
}

/** The v1 mesh of the v1 manager that a v2 mesh was imported from, found by the name and group they share; empty without one */
Ogre::v1::MeshPtr
FindImportSource( const Ogre::MeshPtr& mesh )
{
    return Ogre::v1::MeshManager::getSingleton().getByName( mesh->getName(), mesh->getGroup() );
}

GEOMETRY::CTAxisAlignedBox3D< Float32 >
ToBox( const Ogre::Aabb& box )
{
    const Ogre::Vector3 low = box.getMinimum();
    const Ogre::Vector3 high = box.getMaximum();
    return GEOMETRY::CTAxisAlignedBox3D< Float32 >( MATH::CTPoint3D< Float32 >( low.x, low.y, low.z ), MATH::CTPoint3D< Float32 >( high.x, high.y, high.z ) );
}

/** Makes the names of the wireframe copies of the datablocks unique over the models of the process */
UInt32
NextCopySerial( void )
{
    static UInt32 serial = 0;
    return ++serial;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

COgreNextStageModel::COgreNextStageModel( COgreNextWorkbenchStage& stage )
    : CIStageModel()
    , m_stage( stage )
    , m_mesh()
    , m_meshV1()
    , m_item( GUCEF_NULL )
    , m_node( GUCEF_NULL )
    , m_meshName()
    , m_groupName()
    , m_statistics()
    , m_displayMode( STAGEDISPLAYMODE_SHADED )
    , m_baseMaterials()
    , m_materialChosen()
    , m_subMeshVisible()
    , m_wireframeCopies()
    , m_meshIsManual( false )
    , m_importedFromV1( false )
    , m_visible( true )
    , m_geometryBounds()
    , m_hasGeometryBounds( false )
    , m_partBounds()
    , m_partNames()
    , m_holdNext( false )
    , m_heldMesh()
    , m_heldMeshV1()
    , m_heldMeshIsManual( false )
    , m_weights()
    , m_morph()
    , m_sockets( *this )
    , m_animated()
    , m_skeletonDefinition()
    , m_handleToJoint()
    , m_displayJoints()
    , m_displayBones()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COgreNextStageModel::~COgreNextStageModel()
{GUCEF_TRACE;

    m_holdNext = false;
    Unload();
    ReleaseHeld();
}

/*-------------------------------------------------------------------------*/

Ogre::Item*
COgreNextStageModel::GetItem( void ) const
{GUCEF_TRACE;

    return m_item;
}

/*-------------------------------------------------------------------------*/

ANIMPLUGINOGRENEXT::COgreNextAnimatedItem&
COgreNextStageModel::GetAnimatedItem( void )
{GUCEF_TRACE;

    return m_animated;
}

/*-------------------------------------------------------------------------*/

const Ogre::MeshPtr&
COgreNextStageModel::GetMesh( void ) const
{GUCEF_TRACE;

    return m_mesh;
}

/*-------------------------------------------------------------------------*/

Ogre::SceneNode*
COgreNextStageModel::GetNode( void ) const
{GUCEF_TRACE;

    return m_node;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextStageModel::IsImportedFromV1( void ) const
{GUCEF_TRACE;

    return m_importedFromV1;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextStageModel::IsEngineUp( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != Ogre::Root::getSingletonPtr();
}

/*-------------------------------------------------------------------------*/

CIStageMorphWeights&
COgreNextStageModel::GetMorphWeights( void )
{GUCEF_TRACE;

    return m_morph;
}

/*-------------------------------------------------------------------------*/

CIStageSocketAttachment&
COgreNextStageModel::GetSocketAttachment( void )
{GUCEF_TRACE;

    return m_sockets;
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageModel::SetTransform( const MATH::CTTransform3D< Float32 >& transform )
{GUCEF_TRACE;

    Ogre::SceneNode* content = m_stage.GetContentNode();
    if ( GUCEF_NULL == content )
        return;
    content->setOrientation( Ogre::Quaternion( transform.rotation.w, transform.rotation.x, transform.rotation.y, transform.rotation.z ) );
    content->setPosition( Ogre::Vector3( transform.position.x, transform.position.y, transform.position.z ) );
    m_stage.MarkDirty();
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageModel::SetOwnTransform( const MATH::CTTransform3D< Float32 >& transform, Float32 scale )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_node )
        return;
    m_node->setOrientation( Ogre::Quaternion( transform.rotation.w, transform.rotation.x, transform.rotation.y, transform.rotation.z ) );
    m_node->setPosition( Ogre::Vector3( transform.position.x, transform.position.y, transform.position.z ) );
    m_node->setScale( scale, scale, scale );
    m_stage.MarkDirty();
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageModel::SetVisible( bool visible )
{GUCEF_TRACE;

    m_visible = visible;
    if ( GUCEF_NULL == m_item )
        return;
    // the weight display stands in for the item while it is there
    if ( m_weights.IsAttached() )
    {
        m_item->setVisible( false );
        m_weights.GetItem()->setVisible( visible );
    }
    else
        m_item->setVisible( visible );
    m_stage.MarkDirty();
}

/*-------------------------------------------------------------------------*/

bool
COgreNextStageModel::GetWorldBounds( GEOMETRY::CTAxisAlignedBox3D< Float32 >& bounds ) const
{GUCEF_TRACE;

    bounds = GEOMETRY::CTAxisAlignedBox3D< Float32 >();
    if ( GUCEF_NULL == m_item || GUCEF_NULL == m_node )
        return false;
    // the node transforms of OgreNext are derived once per frame: the bounds of the item are brought up to date from the nodes of the chain
    const Ogre::Aabb box = m_item->getWorldAabbUpdated();
    if ( box.mHalfSize.x < 0.0f || !( box.mCenter.x - box.mCenter.x == 0.0f ) || !( box.mHalfSize.x - box.mHalfSize.x == 0.0f ) )
        return false;
    bounds = ToBox( box );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextStageModel::Load( const CORE::CString& group, const CORE::CString& name, CIStagePreparedModel* prepared, CORE::CString& problem )
{GUCEF_TRACE;

    Unload();
    if ( !m_stage.IsInitialized() || GUCEF_NULL == m_stage.GetSceneManager() )
    {
        problem = "the stage is not initialized";
        return false;
    }

    COgreNextStagePreparedModel* ogrePrepared = GUCEF_NULL == prepared ? GUCEF_NULL : dynamic_cast< COgreNextStagePreparedModel* >( prepared );
    if ( GUCEF_NULL != prepared && GUCEF_NULL == ogrePrepared )
    {
        problem = "the prepared model is not one of the OgreNext line";
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "COgreNextStageModel: " << problem );
        return false;
    }
    if ( GUCEF_NULL != ogrePrepared && !ogrePrepared->IsValid() )
        ogrePrepared = GUCEF_NULL;

    PLUGINGLUE::OGRENEXT::COgreNextRenderContextScope contextScope;
    try
    {
        Ogre::MeshManager& meshes = Ogre::MeshManager::getSingleton();
        Ogre::v1::MeshManager& meshesV1 = Ogre::v1::MeshManager::getSingleton();
        Ogre::MeshPtr existing = meshes.getByName( name.STL_String(), group.STL_String() );
        const bool existingImported = existing && GetImportedMeshes().find( existing.get() ) != GetImportedMeshes().end();

        // a mesh that the application made itself (a manual mesh) is shown as it is; one that was read from a file is read again, as
        // the file may have changed, unless another model shows it
        m_meshIsManual = existing && existing->isManuallyLoaded() && !existingImported;
        m_importedFromV1 = false;
        if ( m_meshIsManual )
        {
            m_mesh = existing;
            m_mesh->load();
        }
        else
        if ( existing && existing->isLoaded() && IsMeshShown( existing ) )
        {
            // another view shows it: that view keeps its mesh, this one shows the same; the last view that lets go of it takes it out of the manager
            m_mesh = existing;
            m_importedFromV1 = existingImported;
            m_meshV1 = existingImported ? FindImportSource( existing ) : Ogre::v1::MeshPtr();
        }
        else
        {
            // a mesh that was prepared on a thread of a pool is the one that is loaded; any other of that name is taken away
            Ogre::MeshPtr preparedMesh;
            Ogre::v1::MeshPtr preparedMeshV1;
            bool isV1 = false;
            if ( GUCEF_NULL != ogrePrepared )
            {
                isV1 = ogrePrepared->IsV1();
                preparedMesh = ogrePrepared->GetMesh();
                preparedMeshV1 = ogrePrepared->GetMeshV1();
            }
            else
            if ( !COgreNextStagePreparedModel::IsV1MeshFile( group, name, isV1, problem ) )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "COgreNextStageModel: The model " << name << " cannot be loaded: " << problem );
                return false;
            }
            Ogre::v1::MeshPtr existingV1 = meshesV1.getByName( name.STL_String(), group.STL_String() );
            if ( existing && !( preparedMesh && preparedMesh == existing ) )
                RemoveMesh( existing, existingImported ? existingV1 : Ogre::v1::MeshPtr() );
            if ( isV1 )
            {
                if ( existingV1 && !( preparedMeshV1 && preparedMeshV1 == existingV1 ) && !existingImported )
                    meshesV1.remove( existingV1 );
                m_meshV1 = preparedMeshV1 ? preparedMeshV1 : Ogre::static_pointer_cast< Ogre::v1::Mesh >( meshesV1.createOrRetrieve( name.STL_String(), group.STL_String(), false, GUCEF_NULL, GUCEF_NULL,
                                                                                                                                       Ogre::v1::HardwareBuffer::HBU_STATIC_WRITE_ONLY,
                                                                                                                                       Ogre::v1::HardwareBuffer::HBU_STATIC_WRITE_ONLY, true, true ).first );
                m_meshV1->load();
                // the full precision layout of the file, as the cooker of the line writes meshes: no half floats, no QTangents
                m_mesh = meshes.createByImportingV1( name.STL_String(), group.STL_String(), m_meshV1.get(), false, false, false );
                GetImportedMeshes().insert( m_mesh.get() );
                m_importedFromV1 = true;
            }
            else
            {
                m_mesh = preparedMesh ? preparedMesh : Ogre::static_pointer_cast< Ogre::Mesh >( meshes.createOrRetrieve( name.STL_String(), group.STL_String(), false, GUCEF_NULL, GUCEF_NULL,
                                                                                                                           Ogre::BT_IMMUTABLE, Ogre::BT_IMMUTABLE, true, true ).first );
            }
            // with copies of the buffers in memory: the inspection reads the geometry from them
            m_mesh->setVertexBufferPolicy( Ogre::BT_IMMUTABLE, true );
            m_mesh->setIndexBufferPolicy( Ogre::BT_IMMUTABLE, true );
            m_mesh->load();
            if ( GUCEF_NULL != ogrePrepared )
            {
                // what the preparation made is used up
                Ogre::MeshPtr usedMesh;
                Ogre::v1::MeshPtr usedMeshV1;
                ogrePrepared->Take( usedMesh, usedMeshV1 );
            }
        }
        if ( !m_mesh )
        {
            problem = "there is no mesh";
            return false;
        }

        m_meshName = name;
        m_groupName = group;
        const UInt32 subMeshCount = (UInt32) m_mesh->getNumSubMeshes();
        m_baseMaterials.clear();
        for ( UInt32 i=0; i<subMeshCount; ++i )
            m_baseMaterials.push_back( CORE::CString( m_mesh->getSubMesh( i )->getMaterialName().c_str() ) );
        m_subMeshVisible.assign( subMeshCount, true );
        m_materialChosen.assign( subMeshCount, false );

        COgreNextMeshInspector::GetStatistics( m_mesh, m_statistics );
        if ( 0 == m_statistics.subMeshCount || 0 == m_statistics.vertexCount )
        {
            problem = "the model has no geometry: it was not read";
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "COgreNextStageModel: The model " << name << " has no geometry: it was not read" );
            ReleaseMesh();
            return false;
        }
        m_partBounds.clear();
        m_partNames.clear();
        m_hasGeometryBounds = COgreNextMeshInspector::GetGeometryBounds( m_mesh, m_geometryBounds, &m_partBounds, &m_partNames );
        if ( !m_hasGeometryBounds )
            m_geometryBounds = ToBox( m_mesh->getAabb() );

        // the datablocks are set below, by name or as the default one: the item does not look the names up itself
        m_item = m_stage.GetSceneManager()->createItem( m_mesh->getName(), m_mesh->getGroup(), Ogre::SCENE_DYNAMIC, false );
        m_node = m_stage.GetContentNode()->createChildSceneNode();
        m_node->attachObject( m_item );
        m_item->setVisible( m_visible );
        AddShown( m_mesh );

        m_displayMode = STAGEDISPLAYMODE_SHADED;
        m_stage.SetWireframe( false );
        ApplyMaterials();
        m_stage.MarkDirty();
        return true;
    }
    catch ( const Ogre::Exception& e )
    {
        problem = e.getDescription().c_str();
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "COgreNextStageModel: The model " << name << " cannot be loaded: " << e.getDescription() );
        Unload();
        return false;
    }
}

/*-------------------------------------------------------------------------*/

bool
COgreNextStageModel::LoadBuilt( const ASSETCONVERTER::CAssetScene& scene, const CORE::CDataNode& options, CORE::CString& problem )
{GUCEF_TRACE;

    problem = "the OgreNext stage shows no built model yet: it has no loader for a scene that the cooker of the line builds in memory";
    return false;
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageModel::HoldOnUnload( void )
{GUCEF_TRACE;

    m_holdNext = true;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextStageModel::HasHeld( void ) const
{GUCEF_TRACE;

    return (bool) m_heldMesh;
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageModel::ReleaseHeld( void )
{GUCEF_TRACE;

    if ( !m_heldMesh )
        return;
    if ( GUCEF_NULL != Ogre::Root::getSingletonPtr() )
    {
        try
        {
            PLUGINGLUE::OGRENEXT::COgreNextRenderContextScope contextScope;
            const bool shownElsewhere = IsMeshShown( m_heldMesh ) || m_heldMesh == m_mesh;
            if ( !m_heldMeshIsManual && !shownElsewhere )
                RemoveMesh( m_heldMesh, m_heldMeshV1 );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextStageModel: The held model cannot be let go of: " << e.getDescription() );
        }
    }
    m_heldMesh.reset();
    m_heldMeshV1.reset();
    m_heldMeshIsManual = false;
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageModel::DestroyWireframeCopies( void )
{GUCEF_TRACE;

    for ( size_t i=0; i<m_wireframeCopies.size(); ++i )
        if ( !m_wireframeCopies[ i ].IsNULLOrEmpty() )
            COgreNextWorkbenchDatablocks::Destroy( m_wireframeCopies[ i ] );
    m_wireframeCopies.clear();
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageModel::DestroyItem( void )
{GUCEF_TRACE;

    // what works on the item and its skeleton instance goes before the item
    m_sockets.Unbind();
    if ( m_animated.IsBound() )
        m_animated.Unbind( false );
    m_weights.Detach();
    if ( GUCEF_NULL == m_item && GUCEF_NULL == m_node )
        return;
    if ( GUCEF_NULL != Ogre::Root::getSingletonPtr() && GUCEF_NULL != m_stage.GetSceneManager() )
    {
        try
        {
            PLUGINGLUE::OGRENEXT::COgreNextRenderContextScope contextScope;
            if ( GUCEF_NULL != m_item )
            {
                m_node->detachObject( m_item );
                m_stage.GetSceneManager()->destroyItem( m_item );
            }
            if ( GUCEF_NULL != m_node && GUCEF_NULL != m_stage.GetContentNode() )
                m_stage.GetContentNode()->removeAndDestroyChild( m_node );
            DestroyWireframeCopies();

            // what is shown next starts from the coordinates of the stage
            if ( GUCEF_NULL != m_stage.GetContentNode() )
            {
                m_stage.GetContentNode()->setOrientation( Ogre::Quaternion::IDENTITY );
                m_stage.GetContentNode()->setPosition( Ogre::Vector3::ZERO );
            }
            m_stage.MarkDirty();
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextStageModel: The model cannot be taken out of the stage: " << e.getDescription() );
        }
    }
    RemoveShown( m_mesh );
    m_item = GUCEF_NULL;
    m_node = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageModel::OnStageShutdown( void )
{GUCEF_TRACE;

    DestroyItem();
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageModel::ReleaseMesh( void )
{GUCEF_TRACE;

    if ( !m_mesh )
    {
        m_meshV1.reset();
        return;
    }
    // held ones wait for ReleaseHeld(); the others go now unless another model shows the mesh
    if ( m_holdNext )
    {
        ReleaseHeld();
        m_heldMesh = m_mesh;
        m_heldMeshV1 = m_meshV1;
        m_heldMeshIsManual = m_meshIsManual;
    }
    else
    if ( GUCEF_NULL != Ogre::Root::getSingletonPtr() && !m_meshIsManual && !IsMeshShown( m_mesh ) )
    {
        try
        {
            PLUGINGLUE::OGRENEXT::COgreNextRenderContextScope contextScope;
            RemoveMesh( m_mesh, m_meshV1 );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextStageModel: The mesh cannot be let go of: " << e.getDescription() );
        }
    }
    m_mesh.reset();
    m_meshV1.reset();
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageModel::Unload( void )
{GUCEF_TRACE;

    DestroyItem();
    // the item is gone: the mesh counts as shown elsewhere only when another model has it
    ReleaseMesh();
    m_holdNext = false;
    m_meshName.Clear();
    m_groupName.Clear();
    m_statistics = SMeshStatistics();
    m_baseMaterials.clear();
    m_materialChosen.clear();
    m_subMeshVisible.clear();
    m_displayMode = STAGEDISPLAYMODE_SHADED;
    m_meshIsManual = false;
    m_importedFromV1 = false;
    m_geometryBounds = GEOMETRY::CTAxisAlignedBox3D< Float32 >();
    m_hasGeometryBounds = false;
    m_partBounds.clear();
    m_partNames.clear();
    m_skeletonDefinition = ANIMATION::TSkeletonDefinitionPtr();
    m_handleToJoint.clear();
}

/*-------------------------------------------------------------------------*/

bool
COgreNextStageModel::IsLoaded( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_item;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextStageModel::IsMadeByApplication( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_item && m_meshIsManual;
}

/*-------------------------------------------------------------------------*/

CORE::CString
COgreNextStageModel::GetSourceDescription( void ) const
{GUCEF_TRACE;

    if ( m_meshIsManual )
        return "made by the workbench";
    if ( m_importedFromV1 )
        return "a v1 mesh imported into a v2 mesh; its materials are replaced by the default datablock of the physically based HLMS";
    return "a v2 mesh of the cooked output for OgreNext";
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageModel::GetStatistics( SMeshStatistics& statistics ) const
{GUCEF_TRACE;

    statistics = m_statistics;
    // what the sub meshes hold is read from the mesh as it is now: a mesh that OgreNext unloaded has no vertex array objects any more
    statistics.subMeshVertexCounts.clear();
    statistics.subMeshTriangleCounts.clear();
    if ( !m_mesh )
        return;
    for ( UInt32 i=0; i<(UInt32) m_mesh->getNumSubMeshes(); ++i )
    {
        const Ogre::VertexArrayObject* vao = COgreNextMeshInspector::GetVao( m_mesh, i );
        UInt32 vertices = 0;
        UInt32 triangles = 0;
        if ( GUCEF_NULL != vao )
        {
            vertices = GUCEF_NULL == vao->getBaseVertexBuffer() ? 0 : (UInt32) vao->getBaseVertexBuffer()->getNumElements();
            triangles = COgreNextMeshInspector::CountTriangles( vao->getOperationType(), GUCEF_NULL == vao->getIndexBuffer() ? vertices : vao->getPrimitiveCount() );
        }
        statistics.subMeshVertexCounts.push_back( vertices );
        statistics.subMeshTriangleCounts.push_back( triangles );
    }
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageModel::RefreshMaterialStatistics( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_item )
        return;
    COgreNextMeshInspector::GetMaterialStatistics( m_baseMaterials, m_statistics );
}

/*-------------------------------------------------------------------------*/

bool
COgreNextStageModel::GetGeometryBounds( GEOMETRY::CTAxisAlignedBox3D< Float32 >& bounds,
                                        GUCEF::vector< GEOMETRY::CTAxisAlignedBox3D< Float32 > >* partBounds,
                                        CORE::CString::StringVector* partNames ) const
{GUCEF_TRACE;

    bounds = GEOMETRY::CTAxisAlignedBox3D< Float32 >();
    if ( GUCEF_NULL != partBounds )
        *partBounds = m_partBounds;
    if ( GUCEF_NULL != partNames )
        *partNames = m_partNames;
    if ( !m_mesh || !m_hasGeometryBounds )
        return false;
    bounds = m_geometryBounds;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextStageModel::ReadSubMesh( UInt32 subMeshIndex, SSubMeshGeometry& geometry ) const
{GUCEF_TRACE;

    return COgreNextMeshInspector::ReadSubMesh( m_mesh, subMeshIndex, geometry );
}

/*-------------------------------------------------------------------------*/

bool
COgreNextStageModel::ReadBoneAssignments( UInt32 subMeshIndex, CStageBoneAssignments& assignments ) const
{GUCEF_TRACE;

    assignments = CStageBoneAssignments();
    if ( !m_mesh || subMeshIndex >= (UInt32) m_mesh->getNumSubMeshes() )
        return false;
    // the joints of the assignments are the bones of the skeleton definition, whatever order the bones of the mesh have
    GetSkeletonDefinition();
    CStageBoneAssignments raw;
    if ( !COgreNextMeshInspector::ReadBoneAssignments( m_mesh, subMeshIndex, raw ) )
        return false;
    assignments.Reset( raw.GetVertexCount(), raw.GetInfluencesPerVertex() );
    for ( UInt32 v=0; v<raw.GetVertexCount(); ++v )
        for ( UInt32 k=0; k<raw.GetInfluencesPerVertex(); ++k )
            if ( raw.GetWeight( v, k ) > 0.0f )
                assignments.SetInfluence( v, k, ToJoint( raw.GetJoint( v, k ) ), raw.GetWeight( v, k ) );
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextStageModel::GetSubMeshCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_subMeshVisible.size();
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageModel::SetSubMeshVisible( UInt32 index, bool visible )
{GUCEF_TRACE;

    if ( index >= m_subMeshVisible.size() )
        return;
    m_subMeshVisible[ index ] = visible;
    ApplyMaterials();
}

/*-------------------------------------------------------------------------*/

CORE::CString
COgreNextStageModel::GetSubMeshMaterial( UInt32 index ) const
{GUCEF_TRACE;

    return index < m_baseMaterials.size() ? m_baseMaterials[ index ] : CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

CORE::CString
COgreNextStageModel::GetSubMeshMaterialGroup( UInt32 index ) const
{GUCEF_TRACE;

    return index < m_baseMaterials.size() ? m_groupName : CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextStageModel::SetSubMeshMaterial( UInt32 index, const CORE::CString& material, const CORE::CString& group )
{GUCEF_TRACE;

    if ( index >= m_baseMaterials.size() || material.IsNULLOrEmpty() )
        return false;
    if ( GUCEF_NULL == COgreNextWorkbenchDatablocks::Find( material ) )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextStageModel: There is no datablock " << material );
        return false;
    }
    m_baseMaterials[ index ] = material;
    m_materialChosen[ index ] = true;
    ApplyMaterials();
    return true;
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageModel::GetMaterialChoices( CORE::CString::StringVector& names ) const
{GUCEF_TRACE;

    names.clear();
    GUCEF::set< CORE::CString > sorted;
    for ( size_t i=0; i<m_baseMaterials.size(); ++i )
        if ( !m_baseMaterials[ i ].IsNULLOrEmpty() )
            sorted.insert( m_baseMaterials[ i ] );
    Ogre::Root* root = Ogre::Root::getSingletonPtr();
    if ( GUCEF_NULL != root && GUCEF_NULL != root->getHlmsManager() )
    {
        const Ogre::HlmsTypes types[ 2 ] = { Ogre::HLMS_PBS, Ogre::HLMS_UNLIT };
        for ( UInt32 t=0; t<2; ++t )
        {
            const Ogre::Hlms* hlms = root->getHlmsManager()->getHlms( types[ t ] );
            if ( GUCEF_NULL == hlms )
                continue;
            const Ogre::Hlms::HlmsDatablockMap& datablocks = hlms->getDatablockMap();
            for ( Ogre::Hlms::HlmsDatablockMap::const_iterator d = datablocks.begin(); d != datablocks.end() && sorted.size() < MaxMaterialChoices; ++d )
            {
                // the datablocks the workbench makes for itself and the copies of the display modes are no choice
                if ( !d->second.visibleToManager || 0 == d->second.name.compare( 0, 15, "AssetWorkbench/" ) )
                    continue;
                sorted.insert( CORE::CString( d->second.name.c_str() ) );
            }
        }
    }
    GUCEF::set< CORE::CString >::const_iterator i = sorted.begin();
    while ( i != sorted.end() )
    {
        names.push_back( *i );
        ++i;
    }
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageModel::RemoveMissingTextures( CORE::CString::StringVector& removed )
{GUCEF_TRACE;

    // a datablock names its textures and OgreNext loads them with it: there is no material of a loader whose layers could be removed
    removed.clear();
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageModel::ApplySourceColourSpace( void )
{GUCEF_TRACE;

    // the colour space of a texture is a property of its datablock slot on OgreNext
}

/*-------------------------------------------------------------------------*/

Ogre::HlmsDatablock*
COgreNextStageModel::ResolveDatablock( UInt32 index ) const
{GUCEF_TRACE;

    // a v1 mesh names scripts of the line that has the RTSS: the datablock of a sub mesh of an import is the default one until one is chosen
    Ogre::HlmsDatablock* datablock = GUCEF_NULL;
    if ( index < m_baseMaterials.size() && ( !m_importedFromV1 || ( index < m_materialChosen.size() && m_materialChosen[ index ] ) ) )
        datablock = COgreNextWorkbenchDatablocks::Find( m_baseMaterials[ index ] );
    return GUCEF_NULL != datablock ? datablock : COgreNextWorkbenchDatablocks::GetDefaultPbs();
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageModel::ApplyMaterials( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_item )
        return;
    try
    {
        PLUGINGLUE::OGRENEXT::COgreNextRenderContextScope contextScope;
        const bool wireframe = STAGEDISPLAYMODE_WIREFRAME == m_displayMode;
        const size_t count = m_item->getNumSubItems();
        // the copies of the last call are not in use after this one
        CORE::CString::StringVector oldCopies;
        oldCopies.swap( m_wireframeCopies );
        Ogre::HlmsDatablock* hidden = GUCEF_NULL;
        for ( UInt32 i=0; i<(UInt32) count; ++i )
        {
            Ogre::HlmsDatablock* shown = ResolveDatablock( i );
            if ( i < m_subMeshVisible.size() && !m_subMeshVisible[ i ] )
            {
                if ( GUCEF_NULL == hidden )
                    hidden = COgreNextWorkbenchDatablocks::EnsureHidden();
                if ( GUCEF_NULL != hidden )
                    shown = hidden;
            }
            else
            if ( wireframe && GUCEF_NULL != shown )
            {
                const CORE::CString copyName = "AssetWorkbench/Wireframe/" + CORE::ToString( NextCopySerial() );
                Ogre::HlmsDatablock* copy = COgreNextWorkbenchDatablocks::MakeWireframeCopy( *shown, copyName );
                if ( GUCEF_NULL != copy )
                {
                    m_wireframeCopies.push_back( copyName );
                    shown = copy;
                }
            }
            if ( GUCEF_NULL != shown )
                m_item->getSubItem( i )->setDatablock( shown );
        }
        for ( size_t i=0; i<oldCopies.size(); ++i )
            COgreNextWorkbenchDatablocks::Destroy( oldCopies[ i ] );
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextStageModel: The datablocks of the sub meshes cannot be set: " << e.getDescription() );
    }
    m_stage.MarkDirty();
}

/*-------------------------------------------------------------------------*/

bool
COgreNextStageModel::SetDisplayMode( EStageDisplayMode mode, CORE::CString& problem )
{GUCEF_TRACE;

    if ( (Int32) mode < 0 || (Int32) mode >= (Int32) STAGEDISPLAYMODE_COUNT )
    {
        problem = "there is no such display mode";
        return false;
    }
    if ( STAGEDISPLAYMODE_SHADED != mode && STAGEDISPLAYMODE_WIREFRAME != mode )
    {
        problem = "the cook target ogrenext shows the models shaded or as wireframe only";
        return false;
    }
    m_displayMode = mode;
    m_stage.SetWireframe( STAGEDISPLAYMODE_WIREFRAME == mode );
    ApplyMaterials();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextStageModel::SetWeightColours( const CStageVertexColours& colours, CORE::CString& problem )
{GUCEF_TRACE;

    problem = "the weight display of the cook target ogrenext computes its colours itself from the skin weights";
    return false;
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageModel::SetDominantBoneColours( bool dominant )
{GUCEF_TRACE;

    m_weights.SetDominantBoneColours( dominant );
}

/*-------------------------------------------------------------------------*/

bool
COgreNextStageModel::EnsureWeightDisplay( CORE::CString& problem )
{GUCEF_TRACE;

    if ( m_weights.IsAttached() )
        return true;
    if ( GUCEF_NULL == m_item || GUCEF_NULL == m_node || GUCEF_NULL == m_stage.GetSceneManager() )
    {
        problem = "no model is shown";
        return false;
    }
    if ( GUCEF_NULL == m_item->getSkeletonInstance() )
    {
        problem = "the model has no skeleton";
        return false;
    }
    if ( !m_weights.Attach( *m_stage.GetSceneManager(), *m_node, *m_item, problem ) )
        return false;
    // the display stands in for the item: the item is hidden while it is there
    m_item->setVisible( false );
    m_weights.GetItem()->setVisible( m_visible );
    CopyBonesToWeightDisplay();
    m_stage.MarkDirty();
    return true;
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageModel::DetachWeightDisplay( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == Ogre::Root::getSingletonPtr() || !m_stage.IsInitialized() || !m_weights.IsAttached() )
        return;
    m_weights.Detach();
    if ( GUCEF_NULL != m_item )
        m_item->setVisible( m_visible );
    m_stage.MarkDirty();
}

/*-------------------------------------------------------------------------*/

COgreNextSkinWeightDisplay&
COgreNextStageModel::GetWeightDisplay( void )
{GUCEF_TRACE;

    return m_weights;
}

/*-------------------------------------------------------------------------*/

const COgreNextSkinWeightDisplay&
COgreNextStageModel::GetWeightDisplay( void ) const
{GUCEF_TRACE;

    return m_weights;
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageModel::CopyBonesToWeightDisplay( void )
{GUCEF_TRACE;

    if ( !m_weights.IsAttached() || !GetSkinningMatrices( m_displayJoints ) )
        return;
    // the display numbers its bones as the mesh does, the joints are those of the skeleton definition
    const UInt32 boneCount = m_weights.GetBoneCount();
    m_displayBones.assign( boneCount, MATH::CTMatrix4D< Float32 >::Identity() );
    for ( UInt32 b=0; b<boneCount; ++b )
    {
        const UInt32 joint = ToJoint( b );
        if ( joint < (UInt32) m_displayJoints.size() )
            m_displayBones[ b ] = m_displayJoints[ joint ];
    }
    if ( m_weights.SetBoneMatrices( m_displayBones ) )
        m_stage.MarkDirty();
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextStageModel::GetLodLevelCount( void ) const
{GUCEF_TRACE;

    return m_mesh ? (UInt32) m_mesh->getNumLodLevels() : 0;
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageModel::SetForcedLod( Int32 level )
{GUCEF_TRACE;

    // the backend does not offer the capability forcedLod: an item has no level of detail that can be chosen
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextStageModel::GetCurrentLod( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_item ? (UInt32) m_item->getCurrentMeshLod() : 0;
}

/*-------------------------------------------------------------------------*/

Ogre::v1::SkeletonPtr
COgreNextStageModel::FindV1Skeleton( void ) const
{GUCEF_TRACE;

    Ogre::v1::SkeletonPtr skeleton;
    Ogre::v1::OldSkeletonManager* manager = Ogre::v1::OldSkeletonManager::getSingletonPtr();
    if ( !m_mesh || !m_mesh->hasSkeleton() || GUCEF_NULL == manager )
        return skeleton;
    try
    {
        skeleton = manager->getByName( m_mesh->getSkeletonName() );
        if ( skeleton )
            skeleton->load();
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextStageModel: The skeleton of " << m_meshName << " cannot be loaded: " << e.getDescription() );
        skeleton.reset();
    }
    return skeleton;
}

/*-------------------------------------------------------------------------*/

ANIMATION::TSkeletonDefinitionPtr
COgreNextStageModel::GetSkeletonDefinition( void ) const
{GUCEF_TRACE;

    if ( !m_skeletonDefinition.IsNULL() )
        return m_skeletonDefinition;
    const Ogre::v1::SkeletonPtr skeleton = FindV1Skeleton();
    if ( !skeleton )
        return ANIMATION::TSkeletonDefinitionPtr();
    ANIMATION::CSkeletonDefinition* definition = GUCEF_NEW ANIMATION::CSkeletonDefinition();
    CORE::CString problem;
    ANIMPLUGINOGRENEXT::COgreSkeletonImporter::TUInt32Vector handleToBone;
    if ( !ANIMPLUGINOGRENEXT::COgreSkeletonImporter::Import( *skeleton, *definition, &handleToBone, &problem ) )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextStageModel: The skeleton of " << m_meshName << " cannot be imported: " << problem );
        GUCEF_DELETE definition;
        return ANIMATION::TSkeletonDefinitionPtr();
    }
    m_handleToJoint.assign( handleToBone.begin(), handleToBone.end() );
    m_skeletonDefinition = Share( definition );
    return m_skeletonDefinition;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextStageModel::ImportClips( GUCEF::vector< ANIMATION::TAnimationClipPtr >& clips, CORE::CString::StringVector& names, CORE::CString& problem ) const
{GUCEF_TRACE;

    const ANIMATION::TSkeletonDefinitionPtr definition = GetSkeletonDefinition();
    const Ogre::v1::SkeletonPtr skeleton = FindV1Skeleton();
    if ( definition.IsNULL() || !skeleton )
    {
        problem = "the model has no skeleton";
        return false;
    }
    for ( unsigned short a=0; a<skeleton->getNumAnimations(); ++a )
    {
        const Ogre::v1::Animation* animation = skeleton->getAnimation( a );
        ANIMATION::CAnimationClip* clip = GUCEF_NEW ANIMATION::CAnimationClip();
        CORE::CString clipProblem;
        if ( !ANIMPLUGINOGRENEXT::COgreClipImporter::Import( *animation, *skeleton, *clip, definition.GetPointerAlways(), GUCEF_NULL, 0.0f, &clipProblem ) )
        {
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextStageModel: The animation " << animation->getName() << " cannot be played: " << clipProblem );
            problem = clipProblem;
            GUCEF_DELETE clip;
            continue;
        }
        clips.push_back( Share( clip ) );
        names.push_back( animation->getName() );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextStageModel::BindPose( CORE::CString& problem )
{GUCEF_TRACE;

    const ANIMATION::TSkeletonDefinitionPtr definition = GetSkeletonDefinition();
    if ( definition.IsNULL() || GUCEF_NULL == m_item )
    {
        problem = "the model has no skeleton";
        return false;
    }
    if ( m_animated.IsBound() )
        return true;
    if ( !m_animated.Bind( m_item, definition ) )
    {
        problem = "the skeleton of the model cannot be driven";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageModel::UnbindPose( bool resetJoints )
{GUCEF_TRACE;

    if ( !m_animated.IsBound() )
        return;
    m_animated.Unbind( resetJoints );
    CopyBonesToWeightDisplay();
}

/*-------------------------------------------------------------------------*/

bool
COgreNextStageModel::ApplyPose( const ANIMATION::CPose& pose )
{GUCEF_TRACE;

    if ( !m_animated.IsBound() || !m_animated.ApplyPose( pose ) )
        return false;
    CopyBonesToWeightDisplay();
    return true;
}

/*-------------------------------------------------------------------------*/

Ogre::Bone*
COgreNextStageModel::GetBone( UInt32 joint ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_item || GUCEF_NULL == m_item->getSkeletonInstance() )
        return GUCEF_NULL;
    const ANIMATION::TSkeletonDefinitionPtr definition = GetSkeletonDefinition();
    if ( definition.IsNULL() || joint >= definition->GetBoneCount() )
        return GUCEF_NULL;
    Ogre::SkeletonInstance* skeleton = m_item->getSkeletonInstance();
    const Ogre::IdString name( definition->GetBone( joint ).name.STL_String() );
    return skeleton->hasBone( name ) ? skeleton->getBone( name ) : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

UInt16
COgreNextStageModel::ToJoint( UInt32 boneIndex ) const
{GUCEF_TRACE;

    return boneIndex < (UInt32) m_handleToJoint.size() ? (UInt16) m_handleToJoint[ boneIndex ] : (UInt16) boneIndex;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextStageModel::ReadLocalTransform( UInt32 joint, bool posed, MATH::CTTransform3D< Float32 >& transform ) const
{GUCEF_TRACE;

    const ANIMATION::TSkeletonDefinitionPtr definition = GetSkeletonDefinition();
    if ( definition.IsNULL() || joint >= definition->GetBoneCount() )
        return false;
    if ( !posed )
    {
        transform = definition->GetBone( joint ).bindLocal;
        return true;
    }
    const Ogre::Bone* bone = GetBone( joint );
    if ( GUCEF_NULL == bone )
        return false;
    transform.position = ANIMPLUGINOGRENEXT::ToMathVector( bone->getPosition() );
    transform.rotation = ANIMPLUGINOGRENEXT::ToMathQuaternion( bone->getOrientation() );
    transform.scale = ANIMPLUGINOGRENEXT::ToMathVector( bone->getScale() );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextStageModel::ReadModelTransform( UInt32 joint, bool posed, MATH::CTTransform3D< Float32 >& transform ) const
{GUCEF_TRACE;

    const ANIMATION::TSkeletonDefinitionPtr definition = GetSkeletonDefinition();
    if ( definition.IsNULL() || joint >= definition->GetBoneCount() )
        return false;
    // the local transforms from the root down: the derived transforms of the bones are brought up to date by the scene manager only
    GUCEF::vector< UInt32 > chain;
    for ( Int32 j=(Int32) joint; j>=0; j=definition->GetBone( (UInt32) j ).parent )
        chain.push_back( (UInt32) j );
    transform = TJointTransform();
    for ( size_t i=chain.size(); i>0; --i )
    {
        TJointTransform local;
        if ( !ReadLocalTransform( chain[ i-1 ], posed, local ) )
            return false;
        transform = TJointTransform::Combine( transform, local );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextStageModel::GetJointTransform( UInt32 joint, EStageJointSpace space, MATH::CTTransform3D< Float32 >& transform ) const
{GUCEF_TRACE;

    switch ( space )
    {
        case STAGEJOINTSPACE_POSED_LOCAL:   return ReadLocalTransform( joint, true, transform );
        case STAGEJOINTSPACE_POSED_MODEL:   return ReadModelTransform( joint, true, transform );
        case STAGEJOINTSPACE_BIND_LOCAL:    return ReadLocalTransform( joint, false, transform );
        case STAGEJOINTSPACE_BIND_MODEL:    return ReadModelTransform( joint, false, transform );
        default:                            return false;
    }
}

/*-------------------------------------------------------------------------*/

bool
COgreNextStageModel::SetJointTransform( UInt32 joint, EStageJointSpace space, const MATH::CTTransform3D< Float32 >& transform )
{GUCEF_TRACE;

    Ogre::Bone* bone = GetBone( joint );
    if ( GUCEF_NULL == bone )
        return false;
    switch ( space )
    {
        case STAGEJOINTSPACE_POSED_LOCAL:
        {
            bone->setPosition( ANIMPLUGINOGRENEXT::ToOgreVector( transform.position ) );
            bone->setOrientation( ANIMPLUGINOGRENEXT::ToOgreQuaternion( transform.rotation ) );
            bone->setScale( ANIMPLUGINOGRENEXT::ToOgreVector( transform.scale ) );
            break;
        }
        case STAGEJOINTSPACE_POSED_MODEL:
        {
            // the transform relative to the model, whatever the parent has now; the scale of the bone stays
            const Int32 parent = GetSkeletonDefinition()->GetBone( joint ).parent;
            TJointTransform parentTransform;
            if ( parent < 0 || !ReadModelTransform( (UInt32) parent, true, parentTransform ) )
            {
                bone->setPosition( ANIMPLUGINOGRENEXT::ToOgreVector( transform.position ) );
                bone->setOrientation( ANIMPLUGINOGRENEXT::ToOgreQuaternion( transform.rotation ) );
            }
            else
            {
                const MATH::CTQuaternion< Float32 > inverse = parentTransform.rotation.Inverse();
                const MATH::CTVector3D< Float32 > offset = inverse.Rotate( transform.position - parentTransform.position );
                bone->setOrientation( ANIMPLUGINOGRENEXT::ToOgreQuaternion( inverse * transform.rotation ) );
                bone->setPosition( ANIMPLUGINOGRENEXT::ToOgreVector( MATH::CTVector3D< Float32 >( offset.x / parentTransform.scale.x, offset.y / parentTransform.scale.y, offset.z / parentTransform.scale.z ) ) );
            }
            break;
        }
        default:
        {
            // the skeleton definition of a mesh is shared by every item of the mesh: it has no new rest pose for one of them
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextStageModel: The bind pose of a joint of " << m_meshName << " cannot be changed on the cook target ogrenext" );
            return false;
        }
    }
    CopyBonesToWeightDisplay();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextStageModel::IsJointPosedByHand( UInt32 joint ) const
{GUCEF_TRACE;

    Ogre::Bone* bone = GetBone( joint );
    return GUCEF_NULL != bone && m_item->getSkeletonInstance()->isManualBone( bone );
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageModel::SetJointPosedByHand( UInt32 joint, bool byHand )
{GUCEF_TRACE;

    Ogre::Bone* bone = GetBone( joint );
    if ( GUCEF_NULL != bone )
        m_item->getSkeletonInstance()->setManualBone( bone, byHand );
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageModel::ResetJoints( void )
{GUCEF_TRACE;

    const ANIMATION::TSkeletonDefinitionPtr definition = GetSkeletonDefinition();
    if ( definition.IsNULL() || GUCEF_NULL == m_item || GUCEF_NULL == m_item->getSkeletonInstance() )
        return;
    for ( UInt32 j=0; j<definition->GetBoneCount(); ++j )
    {
        Ogre::Bone* bone = GetBone( j );
        if ( GUCEF_NULL == bone )
            continue;
        m_item->getSkeletonInstance()->setManualBone( bone, false );
        const TJointTransform& bind = definition->GetBone( j ).bindLocal;
        bone->setPosition( ANIMPLUGINOGRENEXT::ToOgreVector( bind.position ) );
        bone->setOrientation( ANIMPLUGINOGRENEXT::ToOgreQuaternion( bind.rotation ) );
        bone->setScale( ANIMPLUGINOGRENEXT::ToOgreVector( bind.scale ) );
    }
    CopyBonesToWeightDisplay();
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageModel::RefreshJoints( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_item || GUCEF_NULL == m_item->getSkeletonInstance() )
        return;
    // native animations that are enabled move the bones when the skeleton instance updates
    m_item->getSkeletonInstance()->update();
    CopyBonesToWeightDisplay();
}

/*-------------------------------------------------------------------------*/

bool
COgreNextStageModel::GetSkinningMatrices( GUCEF::vector< MATH::CTMatrix4D< Float32 > >& offsets ) const
{GUCEF_TRACE;

    const ANIMATION::TSkeletonDefinitionPtr definition = GetSkeletonDefinition();
    if ( definition.IsNULL() || GUCEF_NULL == m_item || GUCEF_NULL == m_item->getSkeletonInstance() )
    {
        offsets.clear();
        return false;
    }
    const UInt32 count = definition->GetBoneCount();
    offsets.assign( count, MATH::CTMatrix4D< Float32 >::Identity() );
    for ( UInt32 j=0; j<count; ++j )
    {
        TJointTransform posed;
        if ( ReadModelTransform( j, true, posed ) )
            offsets[ j ] = posed.ToMatrix() * definition->GetBone( j ).inverseBind;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextStageModel::AttachToJoint( const CORE::CString& joint, CIStageObject& object, const MATH::CTTransform3D< Float32 >& offset )
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextStageModel::HasSkeleton( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_item && GUCEF_NULL != m_item->getSkeletonInstance();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCHSTAGEOGRENEXT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
