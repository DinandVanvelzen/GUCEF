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
#include <limits>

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

#ifndef ASSETCONVERTERLIB_CASSETCONVERTERGLOBAL_H
#include "AssetConverterLib_CAssetConverterGlobal.h"
#define ASSETCONVERTERLIB_CASSETCONVERTERGLOBAL_H
#endif /* ASSETCONVERTERLIB_CASSETCONVERTERGLOBAL_H ? */

#ifndef ASSETCONVERTERLIB_CASSETPLUGINREGISTRY_H
#include "AssetConverterLib_CAssetPluginRegistry.h"
#define ASSETCONVERTERLIB_CASSETPLUGINREGISTRY_H
#endif /* ASSETCONVERTERLIB_CASSETPLUGINREGISTRY_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef ASSETCONVERTERLIB_CMESHPREPARATION_H
#include "AssetConverterLib_CMeshPreparation.h"
#define ASSETCONVERTERLIB_CMESHPREPARATION_H
#endif /* ASSETCONVERTERLIB_CMESHPREPARATION_H ? */

#ifndef ASSETCONVERTERLIB_CWEIGHTCHANNELSAMPLER_H
#include "AssetConverterLib_CWeightChannelSampler.h"
#define ASSETCONVERTERLIB_CWEIGHTCHANNELSAMPLER_H
#endif /* ASSETCONVERTERLIB_CWEIGHTCHANNELSAMPLER_H ? */

#ifndef ASSETWORKBENCHLIB_CSOURCEMODELFOLDER_H
#include "AssetWorkbenchLib_CSourceModelFolder.h"
#define ASSETWORKBENCHLIB_CSOURCEMODELFOLDER_H
#endif /* ASSETWORKBENCHLIB_CSOURCEMODELFOLDER_H ? */

#ifndef ASSETWORKBENCHLIB_CSOURCEMODELREADER_H
#include "AssetWorkbenchLib_CSourceModelReader.h"
#define ASSETWORKBENCHLIB_CSOURCEMODELREADER_H
#endif /* ASSETWORKBENCHLIB_CSOURCEMODELREADER_H ? */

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

#ifndef ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTSTAGEBACKEND_H
#include "AssetWorkbenchStageOGRENEXT_COgreNextStageBackend.h"
#define ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTSTAGEBACKEND_H
#endif /* ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTSTAGEBACKEND_H ? */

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

#ifndef ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTSTAGERESOURCELOCATIONS_H
#include "AssetWorkbenchStageOGRENEXT_COgreNextStageResourceLocations.h"
#define ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTSTAGERESOURCELOCATIONS_H
#endif /* ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTSTAGERESOURCELOCATIONS_H ? */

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

/** The resource group of the textures of the models that the cooker builds in memory */
const char* const BuiltTextureGroup = "AssetWorkbench/built-textures";

/*-------------------------------------------------------------------------*/

/** Shows a datablock on a sub item; the default datablock of the physically based HLMS when the vertices lack what the datablock needs */
void
SetDatablockOrDefault( Ogre::SubItem& subItem, Ogre::HlmsDatablock* datablock )
{GUCEF_TRACE;

    try
    {
        if ( GUCEF_NULL != datablock )
            subItem.setDatablock( datablock );
        return;
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextStageModel: The deformed surface cannot show its material: " << e.getDescription() );
    }
    subItem.setDatablock( COgreNextWorkbenchDatablocks::GetDefaultPbs() );
}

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

/**
 *  Has every scene manager let go of a skeleton definition: they keep a plain pointer to each definition they had an instance of, by its
 *  name, also when the last instance is gone. False when an item still has an instance of a skeleton of that name
 */
