/*
 *  pluginglueOGRE: Support library of the Ogre 1.x plugin set: Ogre Root setup, log, plugin loading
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
#include "OgreRenderSystem.h"
#include "OgreDefaultWorkQueue.h"
#include "OgreResourceGroupManager.h"
#include "OgreException.h"
#include "OgreConfigOptionMap.h"
#include "OgreGpuProgramManager.h"
#include "OgreMaterialManager.h"
#include "OgreMeshManager.h"
#include "OgrePass.h"
#include "OgreShaderGenerator.h"
#include "OgreTextureManager.h"

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRECOMMON_CIOACCESSTOOGREDATASTREAM_H
#include "pluginglueOGRECOMMON_CIOAccessToOgreDataStream.h"
#define GUCEF_PLUGINGLUE_OGRECOMMON_CIOACCESSTOOGREDATASTREAM_H
#endif /* GUCEF_PLUGINGLUE_OGRECOMMON_CIOACCESSTOOGREDATASTREAM_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRECOMMON_CSHADERCACHEFILE_H
#include "pluginglueOGRECOMMON_CShaderCacheFile.h"
#define GUCEF_PLUGINGLUE_OGRECOMMON_CSHADERCACHEFILE_H
#endif /* GUCEF_PLUGINGLUE_OGRECOMMON_CSHADERCACHEFILE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_COGRETASKWORKQUEUE_H
#include "pluginglueOGRE_COgreTaskWorkQueue.h"
#define GUCEF_PLUGINGLUE_OGRE_COGRETASKWORKQUEUE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_COGRETASKWORKQUEUE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_COGRESHADERTECHNIQUERESOLVER_H
#include "pluginglueOGRE_COgreShaderTechniqueResolver.h"
#define GUCEF_PLUGINGLUE_OGRE_COGRESHADERTECHNIQUERESOLVER_H
#endif /* GUCEF_PLUGINGLUE_OGRE_COGRESHADERTECHNIQUERESOLVER_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_COGRESHADEREXTENSIONS_H
#include "pluginglueOGRE_COgreShaderExtensions.h"
#define GUCEF_PLUGINGLUE_OGRE_COGRESHADEREXTENSIONS_H
#endif /* GUCEF_PLUGINGLUE_OGRE_COGRESHADEREXTENSIONS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_COGRESHADERGENERATORSCENETRACKER_H
#include "pluginglueOGRE_COgreShaderGeneratorSceneTracker.h"
#define GUCEF_PLUGINGLUE_OGRE_COGRESHADERGENERATORSCENETRACKER_H
#endif /* GUCEF_PLUGINGLUE_OGRE_COGRESHADERGENERATORSCENETRACKER_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CTERRAINBUILDER_H
#include "pluginglueOGRE_CTerrainBuilder.h"
#define GUCEF_PLUGINGLUE_OGRE_CTERRAINBUILDER_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CTERRAINBUILDER_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_COGRERENDERCONTEXTSCOPE_H
#include "pluginglueOGRE_COgreRenderContextScope.h"
#define GUCEF_PLUGINGLUE_OGRE_COGRERENDERCONTEXTSCOPE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_COGRERENDERCONTEXTSCOPE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CHARDWARESKINNINGSETUP_H
#include "pluginglueOGRE_CHardwareSkinningSetup.h"
#define GUCEF_PLUGINGLUE_OGRE_CHARDWARESKINNINGSETUP_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CHARDWARESKINNINGSETUP_H ? */

#include "pluginglueOGRE_COgreRootSetup.h"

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
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The lookup tables of the LTC area lights of the run time shader system */
const char* const LtcTables[] = { "ltc_1.dds", "ltc_2.dds" };

}

const CORE::CString COgreRootSetup::DefaultArchiveType = "GucefVFS";
const CORE::CString COgreRootSetup::WorkQueueTypeGucef = "Gucef";
const CORE::CString COgreRootSetup::WorkQueueTypeOgre = "Ogre";
const CORE::CString COgreRootSetup::OgreMediaModuleName = "Ogre";
const CORE::CString COgreRootSetup::RTShaderMediaModuleName = "OgreRTShaderSystem";
const CORE::CString COgreRootSetup::TerrainMediaModuleName = "OgreTerrain";
const CORE::CString COgreRootSetup::PluginglueMediaModuleName = "pluginglueOGRE";
const CORE::CString COgreRootSetup::TextureFilteringAnisotropic = "Anisotropic";
const CORE::CString COgreRootSetup::TextureFilteringTrilinear = "Trilinear";
const CORE::CString COgreRootSetup::TextureFilteringBilinear = "Bilinear";
const CORE::CString COgreRootSetup::TextureFilteringNone = "None";
#if ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_APPLE_IPHONEOS ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_APPLE_IPADOS ) )
const UInt32 COgreRootSetup::DefaultTextureAnisotropy = 2;
#else
const UInt32 COgreRootSetup::DefaultTextureAnisotropy = 8;
#endif

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

