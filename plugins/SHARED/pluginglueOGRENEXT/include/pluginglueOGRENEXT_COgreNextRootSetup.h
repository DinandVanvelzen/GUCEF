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

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTROOTSETUP_H
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTROOTSETUP_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CGLOBALLYCONFIGURABLE_H
#include "gucefCORE_CGloballyConfigurable.h"
#define GUCEF_CORE_CGLOBALLYCONFIGURABLE_H
#endif /* GUCEF_CORE_CGLOBALLYCONFIGURABLE_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H
#include "pluginglueOGRENEXT_macros.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSSETUP_H
#include "pluginglueOGRENEXT_COgreNextHlmsSetup.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSSETUP_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSSETUP_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTTHREADREGISTRAR_H
#include "pluginglueOGRENEXT_COgreNextThreadRegistrar.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTTHREADREGISTRAR_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTTHREADREGISTRAR_H ? */

#include "OgrePrerequisites.h"   /* forward declares Ogre::Root, which lives in a build dependent namespace of OgreNext */

namespace Ogre { class RenderSystem; class FrameListener; }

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

/**
 *  Makes the OgreNext Root without plugin, configuration and log files, selects its render system and declares the
 *  resource groups of the configuration. The settings are those of the section "OgreNext" of the global
 *  configuration; the section "Ogre" of the other line is not read.
 *
 *  The Root is made with the ABI cookie of this build, so the Root refuses plugins built with other settings, and with
 *  the lod strategy "screen_ratio_pixel_count" as the default strategy of the meshes that do not name one.
 *
 *  The configuration section:
 *    renderSystems               the ordered list of render systems, by renderer name ("Vulkan", "OpenGL", "Direct3D 11", "Metal", "Null")
 *                                or OgreNext render system name; empty takes whatever the loaded plugins provide
 *    ResourceGroups              array of objects with name, path, recursive and archiveType (default "GucefVFS")
 *    sceneManagerWorkerThreads   the number of worker threads of the scene managers, default 0: the scene updates run on the
 *                                calling thread
 *    shaderCachePath             the folder of the shader caches, empty for none
 *    hlmsTextureBufferSize       the size in bytes of the texture buffer of the HLMS on Direct3D 11, default 524288
 *    registerHlms                whether RegisterHlms() registers the HLMS, default true
 *    occlusionMaps               whether the PBS draws the occlusion maps of materials (COgreNextHlmsPbs), default true
 *    gucefPbs                    whether the PBS is that of GUCEF (COgreNextHlmsPbs), default true; false registers the stock PBS
 *    registerThreads             whether the threads that OgreNext starts are registered with the task manager as external
 *                                threads (COgreNextThreadRegistrar), default true
 *    renderSystemOptions         array of objects with renderer, name and value that are set on the render system before it
 *                                initialises
 */
class GUCEF_PLUGINGLUE_OGRENEXT_EXPORT_CPP COgreNextRootSetup : public CORE::CGloballyConfigurable
{
    public:

    /** A row of the configuration, filled member by member: plain data of the configuration, no behaviour */
    class SResourceGroup
    {
        public:

        CORE::CString name;
        CORE::CString path;
        bool recursive;
        CORE::CString archiveType;

        SResourceGroup( void )
            : name()
            , path()
            , recursive( false )
            , archiveType()
        {}
    };
    typedef GUCEF::vector< SResourceGroup >     TResourceGroupVector;

    /** A row of the configuration: a config option that is set on a render system before the Root initialises */
    class SRenderSystemOption
    {
        public:

        CORE::CString renderer;
        CORE::CString name;
        CORE::CString value;

        SRenderSystemOption( void )
            : renderer()
            , name()
            , value()
        {}
    };
    typedef GUCEF::vector< SRenderSystemOption >  TRenderSystemOptionVector;

    static const CORE::CString DefaultArchiveType;      /**< "GucefVFS" */
    static const CORE::CString DefaultLodStrategyName;  /**< "screen_ratio_pixel_count" */
    static const CORE::CString ConfigSectionName;       /**< "OgreNext" */

    static const UInt32 DefaultSceneManagerWorkerThreads;   /**< 0 */
    static const UInt32 DefaultHlmsTextureBufferSize;       /**< 524288 */

    COgreNextRootSetup( void );

    virtual ~COgreNextRootSetup() GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  Makes the Root without plugins, configuration and log file. When there is a Root already, which something
     *  else made, that one is used and left to its owner. False when the Root could not be made
     */
    bool CreateRoot( void );

    /** Destroys the Root when this object made it. OgreNext plugins are uninstalled by this, so they are taken out first */
    void DestroyRoot( void );

    /** The Root, NULL when there is none */
    Ogre::Root* GetRoot( void ) const;

    bool IsRootOwned( void ) const;

    /**
     *  Selects the render system from the configured list and initialises the Root without a window. Initialising
     *  more than once is not an error. False, with the reason in the log, when there is no Root or no usable
     *  render system. When the list is empty the first render system that is available is taken.
     */
    bool InitialiseRoot( void );

    /**
     *  As InitialiseRoot(), with the renderer asked for (a renderer name or an OgreNext render system name, in any letter
     *  case) before the configured order when it is available (GetAvailableRenderers()); when it is not, the reason is
     *  logged and the configured order is used. Empty asks for none. A Root that is initialised keeps its renderer
     */
    bool InitialiseRoot( const CORE::CString& preferredRenderer );