bool
ReleaseSkeletonDefinition( const Ogre::SkeletonDef& definition )
{
    typedef GUCEF::vector< Ogre::SceneManager* > TSceneManagerVector;
    TSceneManagerVector sceneManagers;
    Ogre::SceneManagerEnumerator::SceneManagerIterator scenes = Ogre::Root::getSingleton().getSceneManagerIterator();
    while ( scenes.hasMoreElements() )
        sceneManagers.push_back( scenes.getNext() );
    for ( size_t s=0; s<sceneManagers.size(); ++s )
    {
        Ogre::SceneManager::MovableObjectIterator items = sceneManagers[ s ]->getMovableObjectIterator( Ogre::ItemFactory::FACTORY_TYPE_NAME );
        while ( items.hasMoreElements() )
        {
            const Ogre::SkeletonInstance* instance = static_cast< Ogre::Item* >( items.getNext() )->getSkeletonInstance();
            if ( GUCEF_NULL != instance && instance->getDefinition()->getNameStr() == definition.getNameStr() )
                return false;
        }
    }
    for ( size_t s=0; s<sceneManagers.size(); ++s )
    {
        // a scene manager without the definition refuses to remove it: an instance puts it there
        sceneManagers[ s ]->destroySkeletonInstance( sceneManagers[ s ]->createSkeletonInstance( &definition ) );
        sceneManagers[ s ]->_removeSkeletonDef( &definition );
    }
    return true;
}

/**
 *  The skeleton that a mesh of a file names goes from its managers: a mesh of that name loaded later makes that skeleton again. It stays
 *  while something else is shown with it
 */