COgreRootSetup::COgreRootSetup( void )
    : CORE::CGloballyConfigurable( false )
    , m_root( GUCEF_NULL )
    , m_ownsRoot( false )
    , m_renderSystems()
    , m_resourceGroups()
    , m_workQueueType( WorkQueueTypeGucef )
    , m_workerPoolName( COgreWorkQueueCore::DefaultThreadPoolName )
    , m_workerThreadCount( COgreWorkQueueCore::DefaultWorkerThreadCount )
    , m_mainThreadBudgetInMs( COgreWorkQueueCore::DefaultMainThreadBudgetInMs )
    , m_workersCanAccessRenderSystem( 1 == OGRE_THREAD_SUPPORT )
    , m_taskWorkQueue( GUCEF_NULL )
    , m_shaderGeneratorEnabled( true )
    , m_shaderCachePath()
    , m_programCacheEnabled( true )
    , m_internalResourcesDeclared( false )
    , m_techniqueResolver( GUCEF_NULL )
    , m_sceneTracker( GUCEF_NULL )
    , m_hardwareSkinningSetup( GUCEF_NULL )
    , m_hardwareSkinningEnabled( true )
    , m_hardwareSkinningBones( 0 )
    , m_normalisedBlendWeights( true )
    , m_textureFiltering( TextureFilteringAnisotropic )
    , m_textureAnisotropy( DefaultTextureAnisotropy )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COgreRootSetup::~COgreRootSetup()
{GUCEF_TRACE;

    UnregisterFromConfigStore();
    DestroyRoot();
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
COgreRootSetup::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::PLUGINGLUE::OGRE::COgreRootSetup";
    return classTypeName;
}

/*-------------------------------------------------------------------------*/

bool
COgreRootSetup::CreateRoot( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_root )
        return true;

    m_root = Ogre::Root::getSingletonPtr();
    if ( GUCEF_NULL != m_root )
    {
        GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "COgreRootSetup: Using the Ogre Root that exists already" );
        m_ownsRoot = false;
        return true;
    }

    COgreRenderContextScope contextScope;

    try
    {
        // no plugin, configuration and log file: nothing is read from or written to the file system by Ogre
        m_root = OGRE_NEW Ogre::Root( "", "", "" );
        m_ownsRoot = true;

        // before anything can give the Root background work
        InstallWorkQueue();
        ApplyBlendWeightType();
        return true;
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreRootSetup: Failed to make the Ogre Root: " << e.getFullDescription() );
    }
    catch ( ... )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreRootSetup: Failed to make the Ogre Root: unknown exception" );
    }
    m_root = GUCEF_NULL;
    return false;
}

/*-------------------------------------------------------------------------*/

void
COgreRootSetup::DestroyRoot( void )
{GUCEF_TRACE;

    COgreRenderContextScope contextScope;

    // the generator holds materials, programs and scene managers of the Root
    StopShaderGenerator();

    if ( m_ownsRoot && GUCEF_NULL != m_root )
    {
        try
        {
            OGRE_DELETE m_root;
        }
        catch ( ... )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreRootSetup: Exception while destroying the Ogre Root" );
        }
    }
    m_root = GUCEF_NULL;
    m_ownsRoot = false;
    m_taskWorkQueue = GUCEF_NULL;
    m_internalResourcesDeclared = false;
}

/*-------------------------------------------------------------------------*/

Ogre::Root*
COgreRootSetup::GetRoot( void ) const
{GUCEF_TRACE;

    return m_root;
}

/*-------------------------------------------------------------------------*/

bool
COgreRootSetup::IsRootOwned( void ) const
{GUCEF_TRACE;

    return m_ownsRoot;
}

/*-------------------------------------------------------------------------*/

bool
COgreRootSetup::InitialiseRoot( void )
{GUCEF_TRACE;

    return InitialiseRoot( CORE::CString::Empty );
}

/*-------------------------------------------------------------------------*/

CORE::CString
COgreRootSetup::GetRendererName( const CORE::CString& renderSystemName )
{GUCEF_TRACE;

    struct SName { const char* renderSystem; const char* renderer; };
    static const SName names[] = { { "Vulkan Rendering Subsystem", "Vulkan" },
                                   { "OpenGL 3+ Rendering Subsystem", "OpenGL" },
                                   { "OpenGL ES 2.x Rendering Subsystem", "OpenGL ES" },
                                   { "Direct3D11 Rendering Subsystem", "Direct3D 11" },
                                   { "Direct3D9 Rendering Subsystem", "Direct3D 9" },
                                   { "OpenGL Rendering Subsystem", "OpenGL (legacy)" } };
    for ( UInt32 i=0; i<(UInt32)( sizeof( names ) / sizeof( names[ 0 ] ) ); ++i )
        if ( renderSystemName == names[ i ].renderSystem )
            return names[ i ].renderer;
    return renderSystemName;
}

/*-------------------------------------------------------------------------*/

bool
COgreRootSetup::IsRenderSystemUsable( const Ogre::RenderSystem& renderSystem )
{GUCEF_TRACE;

    if ( "Vulkan Rendering Subsystem" != renderSystem.getName() )
        return true;

    // the Vulkan render system lists the devices it found as the possible values of its option "Device": none without a
    // Vulkan driver for a GPU that is there, and no option at all when there is no Vulkan loader or no Vulkan instance
    const Ogre::ConfigOptionMap& options = renderSystem.getConfigOptions();
    Ogre::ConfigOptionMap::const_iterator device = options.find( "Device" );
    return device != options.end() && !(*device).second.possibleValues.empty();
}

/*-------------------------------------------------------------------------*/

Ogre::RenderSystem*
COgreRootSetup::FindRenderSystem( const CORE::CString& rendererName ) const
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
COgreRootSetup::GetUsableRenderSystems( GUCEF::vector< Ogre::RenderSystem* >& renderSystems ) const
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
COgreRootSetup::GetAvailableRenderers( CORE::CString::StringVector& rendererNames ) const
{GUCEF_TRACE;

    rendererNames.clear();
    GUCEF::vector< Ogre::RenderSystem* > renderSystems;
    GetUsableRenderSystems( renderSystems );
    for ( UInt32 i=0; i<(UInt32)renderSystems.size(); ++i )
        rendererNames.push_back( GetRendererName( renderSystems[ i ]->getName().c_str() ) );
}

