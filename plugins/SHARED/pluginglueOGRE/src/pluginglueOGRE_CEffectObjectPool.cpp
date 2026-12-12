/*
 *  pluginglueOGRE: Generic GUCEF Ogre 'glue' module for functionality shared between plugins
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

#include "OgreSceneManager.h"
#include "OgreSceneNode.h"
#include "OgreParticleSystem.h"
#include "OgreParticleEmitter.h"
#include "OgreBillboardSet.h"
#include "OgreBillboardChain.h"
#include "OgreRibbonTrail.h"
#include "OgreEntity.h"
#include "OgreLight.h"
#include "OgreException.h"

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "pluginglueOGRE_CEffectObjectPool.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** Makes the prefixes of the contexts unique in the process: the names of Ogre objects are unique per scene manager, and two players can share one */
UInt32&
GetContextCounter( void )
{GUCEF_TRACE;

    static UInt32 counter = 0;
    return counter;
}

/*-------------------------------------------------------------------------*/

const char*
PooledKindName( TEffectPooledKind kind )
{GUCEF_TRACE;

    switch ( kind )
    {
        case EFFECTPOOLEDKIND_PARTICLESYSTEM:   return "particles";
        case EFFECTPOOLEDKIND_BILLBOARDSET:     return "billboards";
        case EFFECTPOOLEDKIND_BILLBOARDCHAIN:   return "chain";
        case EFFECTPOOLEDKIND_RIBBONTRAIL:      return "trail";
        case EFFECTPOOLEDKIND_ENTITY:           return "entity";
        case EFFECTPOOLEDKIND_LIGHT:            return "light";
        default:                                return "object";
    }
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      CEffectSceneContext                                                //
//                                                                         //
//-------------------------------------------------------------------------*/

CEffectSceneContext::CEffectSceneContext( void )
    : m_sceneManager( GUCEF_NULL )
    , m_poolNode( GUCEF_NULL )
    , m_worldParent( GUCEF_NULL )
    , m_nameCounter( 0 )
    , m_objectsCreated( 0 )
    , m_prefix()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CEffectSceneContext::Initialize( Ogre::SceneManager* sceneManager, Ogre::SceneNode* worldParent )
{GUCEF_TRACE;

    if ( GUCEF_NULL == sceneManager || GUCEF_NULL != m_sceneManager )
        return false;

    m_prefix = CORE::CString( "gupvfx" ) + CORE::UInt32ToString( ++GetContextCounter() );
    try
    {
        m_sceneManager = sceneManager;
        m_worldParent = GUCEF_NULL != worldParent ? worldParent : sceneManager->getRootSceneNode();
        m_poolNode = sceneManager->getRootSceneNode()->createChildSceneNode( MakeName( "pool" ).STL_String() );
        m_poolNode->setVisible( false, false );
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "EffectSceneContext: The pool node cannot be made: " << e.getDescription() );
        m_sceneManager = GUCEF_NULL;
        m_poolNode = GUCEF_NULL;
        m_worldParent = GUCEF_NULL;
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CEffectSceneContext::Shutdown( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_sceneManager && GUCEF_NULL != m_poolNode )
    {
        try
        {
            m_poolNode->removeAllChildren();
            m_sceneManager->destroySceneNode( m_poolNode );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "EffectSceneContext: The pool node cannot be destroyed: " << e.getDescription() );
        }
    }
    Abandon();
}

/*-------------------------------------------------------------------------*/