void
RemoveSkeleton( const Ogre::String& skeletonName, const Ogre::SkeletonDefPtr& definition )
{
    if ( skeletonName.empty() || ( definition && !ReleaseSkeletonDefinition( *definition ) ) )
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
    Ogre::SkeletonDefPtr definition;
    if ( mesh )
    {
        skeletonName = mesh->getSkeletonName();
        definition = mesh->getSkeleton();
        GetImportedMeshes().erase( mesh.get() );
        Ogre::MeshManager::getSingleton().remove( mesh );
    }
    if ( meshV1 )
        Ogre::v1::MeshManager::getSingleton().remove( meshV1 );
    RemoveSkeleton( skeletonName, definition );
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

/** The values of the levels of detail of an object, which OgreNext compares with those of its mesh to find the level that is drawn */
class CObjectLodValues : public Ogre::MovableObject
{
    public:

    static void Set( Ogre::MovableObject& object, const Ogre::FastArray< Ogre::Real >& values )
    {GUCEF_TRACE;

        object.*( &CObjectLodValues::mLodMesh ) = &values;
    }

    private:

    CObjectLodValues( void );               /**< not implemented: only the access to the member is used */
};

void
SetBone( Ogre::Bone& bone, const TJointTransform& transform )
{GUCEF_TRACE;

    bone.setPosition( ANIMPLUGINOGRENEXT::ToOgreVector( transform.position ) );
    bone.setOrientation( ANIMPLUGINOGRENEXT::ToOgreQuaternion( transform.rotation ) );
    bone.setScale( ANIMPLUGINOGRENEXT::ToOgreVector( transform.scale ) );
}

/** The local transform of a joint that has 'model' relative to the model below a parent that has 'parentModel' */
TJointTransform
ToLocal( const TJointTransform& parentModel, const TJointTransform& model )
{GUCEF_TRACE;

    return TJointTransform::Combine( parentModel.Inverse(), model );
}

void
AddFloats( CORE::CDataNode& node, const char* name, const GUCEF::vector< Float32 >& values )
{GUCEF_TRACE;

    CORE::CDataNode* list = node.AddChild( name, GUCEF_DATATYPE_ARRAY );
    for ( size_t v=0; v<values.size(); ++v )
        list->AddValueAsChild( CORE::CVariant( values[ v ] ) );
}

/** The morph targets of a mesh of a scene, their rest weights and the clips that move them, as the cooked documents of the line describe them */
void
DescribeMorphTargets( const ASSETCONVERTER::CAssetScene& scene, UInt32 meshIndex, CORE::CDataNode& morph )
{GUCEF_TRACE;

    morph.Clear();
    if ( meshIndex >= scene.m_meshes.size() )
        return;
    const ASSETCONVERTER::CAssetMesh& mesh = scene.m_meshes[ meshIndex ];
    CORE::CString::StringVector names;
    ASSETCONVERTER::CMeshPreparation::GetMorphTargetNames( mesh, names );
    if ( names.empty() )
        return;

    ASSETCONVERTER::CMeshPreparation::TUInt32Vector nodes;
    for ( size_t n=0; n<scene.m_nodes.size(); ++n )
        if ( (Int32) meshIndex == scene.m_nodes[ n ].mesh )
            nodes.push_back( (UInt32) n );
    const ASSETCONVERTER::CAssetNode* node = nodes.empty() ? GUCEF_NULL : &scene.m_nodes[ nodes[ 0 ] ];

    const UInt32 count = (UInt32) names.size();
    GUCEF::vector< Float32 > weights( count, 0.0f );
    for ( UInt32 w=0; w<count; ++w )
        for ( size_t s=0; s<mesh.subMeshes.size(); ++s )
            if ( w < mesh.subMeshes[ s ].m_morphTargets.size() )
            {
                weights[ w ] = ASSETCONVERTER::CMeshPreparation::GetRestWeight( node, mesh.subMeshes[ s ].m_morphTargets[ w ], w );
                break;
            }

    morph.SetName( "morph" );
    CORE::CDataNode* targets = morph.AddChild( "targets", GUCEF_DATATYPE_ARRAY );
    for ( UInt32 w=0; w<count; ++w )
        targets->AddValueAsChild( CORE::CVariant( names[ w ] ) );
    AddFloats( morph, "weights", weights );

    CORE::CDataNode animations( "animations", GUCEF_DATATYPE_ARRAY );
    for ( size_t c=0; c<scene.m_animations.size(); ++c )
    {
        const ASSETCONVERTER::CAssetAnimation& clip = scene.m_animations[ c ];
        const ASSETCONVERTER::CAssetAnimationChannel* channel = ASSETCONVERTER::CMeshPreparation::FindWeightsChannel( clip, nodes );
        if ( GUCEF_NULL == channel )
            continue;
        const ASSETCONVERTER::CWeightChannelSampler sampler( *channel, count );
        ASSETCONVERTER::CWeightChannelSampler::TFloatVector times;
        sampler.GetPlaybackTimes( times );
        const Float32 length = clip.GetDuration();
        CORE::CDataNode* animation = animations.AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        animation->SetAttribute( "name", clip.name.IsNULLOrEmpty() ? "clip" + CORE::ToString( (UInt32) c ) : clip.name );
        animation->SetAttribute( "length", length > 0.0f ? length : 0.0f );
        animation->SetAttribute( "loop", clip.loop );
        CORE::CDataNode* keys = animation->AddChild( "keys", GUCEF_DATATYPE_ARRAY );
        for ( size_t k=0; k<times.size(); ++k )
        {
            sampler.Sample( times[ k ], &weights[ 0 ] );
            CORE::CDataNode* key = keys->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
            key->SetAttribute( "time", times[ k ] < 0.0f ? 0.0f : times[ k ] );
            AddFloats( *key, "weights", weights );
        }
    }
    if ( animations.HasChildren() )
        morph.AddChild( animations );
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
    , m_meshIsManual( false )
    , m_meshIsBuilt( false )
    , m_built()
    , m_builtMorph()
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
    , m_heldMeshIsBuilt( false )
    , m_heldBuilt()
    , m_weights()
    , m_morph( *this )
    , m_surface( *this )
    , m_sockets( *this )
    , m_animated()
    , m_skeletonDefinition()
    , m_handleToJoint()
    , m_displayJoints()
    , m_displayBones()
    , m_forcedLod()
    , m_rest()
    , m_shown()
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

const Ogre::v1::MeshPtr&
COgreNextStageModel::GetMeshV1( void ) const
{GUCEF_TRACE;

    return m_meshV1;
}

/*-------------------------------------------------------------------------*/

const CORE::CDataNode*
COgreNextStageModel::GetBuiltMorph( void ) const
{GUCEF_TRACE;

    return m_builtMorph.HasChildren() ? &m_builtMorph : GUCEF_NULL;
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
    // the deformed surface stands in for its sub meshes, unless the weight display stands in for the whole model
    if ( m_surface.IsAttached() )
        m_surface.GetItem()->setVisible( visible && !m_weights.IsAttached() );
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
        // a texture has a size when it is loaded, and it is loaded for a datablock that an item uses
        COgreNextStageBackend::WaitForTextures();
        COgreNextMeshInspector::GetMaterialStatistics( m_baseMaterials, m_statistics );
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

    Unload();
    if ( !m_stage.IsInitialized() || GUCEF_NULL == m_stage.GetSceneManager() )
    {
        problem = "the stage is not initialized";
        return false;
    }
    ASSETCONVERTER::CAssetConverterGlobal* global = ASSETCONVERTER::CAssetConverterGlobal::Instance();
    ASSETCONVERTER::TAssetCookerPtr cooker;
    if ( GUCEF_NULL == global || !global->GetPluginRegistry().TryGetCooker( COgreNextStageBackend::CookTarget, cooker ) )
    {
        problem = "the OgreNext cooker plugin is not loaded, which builds the model in memory";
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "COgreNextStageModel: The model " << scene.m_name << " cannot be shown: " << problem );
        return false;
    }

    // the textures of the materials of the scene and its levels of detail
    const CORE::CString builtName = options.GetAttributeValueOrChildValueByName( "name" ).AsString( CORE::CString::Empty, true );
    CORE::CDataNode buildOptions( options );
    buildOptions.SetAttribute( "levels", true );
    const CORE::CString textureRoot = CSourceModelFolder::GetTextureRoot();
    if ( !textureRoot.IsNULLOrEmpty() && COgreNextStageResourceLocations::GetDefault().AddLocation( BuiltTextureGroup, textureRoot, false ) )
    {
        buildOptions.SetAttribute( "textureRoot", textureRoot );
        buildOptions.SetAttribute( "textureGroup", CORE::CString( BuiltTextureGroup ) );
    }

    CORE::CDataNode built;
    ASSETCONVERTER::CConversionReport report;
    report.SelectAsset( scene.m_name );
    const bool ok = cooker->BuildInMemory( scene, buildOptions, built, report );
    built.SetAttribute( "name", builtName );
    CORE::CString meshName;
    Int32 meshIndex = -1;
    for ( const CORE::CDataNode* entry = built.GetFirstChild(); GUCEF_NULL != entry; entry = entry->GetNext() )
    {
        if ( "mesh" != entry->GetName() || "v2" != entry->GetAttributeValue( "meshApi" ).AsString() )
            continue;
        const bool isSkinned = entry->GetAttributeValue( "skin" ).AsInt32( -1 ) >= 0;
        if ( meshName.IsNULLOrEmpty() || isSkinned )
        {
            meshName = entry->GetAttributeValue( "name" ).AsString();
            meshIndex = entry->GetAttributeValue( "mesh" ).AsInt32( -1 );
        }
        if ( isSkinned )
            break;
    }
    if ( !ok || meshName.IsNULLOrEmpty() )
    {
        ReleaseBuilt( built );
        problem = "the OgreNext cooker cannot build the model: " + report.ToSummaryText();
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "COgreNextStageModel: The model " << scene.m_name << " cannot be shown: " << problem );
        return false;
    }
    if ( !Load( built.GetAttributeValue( "resourceGroup" ).AsString(), meshName, GUCEF_NULL, problem ) )
    {
        ReleaseBuilt( built );
        return false;
    }
    // what the cooker left out (a picture that is not there) is seen in the view: the log says why
    const ASSETCONVERTER::CConversionReport::TEntryVector& entries = report.GetEntries();
    for ( size_t e=0; e<entries.size(); ++e )
    {
        for ( size_t i=0; i<entries[ e ].items.size(); ++i )
        {
            const ASSETCONVERTER::CConversionReportItem& item = entries[ e ].items[ i ];
            if ( ASSETCONVERTER::REPORTITEM_WARNING == item.kind || ASSETCONVERTER::REPORTITEM_ERROR == item.kind )
            {
                GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextStageModel: " << scene.m_name << ": " << item.subject << ": " << item.message );
            }
            else
            if ( ASSETCONVERTER::REPORTITEM_APPROXIMATION == item.kind )
            {
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextStageModel: " << scene.m_name << ": " << item.subject << ": " << item.message );
            }
        }
    }
    m_built = built;
    m_meshIsBuilt = true;
    if ( meshIndex >= 0 )
        DescribeMorphTargets( scene, (UInt32) meshIndex, m_builtMorph );
    return true;
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageModel::ReleaseBuilt( CORE::CDataNode& built )
{GUCEF_TRACE;

    ASSETCONVERTER::CAssetConverterGlobal* global = ASSETCONVERTER::CAssetConverterGlobal::Instance();
    ASSETCONVERTER::TAssetCookerPtr cooker;
    if ( GUCEF_NULL != global && global->GetPluginRegistry().TryGetCooker( COgreNextStageBackend::CookTarget, cooker ) )
        cooker->ReleaseInMemory( built );
    else
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextStageModel: The OgreNext cooker plugin is gone: what it built in memory stays until OgreNext ends" );
    CSourceModelFolder::RemoveTextures( built.GetAttributeValue( "name" ).AsString( CORE::CString::Empty, true ) );
    built.Clear();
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
    // the mesh first: it names the datablocks that go with it
    if ( m_heldMeshIsBuilt )
        ReleaseBuilt( m_heldBuilt );
    m_heldMeshIsBuilt = false;
    m_heldMeshIsManual = false;
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageModel::DestroyItem( void )
{GUCEF_TRACE;

    // what works on the item and its skeleton instance goes before the item
    m_sockets.Unbind();
    m_morph.Detach();
    if ( m_animated.IsBound() )
        m_animated.Unbind( false );
    m_surface.Detach();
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
    m_forcedLod.clear();
    m_rest.clear();
    m_shown.clear();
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
        m_heldMeshIsBuilt = m_meshIsBuilt;
        m_heldBuilt = m_built;
        m_meshIsBuilt = false;
        m_built.Clear();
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
    // the mesh first: it names the datablocks that go with it
    if ( m_meshIsBuilt )
        ReleaseBuilt( m_built );
    m_meshIsBuilt = false;
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageModel::Unload( void )
{GUCEF_TRACE;

    DestroyItem();
    // the item is gone: the mesh counts as shown elsewhere only when another model has it
    ReleaseMesh();
    m_holdNext = false;
    m_builtMorph.Clear();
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

    // what the cooker built came from a file
    return GUCEF_NULL != m_item && m_meshIsManual && !m_meshIsBuilt;
}

/*-------------------------------------------------------------------------*/

CORE::CString
COgreNextStageModel::GetSourceDescription( void ) const
{GUCEF_TRACE;

    if ( m_meshIsBuilt )
        return CSourceModelReader::GetSourceDescription( COgreNextStageBackend::CookTarget );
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

COgreNextStageDeformedSurface&
COgreNextStageModel::GetDeformedSurface( void )
{GUCEF_TRACE;

    return m_surface;
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageModel::OnSurfaceChanged( void )
{GUCEF_TRACE;

    ApplyMaterials();
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageModel::ListResources( const CORE::CString& pattern, CORE::CString::StringVector& names ) const
{GUCEF_TRACE;

    names.clear();
    if ( !m_groupName.IsNULLOrEmpty() )
        COgreNextStageResourceLocations().List( m_groupName, pattern, names );
}

/*-------------------------------------------------------------------------*/

bool
COgreNextStageModel::OpenResource( const CORE::CString& name, CORE::CDynamicBuffer& content ) const
{GUCEF_TRACE;

    return !m_groupName.IsNULLOrEmpty() && COgreNextStageResourceLocations().Open( m_groupName, name, content );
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
        const size_t count = m_item->getNumSubItems();
        Ogre::HlmsDatablock* hidden = GUCEF_NULL;
        const COgreNextStageDeformedSurface::TUInt32Vector& covered = m_surface.GetSubMeshes();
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
            // a sub mesh that the deformed surface has a copy of is shown by that copy
            size_t copy = 0;
            while ( copy < covered.size() && covered[ copy ] != i )
                ++copy;
            if ( copy < covered.size() )
            {
                SetDatablockOrDefault( *m_surface.GetItem()->getSubItem( copy ), shown );
                if ( GUCEF_NULL == hidden )
                    hidden = COgreNextWorkbenchDatablocks::EnsureHidden();
                shown = hidden;
            }
            if ( GUCEF_NULL != shown )
                m_item->getSubItem( i )->setDatablock( shown );
        }
        if ( m_surface.IsAttached() )
            m_surface.GetItem()->setVisible( m_visible && !m_weights.IsAttached() );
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
    return true;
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
    if ( m_surface.IsAttached() )
        m_surface.GetItem()->setVisible( false );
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
    if ( m_surface.IsAttached() )
        m_surface.GetItem()->setVisible( m_visible );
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

    if ( GUCEF_NULL == m_item || !m_mesh )
        return;
    const Ogre::FastArray< Ogre::Real >* values = m_mesh->_getLodValueArray();
    m_forcedLod.clear();
    if ( level < 0 || values->empty() )
    {
        CObjectLodValues::Set( *m_item, *values );
    }
    else
    {
        // OgreNext draws the last level whose value is below that of the view: every view is past the forced level and none reaches the next one
        const size_t forced = (size_t) level < values->size() ? (size_t) level : values->size() - 1;
        for ( size_t l=0; l<values->size(); ++l )
            m_forcedLod.push_back( l <= forced ? -std::numeric_limits< Ogre::Real >::max() : std::numeric_limits< Ogre::Real >::max() );
        CObjectLodValues::Set( *m_item, m_forcedLod );
    }
    m_stage.MarkDirty();
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextStageModel::GetCurrentLod( void ) const
{GUCEF_TRACE;

    // a forced level is drawn by the next frame, whatever the last one drew
    for ( size_t l=m_forcedLod.size(); l>0; --l )
        if ( m_forcedLod[ l-1 ] < 0.0f )
            return (UInt32) ( l - 1 );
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
    if ( !m_rest.empty() )
    {
        if ( resetJoints )
            m_shown = m_rest;
        ShowJoints();
    }
    CopyBonesToWeightDisplay();
}

/*-------------------------------------------------------------------------*/

bool
COgreNextStageModel::ApplyPose( const ANIMATION::CPose& pose )
{GUCEF_TRACE;

    if ( !m_animated.IsBound() || !m_animated.ApplyPose( pose ) )
        return false;
    if ( !m_rest.empty() )
    {
        for ( UInt32 j=0; j<(UInt32) m_shown.size(); ++j )
            ReadBone( j, m_shown[ j ] );
        ShowJoints();
    }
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
    if ( joint < m_rest.size() )
    {
        transform = posed ? m_shown[ joint ] : m_rest[ joint ];
        return true;
    }
    if ( !posed )
    {
        transform = definition->GetBone( joint ).bindLocal;
        return true;
    }
    return ReadBone( joint, transform );
}

/*-------------------------------------------------------------------------*/

bool
COgreNextStageModel::ReadBone( UInt32 joint, MATH::CTTransform3D< Float32 >& transform ) const
{GUCEF_TRACE;

    const Ogre::Bone* bone = GetBone( joint );
    if ( GUCEF_NULL == bone )
        return false;
    transform.position = ANIMPLUGINOGRENEXT::ToMathVector( bone->getPosition() );
    transform.rotation = ANIMPLUGINOGRENEXT::ToMathQuaternion( bone->getOrientation() );
    transform.scale = ANIMPLUGINOGRENEXT::ToMathVector( bone->getScale() );
    return true;
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageModel::ShowJoints( void )
{GUCEF_TRACE;

    const ANIMATION::TSkeletonDefinitionPtr definition = GetSkeletonDefinition();
    if ( definition.IsNULL() || m_rest.size() != definition->GetBoneCount() || m_shown.size() != m_rest.size() )
        return;
    // the skin takes the rest pose of the definition out of the bones, so the bones get the pose that is shown relative to the
    // rest pose of this model, put on top of the rest pose of the definition. A parent comes before its children
    const UInt32 count = definition->GetBoneCount();
    GUCEF::vector< TJointTransform > rest( count );
    GUCEF::vector< TJointTransform > shown( count );
    GUCEF::vector< TJointTransform > bind( count );
    GUCEF::vector< TJointTransform > bones( count );
    for ( UInt32 j=0; j<count; ++j )
    {
        const Int32 parent = definition->GetBone( j ).parent;
        const bool isRoot = parent < 0 || (UInt32) parent >= j;
        rest[ j ] = isRoot ? m_rest[ j ] : TJointTransform::Combine( rest[ parent ], m_rest[ j ] );
        shown[ j ] = isRoot ? m_shown[ j ] : TJointTransform::Combine( shown[ parent ], m_shown[ j ] );
        bind[ j ] = isRoot ? definition->GetBone( j ).bindLocal : TJointTransform::Combine( bind[ parent ], definition->GetBone( j ).bindLocal );
        bones[ j ] = TJointTransform::Combine( TJointTransform::Combine( shown[ j ], rest[ j ].Inverse() ), bind[ j ] );
        Ogre::Bone* bone = GetBone( j );
        if ( GUCEF_NULL != bone )
            SetBone( *bone, isRoot ? bones[ j ] : ToLocal( bones[ parent ], bones[ j ] ) );
    }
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
    const bool posed = STAGEJOINTSPACE_POSED_LOCAL == space || STAGEJOINTSPACE_POSED_MODEL == space;
    if ( !posed && STAGEJOINTSPACE_BIND_LOCAL != space && STAGEJOINTSPACE_BIND_MODEL != space )
        return false;

    TJointTransform local = transform;
    if ( STAGEJOINTSPACE_POSED_MODEL == space || STAGEJOINTSPACE_BIND_MODEL == space )
    {
        // the transform relative to the model, whatever the parent has now; the scale of the joint stays
        TJointTransform current;
        TJointTransform parentTransform;
        const Int32 parent = GetSkeletonDefinition()->GetBone( joint ).parent;
        if ( !ReadLocalTransform( joint, posed, current ) )
            return false;
        if ( parent >= 0 && ReadModelTransform( (UInt32) parent, posed, parentTransform ) )
            local = ToLocal( parentTransform, transform );
        local.scale = current.scale;
    }

    if ( !posed && m_rest.empty() )
    {
        // the skeleton definition of a mesh is shared by every item of the mesh: the rest pose of this model is kept here
        const UInt32 count = GetSkeletonDefinition()->GetBoneCount();
        GUCEF::vector< TJointTransform > shown( count );
        for ( UInt32 j=0; j<count; ++j )
            if ( !ReadLocalTransform( j, true, shown[ j ] ) )
                shown[ j ] = GetSkeletonDefinition()->GetBone( j ).bindLocal;
        m_shown = shown;
    }
    if ( posed && m_rest.empty() )
        SetBone( *bone, local );
    else
    {
        m_shown[ joint ] = local;
        // a new rest pose is that of every joint as it is shown, so the mesh keeps its shape
        if ( !posed )
            m_rest = m_shown;
        ShowJoints();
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
        // a bound pose keeps the joints it drives
        m_item->getSkeletonInstance()->setManualBone( bone, m_animated.IsBound() );
        SetBone( *bone, definition->GetBone( j ).bindLocal );
    }
    // the rest pose that was given to the joints of this model has the mesh in the same shape
    m_shown = m_rest;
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
    if ( !m_rest.empty() && !m_animated.IsBound() )
        ShowJoints();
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
    // the bones, not the joints that are shown: a rest pose of this model is in the bones already
    GUCEF::vector< TJointTransform > models( count );
    for ( UInt32 j=0; j<count; ++j )
    {
        const Int32 parent = definition->GetBone( j ).parent;
        TJointTransform local = definition->GetBone( j ).bindLocal;
        ReadBone( j, local );
        models[ j ] = parent < 0 || (UInt32) parent >= j ? local : TJointTransform::Combine( models[ parent ], local );
        offsets[ j ] = models[ j ].ToMatrix() * definition->GetBone( j ).inverseBind;
    }
    return true;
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
