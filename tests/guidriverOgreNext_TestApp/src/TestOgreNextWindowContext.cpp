/*
 *  guidriverOgreNext_TestApp: Test application for the window backend OgreNext (guidriverOgreNext)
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

#include <stdlib.h>
#include <string.h>

#include <Ogre.h>
#include <OgreWindow.h>
#include <Compositor/OgreCompositorManager2.h>
#include <Compositor/OgreCompositorWorkspace.h>
#include <Compositor/OgreCompositorWorkspaceListener.h>
#include <Compositor/OgreCompositorNodeDef.h>
#include <Compositor/OgreCompositorWorkspaceDef.h>
#include <Compositor/Pass/OgreCompositorPassProvider.h>
#include <Compositor/Pass/PassClear/OgreCompositorPassClearDef.h>

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_TEST_UNIQUE_H
#include "gucef_test_unique.h"
#define GUCEF_TEST_UNIQUE_H
#endif /* GUCEF_TEST_UNIQUE_H ? */

#ifndef GUCEF_CORE_CPROCESS_H
#include "gucefCORE_CProcess.h"
#define GUCEF_CORE_CPROCESS_H
#endif /* GUCEF_CORE_CPROCESS_H ? */

#ifndef GUCEF_CORE_CPLUGINCONTROL_H
#include "CPluginControl.h"
#define GUCEF_CORE_CPLUGINCONTROL_H
#endif /* GUCEF_CORE_CPLUGINCONTROL_H ? */

#ifndef GUCEF_CORE_CTHREADCURRENTCONTEXTARBITER_H
#include "gucefCORE_CThreadCurrentContextArbiter.h"
#define GUCEF_CORE_CTHREADCURRENTCONTEXTARBITER_H
#endif /* GUCEF_CORE_CTHREADCURRENTCONTEXTARBITER_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_CVALUELIST_H
#include "CValueList.h"
#define GUCEF_CORE_CVALUELIST_H
#endif /* GUCEF_CORE_CVALUELIST_H ? */

#ifndef GUCEF_CORE_CPULSEGENERATOR_H
#include "gucefCORE_CPulseGenerator.h"
#define GUCEF_CORE_CPULSEGENERATOR_H
#endif /* GUCEF_CORE_CPULSEGENERATOR_H ? */

#ifndef GUCEF_GUI_CGUIGLOBAL_H
#include "gucefGUI_CGuiGlobal.h"
#define GUCEF_GUI_CGUIGLOBAL_H
#endif /* GUCEF_GUI_CGUIGLOBAL_H ? */

#ifndef GUCEF_GUI_CWINDOWMANAGER_H
#include "gucefGUI_CWindowManager.h"
#define GUCEF_GUI_CWINDOWMANAGER_H
#endif /* GUCEF_GUI_CWINDOWMANAGER_H ? */

#ifndef GUCEF_GUI_CVIDEOSETTINGS_H
#include "gucefGUI_CVideoSettings.h"
#define GUCEF_GUI_CVIDEOSETTINGS_H
#endif /* GUCEF_GUI_CVIDEOSETTINGS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGLOBAL_H
#include "pluginglueOGRENEXT_COgreNextGlobal.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGLOBAL_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGLOBAL_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTROOTSETUP_H
#include "pluginglueOGRENEXT_COgreNextRootSetup.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTROOTSETUP_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTROOTSETUP_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTRENDERCONTEXTSCOPE_H
#include "pluginglueOGRENEXT_COgreNextRenderContextScope.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTRENDERCONTEXTSCOPE_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTRENDERCONTEXTSCOPE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTLINELOCKSCOPE_H
#include "pluginglueOGRENEXT_COgreNextLineLockScope.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTLINELOCKSCOPE_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTLINELOCKSCOPE_H ? */

#ifndef GUIDRIVEROGRENEXT_COGRENEXTPLATFORMWINDOWSUPPORT_H
#include "guidriverOgreNext_COgreNextPlatformWindowSupport.h"
#define GUIDRIVEROGRENEXT_COGRENEXTPLATFORMWINDOWSUPPORT_H
#endif /* GUIDRIVEROGRENEXT_COGRENEXTPLATFORMWINDOWSUPPORT_H ? */

#ifndef GUIDRIVEROGRENEXT_COGRENEXTWINDOWCONTEXT_H
#include "guidriverOgreNext_COgreNextWindowContext.h"
#define GUIDRIVEROGRENEXT_COGRENEXTWINDOWCONTEXT_H
#endif /* GUIDRIVEROGRENEXT_COGRENEXTWINDOWCONTEXT_H ? */

#ifndef GUIDRIVEROGRENEXT_COGRENEXTGUIPASSPROVIDER_H
#include "guidriverOgreNext_COgreNextGuiPassProvider.h"
#define GUIDRIVEROGRENEXT_COGRENEXTGUIPASSPROVIDER_H
#endif /* GUIDRIVEROGRENEXT_COGRENEXTGUIPASSPROVIDER_H ? */

#include "TestOgreNextWindowContext.h"
#include "TestOgreNextGuiMaterial.h"
#include "TestOgreNextGuiEffects.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef GUIDRIVEROGRENEXT::COgreNextWindowContext TWindowContext;

const char* const WindowPluginGroup = "guidriverOgreNextTestWindowPlugins";
const char* const OgreNextPluginGroup = "guidriverOgreNextTestOgreNextPlugins";

/*-------------------------------------------------------------------------*/

enum EWindowMode
{
    WINDOWMODE_NONE = 0 ,   /**< no windows: GUCEF_TEST_RENDER_GPU=0, or a display server the tests may not use */
    WINDOWMODE_X11      ,   /**< XWinGL windows on the X server of DISPLAY, when GUCEF_TEST_X11_WINDOWS=1 */
    WINDOWMODE_OFFSCREEN    /**< headless windows, without any display server */
};

bool
EnvIs( const char* name, char value )
{GUCEF_TRACE;

    const char* text = ::getenv( name );
    return GUCEF_NULL != text && value == text[ 0 ];
}

bool
HasDisplay( void )
{GUCEF_TRACE;

    const char* display = ::getenv( "DISPLAY" );
    return GUCEF_NULL != display && '\0' != display[ 0 ];
}

EWindowMode
GetWindowMode( void )
{GUCEF_TRACE;

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )
    if ( EnvIs( "GUCEF_TEST_RENDER_GPU", '0' ) )
        return WINDOWMODE_NONE;
    if ( HasDisplay() )
        return EnvIs( "GUCEF_TEST_X11_WINDOWS", '1' ) ? WINDOWMODE_X11 : WINDOWMODE_NONE;
    return WINDOWMODE_OFFSCREEN;
    #elif ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS )
    return EnvIs( "GUCEF_TEST_RENDER_GPU", '0' ) ? WINDOWMODE_NONE : WINDOWMODE_OFFSCREEN;
    #else
    return WINDOWMODE_NONE;
    #endif
}

/*-------------------------------------------------------------------------*/

void
AddPluginEntry( CORE::CDataNode& group, const CORE::CString& pluginName, bool loadFailAllowed )
{GUCEF_TRACE;

    CORE::CDataNode* entry = group.AddChild( "PluginMetaData" );
    entry->SetAttribute( "Description", pluginName );
    entry->SetAttribute( "Path", "$MODULEDIR$" );
    entry->SetAttribute( "Filename", pluginName );
    entry->SetAttribute( "AltFilename", pluginName + "_d" );
    entry->SetAttribute( "Type", "OgreNextPlugin" );
    entry->SetAttribute( "LoadFailAllowed", loadFailAllowed );
}

/*-------------------------------------------------------------------------*/

/** Loads a plugin module that sits beside the test application, by its release or its debug name */
bool
LoadBesideApplication( const char* moduleName, const char* group )
{GUCEF_TRACE;

    CORE::CPluginControl& pluginControl = CORE::CCoreGlobal::Instance()->GetPluginControl();
    if ( pluginControl.AddPluginFromDir( CORE::CString( "$MODULEDIR$/" ) + moduleName, group, true ) )
        return true;
    return pluginControl.AddPluginFromDir( CORE::CString( "$MODULEDIR$/" ) + moduleName + "_d", group, true );
}

/*-------------------------------------------------------------------------*/

/** Pulses the application until the condition object answers true, about two seconds at most */
template < typename TCondition >
bool
PulseUntil( TCondition condition )
{GUCEF_TRACE;

    CORE::PulseGeneratorPtr pulseGenerator = CORE::CCoreGlobal::Instance()->GetPulseGenerator();
    for ( UInt32 i=0; i<200; ++i )
    {
        pulseGenerator->ForceDirectPulse();
        if ( condition() )
            return true;
        MT::PrecisionDelay( 10 );
    }
    return condition();
}

/*-------------------------------------------------------------------------*/