void
CEffectSceneContext::Abandon( void )
{GUCEF_TRACE;

    m_sceneManager = GUCEF_NULL;
    m_poolNode = GUCEF_NULL;
    m_worldParent = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CEffectSceneContext::IsAlive( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_sceneManager;
}

/*-------------------------------------------------------------------------*/

Ogre::SceneManager*
CEffectSceneContext::GetSceneManager( void ) const
{GUCEF_TRACE;

    return m_sceneManager;
}

/*-------------------------------------------------------------------------*/

Ogre::SceneNode*
CEffectSceneContext::GetPoolNode( void ) const
{GUCEF_TRACE;

    return m_poolNode;
}

/*-------------------------------------------------------------------------*/

Ogre::SceneNode*
CEffectSceneContext::GetWorldParent( void ) const
{GUCEF_TRACE;

    return m_worldParent;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CEffectSceneContext::MakeName( const char* kind )
{GUCEF_TRACE;

    return m_prefix + "/" + kind + "/" + CORE::UInt32ToString( ++m_nameCounter );
}

/*-------------------------------------------------------------------------*/

UInt32
CEffectSceneContext::GetObjectsCreated( void ) const
{GUCEF_TRACE;

    return m_objectsCreated;
}

/*-------------------------------------------------------------------------*/

void
CEffectSceneContext::CountObjectCreated( void )
{GUCEF_TRACE;

    ++m_objectsCreated;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      CEffectPooledObject                                                //
//                                                                         //
//-------------------------------------------------------------------------*/

CEffectPooledObject::CEffectPooledObject( void )
    : m_context()
    , m_kind( EFFECTPOOLEDKIND_PARTICLESYSTEM )
    , m_resource()
    , m_object( GUCEF_NULL )
    , m_node( GUCEF_NULL )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CEffectPooledObject::~CEffectPooledObject()
{GUCEF_TRACE;

    Destroy();
}

/*-------------------------------------------------------------------------*/

void
CEffectPooledObject::Init( const TEffectSceneContextPtr& context, TEffectPooledKind kind, const CORE::CString& resource )
{GUCEF_TRACE;

    // an object that exists keeps what it was made from: a free list holds objects of one kind and resource only
    if ( GUCEF_NULL != m_object )
        return;
    m_context = context;
    m_kind = kind;
    m_resource = resource;
}

/*-------------------------------------------------------------------------*/

bool
CEffectPooledObject::IsInitialized( void ) const
{GUCEF_TRACE;

    return !m_context.IsNULL();
}

/*-------------------------------------------------------------------------*/

Ogre::MovableObject*
CEffectPooledObject::GetObject( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_object )
        return m_object;
    if ( m_context.IsNULL() || !m_context->IsAlive() )
        return GUCEF_NULL;

    Ogre::SceneManager* sceneManager = m_context->GetSceneManager();
    Ogre::MovableObject* object = GUCEF_NULL;
    Ogre::SceneNode* node = GUCEF_NULL;
    try
    {
        const Ogre::String name = m_context->MakeName( PooledKindName( m_kind ) ).STL_String();
        switch ( m_kind )
        {
            case EFFECTPOOLEDKIND_PARTICLESYSTEM:
            {
                object = sceneManager->createParticleSystem( name, m_resource.STL_String() );
                break;
            }
            case EFFECTPOOLEDKIND_BILLBOARDSET:
            {
                Ogre::BillboardSet* set = sceneManager->createBillboardSet( name );
                object = set;
                set->setMaterialName( m_resource.STL_String() );
                break;
            }
            case EFFECTPOOLEDKIND_BILLBOARDCHAIN:
            {
                Ogre::BillboardChain* chain = sceneManager->createBillboardChain( name );
                object = chain;
                chain->setMaterialName( m_resource.STL_String() );
                break;
            }
            case EFFECTPOOLEDKIND_RIBBONTRAIL:
            {
                Ogre::RibbonTrail* trail = sceneManager->createRibbonTrail( name );
                object = trail;
                trail->setMaterialName( m_resource.STL_String() );
                break;
            }
            case EFFECTPOOLEDKIND_ENTITY:
            {
                object = sceneManager->createEntity( name, m_resource.STL_String() );
                break;
            }
            case EFFECTPOOLEDKIND_LIGHT:
            {
                object = sceneManager->createLight( name );
                break;
            }
            default:
            {
                return GUCEF_NULL;
            }
        }
        object->setVisible( false );
        node = m_context->GetPoolNode()->createChildSceneNode( name );
        node->attachObject( object );
        node->setVisible( false, false );
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "EffectObjectPool: The " << PooledKindName( m_kind ) << " object of \"" << m_resource << "\" cannot be made: " << e.getDescription() );
        try
        {
            if ( GUCEF_NULL != node )
                sceneManager->destroySceneNode( node );
            if ( GUCEF_NULL != object )
                sceneManager->destroyMovableObject( object );
        }
        catch ( const Ogre::Exception& )
        {
        }
        return GUCEF_NULL;
    }

    m_object = object;
    m_node = node;
    m_context->CountObjectCreated();
    return m_object;
}

/*-------------------------------------------------------------------------*/

Ogre::SceneNode*
CEffectPooledObject::GetNode( void ) const
{GUCEF_TRACE;

    return m_node;
}

/*-------------------------------------------------------------------------*/

void
CEffectPooledObject::Activate( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_object || GUCEF_NULL == m_node || m_context.IsNULL() || !m_context->IsAlive() )
        return;

    Ogre::SceneNode* worldParent = m_context->GetWorldParent();
    try
    {
        Ogre::Node* parent = m_node->getParent();
        if ( parent != worldParent )
        {
            if ( GUCEF_NULL != parent )
                parent->removeChild( m_node );
            worldParent->addChild( m_node );
        }
        m_node->setVisible( true, false );
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "EffectObjectPool: An object cannot be activated: " << e.getDescription() );
    }
}

