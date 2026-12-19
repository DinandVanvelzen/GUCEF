/*
 *  pluginglueOGRE: Prepares the scene manager for the instance expansion of a cooked scene and loads its chunks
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

#include <map>
#include "OgreRoot.h"
#include "OgreSceneManager.h"
#include "OgreSceneNode.h"
#include "OgreEntity.h"
#include "OgreInstancedEntity.h"
#include "OgreInstanceManager.h"
#include "OgreStaticGeometry.h"
#include "OgreCodec.h"
#include "OgreAny.h"
#include "OgreResourceGroupManager.h"
#include "OgreDataStream.h"

#ifndef GUCEF_PLUGINGLUE_OGRE_CINSTANCEEXPANSIONLOADER_H
#include "pluginglueOGRE_CInstanceExpansionLoader.h"
#define GUCEF_PLUGINGLUE_OGRE_CINSTANCEEXPANSIONLOADER_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CINSTANCEEXPANSIONLOADER_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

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
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const char* const CInstanceExpansionLoader::FormatName = "gupexp";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The instancing technique of a manifest name; false for a name that is none */
bool
ParseTechnique( const CORE::CString& name, Ogre::InstanceManager::InstancingTechnique& technique )
{GUCEF_TRACE;

    static const char* const names[] = { "ShaderBased", "TextureVTF", "HWInstancingBasic", "HWInstancingVTF" };
    static const Ogre::InstanceManager::InstancingTechnique techniques[] = { Ogre::InstanceManager::ShaderBased, Ogre::InstanceManager::TextureVTF,
                                                                              Ogre::InstanceManager::HWInstancingBasic, Ogre::InstanceManager::HWInstancingVTF };
    for ( UInt32 i=0; i<4; ++i )
    {
        if ( name.Equals( names[ i ], false ) )
        {
            technique = techniques[ i ];
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

/** Destroys a node, its children and every object attached to them */
void
DestroyNodeTree( Ogre::SceneManager& sceneManager, Ogre::SceneNode* root )
{GUCEF_TRACE;

    GUCEF::vector< Ogre::SceneNode* > nodes( 1, root );
    for ( size_t n=0; n<nodes.size(); ++n )
    {
        const Ogre::Node::ChildNodeMap& children = nodes[ n ]->getChildren();
        for ( Ogre::Node::ChildNodeMap::const_iterator c = children.begin(); c != children.end(); ++c )
            nodes.push_back( static_cast< Ogre::SceneNode* >( *c ) );
    }
    for ( size_t n=nodes.size(); n>0; --n )
    {
        Ogre::SceneNode* node = nodes[ n-1 ];
        while ( node->numAttachedObjects() > 0 )
        {
            Ogre::MovableObject* object = node->detachObject( (unsigned short) ( node->numAttachedObjects() - 1 ) );
            Ogre::InstancedEntity* instanced = dynamic_cast< Ogre::InstancedEntity* >( object );
            if ( GUCEF_NULL != instanced )
                sceneManager.destroyInstancedEntity( instanced );
            else
                sceneManager.destroyMovableObject( object );
        }
        sceneManager.destroySceneNode( node );
    }
}

/*-------------------------------------------------------------------------*/

const CORE::CVariant&
GetValue( const CORE::CDataNode& node, const char* name )
{GUCEF_TRACE;

    return node.GetAttributeValueOrChildValueByName( name );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CInstanceExpansionLoader::CInstanceExpansionLoader( void )
    : m_sceneManager( GUCEF_NULL )
    , m_sceneManagerName()
    , m_problem()
    , m_output()
    , m_method()
    , m_staticGeometries()
    , m_instanceManagers()
    , m_chunkFiles()
    , m_chunkParents()
    , m_chunkInstances()
    , m_chunkNodes()
    , m_staticSources()
    , m_chunkCount( 0 )
    , m_instanceCount( 0 )
    , m_isPrepared( false )
    , m_isFinished( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CInstanceExpansionLoader::~CInstanceExpansionLoader()
{GUCEF_TRACE;

    Clear();
}

/*-------------------------------------------------------------------------*/

Ogre::SceneManager*
CInstanceExpansionLoader::GetLiveSceneManager( void ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_sceneManager )
        return GUCEF_NULL;
    Ogre::Root* root = Ogre::Root::getSingletonPtr();
    if ( GUCEF_NULL == root || !root->hasSceneManager( m_sceneManagerName.STL_String() ) )
        return GUCEF_NULL;
    Ogre::SceneManager* sceneManager = root->getSceneManager( m_sceneManagerName.STL_String() );
    return sceneManager == m_sceneManager ? sceneManager : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CInstanceExpansionLoader::Prepare( Ogre::SceneManager& sceneManager, const CORE::CDataNode& gupexp, const CORE::CString& resourceGroup )
{GUCEF_TRACE;

    Clear();
    m_problem.Clear();

    const CORE::CString format = GetValue( gupexp, "format" ).AsString();
    if ( !format.Equals( FormatName, false ) )
    {
        m_problem = "the manifest has the format \"" + format + "\", not \"" + FormatName + "\"";
        return false;
    }
    const UInt32 version = GetValue( gupexp, "version" ).AsUInt32( 0 );
    if ( 0 == version || version > FormatVersion )
    {
        m_problem = "the manifest has the version " + CORE::UInt32ToString( version ) + ", this loader reads up to version " + CORE::UInt32ToString( FormatVersion );
        return false;
    }

    // read everything before Ogre gets to see any of it
    CORE::CString::StringVector chunkFiles;
    CORE::CString::StringVector chunkParents;
    GUCEF::vector< UInt64 > chunkInstances;
    const CORE::CDataNode* chunkList = gupexp.FindChild( "chunks" );
    if ( GUCEF_NULL != chunkList )
    {
        for ( const CORE::CDataNode* entry = chunkList->GetFirstChild(); GUCEF_NULL != entry; entry = entry->GetNext() )
        {
            const CORE::CString file = GetValue( *entry, "file" ).AsString();
            const CORE::CString parentNode = GetValue( *entry, "parentNode" ).AsString();
            if ( file.IsNULLOrEmpty() || parentNode.IsNULLOrEmpty() )
            {
                m_problem = "chunk " + CORE::UInt32ToString( (UInt32) chunkFiles.size() ) + " of the manifest has no file or no parent node";
                return false;
            }
            chunkFiles.push_back( file );
            chunkParents.push_back( parentNode );
            chunkInstances.push_back( GetValue( *entry, "instances" ).AsUInt64( 0 ) );
        }
    }

    GUCEF::vector< const CORE::CDataNode* > groupEntries;
    const CORE::CDataNode* groupList = gupexp.FindChild( "staticGeometry" );
    if ( GUCEF_NULL != groupList )
        for ( const CORE::CDataNode* entry = groupList->GetFirstChild(); GUCEF_NULL != entry; entry = entry->GetNext() )
            groupEntries.push_back( entry );

    GUCEF::vector< const CORE::CDataNode* > managerEntries;
    const CORE::CDataNode* managerList = gupexp.FindChild( "instanceManagers" );
    if ( GUCEF_NULL != managerList )
        for ( const CORE::CDataNode* entry = managerList->GetFirstChild(); GUCEF_NULL != entry; entry = entry->GetNext() )
            managerEntries.push_back( entry );

    m_sceneManager = &sceneManager;
    m_sceneManagerName = sceneManager.getName();
    m_output = GetValue( gupexp, "output" ).AsString();
    m_method = GetValue( gupexp, "method" ).AsString();
    m_chunkFiles = chunkFiles;
    m_chunkParents = chunkParents;
    m_chunkInstances = chunkInstances;

    const Ogre::String meshGroup = resourceGroup.IsNULLOrEmpty() ? Ogre::ResourceGroupManager::AUTODETECT_RESOURCE_GROUP_NAME : resourceGroup.STL_String();
    bool ok = true;
    try
    {
        for ( size_t i=0; ok && i<groupEntries.size(); ++i )
        {
            const CORE::CDataNode& entry = *groupEntries[ i ];
            const CORE::CString name = GetValue( entry, "name" ).AsString();
            if ( name.IsNULLOrEmpty() || sceneManager.hasStaticGeometry( name.STL_String() ) )
            {
                m_problem = name.IsNULLOrEmpty() ? CORE::CString( "a static geometry group of the manifest has no name" )
                                                 : "the static geometry group " + name + " exists already";
                ok = false;
                break;
            }
            Ogre::StaticGeometry* group = sceneManager.createStaticGeometry( name.STL_String() );
            m_staticGeometries.push_back( name );
            const Float32 regionSize = GetValue( entry, "regionSize" ).AsFloat32( 0.0f );
            if ( regionSize > 0.0f )
                group->setRegionDimensions( Ogre::Vector3( regionSize, regionSize, regionSize ) );
            group->setRenderingDistance( GetValue( entry, "renderingDistance" ).AsFloat32( 0.0f ) );
            group->setCastShadows( GetValue( entry, "castShadows" ).AsBool( false ) );
            const CORE::CVariant& visibilityFlags = GetValue( entry, "visibilityFlags" );
            if ( !visibilityFlags.IsNULLOrEmpty() )
                group->setVisibilityFlags( visibilityFlags.AsUInt32( 0xFFFFFFFF ) );
        }

        for ( size_t i=0; ok && i<managerEntries.size(); ++i )
        {
            const CORE::CDataNode& entry = *managerEntries[ i ];
            const CORE::CString name = GetValue( entry, "name" ).AsString();
            const CORE::CString mesh = GetValue( entry, "mesh" ).AsString();
            const CORE::CString techniqueName = GetValue( entry, "technique" ).AsString( "HWInstancingBasic" );
            Ogre::InstanceManager::InstancingTechnique technique = Ogre::InstanceManager::HWInstancingBasic;
            if ( name.IsNULLOrEmpty() || mesh.IsNULLOrEmpty() )
            {
                m_problem = "instance manager " + CORE::UInt32ToString( (UInt32) i ) + " of the manifest has no name or no mesh";
                ok = false;
                break;
            }
            if ( !ParseTechnique( techniqueName, technique ) )
            {
                m_problem = "the instance manager " + name + " names the unknown technique " + techniqueName;
                ok = false;
                break;
            }
            if ( sceneManager.hasInstanceManager( name.STL_String() ) )
            {
                m_problem = "the instance manager " + name + " exists already";
                ok = false;
                break;
            }
            const UInt32 perBatch = GetValue( entry, "instancesPerBatch" ).AsUInt32( 512 );
            const UInt32 subMesh = GetValue( entry, "subMesh" ).AsUInt32( 0 );
            sceneManager.createInstanceManager( name.STL_String(), mesh.STL_String(), meshGroup, technique, perBatch > 0 ? perBatch : 1, 0, (unsigned short) subMesh );
            m_instanceManagers.push_back( name );
        }
    }
    catch ( const Ogre::Exception& e )
    {
        m_problem = "Ogre refuses the expansion: " + CORE::CString( e.getDescription().c_str() );
        ok = false;
    }

    if ( !ok )
    {
        const CORE::CString problem = m_problem;
        Clear();
        m_problem = problem;
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CInstanceExpansionLoader:Prepare: " << m_problem );
        return false;
    }
    m_isPrepared = true;
    GUCEF_DEBUG_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "CInstanceExpansionLoader:Prepare: " << m_staticGeometries.size() << " static geometry groups, "
        << m_instanceManagers.size() << " instance managers, " << m_chunkFiles.size() << " chunks" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CInstanceExpansionLoader::LoadChunks( Ogre::SceneManager& sceneManager, const CORE::CString& resourceGroup, const CORE::CString& namePrefix )
{GUCEF_TRACE;

    if ( !m_isPrepared || &sceneManager != m_sceneManager )
    {
        m_problem = "LoadChunks needs a successful Prepare() with the same scene manager";
        return false;
    }
    if ( m_chunkFiles.empty() )
        return true;
    if ( !Ogre::Codec::isCodecRegistered( "scene" ) )
    {
        m_problem = "there is no codec for scenes (is the Ogre plugin OgrePlugin_DotScene loaded?)";
        return false;
    }

    // the entities that exist already; what the chunks add and leave unattached went into a static geometry group
    GUCEF::set< Ogre::MovableObject* > before;
    {
        const Ogre::SceneManager::MovableObjectMap& entities = sceneManager.getMovableObjects( "Entity" );
        for ( Ogre::SceneManager::MovableObjectMap::const_iterator i = entities.begin(); i != entities.end(); ++i )
            before.insert( i->second );
    }

    Ogre::ResourceGroupManager& groups = Ogre::ResourceGroupManager::getSingleton();
    const Ogre::String previousWorldGroup = groups.getWorldResourceGroupName();
    bool ok = true;
    for ( size_t c=m_chunkCount; ok && c<m_chunkFiles.size(); ++c )
    {
        const CORE::CString& file = m_chunkFiles[ c ];
        const Ogre::String parentName = ( namePrefix + m_chunkParents[ c ] ).STL_String();
        Ogre::SceneNode* parent = sceneManager.getSceneNode( parentName, false );
        if ( GUCEF_NULL == parent )
        {
            m_problem = "the chunk " + file + " goes below the node " + CORE::CString( parentName.c_str() ) + ", which the scene does not have";
            ok = false;
            break;
        }

        GUCEF::set< Ogre::Node* > existingChildren;
        {
            const Ogre::Node::ChildNodeMap& children = parent->getChildren();
            existingChildren.insert( children.begin(), children.end() );
        }
        try
        {
            Ogre::DataStreamPtr stream = groups.openResource( file.STL_String(), resourceGroup.STL_String() );
            // the option map type is the one the DotScene loader casts to
            std::map< Ogre::String, Ogre::Any > options;
            options[ "namePrefix" ] = Ogre::Any( namePrefix.STL_String() );
            parent->getUserObjectBindings().setUserAny( "_DotSceneLoaderOptions", Ogre::Any( options ) );
            groups.setWorldResourceGroupName( resourceGroup.STL_String() );
            Ogre::Codec::getCodec( "scene" )->decode( stream, Ogre::Any( parent ) );
        }
        catch ( const Ogre::Exception& e )
        {
            m_problem = "the chunk " + file + " cannot be loaded: " + CORE::CString( e.getDescription().c_str() );
            ok = false;
        }
        groups.setWorldResourceGroupName( previousWorldGroup );
        parent->getUserObjectBindings().eraseUserAny( "_DotSceneLoaderOptions" );

        UInt32 added = 0;
        const Ogre::Node::ChildNodeMap& children = parent->getChildren();
        for ( Ogre::Node::ChildNodeMap::const_iterator i = children.begin(); i != children.end(); ++i )
        {
            if ( existingChildren.end() == existingChildren.find( *i ) )
            {
                m_chunkNodes.push_back( static_cast< Ogre::SceneNode* >( *i ) );
                ++added;
            }
        }
        if ( ok && 0 == added && m_chunkInstances[ c ] > 0 )
        {
            m_problem = "the chunk " + file + " added no nodes (see the Ogre log for what the scene loader reports)";
            ok = false;
        }
        if ( ok )
        {
            ++m_chunkCount;
            m_instanceCount += m_chunkInstances[ c ];
        }
    }

    const Ogre::SceneManager::MovableObjectMap& entities = sceneManager.getMovableObjects( "Entity" );
    for ( Ogre::SceneManager::MovableObjectMap::const_iterator i = entities.begin(); i != entities.end(); ++i )
        if ( !i->second->isAttached() && before.end() == before.find( i->second ) )
            m_staticSources.push_back( static_cast< Ogre::Entity* >( i->second ) );

    if ( !ok )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CInstanceExpansionLoader:LoadChunks: " << m_problem );
        return false;
    }
    GUCEF_DEBUG_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "CInstanceExpansionLoader:LoadChunks: " << m_chunkCount << " chunks, " << m_chunkNodes.size()
        << " cell nodes, " << m_instanceCount << " instances, " << m_staticSources.size() << " entities for static geometry" );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CInstanceExpansionLoader::DestroyStaticSources( Ogre::SceneManager& sceneManager )
{GUCEF_TRACE;

    for ( size_t i=0; i<m_staticSources.size(); ++i )
        sceneManager.destroyEntity( m_staticSources[ i ] );
    m_staticSources.clear();
}

/*-------------------------------------------------------------------------*/

bool
CInstanceExpansionLoader::Finish( void )
{GUCEF_TRACE;

    Ogre::SceneManager* sceneManager = GetLiveSceneManager();
    if ( !m_isPrepared || GUCEF_NULL == sceneManager )
    {
        m_problem = "Finish needs a successful Prepare() and its scene manager";
        return false;
    }
    try
    {
        for ( size_t i=0; i<m_staticGeometries.size(); ++i )
        {
            // build() replaces what an earlier build() made
            sceneManager->getStaticGeometry( m_staticGeometries[ i ].STL_String() )->build();
        }
    }
    catch ( const Ogre::Exception& e )
    {
        m_problem = "a static geometry group cannot be built: " + CORE::CString( e.getDescription().c_str() );
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CInstanceExpansionLoader:Finish: " << m_problem );
        return false;
    }
    // the groups hold copies of the geometry: the entities that were added to them are no longer needed
    DestroyStaticSources( *sceneManager );
    m_isFinished = true;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CInstanceExpansionLoader::Clear( void )
{GUCEF_TRACE;

    Ogre::SceneManager* sceneManager = GetLiveSceneManager();
    if ( GUCEF_NULL != sceneManager )
    {
        for ( size_t i=m_chunkNodes.size(); i>0; --i )
            DestroyNodeTree( *sceneManager, m_chunkNodes[ i-1 ] );
        DestroyStaticSources( *sceneManager );
        for ( size_t i=0; i<m_staticGeometries.size(); ++i )
            if ( sceneManager->hasStaticGeometry( m_staticGeometries[ i ].STL_String() ) )
                sceneManager->destroyStaticGeometry( m_staticGeometries[ i ].STL_String() );
        for ( size_t i=0; i<m_instanceManagers.size(); ++i )
            if ( sceneManager->hasInstanceManager( m_instanceManagers[ i ].STL_String() ) )
                sceneManager->destroyInstanceManager( m_instanceManagers[ i ].STL_String() );
    }
    m_sceneManager = GUCEF_NULL;
    m_sceneManagerName.Clear();
    m_output.Clear();
    m_method.Clear();
    m_staticGeometries.clear();
    m_instanceManagers.clear();
    m_chunkFiles.clear();
    m_chunkParents.clear();
    m_chunkInstances.clear();
    m_chunkNodes.clear();
    m_staticSources.clear();
    m_chunkCount = 0;
    m_instanceCount = 0;
    m_isPrepared = false;
    m_isFinished = false;
}

/*-------------------------------------------------------------------------*/

bool
CInstanceExpansionLoader::IsPrepared( void ) const
{GUCEF_TRACE;

    return m_isPrepared;
}

/*-------------------------------------------------------------------------*/

bool
CInstanceExpansionLoader::IsFinished( void ) const
{GUCEF_TRACE;

    return m_isFinished;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CInstanceExpansionLoader::GetOutput( void ) const
{GUCEF_TRACE;

    return m_output;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CInstanceExpansionLoader::GetMethod( void ) const
{GUCEF_TRACE;

    return m_method;
}

/*-------------------------------------------------------------------------*/

UInt32
CInstanceExpansionLoader::GetStaticGeometryCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_staticGeometries.size();
}

/*-------------------------------------------------------------------------*/

UInt32
CInstanceExpansionLoader::GetInstanceManagerCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_instanceManagers.size();
}

/*-------------------------------------------------------------------------*/

UInt32
CInstanceExpansionLoader::GetManifestChunkCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_chunkFiles.size();
}

/*-------------------------------------------------------------------------*/

UInt32
CInstanceExpansionLoader::GetChunkCount( void ) const
{GUCEF_TRACE;

    return m_chunkCount;
}

/*-------------------------------------------------------------------------*/

UInt64
CInstanceExpansionLoader::GetInstanceCount( void ) const
{GUCEF_TRACE;

    return m_instanceCount;
}

/*-------------------------------------------------------------------------*/

const GUCEF::vector< Ogre::SceneNode* >&
CInstanceExpansionLoader::GetChunkNodes( void ) const
{GUCEF_TRACE;

    return m_chunkNodes;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CInstanceExpansionLoader::GetProblem( void ) const
{GUCEF_TRACE;

    return m_problem;
}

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