/** Whether the OgreNext window of the context has the width, after a frame when the window has no platform window to follow */
class CWindowWidthCondition
{
    private:

    TWindowContext* window;
    UInt32 width;
    bool drawFrames;

    public:

    CWindowWidthCondition( TWindowContext* w, UInt32 wd, bool draw ) : window( w ), width( wd ), drawFrames( draw ) {}
    bool operator()( void ) const
    {
        if ( drawFrames )
            window->RenderFrame();
        return GUCEF_NULL != window->GetOgreNextWindow() && window->GetOgreNextWindow()->getWidth() == width;
    }
};

/*-------------------------------------------------------------------------*/

/** Counts the calls that release and restore the context, and so shows which entries made the line the active owner */
class CRecordingContextOwner : public CORE::CIThreadCurrentContextOwner
{
    public:

    CRecordingContextOwner( void ) : CORE::CIThreadCurrentContextOwner(), m_releases( 0 ), m_restores( 0 ), m_name( "Recording" ) {}
    virtual ~CRecordingContextOwner() GUCEF_VIRTUAL_OVERRIDE {}

    virtual void ReleaseThreadCurrentContext( void ) GUCEF_VIRTUAL_OVERRIDE { ++m_releases; }
    virtual void RestoreThreadCurrentContext( void ) GUCEF_VIRTUAL_OVERRIDE { ++m_restores; }
    virtual const CORE::CString& GetThreadCurrentContextOwnerName( void ) const GUCEF_VIRTUAL_OVERRIDE { return m_name; }

    /** Makes the recorder the active owner of the calling thread, with its counters at zero */
    void Activate( void )
    {
        CORE::CCoreGlobal::Instance()->GetThreadCurrentContextArbiter().Activate( this );
        m_releases = 0;
        m_restores = 0;
    }

    UInt32 m_releases;
    UInt32 m_restores;

    private:

    CORE::CString m_name;
};

/*-------------------------------------------------------------------------*/

/** Writes down the steps of a frame as the application, a GUI context and a workspace see them */
class CFrameRecorder : public Ogre::FrameListener                ,
                       public Ogre::CompositorWorkspaceListener ,
                       public CORE::CObserver
{
    public:

    CFrameRecorder( void ) : m_steps(), m_workspaceUpdates( 0 ), m_stopFrames( false ) {}
    virtual ~CFrameRecorder() GUCEF_VIRTUAL_OVERRIDE { UnsubscribeAllFromObserver(); }

    virtual bool frameStarted( const Ogre::FrameEvent& evt ) GUCEF_VIRTUAL_OVERRIDE { m_steps.push_back( "frameStarted" ); return !m_stopFrames; }
    virtual bool frameRenderingQueued( const Ogre::FrameEvent& evt ) GUCEF_VIRTUAL_OVERRIDE { m_steps.push_back( "frameRenderingQueued" ); return true; }
    virtual bool frameEnded( const Ogre::FrameEvent& evt ) GUCEF_VIRTUAL_OVERRIDE { m_steps.push_back( "frameEnded" ); return true; }
    virtual void workspacePreUpdate( Ogre::CompositorWorkspace* workspace ) GUCEF_VIRTUAL_OVERRIDE { m_steps.push_back( "workspacePreUpdate" ); ++m_workspaceUpdates; }
    virtual void workspacePosUpdate( Ogre::CompositorWorkspace* workspace ) GUCEF_VIRTUAL_OVERRIDE { m_steps.push_back( "workspacePosUpdate" ); }

    virtual void OnNotify( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData = GUCEF_NULL ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( GUI::CWindowContext::WindowContextRedrawEvent == eventId )
            m_steps.push_back( "redraw" );
    }

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE
    {
        static const CORE::CString classTypeName = "CFrameRecorder";
        return classTypeName;
    }

    CORE::CString Joined( void ) const
    {
        CORE::CString text;
        for ( size_t i=0; i<m_steps.size(); ++i )
            text += ( 0 == i ? "" : "," ) + m_steps[ i ];
        return text;
    }

    GUCEF::vector< CORE::CString > m_steps;
    UInt32 m_workspaceUpdates;
    bool m_stopFrames;
};

/*-------------------------------------------------------------------------*/

/** A scene manager, a camera and a workspace that clears the window it is given to one colour */
class CClearWorkspace
{
    public:

    CClearWorkspace( void ) : m_name(), m_sceneManager( GUCEF_NULL ), m_camera( GUCEF_NULL ), m_workspace( GUCEF_NULL ), m_window( GUCEF_NULL ) {}

    ~CClearWorkspace() { Remove(); }

    bool Add( TWindowContext& window, const char* name, const Ogre::ColourValue& colour, bool addToWindow )
    {
        PLUGINGLUE::OGRENEXT::COgreNextRenderContextScope scope;
        Ogre::Root* root = Ogre::Root::getSingletonPtr();
        if ( GUCEF_NULL == root || GUCEF_NULL == window.GetOgreNextWindow() )
            return false;
        try
        {
            m_name = name;
            m_window = &window;
            m_sceneManager = root->createSceneManager( Ogre::ST_GENERIC, 1, name );
            m_camera = m_sceneManager->createCamera( name );
            Ogre::CompositorManager2* compositorManager = root->getCompositorManager2();
            compositorManager->createBasicWorkspaceDef( name, colour );
            m_workspace = compositorManager->addWorkspace( m_sceneManager, window.GetOgreNextWindow()->getTexture(), m_camera, name, true );
            if ( addToWindow )
                window.AddFrameWorkspace( m_workspace );
            return GUCEF_NULL != m_workspace;
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CClearWorkspace: " << e.getFullDescription() );
        }
        return false;
    }

    void Remove( void )
    {
        PLUGINGLUE::OGRENEXT::COgreNextRenderContextScope scope;
        Ogre::Root* root = Ogre::Root::getSingletonPtr();
        if ( GUCEF_NULL == root || GUCEF_NULL == m_sceneManager )
            return;
        try
        {
            if ( GUCEF_NULL != m_workspace )
            {
                if ( GUCEF_NULL != m_window )
                    m_window->RemoveFrameWorkspace( m_workspace );
                root->getCompositorManager2()->removeWorkspace( m_workspace );
            }
            root->getCompositorManager2()->removeWorkspaceDefinition( m_name.C_String() );
            m_sceneManager->destroyCamera( m_camera );
            root->destroySceneManager( m_sceneManager );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CClearWorkspace: " << e.getFullDescription() );
        }
        m_workspace = GUCEF_NULL;
        m_camera = GUCEF_NULL;
        m_sceneManager = GUCEF_NULL;
        m_window = GUCEF_NULL;
    }

    Ogre::CompositorWorkspace* GetWorkspace( void ) const { return m_workspace; }

    private:

    CORE::CString m_name;
    Ogre::SceneManager* m_sceneManager;
    Ogre::Camera* m_camera;
    Ogre::CompositorWorkspace* m_workspace;
    TWindowContext* m_window;
};

/*-------------------------------------------------------------------------*/

/** An overlay that writes down when it is drawn and what the draw context gave it */
class CRecordingOverlay : public GUIDRIVEROGRENEXT::CIOgreNextWindowOverlay
{
    public:

    CRecordingOverlay( const char* name, Int32 order, GUCEF::vector< CORE::CString >* steps )
        : GUIDRIVEROGRENEXT::CIOgreNextWindowOverlay(), m_name( name ), m_order( order ), m_steps( steps )
        , m_calls( 0 ), m_width( 0 ), m_height( 0 ), m_hasRenderSystem( false ), m_hasDescriptor( false ), m_isCapture( false ), m_isAlone( false ) {}

    virtual ~CRecordingOverlay() GUCEF_VIRTUAL_OVERRIDE {}

    virtual Int32 GetOverlayOrder( void ) const GUCEF_VIRTUAL_OVERRIDE { return m_order; }

    virtual void RenderOverlay( GUIDRIVEROGRENEXT::COgreNextGuiDrawContext& drawContext ) GUCEF_VIRTUAL_OVERRIDE
    {
        ++m_calls;
        m_width = drawContext.GetTargetWidth();
        m_height = drawContext.GetTargetHeight();
        m_hasRenderSystem = GUCEF_NULL != drawContext.GetRenderSystem();
        m_hasDescriptor = GUCEF_NULL != drawContext.GetRenderPassDescriptor();
        m_isCapture = drawContext.IsCapture();
        m_isAlone = drawContext.IsOverlayAlone();
        if ( GUCEF_NULL != m_steps )
            m_steps->push_back( m_name );
    }

    CORE::CString m_name;
    Int32 m_order;
    GUCEF::vector< CORE::CString >* m_steps;
    UInt32 m_calls;
    UInt32 m_width;
    UInt32 m_height;
    bool m_hasRenderSystem;
    bool m_hasDescriptor;
    bool m_isCapture;
    bool m_isAlone;
};