/*-------------------------------------------------------------------------*/

void
CEffectPooledObject::Clear( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_object || GUCEF_NULL == m_node || m_context.IsNULL() || !m_context->IsAlive() )
        return;

    try
    {
        switch ( m_kind )
        {
            case EFFECTPOOLEDKIND_PARTICLESYSTEM:
            {
                Ogre::ParticleSystem* system = static_cast< Ogre::ParticleSystem* >( m_object );
                for ( unsigned short e=0; e<system->getNumEmitters(); ++e )
                    system->getEmitter( e )->setEnabled( false );
                system->clear();
                break;
            }
            case EFFECTPOOLEDKIND_BILLBOARDSET:
            {
                static_cast< Ogre::BillboardSet* >( m_object )->clear();
                break;
            }
            case EFFECTPOOLEDKIND_BILLBOARDCHAIN:
            case EFFECTPOOLEDKIND_RIBBONTRAIL:
            {
                static_cast< Ogre::BillboardChain* >( m_object )->clearAllChains();
                break;
            }
            default:
            {
                break;
            }
        }

        // the object stays attached to its own node, which goes back below the pool node
        m_object->setVisible( false );
        m_node->setVisible( false, false );
        m_node->setPosition( Ogre::Vector3::ZERO );
        m_node->setOrientation( Ogre::Quaternion::IDENTITY );
        m_node->setScale( Ogre::Vector3::UNIT_SCALE );
        Ogre::SceneNode* poolNode = m_context->GetPoolNode();
        Ogre::Node* parent = m_node->getParent();
        if ( parent != poolNode )
        {
            if ( GUCEF_NULL != parent )
                parent->removeChild( m_node );
            poolNode->addChild( m_node );
        }
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "EffectObjectPool: An object cannot be parked: " << e.getDescription() );
    }
}

/*-------------------------------------------------------------------------*/

TEffectPooledKind
CEffectPooledObject::GetKind( void ) const
{GUCEF_TRACE;

    return m_kind;
}

/*-------------------------------------------------------------------------*/

