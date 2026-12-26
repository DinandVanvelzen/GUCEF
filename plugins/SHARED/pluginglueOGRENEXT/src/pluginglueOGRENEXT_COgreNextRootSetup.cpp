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

#include <algorithm>

#include "OgreRoot.h"
#include "OgreAbiUtils.h"
#include "OgreRenderSystem.h"
#include "OgreFrameListener.h"
#include "OgreResourceGroupManager.h"
#include "OgreLodStrategyManager.h"
#include "OgreException.h"
#include "OgreConfigOptionMap.h"

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTRENDERCONTEXTSCOPE_H
#include "pluginglueOGRENEXT_COgreNextRenderContextScope.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTRENDERCONTEXTSCOPE_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTRENDERCONTEXTSCOPE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSHADERCACHE_H
#include "pluginglueOGRENEXT_COgreNextShaderCache.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSHADERCACHE_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSHADERCACHE_H ? */

#include "pluginglueOGRENEXT_COgreNextRootSetup.h"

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
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString COgreNextRootSetup::DefaultArchiveType = "GucefVFS";
const CORE::CString COgreNextRootSetup::DefaultLodStrategyName = "screen_ratio_pixel_count";
const CORE::CString COgreNextRootSetup::ConfigSectionName = "OgreNext";
const UInt32 COgreNextRootSetup::DefaultSceneManagerWorkerThreads = 0;
const UInt32 COgreNextRootSetup::DefaultHlmsTextureBufferSize = 512 * 1024;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The rendering metrics of a frame are those of the last frame only when the render system resets them at the start of
 *  a frame. The Metal render system does not, so they add up over the frames. This resets them for it.
 */
class CRenderMetricsReset : public Ogre::FrameListener
{
    public:

    virtual bool frameStarted( const Ogre::FrameEvent& evt ) GUCEF_VIRTUAL_OVERRIDE
    {
        Ogre::Root* root = Ogre::Root::getSingletonPtr();
        if ( GUCEF_NULL != root && GUCEF_NULL != root->getRenderSystem() )
            root->getRenderSystem()->_resetMetrics();
        return true;
    }
};

/*-------------------------------------------------------------------------*/

COgreNextRootSetup::COgreNextRootSetup( void )
    : CORE::CGloballyConfigurable( false )
    , m_root( GUCEF_NULL )
    , m_ownsRoot( false )
    , m_metricsReset( GUCEF_NULL )
    , m_renderSystems()
    , m_resourceGroups()
    , m_renderSystemOptions()
    , m_sceneManagerWorkerThreads( DefaultSceneManagerWorkerThreads )
    , m_shaderCachePath()
    , m_hlmsTextureBufferSize( DefaultHlmsTextureBufferSize )
    , m_registerHlms( true )
    , m_occlusionMaps( true )
    , m_gucefPbs( true )
    , m_registerThreads( true )
    , m_hlmsSetup()
    , m_threadRegistrar()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COgreNextRootSetup::~COgreNextRootSetup()
{GUCEF_TRACE;

    UnregisterFromConfigStore();
    DestroyRoot();
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
COgreNextRootSetup::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::PLUGINGLUE::OGRENEXT::COgreNextRootSetup";
    return classTypeName;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextRootSetup::CreateRoot( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_root )
        return true;

    m_root = Ogre::Root::getSingletonPtr();
    if ( GUCEF_NULL != m_root )
    {
        GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextRootSetup: Using the OgreNext Root that exists already" );
        m_ownsRoot = false;
        return true;
    }

    COgreNextRenderContextScope contextScope;

    try
    {
        // no plugin, configuration and log file: nothing is read from or written to the file system by OgreNext, and the
        // ABI cookie of this build lets the Root refuse plugins that were built with other settings
        const Ogre::AbiCookie abiCookie = Ogre::generateAbiCookie();
        // the threads of OgreNext start with the Root: the listener is in place before they do
        if ( m_registerThreads )
            m_threadRegistrar.Install();
        m_root = OGRE_NEW Ogre::Root( &abiCookie, "", "", "", "GUCEF" );
        m_ownsRoot = true;

        // the lod strategy of the meshes that name none: the ratio of the screen that the object covers, which is
        // what the asset cooker writes into the meshes
        Ogre::LodStrategyManager* lodStrategies = Ogre::LodStrategyManager::getSingletonPtr();
        if ( GUCEF_NULL != lodStrategies )
            lodStrategies->setDefaultStrategy( DefaultLodStrategyName.C_String() );
        return true;
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextRootSetup: Failed to make the OgreNext Root: " << e.getFullDescription() );
    }
    catch ( ... )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextRootSetup: Failed to make the OgreNext Root: unknown exception" );
    }
    m_threadRegistrar.Uninstall();
    m_root = GUCEF_NULL;
    return false;
}