/*-------------------------------------------------------------------------*/

CORE::CString
COgreRootSetup::GetActiveRenderer( void ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_root || GUCEF_NULL == m_root->getRenderSystem() )
        return CORE::CString::Empty;
    return GetRendererName( m_root->getRenderSystem()->getName().c_str() );
}

/*-------------------------------------------------------------------------*/

bool
COgreRootSetup::InitialiseRoot( const CORE::CString& preferredRenderer )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_root )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreRootSetup: There is no Ogre Root to initialise" );
        return false;
    }
    if ( m_root->isInitialised() )
    {
        if ( !preferredRenderer.IsNULLOrEmpty() && GUCEF_NULL != m_root->getRenderSystem() &&
             FindRenderSystem( preferredRenderer ) != m_root->getRenderSystem() )
        {
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "COgreRootSetup: The Ogre Root draws with " << GetActiveRenderer()
                << " already, the renderer " << preferredRenderer << " can be used from the next start" );
        }
        return true;
    }

    COgreRenderContextScope contextScope;

    // the queue of the configuration, before the Root starts it
    InstallWorkQueue();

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
                GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "COgreRootSetup: The renderer " << preferredRenderer
                    << " is not there: no loaded Ogre plugin provides it. The configured order is used" );
            }
            else
            if ( !IsRenderSystemUsable( *asked ) )
            {
                GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "COgreRootSetup: The renderer " << preferredRenderer
                    << " cannot draw on this system (for Vulkan: no Vulkan driver for a GPU that is there). The configured order is used" );
            }
            else
            if ( usable.end() == std::find( usable.begin(), usable.end(), asked ) )
            {
                GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "COgreRootSetup: The renderer " << preferredRenderer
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
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreRootSetup: None of the configured render systems is available, "
                "load the Ogre render system plugin of the platform" );
            return false;
        }

        GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "COgreRootSetup: Using render system " << renderSystem->getName() );
        m_root->setRenderSystem( renderSystem );
        m_root->initialise( false );
        return true;
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreRootSetup: Failed to initialise the Ogre Root: " << e.getFullDescription() );
    }
    catch ( ... )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreRootSetup: Failed to initialise the Ogre Root: unknown exception" );
    }
    return false;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreRootSetup::DeclareResourceGroups( void )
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
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreRootSetup: Failed to declare resource group " << group.name
                << " with location " << group.path << ": " << e.getFullDescription() );
        }
        ++i;
    }
    return locationsAdded;
}

/*-------------------------------------------------------------------------*/

bool
COgreRootSetup::DeclareInternalResources( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_root )
        return false;
    if ( m_internalResourcesDeclared )
        return true;

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    Ogre::ResourceGroupManager& groupManager = Ogre::ResourceGroupManager::getSingleton();
    const UInt32 moduleCount = 4;
    const CORE::CString modules[ moduleCount ] = { OgreMediaModuleName, RTShaderMediaModuleName, TerrainMediaModuleName, PluginglueMediaModuleName };

    // the data of pluginglueOGRE (scripts and shaders of the scene look and the sky) is copied next to the modules by the
    // desktop builds; the other platforms may ship without it
    #if ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) )
    const bool pluginglueDataRequired = true;
    #else
    const bool pluginglueDataRequired = false;
    #endif

    bool totalSuccess = true;
    for ( UInt32 i=0; i<moduleCount; ++i )
    {
        // the terrain shader library is there where the Ogre terrain component is built
        const bool required = i < 2 || ( 3 == i && pluginglueDataRequired );
        if ( !vfs.MountModuleData( modules[ i ] ) )
        {
            if ( !required )
            {
                GUCEF_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "COgreRootSetup: The data of the module " << modules[ i ] << " is not there: the resources of that module are not available on this platform" );
                continue;
            }
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreRootSetup: The data of the module " << modules[ i ]
                << " cannot be mounted: the build copies it to data/" << modules[ i ] << " next to the modules" );
            totalSuccess = false;
            continue;
        }
        try
        {
            groupManager.addResourceLocation( modules[ i ].C_String(), DefaultArchiveType.C_String(), Ogre::RGN_INTERNAL, true );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreRootSetup: The data of the module " << modules[ i ]
                << " cannot be added to Ogre's internal resources (is OgrePlugin_GucefVFS loaded?): " << e.getFullDescription() );
            totalSuccess = false;
        }
    }
    m_internalResourcesDeclared = totalSuccess;
    return totalSuccess;
}

/*-------------------------------------------------------------------------*/