void
CEffectPooledObject::Destroy( void )
{GUCEF_TRACE;

    if ( !m_context.IsNULL() && m_context->IsAlive() && GUCEF_NULL != m_object )
    {
        Ogre::SceneManager* sceneManager = m_context->GetSceneManager();
        try
        {
            if ( GUCEF_NULL != m_node )
            {
                m_node->detachObject( m_object );
                sceneManager->destroySceneNode( m_node );
            }
            sceneManager->destroyMovableObject( m_object );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "EffectObjectPool: An object cannot be destroyed: " << e.getDescription() );
        }
    }
    m_object = GUCEF_NULL;
    m_node = GUCEF_NULL;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      CEffectObjectPools                                                 //
//                                                                         //
//-------------------------------------------------------------------------*/

CEffectObjectPools::CEffectObjectPools( void )
    : m_context()
    , m_pools()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CEffectObjectPools::~CEffectObjectPools()
{GUCEF_TRACE;

    Clear();
}

/*-------------------------------------------------------------------------*/

void
CEffectObjectPools::SetContext( const TEffectSceneContextPtr& context )
{GUCEF_TRACE;

    m_context = context;
}

/*-------------------------------------------------------------------------*/

TEffectObjectFreeList*
CEffectObjectPools::GetList( TEffectPooledKind kind, const CORE::CString& resource )
{GUCEF_TRACE;

    const TPoolKey key( (Int32) kind, resource );
    TPoolMap::iterator i = m_pools.find( key );
    if ( i != m_pools.end() )
        return (*i).second;
    TEffectObjectFreeList* list = GUCEF_NEW TEffectObjectFreeList( TEffectObjectFreeList::REUSE_OBJECT_VIA_CLEAR_METHOD_IF_AVAILABLE );
    m_pools[ key ] = list;
    return list;
}

/*-------------------------------------------------------------------------*/

TEffectPooledObjectPtr
CEffectObjectPools::Acquire( TEffectPooledKind kind, const CORE::CString& resource )
{GUCEF_TRACE;

    if ( m_context.IsNULL() || !m_context->IsAlive() )
        return TEffectPooledObjectPtr();

    TEffectObjectFreeList* list = GetList( kind, resource );
    TEffectPooledObjectPtr object = list->Acquire();
    if ( object.IsNULL() )
        return TEffectPooledObjectPtr();

    // the free list keeps objects as they are when they come back: what they were made from stays
    object->Init( m_context, kind, resource );
    if ( GUCEF_NULL == object->GetObject() )
        return TEffectPooledObjectPtr();
    object->Activate();
    return object;
}

/*-------------------------------------------------------------------------*/

bool
CEffectObjectPools::Prewarm( TEffectPooledKind kind, const CORE::CString& resource, UInt32 count )
{GUCEF_TRACE;

    GUCEF::vector< TEffectPooledObjectPtr > held;
    held.reserve( count );
    for ( UInt32 i=0; i<count; ++i )
    {
        TEffectPooledObjectPtr object = Acquire( kind, resource );
        if ( object.IsNULL() )
            break;
        held.push_back( object );
    }
    const bool allMade = held.size() == (size_t) count;
    // dropping the references parks the objects
    held.clear();
    return allMade;
}

/*-------------------------------------------------------------------------*/

UInt32
CEffectObjectPools::GetPooledCount( void ) const
{GUCEF_TRACE;

    if ( m_context.IsNULL() || m_pools.empty() )
        return 0;
    UInt32 active = 0;
    TPoolMap::const_iterator i = m_pools.begin();
    while ( i != m_pools.end() )
    {
        active += (*i).second->GetActiveCount();
        ++i;
    }
    const UInt32 created = m_context->GetObjectsCreated();
    return created > active ? created - active : 0;
}

/*-------------------------------------------------------------------------*/

void
CEffectObjectPools::Clear( void )
{GUCEF_TRACE;

    TPoolMap::iterator i = m_pools.begin();
    while ( i != m_pools.end() )
    {
        GUCEF_DELETE (*i).second;
        ++i;
    }
    m_pools.clear();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