/*-------------------------------------------------------------------------*/

/** A compositor pass provider of an application: counts what it is asked and makes nothing */
class CForeignPassProvider : public Ogre::CompositorPassProvider
{
    public:

    CForeignPassProvider( void ) : Ogre::CompositorPassProvider(), m_definitionRequests( 0 ) {}
    virtual ~CForeignPassProvider() GUCEF_VIRTUAL_OVERRIDE {}

    virtual Ogre::CompositorPassDef* addPassDef( Ogre::CompositorPassType passType, Ogre::IdString customId, Ogre::CompositorTargetDef* parentTargetDef, Ogre::CompositorNodeDef* parentNodeDef ) GUCEF_VIRTUAL_OVERRIDE
    {
        ++m_definitionRequests;
        return GUCEF_NULL;
    }

    virtual Ogre::CompositorPass* addPass( const Ogre::CompositorPassDef* definition, Ogre::Camera* defaultCamera, Ogre::CompositorNode* parentNode, const Ogre::RenderTargetViewDef* rtvDef, Ogre::SceneManager* sceneManager ) GUCEF_VIRTUAL_OVERRIDE
    {
        return GUCEF_NULL;
    }

    UInt32 m_definitionRequests;
};

/*-------------------------------------------------------------------------*/

/** A workspace of an application with a clear pass and a GUI pass of its own, on the texture of the window */
class CApplicationGuiWorkspace
{
    public:

    CApplicationGuiWorkspace( void ) : m_sceneManager( GUCEF_NULL ), m_camera( GUCEF_NULL ), m_workspace( GUCEF_NULL ), m_window( GUCEF_NULL ) {}
    ~CApplicationGuiWorkspace() { Remove(); }

    bool Add( TWindowContext& window )
    {
        PLUGINGLUE::OGRENEXT::COgreNextRenderContextScope scope;
        Ogre::Root* root = Ogre::Root::getSingletonPtr();
        if ( GUCEF_NULL == root || GUCEF_NULL == window.GetOgreNextWindow() )
            return false;
        try
        {
            m_sceneManager = root->createSceneManager( Ogre::ST_GENERIC, 1, "OgreNextTestGuiApp" );
            m_camera = m_sceneManager->createCamera( "OgreNextTestGuiApp" );
            Ogre::CompositorManager2* compositorManager = root->getCompositorManager2();
            Ogre::CompositorNodeDef* nodeDef = compositorManager->addNodeDefinition( "OgreNextTestGuiAppNode" );
            nodeDef->addTextureSourceName( "WindowRT", 0, Ogre::TextureDefinitionBase::TEXTURE_INPUT );
            nodeDef->setNumTargetPass( 1 );
            Ogre::CompositorTargetDef* targetDef = nodeDef->addTargetPass( "WindowRT" );
            targetDef->setNumPasses( 2 );
            Ogre::CompositorPassClearDef* clear = static_cast< Ogre::CompositorPassClearDef* >( targetDef->addPass( Ogre::PASS_CLEAR ) );
            clear->setAllClearColours( Ogre::ColourValue( 1.0f, 0.0f, 0.0f, 1.0f ) );
            if ( GUCEF_NULL == GUIDRIVEROGRENEXT::COgreNextGuiPassProvider::AddGuiPass( *targetDef ) )
                return false;
            Ogre::CompositorWorkspaceDef* workspaceDef = compositorManager->addWorkspaceDefinition( "OgreNextTestGuiAppWorkspace" );
            workspaceDef->connectExternal( 0, nodeDef->getName(), 0 );
            m_workspace = compositorManager->addWorkspace( m_sceneManager, window.GetOgreNextWindow()->getTexture(), m_camera, "OgreNextTestGuiAppWorkspace", true );
            window.AddFrameWorkspace( m_workspace );
            m_window = &window;
            return GUCEF_NULL != m_workspace;
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CApplicationGuiWorkspace: " << e.getFullDescription() );
        }
        return false;
    }

    void Remove( void )
    {
        PLUGINGLUE::OGRENEXT::COgreNextRenderContextScope scope;
        Ogre::Root* root = Ogre::Root::getSingletonPtr();
        if ( GUCEF_NULL == root || GUCEF_NULL == m_sceneManager )
            return;
        try
        {
            Ogre::CompositorManager2* compositorManager = root->getCompositorManager2();
            if ( GUCEF_NULL != m_workspace )
            {
                m_window->RemoveFrameWorkspace( m_workspace );
                compositorManager->removeWorkspace( m_workspace );
            }
            compositorManager->removeWorkspaceDefinition( "OgreNextTestGuiAppWorkspace" );
            compositorManager->removeNodeDefinition( "OgreNextTestGuiAppNode" );
            m_sceneManager->destroyCamera( m_camera );
            root->destroySceneManager( m_sceneManager );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CApplicationGuiWorkspace: " << e.getFullDescription() );
        }
        m_workspace = GUCEF_NULL;
        m_camera = GUCEF_NULL;
        m_sceneManager = GUCEF_NULL;
    }

    private:

    Ogre::SceneManager* m_sceneManager;
    Ogre::Camera* m_camera;
    Ogre::CompositorWorkspace* m_workspace;
    TWindowContext* m_window;
};

/*-------------------------------------------------------------------------*/

/** The systems of an application: the support library of the line, one render system plugin, the window plugins */
class CWindowSystems
{
    public:

    CWindowSystems( void ) : m_loaded( false ) {}
    ~CWindowSystems() { TearDown(); }

    /** False when the render system or the platform window driver is not there; the reason in 'reason' */
    bool SetUp( const char* rendererName, const char* renderSystemPlugin, EWindowMode mode, CORE::CString& reason )
    {
        if ( GUCEF_NULL == PLUGINGLUE::OGRENEXT::COgreNextGlobal::Instance() )
        {
            reason = "the support library of the OgreNext line did not start";
            return false;
        }
        m_loaded = true;

        CORE::CDataNode config;
        CORE::CDataNode* group = config.AddChild( "PluginGroup" );
        group->SetAttribute( "GroupName", OgreNextPluginGroup );
        group->SetAttribute( "LoadImmediately", true );
        AddPluginEntry( *group, renderSystemPlugin, true );
        AddPluginEntry( *group, "OgreNextPlugin_GucefVFS", true );
        AddPluginEntry( *group, "OgreNextCodec_GucefIMAGE", true );
        CORE::CCoreGlobal::Instance()->GetPluginControl().LoadConfig( config );

        PLUGINGLUE::OGRENEXT::COgreNextRootSetup& rootSetup = PLUGINGLUE::OGRENEXT::COgreNextGlobal::Instance()->GetRootSetup();
        CORE::CString::StringVector renderSystems;
        renderSystems.push_back( rendererName );
        rootSetup.SetRenderSystems( renderSystems );
        CORE::CString::StringVector available;
        if ( !rootSetup.CreateRoot() )
        {
            reason = "no OgreNext Root";
            return false;
        }
        rootSetup.GetAvailableRenderers( available );
        bool found = false;
        for ( size_t i=0; i<available.size(); ++i )
            found = found || available[ i ].Equals( rendererName, false );
        if ( !found )
        {
            reason = CORE::CString( "the renderer " ) + rendererName + " is not available on this system";
            return false;
        }

        if ( !LoadBesideApplication( "guidriverOgreNext", WindowPluginGroup ) )
        {
            reason = "the plugin guidriverOgreNext is not beside the test application";
            return false;
        }
        if ( WINDOWMODE_X11 == mode && !LoadBesideApplication( "guidriverXWinGL", WindowPluginGroup ) )
        {
            reason = "the plugin guidriverXWinGL is not beside the test application";
            return false;
        }
        return !GUI::CGuiGlobal::Instance()->GetWindowManager().GetBackend( "OgreNext" ).IsNULL();
    }

    void TearDown( void )
    {
        if ( !m_loaded )
            return;
        m_loaded = false;
        // the order of an application: the GUI and window plugins, the Root, the render system plugin
        CORE::CPluginControl& pluginControl = CORE::CCoreGlobal::Instance()->GetPluginControl();
        pluginControl.UnloadPluginGroup( WindowPluginGroup );
        PLUGINGLUE::OGRENEXT::COgreNextGlobal::Instance()->GetRootSetup().DestroyRoot();
        pluginControl.UnloadPluginGroup( OgreNextPluginGroup );
        pluginControl.ClearMetaDataFromGroup( OgreNextPluginGroup );
        PLUGINGLUE::OGRENEXT::COgreNextGlobal::Deinstance();
    }

    private:

    bool m_loaded;
};

/*-------------------------------------------------------------------------*/