bool
COgreRootSetup::StartShaderGenerator( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_techniqueResolver )
        return true;
    ApplyTextureFiltering();
    if ( !m_shaderGeneratorEnabled )
    {
        GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "COgreRootSetup: The run time shader system is disabled by the configuration" );
        return true;
    }
    if ( GUCEF_NULL == m_root || !m_root->isInitialised() || GUCEF_NULL == m_root->getRenderSystem() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreRootSetup: The run time shader system needs an initialised Root with a render system" );
        return false;
    }
    if ( GUCEF_NULL != Ogre::RTShader::ShaderGenerator::getSingletonPtr() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreRootSetup: A shader generator exists already, made by something else: it is left to its owner" );
        return false;
    }

    if ( !DeclareInternalResources() )
        return false;

    try
    {
        if ( !Ogre::RTShader::ShaderGenerator::initialize() )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreRootSetup: The shader generator could not be made" );
            return false;
        }
        Ogre::RTShader::ShaderGenerator& shaderGenerator = Ogre::RTShader::ShaderGenerator::getSingleton();
        if ( "null" == shaderGenerator.getTargetLanguage() )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreRootSetup: The render system " << m_root->getRenderSystem()->getName()
                << " has no shader language for the shader generator yet: start it after the first render window was made" );
            Ogre::RTShader::ShaderGenerator::destroy();
            return false;
        }
        if ( !COgreShaderExtensions::Register( shaderGenerator ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreRootSetup: The sub render states of pluginglueOGRE could not be added to the shader generator" );
            Ogre::RTShader::ShaderGenerator::destroy();
            COgreShaderExtensions::Unregister();
            return false;
        }

        if ( !m_shaderCachePath.IsNULLOrEmpty() )
        {
            if ( !CORE::CreateDirs( m_shaderCachePath ) )
            {
                GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "COgreRootSetup: The shader cache folder " << m_shaderCachePath
                    << " cannot be made, the generated programs are not cached" );
            }
            else
            {
                Ogre::String cachePath = m_shaderCachePath.C_String();
                if ( '/' != cachePath[ cachePath.size()-1 ] && '\\' != cachePath[ cachePath.size()-1 ] )
                    cachePath += '/';
                shaderGenerator.setShaderCachePath( cachePath );
                LoadProgramCache();
            }
        }

        m_techniqueResolver = GUCEF_NEW COgreShaderTechniqueResolver( shaderGenerator );
        Ogre::MaterialManager::getSingleton().addListener( m_techniqueResolver );

        // the script of the RTSS samplers and the shader library are read when the group is initialised; the
        // generator's script translator is registered now, so this comes after it
        Ogre::ResourceGroupManager& groupManager = Ogre::ResourceGroupManager::getSingleton();
        if ( !groupManager.isResourceGroupInitialised( Ogre::RGN_INTERNAL ) )
        {
            groupManager.initialiseResourceGroup( Ogre::RGN_INTERNAL );
        }
        else
        {
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "COgreRootSetup: Ogre's internal resource group was initialised before the shader "
                "generator started: the scripts of the shader library were not parsed" );
        }

        // the area lights of the Cook Torrance lighting sample the LTC tables by name from the group of the material:
        // declared in the internal group, which is in the global pool, every group finds them
        Ogre::TextureManager& textures = Ogre::TextureManager::getSingleton();
        for ( size_t i=0; i<sizeof( LtcTables ) / sizeof( LtcTables[ 0 ] ); ++i )
        {
            if ( groupManager.resourceExists( Ogre::RGN_INTERNAL, LtcTables[ i ] ) )
                textures.createOrRetrieve( LtcTables[ i ], Ogre::RGN_INTERNAL );
        }

        // before the first material is generated; without the shadow casters the materials still draw
        m_hardwareSkinningSetup = GUCEF_NEW CHardwareSkinningSetup();
        if ( m_hardwareSkinningEnabled )
            m_hardwareSkinningSetup->Install( shaderGenerator, m_hardwareSkinningBones );
        else
            m_hardwareSkinningSetup->InstallDisabled();

        m_sceneTracker = GUCEF_NEW COgreShaderGeneratorSceneTracker( *m_root, shaderGenerator );
        m_sceneTracker->Start();

        GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "COgreRootSetup: Started the run time shader system with the shader language "
            << shaderGenerator.getTargetLanguage() << " on " << m_root->getRenderSystem()->getName() );
        return true;
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreRootSetup: Failed to start the run time shader system: " << e.getFullDescription() );
    }
    catch ( ... )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreRootSetup: Failed to start the run time shader system: unknown exception" );
    }
    StopShaderGenerator();
    if ( GUCEF_NULL != Ogre::RTShader::ShaderGenerator::getSingletonPtr() )
        Ogre::RTShader::ShaderGenerator::destroy();
    COgreShaderExtensions::Unregister();
    return false;
}

/*-------------------------------------------------------------------------*/

void
COgreRootSetup::StopShaderGenerator( void )
{GUCEF_TRACE;

    // the material generator of the Ogre terrain holds sub render states of the generator that goes below
    CTerrainBuilder::Shutdown();

    if ( GUCEF_NULL == m_techniqueResolver && GUCEF_NULL == m_sceneTracker )
        return;

    SaveProgramCache();
    try
    {
        if ( GUCEF_NULL != m_sceneTracker )
        {
            m_sceneTracker->Stop();
            GUCEF_DELETE m_sceneTracker;
            m_sceneTracker = GUCEF_NULL;
        }
        if ( GUCEF_NULL != m_techniqueResolver )
        {
            Ogre::MaterialManager* materialManager = Ogre::MaterialManager::getSingletonPtr();
            if ( GUCEF_NULL != materialManager )
            {
                materialManager->removeListener( m_techniqueResolver );
                materialManager->setActiveScheme( Ogre::MaterialManager::DEFAULT_SCHEME_NAME );
            }
            GUCEF_DELETE m_techniqueResolver;
            m_techniqueResolver = GUCEF_NULL;
        }
        if ( GUCEF_NULL != m_hardwareSkinningSetup )
        {
            m_hardwareSkinningSetup->Uninstall();
            GUCEF_DELETE m_hardwareSkinningSetup;
            m_hardwareSkinningSetup = GUCEF_NULL;
        }
        // the passes of removed materials wait in the pass graveyard of Ogre until the next frame, with the target render
        // states in their user bindings: they go now, while the generator that made their sub render states exists
        Ogre::Pass::processPendingPassUpdates();
        if ( GUCEF_NULL != Ogre::RTShader::ShaderGenerator::getSingletonPtr() )
            Ogre::RTShader::ShaderGenerator::destroy();

        // the generator destroys the sub render states through their factories: the factories go after it
        COgreShaderExtensions::Unregister();
        GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "COgreRootSetup: Stopped the run time shader system" );
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreRootSetup: Exception while stopping the run time shader system: " << e.getFullDescription() );
    }
    catch ( ... )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreRootSetup: Exception while stopping the run time shader system" );
    }
    m_sceneTracker = GUCEF_NULL;
    m_techniqueResolver = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