    /** The renderers that can be used, by renderer name, in the configured order */
    void GetAvailableRenderers( CORE::CString::StringVector& rendererNames ) const;

    /** The renderer name of the render system the Root uses, empty while there is none */
    CORE::CString GetActiveRenderer( void ) const;

    /** The renderer name of an OgreNext render system name: "Vulkan" for "Vulkan Rendering Subsystem", ...; other names as they are */
    static CORE::CString GetRendererName( const CORE::CString& renderSystemName );

    /**
     *  Whether a render system can draw on this system: the Vulkan render system needs a Vulkan device, the OpenGL render
     *  system needs a window system interface that it can use; the others can
     */
    static bool IsRenderSystemUsable( Ogre::RenderSystem& renderSystem );

    /**
     *  Registers the HLMS Unlit and PBS from the data files of the OgreNext modules through the VFS (COgreNextHlmsSetup),
     *  and loads the shader caches of the configured folder when there is one (COgreNextShaderCache). To be called once the
     *  render system is initialised and the first window exists, before it draws. The caches are saved when the Root is destroyed.
     *  True also when the configuration switches the registration off. Registering again is not an error.
     */
    bool RegisterHlms( void );

    /** Whether the HLMS are registered on the current Root */
    bool AreHlmsRegistered( void ) const;

    /** Creates the configured resource groups and adds their locations. Returns the number of locations added */
    UInt32 DeclareResourceGroups( void );

    const CORE::CString::StringVector& GetRenderSystems( void ) const;

    void SetRenderSystems( const CORE::CString::StringVector& renderSystems );

    const TResourceGroupVector& GetResourceGroups( void ) const;

    void AddResourceGroup( const SResourceGroup& group );

    const TRenderSystemOptionVector& GetRenderSystemOptions( void ) const;

    void AddRenderSystemOption( const SRenderSystemOption& option );

    /** The number of worker threads that the scene managers of the line are asked to start */
    UInt32 GetSceneManagerWorkerThreads( void ) const;

    void SetSceneManagerWorkerThreads( UInt32 threadCount );

    /** Whether RegisterHlms() registers the HLMS, default true */
    bool GetRegisterHlms( void ) const;

    void SetRegisterHlms( bool registerHlms );

    /** Whether the HLMS that RegisterHlms() registers draws the occlusion maps of materials, default true */
    bool GetOcclusionMaps( void ) const;

    void SetOcclusionMaps( bool occlusionMaps );

    /** Whether RegisterHlms() registers the PBS of GUCEF, default true; false registers the stock one of OgreNext */
    bool GetGucefPbs( void ) const;

    void SetGucefPbs( bool gucefPbs );

    /** Whether the threads of OgreNext are registered with the task manager, default true. With a Root of this object the threads that start afterwards follow the switch */
    bool GetRegisterThreads( void ) const;

    void SetRegisterThreads( bool registerThreads );

    /** The registrar of the threads of OgreNext, installed while this object owns a Root and registration is on */
    const COgreNextThreadRegistrar& GetThreadRegistrar( void ) const;

    /** The folder of the shader caches, empty for none */
    const CORE::CString& GetShaderCachePath( void ) const;

    void SetShaderCachePath( const CORE::CString& path );

    /** The size in bytes of the texture buffer of the HLMS on Direct3D 11 */
    UInt32 GetHlmsTextureBufferSize( void ) const;

    void SetHlmsTextureBufferSize( UInt32 sizeInBytes );

    virtual bool SaveConfig( CORE::CDataNode& config ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool LoadConfig( const CORE::CDataNode& config ) GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    /** The render system of a renderer name or OgreNext render system name, in any letter case, that a loaded plugin provides; NULL when there is none */
    Ogre::RenderSystem* FindRenderSystem( const CORE::CString& rendererName ) const;

    /** The render systems that can be used, in the configured order */
    void GetUsableRenderSystems( GUCEF::vector< Ogre::RenderSystem* >& renderSystems ) const;

    /** Sets the configured options of the renderer on the render system */
    void ApplyRenderSystemOptions( Ogre::RenderSystem& renderSystem ) const;

    COgreNextRootSetup( const COgreNextRootSetup& src );              /**< not implemented */
    COgreNextRootSetup& operator=( const COgreNextRootSetup& src );   /**< not implemented */

    private:

    Ogre::Root* m_root;
    bool m_ownsRoot;
    Ogre::FrameListener* m_metricsReset;     /**< resets the rendering metrics at the start of a frame, for a render system that does not */
    CORE::CString::StringVector m_renderSystems;
    TResourceGroupVector m_resourceGroups;
    TRenderSystemOptionVector m_renderSystemOptions;
    UInt32 m_sceneManagerWorkerThreads;
    CORE::CString m_shaderCachePath;
    UInt32 m_hlmsTextureBufferSize;
    bool m_registerHlms;
    bool m_occlusionMaps;
    bool m_gucefPbs;
    bool m_registerThreads;
    COgreNextHlmsSetup m_hlmsSetup;
    COgreNextThreadRegistrar m_threadRegistrar;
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

#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTROOTSETUP_H ? */