/*-------------------------------------------------------------------------*/

void
COgreNextRootSetup::DestroyRoot( void )
{GUCEF_TRACE;

    COgreNextRenderContextScope contextScope;

    if ( GUCEF_NULL != m_metricsReset && GUCEF_NULL != m_root )
        m_root->removeFrameListener( m_metricsReset );

    if ( m_ownsRoot && GUCEF_NULL != m_root )
    {
        try
        {
            if ( m_hlmsSetup.IsRegistered( m_root ) && !m_shaderCachePath.IsNULLOrEmpty() )
            {
                COgreNextShaderCache shaderCache( m_shaderCachePath );
                shaderCache.SaveAll( *m_root );
            }
            OGRE_DELETE m_root;
        }
        catch ( ... )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextRootSetup: Exception while destroying the OgreNext Root" );
        }
    }
    // every thread of OgreNext has ended with the Root
    if ( m_ownsRoot )
        m_threadRegistrar.Uninstall();
    GUCEF_DELETE m_metricsReset;
    m_metricsReset = GUCEF_NULL;
    m_root = GUCEF_NULL;
    m_ownsRoot = false;
    m_hlmsSetup.Reset();
}

/*-------------------------------------------------------------------------*/

Ogre::Root*
COgreNextRootSetup::GetRoot( void ) const
{GUCEF_TRACE;

    return m_root;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextRootSetup::IsRootOwned( void ) const
{GUCEF_TRACE;

    return m_ownsRoot;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextRootSetup::InitialiseRoot( void )
{GUCEF_TRACE;

    return InitialiseRoot( CORE::CString::Empty );
}

/*-------------------------------------------------------------------------*/

CORE::CString
COgreNextRootSetup::GetRendererName( const CORE::CString& renderSystemName )
{GUCEF_TRACE;

    // a table of C strings that is only read, filled by aggregate initialisation
    struct SName { const char* renderSystem; const char* renderer; };
    static const SName names[] = { { "Vulkan Rendering Subsystem", "Vulkan" },
                                   { "OpenGL 3+ Rendering Subsystem", "OpenGL" },
                                   { "Direct3D11 Rendering Subsystem", "Direct3D 11" },
                                   { "Metal Rendering Subsystem", "Metal" },
                                   { "NULL Rendering Subsystem", "Null" } };
    for ( UInt32 i=0; i<(UInt32)( sizeof( names ) / sizeof( names[ 0 ] ) ); ++i )
        if ( renderSystemName == names[ i ].renderSystem )
            return names[ i ].renderer;
    return renderSystemName;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextRootSetup::IsRenderSystemUsable( Ogre::RenderSystem& renderSystem )
{GUCEF_TRACE;

    const CORE::CString name( renderSystem.getName().c_str() );
    if ( "Vulkan Rendering Subsystem" != name && "OpenGL 3+ Rendering Subsystem" != name )
        return true;

    try
    {
        Ogre::ConfigOptionMap& options = renderSystem.getConfigOptions();
        if ( "Vulkan Rendering Subsystem" == name )
        {
            // the Vulkan render system lists the devices it found as the possible values of its option "Device": none
            // without a Vulkan driver for a GPU that is there, and no option at all when there is no Vulkan loader
            Ogre::ConfigOptionMap::const_iterator device = options.find( "Device" );
            return device != options.end() && !(*device).second.possibleValues.empty();
        }

        // the OpenGL render system lists the window system interfaces it can use, when it has a choice of them
        Ogre::ConfigOptionMap::const_iterator interfaces = options.find( "Interface" );
        return interfaces == options.end() || !(*interfaces).second.possibleValues.empty();
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextRootSetup: Failed to read the options of the render system " << name << ": " << e.getFullDescription() );
    }
    return false;
}

/*-------------------------------------------------------------------------*/

Ogre::RenderSystem*
COgreNextRootSetup::FindRenderSystem( const CORE::CString& rendererName ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_root || rendererName.IsNULLOrEmpty() )
        return GUCEF_NULL;

    const Ogre::RenderSystemList& available = m_root->getAvailableRenderers();
    Ogre::RenderSystemList::const_iterator i = available.begin();
    while ( i != available.end() )
    {
        const CORE::CString renderSystemName( (*i)->getName().c_str() );
        if ( renderSystemName.Equals( rendererName, false ) || GetRendererName( renderSystemName ).Equals( rendererName, false ) )
            return (*i);
        ++i;
    }
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
COgreNextRootSetup::GetUsableRenderSystems( GUCEF::vector< Ogre::RenderSystem* >& renderSystems ) const
{GUCEF_TRACE;

    renderSystems.clear();
    if ( GUCEF_NULL == m_root )
        return;

    if ( m_renderSystems.empty() )
    {
        // the application named none: whatever the loaded plugins provide
        const Ogre::RenderSystemList& available = m_root->getAvailableRenderers();
        Ogre::RenderSystemList::const_iterator i = available.begin();
        while ( i != available.end() )
        {
            if ( IsRenderSystemUsable( *(*i) ) )
                renderSystems.push_back( (*i) );
            ++i;
        }
        return;
    }

    CORE::CString::StringVector::const_iterator i = m_renderSystems.begin();
    while ( i != m_renderSystems.end() )
    {
        Ogre::RenderSystem* renderSystem = FindRenderSystem( (*i) );
        if ( GUCEF_NULL != renderSystem && IsRenderSystemUsable( *renderSystem ) &&
             renderSystems.end() == std::find( renderSystems.begin(), renderSystems.end(), renderSystem ) )
            renderSystems.push_back( renderSystem );
        ++i;
    }
}

/*-------------------------------------------------------------------------*/

void
COgreNextRootSetup::GetAvailableRenderers( CORE::CString::StringVector& rendererNames ) const
{GUCEF_TRACE;

    rendererNames.clear();
    GUCEF::vector< Ogre::RenderSystem* > renderSystems;
    GetUsableRenderSystems( renderSystems );
    for ( UInt32 i=0; i<(UInt32)renderSystems.size(); ++i )
        rendererNames.push_back( GetRendererName( renderSystems[ i ]->getName().c_str() ) );
}

/*-------------------------------------------------------------------------*/

CORE::CString
COgreNextRootSetup::GetActiveRenderer( void ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_root || GUCEF_NULL == m_root->getRenderSystem() )
        return CORE::CString::Empty;
    return GetRendererName( m_root->getRenderSystem()->getName().c_str() );
}

/*-------------------------------------------------------------------------*/

void
COgreNextRootSetup::ApplyRenderSystemOptions( Ogre::RenderSystem& renderSystem ) const
{GUCEF_TRACE;

    const CORE::CString renderSystemName( renderSystem.getName().c_str() );
    TRenderSystemOptionVector::const_iterator i = m_renderSystemOptions.begin();
    while ( i != m_renderSystemOptions.end() )
    {
        if ( renderSystemName.Equals( (*i).renderer, false ) || GetRendererName( renderSystemName ).Equals( (*i).renderer, false ) )
        {
            try
            {
                renderSystem.setConfigOption( (*i).name.C_String(), (*i).value.C_String() );
            }
            catch ( const Ogre::Exception& e )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextRootSetup: Failed to set the option " << (*i).name << " of the render system "
                    << renderSystemName << " to " << (*i).value << ": " << e.getFullDescription() );
            }
        }
        ++i;
    }
}