COgreRootSetup::IsShaderGeneratorStarted( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_techniqueResolver;
}

/*-------------------------------------------------------------------------*/

void
COgreRootSetup::SetShaderGeneratorEnabled( bool enabled )
{GUCEF_TRACE;

    m_shaderGeneratorEnabled = enabled;
}

/*-------------------------------------------------------------------------*/

bool
COgreRootSetup::GetShaderGeneratorEnabled( void ) const
{GUCEF_TRACE;

    return m_shaderGeneratorEnabled;
}

/*-------------------------------------------------------------------------*/

void
COgreRootSetup::SetShaderCachePath( const CORE::CString& path )
{GUCEF_TRACE;

    m_shaderCachePath = path;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
COgreRootSetup::GetShaderCachePath( void ) const
{GUCEF_TRACE;

    return m_shaderCachePath;
}

/*-------------------------------------------------------------------------*/

void
COgreRootSetup::SetProgramCacheEnabled( bool enabled )
{GUCEF_TRACE;

    m_programCacheEnabled = enabled;
}

/*-------------------------------------------------------------------------*/

bool
COgreRootSetup::GetProgramCacheEnabled( void ) const
{GUCEF_TRACE;

    return m_programCacheEnabled;
}

/*-------------------------------------------------------------------------*/

CORE::CString
COgreRootSetup::GetProgramCacheFilePath( void ) const
{GUCEF_TRACE;

    if ( m_shaderCachePath.IsNULLOrEmpty() || GUCEF_NULL == m_root || GUCEF_NULL == m_root->getRenderSystem() )
        return CORE::CString();
    const CORE::CString renderer = OGRECOMMON::CShaderCacheFile::FileNamePart( GetRendererName( m_root->getRenderSystem()->getName() ) );
    return CORE::CombinePath( m_shaderCachePath, "programs-" + renderer + ".cache" );
}

/*-------------------------------------------------------------------------*/

CORE::CString
COgreRootSetup::GetProgramCacheIdentity( void ) const
{GUCEF_TRACE;

    Ogre::RenderSystem* renderSystem = m_root->getRenderSystem();
    CORE::CString identity = "ogre=" + CORE::ToString( (UInt32) OGRE_VERSION ) + "|renderSystem=" + CORE::CString( renderSystem->getName() );
    const Ogre::RenderSystemCapabilities* capabilities = renderSystem->getCapabilities();
    if ( GUCEF_NULL != capabilities )
        identity += "|device=" + CORE::CString( capabilities->getDeviceName() ) + "|driver=" + CORE::CString( capabilities->getDriverVersion().toString() );
    return identity;
}

/*-------------------------------------------------------------------------*/

void
COgreRootSetup::LoadProgramCache( void )
{GUCEF_TRACE;

    const CORE::CString path = GetProgramCacheFilePath();
    if ( !m_programCacheEnabled || path.IsNULLOrEmpty() || !Ogre::GpuProgramManager::canGetCompiledShaderBuffer() )
        return;
    Ogre::GpuProgramManager& programs = Ogre::GpuProgramManager::getSingleton();
    programs.setSaveMicrocodesToCache( true );
    CORE::CDynamicBuffer file;
    UInt32 offset = 0, size = 0;
    if ( !OGRECOMMON::CShaderCacheFile::Read( path, GetProgramCacheIdentity(), file, offset, size ) )
        return;
    CORE::CDynamicBuffer payload( file.AsConstTypePtr< char >( offset ), size );
    CORE::CDynamicBufferAccess access( payload );
    Ogre::DataStreamPtr stream( OGRE_NEW OGRECOMMON::CIOAccessToOgreDataStream( access, "programs", true ) );
    programs.loadMicrocodeCache( stream );
    GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "COgreRootSetup: Read the compiled programs of the last run from " << path );
}

/*-------------------------------------------------------------------------*/

void
COgreRootSetup::SaveProgramCache( void )
{GUCEF_TRACE;

    Ogre::GpuProgramManager* programs = Ogre::GpuProgramManager::getSingletonPtr();
    const CORE::CString path = GetProgramCacheFilePath();
    if ( !m_programCacheEnabled || path.IsNULLOrEmpty() || GUCEF_NULL == programs || !programs->getSaveMicrocodesToCache() || !programs->isCacheDirty() )
        return;
    try
    {
        CORE::CDynamicBuffer payload;
        CORE::CDynamicBufferAccess access( payload );
        Ogre::DataStreamPtr stream( OGRE_NEW OGRECOMMON::CIOAccessToOgreDataStream( access, "programs" ) );
        programs->saveMicrocodeCache( stream );
        stream->close();
        if ( OGRECOMMON::CShaderCacheFile::Write( path, GetProgramCacheIdentity(), payload ) )
            GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "COgreRootSetup: Kept the compiled programs in " << path );
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "COgreRootSetup: The compiled programs cannot be kept: " << e.getFullDescription() );
    }
}

