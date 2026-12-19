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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgreHlmsDatablock.h"
#include "OgreHlmsManager.h"
#include "OgreItem.h"
#include "OgreMesh2.h"
#include "OgreMeshManager2.h"
#include "OgreRoot.h"
#include "OgreSceneManager.h"
#include "OgreSceneNode.h"
#include "OgreSubItem.h"

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "pluginglueOGRENEXT_CIOgreNextSceneImporter.h"
#include "pluginglueOGRENEXT_COgreNextDistanceFade.h"
#include "pluginglueOGRENEXT_COgreNextHlmsPbs.h"
#include "pluginglueOGRENEXT_COgreNextInstanceBuilder.h"
#include "pluginglueOGRENEXT_COgreNextInstanceField.h"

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
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The transform of an instance relative to the origin of its batch */
Ogre::Matrix4
GetInstanceTransform( const Float32* values )
{GUCEF_TRACE;

    Ogre::Quaternion rotation( values[ 6 ], values[ 3 ], values[ 4 ], values[ 5 ] );
    rotation.normalise();
    Ogre::Matrix4 transform;
    transform.makeTransform( Ogre::Vector3( values[ 0 ], values[ 1 ], values[ 2 ] ), Ogre::Vector3( values[ 7 ], values[ 8 ], values[ 9 ] ), rotation );
    return transform;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

COgreNextInstanceBuilder::CPart::CPart( void )
    : mesh()
    , transform( Ogre::Matrix4::IDENTITY )
    , datablocks()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COgreNextInstanceBuilder::CBuiltBatch::CBuiltBatch( void )
    : name()
    , sceneManager( GUCEF_NULL )
    , itemsPerInstance( 0 )
    , instanceCount( 0 )
    , field( GUCEF_NULL )
    , records()
    , items()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COgreNextInstanceBuilder::COgreNextInstanceBuilder( CIOgreNextSceneImporter* importer )
    : m_importer( importer )
    , m_fieldThreshold( DefaultFieldThreshold )
    , m_fadeFraction( 0.1f )
    , m_itemBatches()
    , m_batches()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COgreNextInstanceBuilder::~COgreNextInstanceBuilder()
{GUCEF_TRACE;

    Clear();
}

/*-------------------------------------------------------------------------*/

void
COgreNextInstanceBuilder::CollectParts( Ogre::SceneNode& node, TPartVector& parts )
{GUCEF_TRACE;

    for ( size_t i=0; i<node.numAttachedObjects(); ++i )
    {
        Ogre::Item* item = dynamic_cast< Ogre::Item* >( node.getAttachedObject( i ) );
        if ( GUCEF_NULL == item )
            continue;
        CPart part;
        part.mesh = item->getMesh();
        part.transform = node._getFullTransformUpdated();
        for ( size_t s=0; s<item->getNumSubItems(); ++s )
            part.datablocks.push_back( item->getSubItem( s )->getDatablock() );
        parts.push_back( part );
    }
    for ( size_t i=0; i<node.numChildren(); ++i )
        CollectParts( *static_cast< Ogre::SceneNode* >( node.getChild( i ) ), parts );
}

/*-------------------------------------------------------------------------*/

void
COgreNextInstanceBuilder::DestroyNode( Ogre::SceneManager& sceneManager, Ogre::SceneNode& node )
{GUCEF_TRACE;

    while ( node.numChildren() > 0 )
        DestroyNode( sceneManager, *static_cast< Ogre::SceneNode* >( node.getChild( 0 ) ) );
    while ( node.numAttachedObjects() > 0 )
    {
        Ogre::MovableObject* object = node.getAttachedObject( 0 );
        object->detachFromParent();
        sceneManager.destroyMovableObject( object );
    }
    sceneManager.destroySceneNode( &node );
}

/*-------------------------------------------------------------------------*/

bool
COgreNextInstanceBuilder::FindParts( Ogre::SceneManager& sceneManager, const CORE::CString& mesh, const CORE::CString& resourceGroup, TPartVector& parts, CORE::CString& problem ) const
{GUCEF_TRACE;

    if ( mesh.Lowercase().HasSubstr( ".scene" ) < 0 )
    {
        CPart part;
        part.mesh = Ogre::MeshManager::getSingleton().load( mesh.STL_String(), resourceGroup.STL_String() );
        for ( unsigned s=0; s<part.mesh->getNumSubMeshes(); ++s )
            part.datablocks.push_back( GUCEF_NULL );
        parts.push_back( part );
        return true;
    }
    if ( GUCEF_NULL == m_importer )
    {
        problem = "the mesh " + mesh + " is a scene and there is no importer for scenes";
        return false;
    }

    // the scene is there for as long as its items are read
    Ogre::SceneNode* dynamicRoot = sceneManager.getRootSceneNode( Ogre::SCENE_DYNAMIC )->createChildSceneNode( Ogre::SCENE_DYNAMIC );
    Ogre::SceneNode* staticRoot = sceneManager.getRootSceneNode( Ogre::SCENE_STATIC )->createChildSceneNode( Ogre::SCENE_STATIC );
    bool isImported = false;
    try
    {
        isImported = m_importer->ImportScene( mesh, resourceGroup, sceneManager, *dynamicRoot, *staticRoot, problem );
        if ( isImported )
        {
            CollectParts( *dynamicRoot, parts );
            CollectParts( *staticRoot, parts );
        }
    }
    catch ( const Ogre::Exception& e )
    {
        isImported = false;
        problem = e.getFullDescription();
    }
    DestroyNode( sceneManager, *dynamicRoot );
    DestroyNode( sceneManager, *staticRoot );
    if ( isImported && parts.empty() )
    {
        problem = "the scene " + mesh + " has no items";
        return false;
    }
    return isImported;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextInstanceBuilder::Build( Ogre::SceneManager& sceneManager, const Ogre::SceneNode* parent, const SFX::CInstanceBatchFile::SBatch& batch, const CORE::CString& resourceGroup, CORE::CString& problem )
{GUCEF_TRACE;

    if ( FindBatch( batch.name ) >= 0 )
    {
        problem = "there is a batch " + batch.name + " already";
        return false;
    }
    CBuiltBatch built;
    built.name = batch.name;
    built.sceneManager = &sceneManager;
    const UInt32 instanceCount = batch.GetInstanceCount();
    try
    {
        TPartVector parts;
        if ( instanceCount > 0 && !FindParts( sceneManager, batch.mesh, resourceGroup, parts, problem ) )
            return false;
        size_t slot = 0;
        for ( size_t p=0; p<parts.size(); ++p )
        {
            for ( size_t s=0; s<parts[ p ].datablocks.size(); ++s, ++slot )
            {
                if ( slot >= batch.materials.size() || batch.materials[ slot ].IsNULLOrEmpty() )
                    continue;
                Ogre::HlmsDatablock* datablock = Ogre::Root::getSingleton().getHlmsManager()->getDatablockNoDefault( batch.materials[ slot ].STL_String() );
                if ( GUCEF_NULL != datablock )
                    parts[ p ].datablocks[ s ] = datablock;
                else
                    GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextInstanceBuilder: the batch " << batch.name << " keeps the material of the mesh in slot " << (UInt32) slot << ", there is no " << batch.materials[ slot ] );
            }
        }

        Ogre::Matrix4 place = Ogre::Matrix4::IDENTITY;
        place.setTrans( Ogre::Vector3( (Ogre::Real) batch.origin[ 0 ], (Ogre::Real) batch.origin[ 1 ], (Ogre::Real) batch.origin[ 2 ] ) );
        if ( GUCEF_NULL != parent )
            place = const_cast< Ogre::SceneNode* >( parent )->_getFullTransformUpdated().concatenateAffine( place );
        built.itemsPerInstance = (UInt32) parts.size();
        built.instanceCount = instanceCount;
        bool needsItems = false;
        for ( size_t n=0; n<m_itemBatches.size(); ++n )
            needsItems = needsItems || m_itemBatches[ n ] == batch.name;
        bool isField = !needsItems && m_fieldThreshold > 0 && instanceCount >= m_fieldThreshold;
        for ( size_t p=0; p<parts.size(); ++p )
            isField = isField && COgreNextInstanceField::IsSuitable( *parts[ p ].mesh, parts[ p ].datablocks );

        COgreNextHlmsPbs* hlms = COgreNextHlmsPbs::Get( Ogre::Root::getSingleton().getHlmsManager() );
        if ( GUCEF_NULL == hlms && batch.visibleFrom > 0.0f )
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextInstanceBuilder: the batch " << batch.name << " is drawn from the camera on, not from " << batch.visibleFrom << ": the PBS of GUCEF is not there" );
        const bool fadesOut = batch.visibleTo > 0.0f && m_fadeFraction > 0.0f;
        const bool fades = GUCEF_NULL != hlms && ( fadesOut || batch.visibleFrom > 0.0f );
        COgreNextObjectData fade;
        if ( fadesOut )
            fade.SetFadeRange( batch.visibleTo * ( 1.0f - m_fadeFraction ), batch.visibleTo );
        fade.SetNearDistance( batch.visibleFrom );
        UInt32 record = 0;
        if ( fades && !needsItems )
        {
            record = hlms->GetObjectData().Create( fade );
            built.records.push_back( record );
        }
        if ( isField )
        {
            built.field = GUCEF_NEW COgreNextInstanceField();
            COgreNextInstanceField::TMatrixVector transforms( instanceCount );
            for ( size_t p=0; p<parts.size(); ++p )
            {
                for ( UInt32 i=0; i<instanceCount; ++i )
                    transforms[ i ] = place.concatenateAffine( GetInstanceTransform( &batch.transforms[ (size_t) i * SFX::CInstanceBatchFile::FloatsPerInstance ] ) ).concatenateAffine( parts[ p ].transform );
                if ( !built.field->Add( sceneManager, parts[ p ].mesh, parts[ p ].datablocks, transforms, batch.castShadows, batch.visibleTo, record, problem ) )
                {
                    Destroy( built );
                    return false;
                }
            }
            m_batches.push_back( built );
            return true;
        }
        built.items.reserve( (size_t) instanceCount * parts.size() );
        Ogre::SceneNode* root = sceneManager.getRootSceneNode( Ogre::SCENE_STATIC );
        for ( UInt32 i=0; i<instanceCount; ++i )
        {
            const Ogre::Matrix4 instance = place.concatenateAffine( GetInstanceTransform( &batch.transforms[ (size_t) i * SFX::CInstanceBatchFile::FloatsPerInstance ] ) );
            for ( size_t p=0; p<parts.size(); ++p )
            {
                Ogre::Vector3 position, scale;
                Ogre::Quaternion orientation;
                instance.concatenateAffine( parts[ p ].transform ).decomposition( position, scale, orientation );

                Ogre::Item* item = sceneManager.createItem( parts[ p ].mesh, Ogre::SCENE_STATIC );
                built.items.push_back( item );
                Ogre::SceneNode* node = root->createChildSceneNode( Ogre::SCENE_STATIC, position, orientation );
                node->setScale( scale );
                node->attachObject( item );
                for ( size_t s=0; s<parts[ p ].datablocks.size(); ++s )
                {
                    if ( GUCEF_NULL != parts[ p ].datablocks[ s ] )
                        item->getSubItem( s )->setDatablock( parts[ p ].datablocks[ s ] );
                }
                if ( fades && needsItems )
                {
                    record = hlms->GetObjectData().Create( fade );
                    built.records.push_back( record );
                }
                for ( size_t s=0; 0 != record && s<item->getNumSubItems(); ++s )
                    if ( item->getSubItem( s )->getDatablock()->getCreator() == hlms )
                        COgreNextDistanceFade::Assign( *item->getSubItem( s ), record );
                item->setCastShadows( batch.castShadows );
                if ( batch.visibleTo > 0.0f )
                    item->setRenderingDistance( batch.visibleTo );
            }
        }
    }
    catch ( const Ogre::Exception& e )
    {
        problem = e.getFullDescription();
        Destroy( built );
        return false;
    }
    m_batches.push_back( built );
    return true;
}

/*-------------------------------------------------------------------------*/

void
COgreNextInstanceBuilder::Destroy( CBuiltBatch& batch )
{GUCEF_TRACE;

    for ( size_t i=0; i<batch.items.size(); ++i )
    {
        Ogre::SceneNode* node = batch.items[ i ]->getParentSceneNode();
        batch.items[ i ]->detachFromParent();
        batch.sceneManager->destroyItem( batch.items[ i ] );
        if ( GUCEF_NULL != node )
            batch.sceneManager->destroySceneNode( node );
    }
    batch.items.clear();
    GUCEF_DELETE batch.field;
    batch.field = GUCEF_NULL;
    COgreNextHlmsPbs* hlms = batch.records.empty() || GUCEF_NULL == Ogre::Root::getSingletonPtr() ? GUCEF_NULL : COgreNextHlmsPbs::Get( Ogre::Root::getSingleton().getHlmsManager() );
    for ( size_t r=0; GUCEF_NULL != hlms && r<batch.records.size(); ++r )
        hlms->GetObjectData().Release( batch.records[ r ] );
    batch.records.clear();
}

/*-------------------------------------------------------------------------*/

void
COgreNextInstanceBuilder::Clear( void )
{GUCEF_TRACE;

    for ( size_t b=0; b<m_batches.size(); ++b )
        Destroy( m_batches[ b ] );
    m_batches.clear();
}

/*-------------------------------------------------------------------------*/

void
COgreNextInstanceBuilder::SetVisible( bool visible ) const
{GUCEF_TRACE;

    for ( size_t b=0; b<m_batches.size(); ++b )
    {
        for ( size_t i=0; i<m_batches[ b ].items.size(); ++i )
            m_batches[ b ].items[ i ]->setVisible( visible );
        if ( GUCEF_NULL != m_batches[ b ].field )
            m_batches[ b ].field->SetVisible( visible );
    }
}

/*-------------------------------------------------------------------------*/

void
COgreNextInstanceBuilder::SetFieldThreshold( UInt32 instanceCount )
{GUCEF_TRACE;

    m_fieldThreshold = instanceCount;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextInstanceBuilder::GetFieldThreshold( void ) const
{GUCEF_TRACE;

    return m_fieldThreshold;
}

/*-------------------------------------------------------------------------*/

void
COgreNextInstanceBuilder::SetFadeFraction( Float32 fraction )
{GUCEF_TRACE;

    m_fadeFraction = fraction < 0.0f ? 0.0f : ( fraction > 1.0f ? 1.0f : fraction );
}

/*-------------------------------------------------------------------------*/

Float32
COgreNextInstanceBuilder::GetFadeFraction( void ) const
{GUCEF_TRACE;

    return m_fadeFraction;
}

/*-------------------------------------------------------------------------*/

void
COgreNextInstanceBuilder::KeepItems( const CORE::CString& batch )
{GUCEF_TRACE;

    m_itemBatches.push_back( batch );
}

/*-------------------------------------------------------------------------*/

const COgreNextInstanceField*
COgreNextInstanceBuilder::GetField( UInt32 batch ) const
{GUCEF_TRACE;

    return batch < m_batches.size() ? m_batches[ batch ].field : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextInstanceBuilder::GetBatchCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_batches.size();
}

/*-------------------------------------------------------------------------*/

Int32
COgreNextInstanceBuilder::FindBatch( const CORE::CString& name ) const
{GUCEF_TRACE;

    for ( size_t b=0; b<m_batches.size(); ++b )
    {
        if ( m_batches[ b ].name == name )
            return (Int32) b;
    }
    return -1;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextInstanceBuilder::GetInstanceCount( UInt32 batch ) const
{GUCEF_TRACE;

    return batch < m_batches.size() ? m_batches[ batch ].instanceCount : 0;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextInstanceBuilder::GetItemsPerInstance( UInt32 batch ) const
{GUCEF_TRACE;

    return batch < m_batches.size() ? m_batches[ batch ].itemsPerInstance : 0;
}

/*-------------------------------------------------------------------------*/

Ogre::Item*
COgreNextInstanceBuilder::GetItem( UInt32 batch, UInt32 instance, UInt32 item ) const
{GUCEF_TRACE;

    if ( instance >= GetInstanceCount( batch ) || item >= m_batches[ batch ].itemsPerInstance || GUCEF_NULL != m_batches[ batch ].field )
        return GUCEF_NULL;
    return m_batches[ batch ].items[ (size_t) instance * m_batches[ batch ].itemsPerInstance + item ];
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRENEXT */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