GUI::TWindowContextPtr
MakeWindow( const char* rendererName, EWindowMode mode, UInt32 width, UInt32 height, const char* guiOverlay = GUCEF_NULL )
{GUCEF_TRACE;

    GUI::TWindowManagerBackendPtr backend = GUI::CGuiGlobal::Instance()->GetWindowManager().GetBackend( "OgreNext" );
    if ( backend.IsNULL() )
        return GUI::TWindowContextPtr();
    GUI::CVideoSettings settings;
    settings.SetResolution( width, height, 32 );
    settings.SetFullscreenState( false );
    settings.SetVSyncState( false );
    settings.SetRenderer( rendererName );
    settings.SetFrequency( 0 );
    CORE::CValueList params;
    params.Set( "PlatformBackend", WINDOWMODE_OFFSCREEN == mode ? "Offscreen" : "XWinGL" );
    if ( GUCEF_NULL != guiOverlay )
        params.Set( "GuiOverlay", guiOverlay );
    return backend->CreateWindowContext( "OgreNextTest", settings, &params );
}

/*-------------------------------------------------------------------------*/

TWindowContext*
AsContext( const GUI::TWindowContextPtr& window )
{GUCEF_TRACE;

    if ( window.IsNULL() || TWindowContext::ClassTypeName != window->GetClassTypeName() )
        return GUCEF_NULL;
    return static_cast< TWindowContext* >( const_cast< GUI::CWindowContext* >( window.GetPointerAlways() ) );
}

/*-------------------------------------------------------------------------*/

void
DestroyWindow( GUI::TWindowContextPtr& window )
{GUCEF_TRACE;

    GUI::TWindowManagerBackendPtr backend = GUI::CGuiGlobal::Instance()->GetWindowManager().GetBackend( "OgreNext" );
    if ( !backend.IsNULL() && !window.IsNULL() )
        backend->DestroyWindowContext( window );
    window.Unlink();
}

/*-------------------------------------------------------------------------*/

/** Whether the pixel of the RGBA pixel map has the colour, give or take 'tolerance' per channel */
bool
PixelIs( const IMAGE::TPixelMapPtr& pixels, Int32 x, Int32 y, UInt8 r, UInt8 g, UInt8 b, Int32 tolerance )
{GUCEF_TRACE;

    if ( pixels.IsNULL() || x < 0 || y < 0 || x >= (Int32) pixels->GetWidthInPixels() || y >= (Int32) pixels->GetHeightInPixels() )
        return false;
    const UInt8* data = static_cast< const UInt8* >( pixels->GetDataPtr() ) + ( (size_t) y * pixels->GetWidthInPixels() + x ) * 4;
    const bool same = abs( (Int32) data[ 0 ] - r ) <= tolerance && abs( (Int32) data[ 1 ] - g ) <= tolerance && abs( (Int32) data[ 2 ] - b ) <= tolerance;
    if ( !same )
    {
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "PixelIs: pixel " << x << "," << y << " is " << (UInt32) data[ 0 ] << "," << (UInt32) data[ 1 ] << ","
            << (UInt32) data[ 2 ] << "," << (UInt32) data[ 3 ] << ", expected " << (UInt32) r << "," << (UInt32) g << "," << (UInt32) b );
    }
    return same;
}

/*-------------------------------------------------------------------------*/