/*-------------------------------------------------------------------------*/

COgreShaderTechniqueResolver*
COgreRootSetup::GetShaderTechniqueResolver( void ) const
{GUCEF_TRACE;

    return m_techniqueResolver;
}

/*-------------------------------------------------------------------------*/

COgreShaderGeneratorSceneTracker*
COgreRootSetup::GetShaderGeneratorSceneTracker( void ) const
{GUCEF_TRACE;

    return m_sceneTracker;
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector&
COgreRootSetup::GetRenderSystems( void ) const
{GUCEF_TRACE;

    return m_renderSystems;
}

/*-------------------------------------------------------------------------*/

void
COgreRootSetup::SetRenderSystems( const CORE::CString::StringVector& renderSystems )
{GUCEF_TRACE;

    m_renderSystems = renderSystems;
}

/*-------------------------------------------------------------------------*/

const COgreRootSetup::TResourceGroupVector&
COgreRootSetup::GetResourceGroups( void ) const
{GUCEF_TRACE;

    return m_resourceGroups;
}

/*-------------------------------------------------------------------------*/

void
COgreRootSetup::AddResourceGroup( const SResourceGroup& group )
{GUCEF_TRACE;

    m_resourceGroups.push_back( group );
}

/*-------------------------------------------------------------------------*/

bool
COgreRootSetup::InstallWorkQueue( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_root || !m_ownsRoot )
        return false;

    // an initialised Root starts the queue at once, and the start releases and restores the context of the line
    COgreRenderContextScope contextScope;

    const bool hasTaskWorkQueue = GUCEF_NULL != m_taskWorkQueue && m_root->getWorkQueue() == m_taskWorkQueue;
    try
    {
        if ( WorkQueueTypeOgre == m_workQueueType )
        {
            if ( !hasTaskWorkQueue && GUCEF_NULL != m_root->getWorkQueue() )
                return true;

            // Ogre's own queue, as the Root makes it, with the threads of the configuration
            Ogre::DefaultWorkQueue* ogreQueue = OGRE_NEW Ogre::DefaultWorkQueue( "Root" );
            ogreQueue->setWorkerThreadCount( 0 == m_workerThreadCount ? 1 : (size_t) m_workerThreadCount );
            ogreQueue->setWorkersCanAccessRenderSystem( m_workersCanAccessRenderSystem );
            ogreQueue->setResponseProcessingTimeLimit( (unsigned long) m_mainThreadBudgetInMs );
            m_taskWorkQueue = GUCEF_NULL;
            m_root->setWorkQueue( ogreQueue );
            GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "COgreRootSetup: The Root uses Ogre's own work queue" );
            return true;
        }

        COgreTaskWorkQueue* queue = hasTaskWorkQueue ? m_taskWorkQueue : OGRE_NEW COgreTaskWorkQueue();
        queue->SetThreadPoolName( m_workerPoolName );
        queue->setWorkerThreadCount( (size_t) m_workerThreadCount );
        queue->setResponseProcessingTimeLimit( (unsigned long) m_mainThreadBudgetInMs );
        queue->SetWorkersCanAccessRenderSystem( m_workersCanAccessRenderSystem );
        if ( !hasTaskWorkQueue )
        {
            // the Root owns the queue from now on; one that is initialised already starts it at once
            m_taskWorkQueue = queue;
            m_root->setWorkQueue( queue );
            GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "COgreRootSetup: The Root uses the work queue on GUCEF thread pool " << m_workerPoolName );
        }
        return true;
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreRootSetup: Failed to install the work queue: " << e.getFullDescription() );
    }
    return false;
}

/*-------------------------------------------------------------------------*/