/*-------------------------------------------------------------------------*/

bool
COgreNextRootSetup::InitialiseRoot( const CORE::CString& preferredRenderer )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_root )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextRootSetup: There is no OgreNext Root to initialise" );
        return false;
    }
    if ( m_root->isInitialised() )
    {
        if ( !preferredRenderer.IsNULLOrEmpty() && GUCEF_NULL != m_root->getRenderSystem() &&
             FindRenderSystem( preferredRenderer ) != m_root->getRenderSystem() )
        {
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextRootSetup: The OgreNext Root draws with " << GetActiveRenderer()
                << " already, the renderer " << preferredRenderer << " can be used from the next start" );
        }
        return true;
    }

    COgreNextRenderContextScope contextScope;

    try
    {
        GUCEF::vector< Ogre::RenderSystem* > usable;
        GetUsableRenderSystems( usable );

        Ogre::RenderSystem* renderSystem = GUCEF_NULL;
        if ( !preferredRenderer.IsNULLOrEmpty() )
        {
            Ogre::RenderSystem* asked = FindRenderSystem( preferredRenderer );
            if ( GUCEF_NULL == asked )
            {
                GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextRootSetup: The renderer " << preferredRenderer
                    << " is not there: no loaded OgreNext plugin provides it. The configured order is used" );
            }
            else
            if ( !IsRenderSystemUsable( *asked ) )
            {
                GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextRootSetup: The renderer " << preferredRenderer
                    << " cannot draw on this system (for Vulkan: no Vulkan driver for a GPU that is there). The configured order is used" );
            }
            else
            if ( usable.end() == std::find( usable.begin(), usable.end(), asked ) )
            {
                GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextRootSetup: The renderer " << preferredRenderer
                    << " is not one of the render systems of the configuration. The configured order is used" );
            }
            else
            {
                renderSystem = asked;
            }
        }
        if ( GUCEF_NULL == renderSystem && !usable.empty() )
            renderSystem = usable.front();

        if ( GUCEF_NULL == renderSystem )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextRootSetup: None of the configured render systems is available, "
                "load the OgreNext render system plugin of the platform" );
            return false;
        }

        GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextRootSetup: Using render system " << renderSystem->getName() );
        ApplyRenderSystemOptions( *renderSystem );
        m_root->setRenderSystem( renderSystem );
        m_root->initialise( false );
        if ( GUCEF_NULL == m_metricsReset && renderSystem->getName().find( "Metal" ) != Ogre::String::npos )
        {
            m_metricsReset = GUCEF_NEW CRenderMetricsReset();
            m_root->addFrameListener( m_metricsReset );
        }
        return true;
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextRootSetup: Failed to initialise the OgreNext Root: " << e.getFullDescription() );
    }
    catch ( ... )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextRootSetup: Failed to initialise the OgreNext Root: unknown exception" );
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextRootSetup::RegisterHlms( void )
{GUCEF_TRACE;

    if ( !m_registerHlms )
        return true;
    if ( GUCEF_NULL == m_root )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextRootSetup: There is no OgreNext Root to register the HLMS on" );
        return false;
    }
    if ( m_hlmsSetup.IsRegistered( m_root ) )
        return true;
    if ( !m_hlmsSetup.RegisterHlms( *m_root, m_hlmsTextureBufferSize, m_occlusionMaps, m_gucefPbs ) )
        return false;

    if ( !m_shaderCachePath.IsNULLOrEmpty() )
    {
        COgreNextShaderCache shaderCache( m_shaderCachePath );
        shaderCache.LoadAll( *m_root );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextRootSetup::AreHlmsRegistered( void ) const
{GUCEF_TRACE;

    return m_hlmsSetup.IsRegistered( m_root );
}

/*-------------------------------------------------------------------------*/

bool
COgreNextRootSetup::GetRegisterHlms( void ) const
{GUCEF_TRACE;

    return m_registerHlms;
}

/*-------------------------------------------------------------------------*/

void
COgreNextRootSetup::SetRegisterHlms( bool registerHlms )
{GUCEF_TRACE;

    m_registerHlms = registerHlms;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextRootSetup::GetOcclusionMaps( void ) const
{GUCEF_TRACE;

    return m_occlusionMaps;
}

/*-------------------------------------------------------------------------*/

void
COgreNextRootSetup::SetOcclusionMaps( bool occlusionMaps )
{GUCEF_TRACE;

    m_occlusionMaps = occlusionMaps;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextRootSetup::GetGucefPbs( void ) const
{GUCEF_TRACE;

    return m_gucefPbs;
}

/*-------------------------------------------------------------------------*/

void
COgreNextRootSetup::SetGucefPbs( bool gucefPbs )
{GUCEF_TRACE;

    m_gucefPbs = gucefPbs;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextRootSetup::GetRegisterThreads( void ) const
{GUCEF_TRACE;

    return m_registerThreads;
}

/*-------------------------------------------------------------------------*/

void
COgreNextRootSetup::SetRegisterThreads( bool registerThreads )
{GUCEF_TRACE;

    m_registerThreads = registerThreads;

    // a Root that exists already: threads that start from now on follow the switch, the ones that run keep their registration until they end
    if ( m_ownsRoot )
    {
        if ( m_registerThreads )
            m_threadRegistrar.Install();
        else
            m_threadRegistrar.Uninstall();
    }
}

/*-------------------------------------------------------------------------*/

const COgreNextThreadRegistrar&
COgreNextRootSetup::GetThreadRegistrar( void ) const
{GUCEF_TRACE;

    return m_threadRegistrar;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextRootSetup::DeclareResourceGroups( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_root )
        return 0;

    UInt32 locationsAdded = 0;
    Ogre::ResourceGroupManager& groupManager = Ogre::ResourceGroupManager::getSingleton();
    TResourceGroupVector::const_iterator i = m_resourceGroups.begin();
    while ( i != m_resourceGroups.end() )
    {
        const SResourceGroup& group = (*i);
        try
        {
            const Ogre::String groupName = group.name.C_String();
            if ( !groupManager.resourceGroupExists( groupName ) )
                groupManager.createResourceGroup( groupName );

            const Ogre::String archiveType = group.archiveType.IsNULLOrEmpty() ? DefaultArchiveType.C_String() : group.archiveType.C_String();
            groupManager.addResourceLocation( group.path.C_String(), archiveType, groupName, group.recursive );
            ++locationsAdded;
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextRootSetup: Failed to declare resource group " << group.name
                << " with location " << group.path << ": " << e.getFullDescription() );
        }
        ++i;
    }
    return locationsAdded;
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector&
COgreNextRootSetup::GetRenderSystems( void ) const
{GUCEF_TRACE;

    return m_renderSystems;
}

/*-------------------------------------------------------------------------*/

void
COgreNextRootSetup::SetRenderSystems( const CORE::CString::StringVector& renderSystems )
{GUCEF_TRACE;

    m_renderSystems = renderSystems;
}

/*-------------------------------------------------------------------------*/

const COgreNextRootSetup::TResourceGroupVector&
COgreNextRootSetup::GetResourceGroups( void ) const
{GUCEF_TRACE;

    return m_resourceGroups;
}

/*-------------------------------------------------------------------------*/

void
COgreNextRootSetup::AddResourceGroup( const SResourceGroup& group )
{GUCEF_TRACE;

    m_resourceGroups.push_back( group );
}

/*-------------------------------------------------------------------------*/

const COgreNextRootSetup::TRenderSystemOptionVector&
COgreNextRootSetup::GetRenderSystemOptions( void ) const
{GUCEF_TRACE;

    return m_renderSystemOptions;
}

/*-------------------------------------------------------------------------*/

void
COgreNextRootSetup::AddRenderSystemOption( const SRenderSystemOption& option )
{GUCEF_TRACE;

    m_renderSystemOptions.push_back( option );
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextRootSetup::GetSceneManagerWorkerThreads( void ) const
{GUCEF_TRACE;

    return m_sceneManagerWorkerThreads;
}

/*-------------------------------------------------------------------------*/

void
COgreNextRootSetup::SetSceneManagerWorkerThreads( UInt32 threadCount )
{GUCEF_TRACE;

    m_sceneManagerWorkerThreads = threadCount;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
COgreNextRootSetup::GetShaderCachePath( void ) const
{GUCEF_TRACE;

    return m_shaderCachePath;
}

/*-------------------------------------------------------------------------*/

void
COgreNextRootSetup::SetShaderCachePath( const CORE::CString& path )
{GUCEF_TRACE;

    m_shaderCachePath = path;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextRootSetup::GetHlmsTextureBufferSize( void ) const
{GUCEF_TRACE;

    return m_hlmsTextureBufferSize;
}

/*-------------------------------------------------------------------------*/

void
COgreNextRootSetup::SetHlmsTextureBufferSize( UInt32 sizeInBytes )
{GUCEF_TRACE;

    m_hlmsTextureBufferSize = sizeInBytes;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextRootSetup::LoadConfig( const CORE::CDataNode& config )
{GUCEF_TRACE;

    const CORE::CDataNode* section = config.Find( ConfigSectionName );
    if ( GUCEF_NULL == section )
        return true;

    m_renderSystems.clear();
    CORE::CDataNode::TVariantVector renderSystems;
    if ( section->GetValuesOfChildByName( "renderSystems", renderSystems, false ) )
    {
        CORE::CDataNode::TVariantVector::const_iterator i = renderSystems.begin();
        while ( i != renderSystems.end() )
        {
            const CORE::CString name = (*i).AsString( CORE::CString::Empty, true );
            if ( !name.IsNULLOrEmpty() )
                m_renderSystems.push_back( name );
            ++i;
        }
    }

    m_resourceGroups.clear();
    const CORE::CDataNode* groups = section->FindChild( "ResourceGroups" );
    if ( GUCEF_NULL != groups )
    {
        CORE::CDataNode::const_iterator i = groups->ConstBegin();
        while ( i != groups->ConstEnd() )
        {
            const CORE::CDataNode* groupNode = (*i);
            SResourceGroup group;
            group.name = groupNode->GetAttributeValueOrChildValueByName( "name" ).AsString( CORE::CString::Empty, true );
            group.path = groupNode->GetAttributeValueOrChildValueByName( "path" ).AsString( CORE::CString::Empty, true );
            group.recursive = groupNode->GetAttributeValueOrChildValueByName( "recursive" ).AsBool( true, true );
            group.archiveType = groupNode->GetAttributeValueOrChildValueByName( "archiveType" ).AsString( DefaultArchiveType, true );
            if ( group.name.IsNULLOrEmpty() || group.path.IsNULLOrEmpty() )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextRootSetup: A resource group of the configuration has no name or no path and is skipped" );
            }
            else
            {
                m_resourceGroups.push_back( group );
            }
            ++i;
        }
    }

    m_renderSystemOptions.clear();
    const CORE::CDataNode* options = section->FindChild( "renderSystemOptions" );
    if ( GUCEF_NULL != options )
    {
        CORE::CDataNode::const_iterator i = options->ConstBegin();
        while ( i != options->ConstEnd() )
        {
            const CORE::CDataNode* optionNode = (*i);
            SRenderSystemOption option;
            option.renderer = optionNode->GetAttributeValueOrChildValueByName( "renderer" ).AsString( CORE::CString::Empty, true );
            option.name = optionNode->GetAttributeValueOrChildValueByName( "name" ).AsString( CORE::CString::Empty, true );
            option.value = optionNode->GetAttributeValueOrChildValueByName( "value" ).AsString( CORE::CString::Empty, true );
            if ( option.renderer.IsNULLOrEmpty() || option.name.IsNULLOrEmpty() )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextRootSetup: A render system option of the configuration has no renderer or no name and is skipped" );
            }
            else
            {
                m_renderSystemOptions.push_back( option );
            }
            ++i;
        }
    }

    m_sceneManagerWorkerThreads = section->GetAttributeValueOrChildValueByName( "sceneManagerWorkerThreads" ).AsUInt32( DefaultSceneManagerWorkerThreads, true );
    m_shaderCachePath = section->GetAttributeValueOrChildValueByName( "shaderCachePath" ).AsString( CORE::CString::Empty, true );
    m_hlmsTextureBufferSize = section->GetAttributeValueOrChildValueByName( "hlmsTextureBufferSize" ).AsUInt32( DefaultHlmsTextureBufferSize, true );
    m_registerHlms = section->GetAttributeValueOrChildValueByName( "registerHlms" ).AsBool( true, true );
    m_occlusionMaps = section->GetAttributeValueOrChildValueByName( "occlusionMaps" ).AsBool( true, true );
    m_gucefPbs = section->GetAttributeValueOrChildValueByName( "gucefPbs" ).AsBool( true, true );
    SetRegisterThreads( section->GetAttributeValueOrChildValueByName( "registerThreads" ).AsBool( true, true ) );

    GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextRootSetup: Configuration loaded with " << m_renderSystems.size()
        << " render systems and " << m_resourceGroups.size() << " resource groups, " << m_sceneManagerWorkerThreads << " scene manager worker threads" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextRootSetup::SaveConfig( CORE::CDataNode& config ) const
{GUCEF_TRACE;

    CORE::CDataNode* section = config.FindOrAddChild( ConfigSectionName );
    if ( GUCEF_NULL == section )
        return false;

    bool totalSuccess = true;
    section->DelChild( "renderSystems" );
    section->DelChild( "ResourceGroups" );
    section->DelChild( "renderSystemOptions" );
    totalSuccess = section->SetValuesOfChildByName( "renderSystems", m_renderSystems ) && totalSuccess;

    totalSuccess = section->SetAttribute( "sceneManagerWorkerThreads", m_sceneManagerWorkerThreads ) && totalSuccess;
    totalSuccess = section->SetAttribute( "shaderCachePath", m_shaderCachePath ) && totalSuccess;
    totalSuccess = section->SetAttribute( "hlmsTextureBufferSize", m_hlmsTextureBufferSize ) && totalSuccess;
    totalSuccess = section->SetAttribute( "registerHlms", m_registerHlms ) && totalSuccess;
    totalSuccess = section->SetAttribute( "occlusionMaps", m_occlusionMaps ) && totalSuccess;
    totalSuccess = section->SetAttribute( "gucefPbs", m_gucefPbs ) && totalSuccess;
    totalSuccess = section->SetAttribute( "registerThreads", m_registerThreads ) && totalSuccess;

    CORE::CDataNode* groups = section->AddChild( "ResourceGroups", GUCEF_DATATYPE_ARRAY );
    if ( GUCEF_NULL == groups )
        return false;
    TResourceGroupVector::const_iterator i = m_resourceGroups.begin();
    while ( i != m_resourceGroups.end() )
    {
        CORE::CDataNode* groupNode = groups->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL == groupNode )
        {
            totalSuccess = false;
        }
        else
        {
            totalSuccess = groupNode->SetAttribute( "name", (*i).name ) && totalSuccess;
            totalSuccess = groupNode->SetAttribute( "path", (*i).path ) && totalSuccess;
            totalSuccess = groupNode->SetAttribute( "recursive", (*i).recursive ) && totalSuccess;
            totalSuccess = groupNode->SetAttribute( "archiveType", (*i).archiveType ) && totalSuccess;
        }
        ++i;
    }

    CORE::CDataNode* options = section->AddChild( "renderSystemOptions", GUCEF_DATATYPE_ARRAY );
    if ( GUCEF_NULL == options )
        return false;
    TRenderSystemOptionVector::const_iterator o = m_renderSystemOptions.begin();
    while ( o != m_renderSystemOptions.end() )
    {
        CORE::CDataNode* optionNode = options->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL == optionNode )
        {
            totalSuccess = false;
        }
        else
        {
            totalSuccess = optionNode->SetAttribute( "renderer", (*o).renderer ) && totalSuccess;
            totalSuccess = optionNode->SetAttribute( "name", (*o).name ) && totalSuccess;
            totalSuccess = optionNode->SetAttribute( "value", (*o).value ) && totalSuccess;
        }
        ++o;
    }
    return totalSuccess;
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