void
TestWindowCases( const char* rendererName, const char* renderSystemPlugin, EWindowMode mode )
{GUCEF_TRACE;

    const CORE::CString label = CORE::CString( rendererName ) + ( WINDOWMODE_OFFSCREEN == mode ? " offscreen" : " on XWinGL" );
    CWindowSystems systems;
    CORE::CString reason;
    const bool ready = systems.SetUp( rendererName, renderSystemPlugin, mode, reason );

    // the GL3Plus render system keeps its main context in the first window it made: a Root whose last window is closed
    // cannot take a new one, so the first window stays for all cases
    GUI::TWindowContextPtr primaryWindow;
    if ( ready )
        primaryWindow = MakeWindow( rendererName, mode, 32, 32 );

    GUCEF_TESTFW_TESTCASE( ( CORE::CString( "OgreNextWindowContext " ) + label + ": a window is made, reports its properties, follows a new size and closes" ).C_String() )
        if ( !ready )
            GUCEF_TESTFW_SKIP( reason.C_String() );
        try
        {
            GUI::TWindowContextPtr window = MakeWindow( rendererName, mode, 160, 120 );
            ASSERT_FALSE( window.IsNULL() );
            TWindowContext* context = AsContext( window );
            ASSERT_TRUE( GUCEF_NULL != context );
            ASSERT_TRUE( GUCEF_NULL != context->GetOgreNextWindow() );
            ASSERT_TRUE( "OgreNext" == window->GetProperty( "GRAPHICS_API" ) );
            ASSERT_TRUE( window->GetProperty( "GL_VERSION" ).IsNULLOrEmpty() );
            ASSERT_TRUE( window->GetProperty( "RENDERER" ).Equals( rendererName, false ) );
            ASSERT_TRUE( CORE::PointerToString( context->GetOgreNextWindow() ) == window->GetProperty( "OgreNext::Window" ) );
            ASSERT_TRUE( 160 == window->GetWidth() && 120 == window->GetHeight() );
            ASSERT_TRUE( 160 == context->GetOgreNextWindow()->getWidth() );
            ASSERT_TRUE( context->HasStencil() );
            ASSERT_TRUE( context->GetPlatformWindowContext().IsNULL() == ( WINDOWMODE_OFFSCREEN == mode ) );
            if ( WINDOWMODE_OFFSCREEN == mode )
                ASSERT_FALSE( HasDisplay() );

            GUI::TWindowManagerBackendPtr backend = GUI::CGuiGlobal::Instance()->GetWindowManager().GetBackend( "OgreNext" );
            GUI::CVideoSettings settings = context->GetVideoSettings();
            settings.SetResolution( 200, 150, 32 );
            if ( WINDOWMODE_OFFSCREEN == mode && !GUIDRIVEROGRENEXT::COgreNextPlatformWindowSupport::CanResizeOffscreenWindow( context->GetRenderSystemKind() ) )
            {
                // the render system has no size change for a window without a platform window: the size stays and the call says so
                ASSERT_FALSE( backend->ApplyVideoSettings( window, settings ) );
                ASSERT_TRUE( 160 == window->GetWidth() && 120 == window->GetHeight() );
            }
            else
            {
                ASSERT_TRUE( backend->ApplyVideoSettings( window, settings ) );
                ASSERT_TRUE( PulseUntil( CWindowWidthCondition( context, 200, WINDOWMODE_OFFSCREEN == mode ) ) );
                ASSERT_TRUE( 200 == window->GetWidth() && 150 == window->GetHeight() );
                ASSERT_TRUE( 150 == context->GetOgreNextWindow()->getHeight() );
            }

            // the context is looked at after it closed, so it is kept
            const GUI::TWindowContextPtr closedWindow = window;
            DestroyWindow( window );
            ASSERT_TRUE( GUCEF_NULL == context->GetOgreNextWindow() );
            ASSERT_FALSE( context->RenderFrame() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( ( CORE::CString( "OgreNextWindowContext " ) + label + ": a frame runs in the order of the frame, and a frame that a listener stops is skipped" ).C_String() )
        if ( !ready )
            GUCEF_TESTFW_SKIP( reason.C_String() );
        try
        {
            GUI::TWindowContextPtr window = MakeWindow( rendererName, mode, 96, 64 );
            TWindowContext* context = AsContext( window );
            ASSERT_TRUE( GUCEF_NULL != context );
            CClearWorkspace clear;
            ASSERT_TRUE( clear.Add( *context, "OgreNextTestOrder", Ogre::ColourValue( 1.0f, 0.0f, 0.0f, 1.0f ), true ) );

            CFrameRecorder recorder;
            Ogre::Root::getSingleton().addFrameListener( &recorder );
            clear.GetWorkspace()->addListener( &recorder );
            recorder.SubscribeTo( context, GUI::CWindowContext::WindowContextRedrawEvent );

            ASSERT_TRUE( context->RenderFrame() );
            ASSERT_TRUE( "frameStarted,redraw,workspacePreUpdate,workspacePosUpdate,frameRenderingQueued,frameEnded" == recorder.Joined() );
            ASSERT_TRUE( 1 == context->GetFrameCount() );

            recorder.m_steps.clear();
            recorder.m_stopFrames = true;
            ASSERT_FALSE( context->RenderFrame() );
            ASSERT_TRUE( "frameStarted" == recorder.Joined() );
            ASSERT_TRUE( 1 == context->GetFrameCount() );

            recorder.m_stopFrames = false;
            recorder.UnsubscribeAllFromObserver();
            clear.GetWorkspace()->removeListener( &recorder );
            Ogre::Root::getSingleton().removeFrameListener( &recorder );
            clear.Remove();
            DestroyWindow( window );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( ( CORE::CString( "OgreNextWindowContext " ) + label + ": the line becomes the active owner of the thread-current context once per frame and once per scoped entry" ).C_String() )
        if ( !ready )
            GUCEF_TESTFW_SKIP( reason.C_String() );
        try
        {
            CORE::CThreadCurrentContextArbiter& arbiter = CORE::CCoreGlobal::Instance()->GetThreadCurrentContextArbiter();
            CRecordingContextOwner recorder;
            ASSERT_TRUE( arbiter.RegisterOwner( &recorder ) );
            CORE::CIThreadCurrentContextOwner* lineOwner = PLUGINGLUE::OGRENEXT::COgreNextGlobal::GetThreadCurrentContextOwnerIfLoaded();
            ASSERT_TRUE( GUCEF_NULL != lineOwner );

            // creating the window is one entry
            recorder.Activate();
            GUI::TWindowContextPtr window = MakeWindow( rendererName, mode, 96, 64 );
            TWindowContext* context = AsContext( window );
            ASSERT_TRUE( GUCEF_NULL != context );
            ASSERT_TRUE( 1 == recorder.m_releases && lineOwner == arbiter.GetActiveOwner() );

            CClearWorkspace clear;
            ASSERT_TRUE( clear.Add( *context, "OgreNextTestOwner", Ogre::ColourValue( 0.0f, 0.0f, 1.0f, 1.0f ), true ) );

            // a frame is one entry
            recorder.Activate();
            ASSERT_TRUE( context->RenderFrame() );
            ASSERT_TRUE( 1 == recorder.m_releases && lineOwner == arbiter.GetActiveOwner() );

            // the line is the active owner already: the next frame calls nobody
            ASSERT_TRUE( context->RenderFrame() );
            ASSERT_TRUE( 1 == recorder.m_releases );

            // a size change is one entry
            GUI::TWindowManagerBackendPtr backend = GUI::CGuiGlobal::Instance()->GetWindowManager().GetBackend( "OgreNext" );
            GUI::CVideoSettings settings = context->GetVideoSettings();
            settings.SetResolution( 112, 80, 32 );
            recorder.Activate();
            backend->ApplyVideoSettings( window, settings );
            ASSERT_TRUE( 1 == recorder.m_releases && lineOwner == arbiter.GetActiveOwner() );

            // closing the window is one entry
            clear.Remove();
            recorder.Activate();
            DestroyWindow( window );
            ASSERT_TRUE( 1 == recorder.m_releases && lineOwner == arbiter.GetActiveOwner() );

            arbiter.UnregisterOwner( &recorder );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( ( CORE::CString( "OgreNextWindowContext " ) + label + ": a frame is captured as RGBA pixels of the clear colour" ).C_String() )
        if ( !ready )
            GUCEF_TESTFW_SKIP( reason.C_String() );
        try
        {
            GUI::TWindowContextPtr window = MakeWindow( rendererName, mode, 96, 64 );
            TWindowContext* context = AsContext( window );
            ASSERT_TRUE( GUCEF_NULL != context );
            CClearWorkspace clear;
            ASSERT_TRUE( clear.Add( *context, "OgreNextTestCapture", Ogre::ColourValue( 1.0f, 0.0f, 0.0f, 1.0f ), true ) );

            IMAGE::TPixelMapPtr pixels;
            ASSERT_TRUE( context->RenderFrame( &pixels ) );
            ASSERT_FALSE( pixels.IsNULL() );
            ASSERT_TRUE( 96 == pixels->GetWidthInPixels() && 64 == pixels->GetHeightInPixels() );
            ASSERT_TRUE( PixelIs( pixels, 0, 0, 255, 0, 0, 3 ) );
            ASSERT_TRUE( PixelIs( pixels, 48, 32, 255, 0, 0, 3 ) );
            ASSERT_TRUE( PixelIs( pixels, 95, 63, 255, 0, 0, 3 ) );

            // the pixel map of the capture is reused for the next one
            const void* data = pixels->GetDataPtr();
            ASSERT_TRUE( context->RenderFrame( &pixels ) );
            ASSERT_TRUE( data == pixels->GetDataPtr() );

            clear.Remove();
            DestroyWindow( window );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( ( CORE::CString( "OgreNextWindowContext " ) + label + ": each window updates its own workspaces, a workspace of another window is updated once when it is marked, flags come back" ).C_String() )
        if ( !ready )
            GUCEF_TESTFW_SKIP( reason.C_String() );
        try
        {
            GUI::TWindowContextPtr windowA = MakeWindow( rendererName, mode, 96, 64 );
            GUI::TWindowContextPtr windowB = MakeWindow( rendererName, mode, 80, 48 );
            TWindowContext* a = AsContext( windowA );
            TWindowContext* b = AsContext( windowB );
            ASSERT_TRUE( GUCEF_NULL != a && GUCEF_NULL != b );
            CClearWorkspace clearA;
            CClearWorkspace clearB;
            ASSERT_TRUE( clearA.Add( *a, "OgreNextTestWindowA", Ogre::ColourValue( 1.0f, 0.0f, 0.0f, 1.0f ), true ) );
            ASSERT_TRUE( clearB.Add( *b, "OgreNextTestWindowB", Ogre::ColourValue( 0.0f, 1.0f, 0.0f, 1.0f ), true ) );
            ASSERT_TRUE( 1 == a->GetFrameWorkspaceCount() && 1 == b->GetFrameWorkspaceCount() );

            CFrameRecorder recorderA;
            CFrameRecorder recorderB;
            clearA.GetWorkspace()->addListener( &recorderA );
            clearB.GetWorkspace()->addListener( &recorderB );

            // a frame of one window draws that window, and the workspace of the other is not updated
            IMAGE::TPixelMapPtr picture;
            ASSERT_TRUE( a->RenderFrame( &picture ) );
            ASSERT_TRUE( PixelIs( picture, 10, 10, 255, 0, 0, 3 ) );
            ASSERT_TRUE( 1 == recorderA.m_workspaceUpdates && 0 == recorderB.m_workspaceUpdates );
            ASSERT_TRUE( b->RenderFrame( &picture ) );
            ASSERT_TRUE( PixelIs( picture, 10, 10, 0, 255, 0, 3 ) );
            ASSERT_TRUE( 1 == recorderA.m_workspaceUpdates && 1 == recorderB.m_workspaceUpdates );

            // the flags of the application are there again after the frames
            ASSERT_TRUE( clearA.GetWorkspace()->getEnabled() && clearB.GetWorkspace()->getEnabled() );

            // the workspace of window B marked in window A: updated once in the next frame of A, together with the one of A
            a->AddFrameWorkspace( clearB.GetWorkspace() );
            ASSERT_TRUE( 2 == a->GetFrameWorkspaceCount() );
            ASSERT_TRUE( a->RenderFrame() );
            ASSERT_TRUE( 2 == recorderA.m_workspaceUpdates && 2 == recorderB.m_workspaceUpdates );
            ASSERT_TRUE( 1 == a->GetFrameWorkspaceCount() );
            ASSERT_TRUE( clearA.GetWorkspace()->getEnabled() && clearB.GetWorkspace()->getEnabled() );
            ASSERT_TRUE( a->RenderFrame() );
            ASSERT_TRUE( 3 == recorderA.m_workspaceUpdates && 2 == recorderB.m_workspaceUpdates );

            // a workspace that the application switched off stays off
            clearA.GetWorkspace()->setEnabled( false );
            ASSERT_TRUE( a->RenderFrame() );
            ASSERT_TRUE( 3 == recorderA.m_workspaceUpdates );
            ASSERT_FALSE( clearA.GetWorkspace()->getEnabled() );
            clearA.GetWorkspace()->setEnabled( true );

            clearA.GetWorkspace()->removeListener( &recorderA );
            clearB.GetWorkspace()->removeListener( &recorderB );
            clearA.Remove();
            clearB.Remove();
            DestroyWindow( windowA );
            DestroyWindow( windowB );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( ( CORE::CString( "OgreNextWindowContext " ) + label + ": a frame inside a scoped entry or a line lock of the same thread does not deadlock" ).C_String() )
        if ( !ready )
            GUCEF_TESTFW_SKIP( reason.C_String() );
        try
        {
            GUI::TWindowContextPtr window = MakeWindow( rendererName, mode, 64, 48 );
            TWindowContext* context = AsContext( window );
            ASSERT_TRUE( GUCEF_NULL != context );
            CClearWorkspace clear;
            ASSERT_TRUE( clear.Add( *context, "OgreNextTestLock", Ogre::ColourValue( 0.0f, 1.0f, 0.0f, 1.0f ), true ) );

            // the recursive lock: a frame in a scoped entry of the same thread
            {
                PLUGINGLUE::OGRENEXT::COgreNextRenderContextScope scope;
                ASSERT_TRUE( context->RenderFrame() );
            }
            {
                PLUGINGLUE::OGRENEXT::COgreNextLineLockScope lock;
                ASSERT_TRUE( context->RenderFrame() );
            }
            clear.Remove();
            DestroyWindow( window );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END


    GUCEF_TESTFW_TESTCASE( ( CORE::CString( "OgreNextWindowContext " ) + label + ": overlays draw in overlay order, equal orders in registration order, with a draw context that describes the window" ).C_String() )
        if ( !ready )
            GUCEF_TESTFW_SKIP( reason.C_String() );
        try
        {
            GUI::TWindowContextPtr window = MakeWindow( rendererName, mode, 96, 64 );
            TWindowContext* context = AsContext( window );
            ASSERT_TRUE( GUCEF_NULL != context );
            GUIDRIVEROGRENEXT::COgreNextGuiPassProvider* provider = context->GetGuiPassProvider();
            ASSERT_TRUE( GUCEF_NULL != provider && provider->IsInstalled() );
            ASSERT_TRUE( provider == GUIDRIVEROGRENEXT::COgreNextGuiPassProvider::GetInstance() );
            ASSERT_TRUE( GUCEF_NULL != context->GetOverlayWorkspace() );

            GUCEF::vector< CORE::CString > steps;
            CRecordingOverlay first( "first", 5, &steps );
            CRecordingOverlay second( "second", 1, &steps );
            CRecordingOverlay third( "third", 5, &steps );
            ASSERT_TRUE( context->RegisterOverlay( &first ) );
            ASSERT_TRUE( context->RegisterOverlay( &second ) );
            ASSERT_TRUE( context->RegisterOverlay( &third ) );

            ASSERT_TRUE( context->RenderFrame() );
            ASSERT_TRUE( 3 == steps.size() );
            ASSERT_TRUE( "second" == steps[ 0 ] && "first" == steps[ 1 ] && "third" == steps[ 2 ] );
            ASSERT_TRUE( 96 == first.m_width && 64 == first.m_height );
            ASSERT_TRUE( first.m_hasRenderSystem && first.m_hasDescriptor );
            ASSERT_FALSE( first.m_isCapture );

            // an overlay that is taken out is not drawn any more
            context->UnregisterOverlay( &second );
            ASSERT_TRUE( context->RenderFrame() );
            ASSERT_TRUE( 1 == second.m_calls && 2 == first.m_calls && 2 == third.m_calls );

            // the frame of a capture tells the overlays
            IMAGE::TPixelMapPtr pixels;
            ASSERT_TRUE( context->RenderFrame( &pixels ) );
            ASSERT_TRUE( first.m_isCapture );
            ASSERT_TRUE( context->RenderFrame() );
            ASSERT_FALSE( first.m_isCapture );

            context->UnregisterOverlay( &first );
            context->UnregisterOverlay( &third );
            DestroyWindow( window );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( ( CORE::CString( "OgreNextWindowContext " ) + label + ": an overlay is captured alone at the size that is asked for, on black or on nothing, without a frame of the window" ).C_String() )
        if ( !ready )
            GUCEF_TESTFW_SKIP( reason.C_String() );
        try
        {
            GUI::TWindowContextPtr window = MakeWindow( rendererName, mode, 96, 64 );
            TWindowContext* context = AsContext( window );
            ASSERT_TRUE( GUCEF_NULL != context );
            CClearWorkspace clear;
            ASSERT_TRUE( clear.Add( *context, "OgreNextTestCaptureAlone", Ogre::ColourValue( 1.0f, 0.0f, 0.0f, 1.0f ), true ) );
            CRecordingOverlay first( "first", 0, GUCEF_NULL );
            CRecordingOverlay second( "second", 1, GUCEF_NULL );
            CRecordingOverlay unregistered( "unregistered", 2, GUCEF_NULL );
            ASSERT_TRUE( context->RegisterOverlay( &first ) && context->RegisterOverlay( &second ) );
            ASSERT_TRUE( context->RenderFrame() );
            ASSERT_TRUE( 1 == first.m_calls && 1 == second.m_calls );
            ASSERT_FALSE( first.m_isAlone );
            const UInt64 frames = context->GetFrameCount();

            // only the overlay that was asked for draws, into a picture of its own size, opaque black where it draws nothing
            IMAGE::TPixelMapPtr pixels;
            ASSERT_TRUE( context->CaptureOverlay( first, 40, 30, true, pixels ) );
            ASSERT_TRUE( 2 == first.m_calls && 1 == second.m_calls );
            ASSERT_TRUE( first.m_isCapture && first.m_isAlone && 40 == first.m_width && 30 == first.m_height );
            ASSERT_TRUE( !pixels.IsNULL() && 40 == pixels->GetWidthInPixels() && 30 == pixels->GetHeightInPixels() );
            ASSERT_TRUE( PixelIs( pixels, 0, 0, 0, 0, 0, 0 ) && PixelIs( pixels, 39, 29, 0, 0, 0, 0 ) );
            ASSERT_TRUE( 255 == static_cast< const UInt8* >( pixels->GetDataPtr() )[ 3 ] );

            // on transparent black, at another size, of an overlay that no window has
            ASSERT_TRUE( context->CaptureOverlay( unregistered, 128, 100, false, pixels ) );
            ASSERT_TRUE( 1 == unregistered.m_calls && 128 == unregistered.m_width && 100 == unregistered.m_height );
            ASSERT_TRUE( 128 == pixels->GetWidthInPixels() && 100 == pixels->GetHeightInPixels() );
            ASSERT_TRUE( 0 == static_cast< const UInt8* >( pixels->GetDataPtr() )[ 3 ] );

            // nothing was presented, and there is no picture without a size
            ASSERT_TRUE( frames == context->GetFrameCount() );
            ASSERT_FALSE( context->CaptureOverlay( first, 0, 30, true, pixels ) );

            // many captures between the frames, and the window draws as before
            for ( UInt32 i=0; i<20; ++i )
                ASSERT_TRUE( context->CaptureOverlay( first, 40, 30, 0 == i % 2, pixels ) );
            ASSERT_TRUE( context->RenderFrame( &pixels ) );
            ASSERT_TRUE( PixelIs( pixels, 48, 32, 255, 0, 0, 3 ) );
            ASSERT_TRUE( 2 == second.m_calls && 1 == unregistered.m_calls );
            ASSERT_FALSE( first.m_isAlone );

            context->UnregisterOverlay( &first );
            context->UnregisterOverlay( &second );
            clear.Remove();
            DestroyWindow( window );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( ( CORE::CString( "OgreNextWindowContext " ) + label + ": a window with only a GUI is cleared to black, the picture of the application stays under the GUI, and the GUI stays last when the application adds a workspace later" ).C_String() )
        if ( !ready )
            GUCEF_TESTFW_SKIP( reason.C_String() );
        try
        {
            GUI::TWindowContextPtr window = MakeWindow( rendererName, mode, 96, 64 );
            TWindowContext* context = AsContext( window );
            ASSERT_TRUE( GUCEF_NULL != context );
            CFrameRecorder recorder;
            CRecordingOverlay overlay( "overlay", 0, &recorder.m_steps );
            ASSERT_TRUE( context->RegisterOverlay( &overlay ) );

            // GUI only: the picture is cleared to opaque black
            IMAGE::TPixelMapPtr pixels;
            ASSERT_TRUE( context->RenderFrame( &pixels ) );
            ASSERT_TRUE( 1 == overlay.m_calls );
            ASSERT_TRUE( PixelIs( pixels, 0, 0, 0, 0, 0, 3 ) );
            ASSERT_TRUE( PixelIs( pixels, 48, 32, 0, 0, 0, 3 ) );
            ASSERT_TRUE( PixelIs( pixels, 95, 63, 0, 0, 0, 3 ) );

            // a workspace the application adds after the window was made is updated before the GUI
            CClearWorkspace clear;
            ASSERT_TRUE( clear.Add( *context, "OgreNextTestGuiLater", Ogre::ColourValue( 1.0f, 0.0f, 0.0f, 1.0f ), true ) );
            Ogre::Root::getSingleton().addFrameListener( &recorder );
            clear.GetWorkspace()->addListener( &recorder );
            recorder.m_steps.clear();
            ASSERT_TRUE( context->RenderFrame( &pixels ) );
            ASSERT_TRUE( "frameStarted,workspacePreUpdate,workspacePosUpdate,overlay,frameRenderingQueued,frameEnded" == recorder.Joined() );

            // the picture of the application is not cleared by the GUI
            ASSERT_TRUE( PixelIs( pixels, 0, 0, 255, 0, 0, 3 ) );
            ASSERT_TRUE( PixelIs( pixels, 48, 32, 255, 0, 0, 3 ) );

            // the order holds from frame to frame, and the overlay workspace is not made again without a reason
            Ogre::CompositorWorkspace* overlayWorkspace = context->GetOverlayWorkspace();
            recorder.m_steps.clear();
            ASSERT_TRUE( context->RenderFrame() );
            ASSERT_TRUE( overlayWorkspace == context->GetOverlayWorkspace() );
            ASSERT_TRUE( "frameStarted,workspacePreUpdate,workspacePosUpdate,overlay,frameRenderingQueued,frameEnded" == recorder.Joined() );

            // the application workspace goes: the window is a GUI only window again
            clear.GetWorkspace()->removeListener( &recorder );
            Ogre::Root::getSingleton().removeFrameListener( &recorder );
            clear.Remove();
            ASSERT_TRUE( context->RenderFrame( &pixels ) );
            ASSERT_TRUE( PixelIs( pixels, 48, 32, 0, 0, 0, 3 ) );

            context->UnregisterOverlay( &overlay );
            DestroyWindow( window );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( ( CORE::CString( "OgreNextWindowContext " ) + label + ": a provider that replaced the GUI provider is found, no GUI is drawn, and a provider chained to the GUI provider is asked for the custom ids of others" ).C_String() )
        if ( !ready )
            GUCEF_TESTFW_SKIP( reason.C_String() );
        try
        {
            GUI::TWindowContextPtr window = MakeWindow( rendererName, mode, 64, 48 );
            TWindowContext* context = AsContext( window );
            ASSERT_TRUE( GUCEF_NULL != context );
            GUIDRIVEROGRENEXT::COgreNextGuiPassProvider* provider = context->GetGuiPassProvider();
            ASSERT_TRUE( GUCEF_NULL != provider );
            Ogre::CompositorManager2* compositorManager = Ogre::Root::getSingleton().getCompositorManager2();

            GUCEF::vector< CORE::CString > steps;
            CRecordingOverlay overlay( "overlay", 0, &steps );
            ASSERT_TRUE( context->RegisterOverlay( &overlay ) );
            ASSERT_TRUE( context->RenderFrame() );
            ASSERT_TRUE( 1 == overlay.m_calls );

            // an application that installs its provider over the one of the GUI
            CForeignPassProvider foreign;
            compositorManager->setCompositorPassProvider( &foreign );
            ASSERT_FALSE( provider->IsInstalled() );
            ASSERT_TRUE( context->RenderFrame() );
            ASSERT_TRUE( 1 == overlay.m_calls );
            ASSERT_TRUE( context->RenderFrame() );
            ASSERT_TRUE( 1 == overlay.m_calls );

            // it chains instead: the custom ids that are not the GUI's go to it and the GUI is drawn again
            compositorManager->setCompositorPassProvider( provider );
            provider->SetChained( &foreign );
            ASSERT_TRUE( &foreign == provider->GetChained() );
            ASSERT_TRUE( provider->IsInstalled() );
            ASSERT_TRUE( GUCEF_NULL == provider->addPassDef( Ogre::PASS_CUSTOM, Ogre::IdString( "application_pass" ), GUCEF_NULL, GUCEF_NULL ) );
            ASSERT_TRUE( 1 == foreign.m_definitionRequests );
            ASSERT_TRUE( context->RenderFrame() );
            ASSERT_TRUE( 2 == overlay.m_calls );
            ASSERT_TRUE( 1 == foreign.m_definitionRequests );

            // a provider cannot chain to itself
            provider->SetChained( provider );
            ASSERT_TRUE( GUCEF_NULL == provider->GetChained() );

            context->UnregisterOverlay( &overlay );
            DestroyWindow( window );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( ( CORE::CString( "OgreNextWindowContext " ) + label + ": a GUI pass in a workspace of the application draws the GUI once and the overlay workspace stands aside; the switch of the window turns the overlay workspace off and on" ).C_String() )
        if ( !ready )
            GUCEF_TESTFW_SKIP( reason.C_String() );
        try
        {
            GUI::TWindowContextPtr window = MakeWindow( rendererName, mode, 96, 64 );
            TWindowContext* context = AsContext( window );
            ASSERT_TRUE( GUCEF_NULL != context );
            GUCEF::vector< CORE::CString > steps;
            CRecordingOverlay overlay( "overlay", 0, &steps );
            ASSERT_TRUE( context->RegisterOverlay( &overlay ) );

            {
                CApplicationGuiWorkspace application;
                ASSERT_TRUE( application.Add( *context ) );
                IMAGE::TPixelMapPtr pixels;
                ASSERT_TRUE( context->RenderFrame( &pixels ) );
                ASSERT_TRUE( 1 == overlay.m_calls );
                ASSERT_TRUE( PixelIs( pixels, 48, 32, 255, 0, 0, 3 ) );
                ASSERT_TRUE( GUIDRIVEROGRENEXT::COgreNextGuiPassProvider::GetInstance()->HasExternalPass( context->GetOgreNextWindow()->getTexture() ) );
            }

            // the pass of the application is gone: the overlay workspace draws again
            ASSERT_FALSE( GUIDRIVEROGRENEXT::COgreNextGuiPassProvider::GetInstance()->HasExternalPass( context->GetOgreNextWindow()->getTexture() ) );
            ASSERT_TRUE( context->RenderFrame() );
            ASSERT_TRUE( 2 == overlay.m_calls );

            // the off switch
            ASSERT_TRUE( context->IsGuiOverlayEnabled() );
            context->SetGuiOverlayEnabled( false );
            ASSERT_TRUE( GUCEF_NULL == context->GetOverlayWorkspace() );
            ASSERT_TRUE( context->RenderFrame() );
            ASSERT_TRUE( 2 == overlay.m_calls );
            context->SetGuiOverlayEnabled( true );
            ASSERT_TRUE( GUCEF_NULL != context->GetOverlayWorkspace() );
            ASSERT_TRUE( context->RenderFrame() );
            ASSERT_TRUE( 3 == overlay.m_calls );

            context->UnregisterOverlay( &overlay );
            DestroyWindow( window );

            // the window parameter does the same from the start
            GUI::TWindowContextPtr quietWindow = MakeWindow( rendererName, mode, 64, 48, "0" );
            TWindowContext* quiet = AsContext( quietWindow );
            ASSERT_TRUE( GUCEF_NULL != quiet );
            ASSERT_FALSE( quiet->IsGuiOverlayEnabled() );
            ASSERT_TRUE( GUCEF_NULL == quiet->GetOverlayWorkspace() );
            CRecordingOverlay quietOverlay( "quiet", 0, &steps );
            ASSERT_TRUE( quiet->RegisterOverlay( &quietOverlay ) );
            ASSERT_TRUE( quiet->RenderFrame() );
            ASSERT_TRUE( 0 == quietOverlay.m_calls );
            quiet->UnregisterOverlay( &quietOverlay );
            DestroyWindow( quietWindow );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( ( CORE::CString( "OgreNextWindowContext " ) + label + ": two windows draw their own overlays, and the provider is gone with the last window" ).C_String() )
        if ( !ready )
            GUCEF_TESTFW_SKIP( reason.C_String() );
        try
        {
            GUI::TWindowContextPtr windowA = MakeWindow( rendererName, mode, 96, 64 );
            GUI::TWindowContextPtr windowB = MakeWindow( rendererName, mode, 80, 48 );
            TWindowContext* a = AsContext( windowA );
            TWindowContext* b = AsContext( windowB );
            ASSERT_TRUE( GUCEF_NULL != a && GUCEF_NULL != b );
            ASSERT_TRUE( a->GetGuiPassProvider() == b->GetGuiPassProvider() );
            CRecordingOverlay overlayA( "a", 0, GUCEF_NULL );
            CRecordingOverlay overlayB( "b", 0, GUCEF_NULL );
            ASSERT_TRUE( a->RegisterOverlay( &overlayA ) );
            ASSERT_TRUE( b->RegisterOverlay( &overlayB ) );

            ASSERT_TRUE( a->RenderFrame() );
            ASSERT_TRUE( 1 == overlayA.m_calls && 0 == overlayB.m_calls );
            ASSERT_TRUE( 96 == overlayA.m_width );
            ASSERT_TRUE( b->RenderFrame() );
            ASSERT_TRUE( 1 == overlayA.m_calls && 1 == overlayB.m_calls );
            ASSERT_TRUE( 80 == overlayB.m_width && 48 == overlayB.m_height );

            // the overlays of a window that closes are taken out with it
            DestroyWindow( windowA );
            ASSERT_TRUE( b->RenderFrame() );
            ASSERT_TRUE( 2 == overlayB.m_calls && 1 == overlayA.m_calls );
            ASSERT_TRUE( GUCEF_NULL != GUIDRIVEROGRENEXT::COgreNextGuiPassProvider::GetInstance() );
            b->UnregisterOverlay( &overlayB );
            DestroyWindow( windowB );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    PerformOgreNextGuiMaterialCases( rendererName, label.C_String(), ready, reason.C_String(), WINDOWMODE_OFFSCREEN == mode );
    // effects are GLSL: a render system without GLSL reports them as not available, which the platform tests cover
    #if ( GUCEF_PLATFORM != GUCEF_PLATFORM_MACOS )
    PerformOgreNextGuiEffectsCases( rendererName, label.C_String(), ready, reason.C_String(), WINDOWMODE_OFFSCREEN == mode );
    #endif

    DestroyWindow( primaryWindow );

    GUCEF_TESTFW_TESTCASE( ( CORE::CString( "OgreNextWindowContext " ) + label + ": the provider of the GUI pass is taken out of the compositor manager with the last window" ).C_String() )
        if ( !ready )
            GUCEF_TESTFW_SKIP( reason.C_String() );
        try
        {
            ASSERT_TRUE( GUCEF_NULL == GUIDRIVEROGRENEXT::COgreNextGuiPassProvider::GetInstance() );
            ASSERT_TRUE( GUCEF_NULL == Ogre::Root::getSingleton().getCompositorManager2()->getCompositorPassProvider() );
            ASSERT_FALSE( Ogre::Root::getSingleton().getCompositorManager2()->hasWorkspaceDefinition( "GucefGuiOverlayWorkspace" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // the order of an application at its end: windows, window plugins, Root, render system plugin
    systems.TearDown();

    GUCEF_TESTFW_TESTCASE( ( CORE::CString( "OgreNextWindowContext " ) + label + ": after the shutdown of the application there is no backend, no Root and no provider of the GUI pass" ).C_String() )
        if ( !ready )
            GUCEF_TESTFW_SKIP( reason.C_String() );
        try
        {
            ASSERT_TRUE( GUI::CGuiGlobal::Instance()->GetWindowManager().GetBackend( "OgreNext" ).IsNULL() );
            ASSERT_TRUE( GUCEF_NULL == Ogre::Root::getSingletonPtr() );
            ASSERT_TRUE( GUCEF_NULL == GUIDRIVEROGRENEXT::COgreNextGuiPassProvider::GetInstance() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // a second run of the same systems: the shutdown leaves nothing behind that stops the next start
    CWindowSystems secondRun;
    CORE::CString secondReason;
    const bool secondReady = ready && secondRun.SetUp( rendererName, renderSystemPlugin, mode, secondReason );

    PerformOgreNextGuiMultisampleCase( rendererName, label.C_String(), secondReady, ready ? secondReason.C_String() : reason.C_String(), WINDOWMODE_OFFSCREEN == mode );

    GUCEF_TESTFW_TESTCASE( ( CORE::CString( "OgreNextWindowContext " ) + label + ": the systems start again after a shutdown and draw a frame" ).C_String() )
        if ( !ready )
            GUCEF_TESTFW_SKIP( reason.C_String() );
        try
        {
            ASSERT_TRUE( secondReady );
            GUI::TWindowContextPtr window = MakeWindow( rendererName, mode, 64, 48 );
            TWindowContext* context = AsContext( window );
            ASSERT_TRUE( GUCEF_NULL != context );
            CClearWorkspace clear;
            ASSERT_TRUE( clear.Add( *context, "OgreNextTestSecondRun", Ogre::ColourValue( 0.0f, 0.0f, 1.0f, 1.0f ), true ) );
            IMAGE::TPixelMapPtr pixels;
            ASSERT_TRUE( context->RenderFrame( &pixels ) );
            ASSERT_TRUE( PixelIs( pixels, 10, 10, 0, 0, 255, 3 ) );

            // the application closes what it made, and the window plugins and the Root go with the systems
            clear.Remove();
            DestroyWindow( window );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
    secondRun.TearDown();
}

}

/*-------------------------------------------------------------------------*/

void
PerformOgreNextWindowContextTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "OgreNextWindowContext" );

    const EWindowMode mode = GetWindowMode();
    if ( WINDOWMODE_NONE == mode )
    {
        GUCEF_TESTFW_TESTCASE( "OgreNextWindowContext: windows are made only with GUCEF_TEST_X11_WINDOWS=1 on a display (a server for tests such as Xvfb), or without a display" )
            GUCEF_TESTFW_SKIP( "no window mode: GUCEF_TEST_RENDER_GPU=0, no GUCEF_TEST_X11_WINDOWS=1 or not a Linux or macOS build" );
        GUCEF_TESTFW_TESTCASE_END
        return;
    }

    // one Root per render system: the Root keeps the render system and the interface (GLX or headless EGL) it was made with
    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS )
    TestWindowCases( "Metal", "OgreNextRenderSystem_Metal", mode );
    #else
    TestWindowCases( "OpenGL", "OgreNextRenderSystem_GL3Plus", mode );
    // a run on a driver without indirect draws is about OpenGL only
    if ( GUCEF_NULL == ::getenv( "GUCEF_TEST_OGRENEXT_DRAW_PATH" ) )
        TestWindowCases( "Vulkan", "OgreNextRenderSystem_Vulkan", mode );
    #endif
}

/*-------------------------------------------------------------------------*/

void
PerformOgreNextDrawPathTests( void )
{GUCEF_TRACE;

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )

    // the run that is started below
    if ( GUCEF_NULL != ::getenv( "GUCEF_TEST_OGRENEXT_DRAW_PATH" ) )
        return;

    GUCEF_TESTFW_SUITE_SCOPE( "OgreNextDrawPaths" );

    const char* labels[ 2 ] = { "Draw paths: everything is drawn by a driver without indirect draws",
                                "Draw paths: everything is drawn by a driver without indirect draws and base instances" };
    for ( UInt32 i=0; i<2; ++i )
    {
        GUCEF_TESTFW_TESTCASE( labels[ i ] )
            GUCEF_TESTFW_SKIP_IF( WINDOWMODE_NONE == GetWindowMode(), "no window mode, see the tests of the window context" );
            CORE::CString runLog;
            Int32 exitCode = -1;
            bool ended = false;
            try
            {
                // the other run writes its log and its results into a directory of its own
                TESTFW::CScopedTestDir runDir( "guidriverOgreNext_TestApp_DrawPath" );
                CORE::CProcess::TStringMap environment;
                environment[ "GUCEF_TEST_OGRENEXT_DRAW_PATH" ] = 0 == i ? "1" : "0";
                environment[ "GUCEF_TEST_XML_OUTPUT" ] = CORE::CombinePath( runDir.GetPath(), "results.xml" );
                environment[ "MESA_GL_VERSION_OVERRIDE" ] = 0 == i ? "4.5" : "4.1";
                environment[ "MESA_GLSL_VERSION_OVERRIDE" ] = 0 == i ? "450" : "410";
                environment[ "MESA_EXTENSION_OVERRIDE" ] = 0 == i ? "-GL_ARB_multi_draw_indirect" : "-GL_ARB_multi_draw_indirect -GL_ARB_base_instance";
                CORE::CProcess process;
                if ( process.Launch( "/proc/self/exe", CORE::CProcess::TStringVector(), runDir.GetPath(), environment ) )
                {
                    ended = process.WaitForExit( 300000, exitCode );
                    if ( !ended )
                        process.Terminate( false );
                }
                CORE::LoadTextFileAsString( CORE::CombinePath( runDir.GetPath(), "guidriverOgreNext_TestApp_Log.txt" ), runLog );
            }
            catch ( ... )
            {
                ERRORHERE;
            }
            const Int32 version = runLog.HasSubstr( "GL_VERSION = ", true );
            GUCEF_TESTFW_SKIP_IF( version >= 0 && runLog.HasSubstr( "Mesa", version, true ) < 0, "the OpenGL driver is not Mesa, which can be told to leave out what it has" );
            try
            {
                ASSERT_TRUE( ended );
                ASSERT_TRUE( 0 == exitCode );
                ASSERT_TRUE( runLog.HasSubstr( "the driver of this run has no indirect draws - PASSED", true ) >= 0 );

                // what failed over there
                Int32 failure = runLog.HasSubstr( "ASSERTION FAILED", true );
                for ( UInt32 n=0; n<20 && failure >= 0; ++n )
                {
                    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "In the other run: " << runLog.SubstrFromRange( failure, failure + 200 ) );
                    failure = runLog.HasSubstr( "ASSERTION FAILED", failure + 1, true );
                }
            }
            catch ( ... )
            {
                ERRORHERE;
            }
        GUCEF_TESTFW_TESTCASE_END
    }
    #endif
}

/*-------------------------------------------------------------------------*/