COgreTaskWorkQueue*
COgreRootSetup::GetTaskWorkQueue( void ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_root && GUCEF_NULL != m_taskWorkQueue && m_root->getWorkQueue() == m_taskWorkQueue )
        return m_taskWorkQueue;
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
COgreRootSetup::SetWorkQueueType( const CORE::CString& workQueueType )
{GUCEF_TRACE;

    m_workQueueType = WorkQueueTypeOgre == workQueueType ? WorkQueueTypeOgre : WorkQueueTypeGucef;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
COgreRootSetup::GetWorkQueueType( void ) const
{GUCEF_TRACE;

    return m_workQueueType;
}

/*-------------------------------------------------------------------------*/

void
COgreRootSetup::SetWorkerPoolName( const CORE::CString& poolName )
{GUCEF_TRACE;

    m_workerPoolName = poolName.IsNULLOrEmpty() ? COgreWorkQueueCore::DefaultThreadPoolName : poolName;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
COgreRootSetup::GetWorkerPoolName( void ) const
{GUCEF_TRACE;

    return m_workerPoolName;
}

/*-------------------------------------------------------------------------*/

void
COgreRootSetup::SetWorkerThreadCount( UInt32 threadCount )
{GUCEF_TRACE;

    m_workerThreadCount = threadCount;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreRootSetup::GetWorkerThreadCount( void ) const
{GUCEF_TRACE;

    return m_workerThreadCount;
}

/*-------------------------------------------------------------------------*/

void
COgreRootSetup::SetMainThreadBudgetInMs( UInt32 budgetInMs )
{GUCEF_TRACE;

    m_mainThreadBudgetInMs = budgetInMs;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreRootSetup::GetMainThreadBudgetInMs( void ) const
{GUCEF_TRACE;

    return m_mainThreadBudgetInMs;
}

/*-------------------------------------------------------------------------*/

void
COgreRootSetup::SetWorkersCanAccessRenderSystem( bool canAccess )
{GUCEF_TRACE;

    m_workersCanAccessRenderSystem = canAccess;
}

/*-------------------------------------------------------------------------*/

bool
COgreRootSetup::GetWorkersCanAccessRenderSystem( void ) const
{GUCEF_TRACE;

    return m_workersCanAccessRenderSystem;
}

/*-------------------------------------------------------------------------*/

void
COgreRootSetup::SetHardwareSkinningEnabled( bool enabled )
{GUCEF_TRACE;

    m_hardwareSkinningEnabled = enabled;
}

/*-------------------------------------------------------------------------*/

bool
COgreRootSetup::GetHardwareSkinningEnabled( void ) const
{GUCEF_TRACE;

    return m_hardwareSkinningEnabled;
}

/*-------------------------------------------------------------------------*/

void
COgreRootSetup::SetHardwareSkinningBones( UInt32 bones )
{GUCEF_TRACE;

    m_hardwareSkinningBones = std::min( bones, (UInt32) CHardwareSkinningSetup::MaxBones );
}

/*-------------------------------------------------------------------------*/

UInt32
COgreRootSetup::GetHardwareSkinningBones( void ) const
{GUCEF_TRACE;

    return m_hardwareSkinningBones;
}

/*-------------------------------------------------------------------------*/

CHardwareSkinningSetup*
COgreRootSetup::GetHardwareSkinningSetup( void ) const
{GUCEF_TRACE;

    return m_hardwareSkinningSetup;
}

/*-------------------------------------------------------------------------*/

void
COgreRootSetup::SetNormalisedBlendWeights( bool normalised )
{GUCEF_TRACE;

    m_normalisedBlendWeights = normalised;
    if ( m_ownsRoot )
        ApplyBlendWeightType();
}

/*-------------------------------------------------------------------------*/

bool
COgreRootSetup::GetNormalisedBlendWeights( void ) const
{GUCEF_TRACE;

    return m_normalisedBlendWeights;
}

/*-------------------------------------------------------------------------*/

void
COgreRootSetup::ApplyBlendWeightType( void ) const
{GUCEF_TRACE;

    Ogre::MeshManager* meshes = Ogre::MeshManager::getSingletonPtr();
    if ( GUCEF_NULL == meshes )
        return;
    meshes->setBlendWeightsBaseElementType( m_normalisedBlendWeights ? Ogre::VET_UBYTE4_NORM : Ogre::VET_FLOAT1 );
    // an entity of which one material skins and another does not is skinned by the CPU: the vertex program that skins still
    // reads the indices and weights of the skinned copy
    Ogre::Root::getSingleton().setBlendIndicesGpuRedundant( false );
    Ogre::Root::getSingleton().setBlendWeightsGpuRedundant( false );
}

/*-------------------------------------------------------------------------*/

bool
COgreRootSetup::SetTextureFiltering( const CORE::CString& filtering )
{GUCEF_TRACE;

    const CORE::CString* const names[] = { &TextureFilteringAnisotropic, &TextureFilteringTrilinear, &TextureFilteringBilinear, &TextureFilteringNone };
    for ( UInt32 i=0; i<(UInt32)( sizeof( names ) / sizeof( names[ 0 ] ) ); ++i )
    {
        if ( names[ i ]->Equals( filtering, false ) )
        {
            m_textureFiltering = *names[ i ];
            ApplyTextureFiltering();
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
COgreRootSetup::GetTextureFiltering( void ) const
{GUCEF_TRACE;

    return m_textureFiltering;
}

/*-------------------------------------------------------------------------*/

void
COgreRootSetup::SetTextureAnisotropy( UInt32 anisotropy )
{GUCEF_TRACE;

    m_textureAnisotropy = std::max( anisotropy, (UInt32) 1 );
    ApplyTextureFiltering();
}

/*-------------------------------------------------------------------------*/

UInt32
COgreRootSetup::GetTextureAnisotropy( void ) const
{GUCEF_TRACE;

    return m_textureAnisotropy;
}

/*-------------------------------------------------------------------------*/

bool
COgreRootSetup::ApplyTextureFiltering( void ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL == Ogre::TextureManager::getSingletonPtr() || GUCEF_NULL == Ogre::MaterialManager::getSingletonPtr() )
        return false;

    Ogre::MaterialManager& materials = Ogre::MaterialManager::getSingleton();
    if ( TextureFilteringAnisotropic == m_textureFiltering )
        materials.setDefaultTextureFiltering( Ogre::FO_ANISOTROPIC, Ogre::FO_ANISOTROPIC, Ogre::FO_LINEAR );
    else
        materials.setDefaultTextureFiltering( TextureFilteringTrilinear == m_textureFiltering ? Ogre::TFO_TRILINEAR
                                                : ( TextureFilteringBilinear == m_textureFiltering ? Ogre::TFO_BILINEAR : Ogre::TFO_NONE ) );
    materials.setDefaultAnisotropy( TextureFilteringAnisotropic == m_textureFiltering ? m_textureAnisotropy : 1 );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
COgreRootSetup::LoadConfig( const CORE::CDataNode& config )
{GUCEF_TRACE;

    const CORE::CDataNode* section = config.Find( "Ogre" );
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
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreRootSetup: A resource group of the configuration has no name or no path and is skipped" );
            }
            else
            {
                m_resourceGroups.push_back( group );
            }
            ++i;
        }
    }

    m_workQueueType = section->GetAttributeValueOrChildValueByName( "workQueue" ).AsString( WorkQueueTypeGucef, true );
    if ( WorkQueueTypeGucef != m_workQueueType && WorkQueueTypeOgre != m_workQueueType )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreRootSetup: Unknown work queue type " << m_workQueueType << ", " << WorkQueueTypeGucef << " is used" );
        m_workQueueType = WorkQueueTypeGucef;
    }
    m_workerPoolName = section->GetAttributeValueOrChildValueByName( "workerPool" ).AsString( COgreWorkQueueCore::DefaultThreadPoolName, true );
    if ( m_workerPoolName.IsNULLOrEmpty() )
        m_workerPoolName = COgreWorkQueueCore::DefaultThreadPoolName;
    m_workerThreadCount = section->GetAttributeValueOrChildValueByName( "workerThreads" ).AsUInt32( COgreWorkQueueCore::DefaultWorkerThreadCount, true );
    m_mainThreadBudgetInMs = section->GetAttributeValueOrChildValueByName( "mainThreadBudgetMs" ).AsUInt32( COgreWorkQueueCore::DefaultMainThreadBudgetInMs, true );
    m_workersCanAccessRenderSystem = section->GetAttributeValueOrChildValueByName( "workersCanAccessRenderSystem" ).AsBool( 1 == OGRE_THREAD_SUPPORT, true );
    m_shaderGeneratorEnabled = section->GetAttributeValueOrChildValueByName( "shaderGenerator" ).AsBool( true, true );
    m_shaderCachePath = section->GetAttributeValueOrChildValueByName( "shaderCachePath" ).AsString( CORE::CString::Empty, true );
    m_programCacheEnabled = section->GetAttributeValueOrChildValueByName( "programCache" ).AsBool( true, true );
    m_hardwareSkinningEnabled = section->GetAttributeValueOrChildValueByName( "hardwareSkinning" ).AsBool( true, true );
    SetHardwareSkinningBones( section->GetAttributeValueOrChildValueByName( "hardwareSkinningBones" ).AsUInt32( 0, true ) );
    m_normalisedBlendWeights = section->GetAttributeValueOrChildValueByName( "normalisedBlendWeights" ).AsBool( true, true );
    m_textureAnisotropy = std::max( section->GetAttributeValueOrChildValueByName( "textureAnisotropy" ).AsUInt32( DefaultTextureAnisotropy, true ), (UInt32) 1 );
    const CORE::CString filtering = section->GetAttributeValueOrChildValueByName( "textureFiltering" ).AsString( TextureFilteringAnisotropic, true );
    if ( !SetTextureFiltering( filtering ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreRootSetup: Unknown texture filtering " << filtering << ", " << TextureFilteringAnisotropic << " is used" );
        SetTextureFiltering( TextureFilteringAnisotropic );
    }
    if ( m_ownsRoot && GUCEF_NULL != m_root )
    {
        InstallWorkQueue();
        ApplyBlendWeightType();
    }

    GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "COgreRootSetup: Configuration loaded with " << m_renderSystems.size()
        << " render systems and " << m_resourceGroups.size() << " resource groups, work queue " << m_workQueueType
        << " on thread pool " << m_workerPoolName << " with " << m_workerThreadCount << " worker threads" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
COgreRootSetup::SaveConfig( CORE::CDataNode& config ) const
{GUCEF_TRACE;

    CORE::CDataNode* section = config.FindOrAddChild( "Ogre" );
    if ( GUCEF_NULL == section )
        return false;

    bool totalSuccess = true;
    section->DelChild( "renderSystems" );
    section->DelChild( "ResourceGroups" );
    totalSuccess = section->SetValuesOfChildByName( "renderSystems", m_renderSystems ) && totalSuccess;

    totalSuccess = section->SetAttribute( "workQueue", m_workQueueType ) && totalSuccess;
    totalSuccess = section->SetAttribute( "workerPool", m_workerPoolName ) && totalSuccess;
    totalSuccess = section->SetAttribute( "workerThreads", m_workerThreadCount ) && totalSuccess;
    totalSuccess = section->SetAttribute( "mainThreadBudgetMs", m_mainThreadBudgetInMs ) && totalSuccess;
    totalSuccess = section->SetAttribute( "workersCanAccessRenderSystem", m_workersCanAccessRenderSystem ) && totalSuccess;
    totalSuccess = section->SetAttribute( "shaderGenerator", m_shaderGeneratorEnabled ) && totalSuccess;
    totalSuccess = section->SetAttribute( "shaderCachePath", m_shaderCachePath ) && totalSuccess;
    totalSuccess = section->SetAttribute( "programCache", m_programCacheEnabled ) && totalSuccess;

    totalSuccess = section->SetAttribute( "hardwareSkinning", m_hardwareSkinningEnabled ) && totalSuccess;
    totalSuccess = section->SetAttribute( "hardwareSkinningBones", m_hardwareSkinningBones ) && totalSuccess;
    totalSuccess = section->SetAttribute( "normalisedBlendWeights", m_normalisedBlendWeights ) && totalSuccess;
    totalSuccess = section->SetAttribute( "textureFiltering", m_textureFiltering ) && totalSuccess;
    totalSuccess = section->SetAttribute( "textureAnisotropy", m_textureAnisotropy ) && totalSuccess;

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
    return totalSuccess;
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
