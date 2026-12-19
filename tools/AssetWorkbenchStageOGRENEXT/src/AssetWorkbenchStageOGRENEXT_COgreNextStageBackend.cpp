/*
 *  AssetWorkbenchStageOGRENEXT: the stage backend of the OgreNext line, cook target "ogrenext"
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
//      INCLUDES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <OgreRoot.h>
#include <OgreException.h>
#include <OgreRenderSystem.h>
#include <OgreRenderSystemCapabilities.h>
#include <Compositor/OgreCompositorWorkspace.h>

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_GUI_CGUIGLOBAL_H
#include "gucefGUI_CGuiGlobal.h"
#define GUCEF_GUI_CGUIGLOBAL_H
#endif /* GUCEF_GUI_CGUIGLOBAL_H ? */

#ifndef GUCEF_GUI_CWINDOWMANAGER_H
#include "gucefGUI_CWindowManager.h"
#define GUCEF_GUI_CWINDOWMANAGER_H
#endif /* GUCEF_GUI_CWINDOWMANAGER_H ? */

#ifndef GUCEF_GUI_CGUIMANAGER_H
#include "gucefGUI_CGUIManager.h"
#define GUCEF_GUI_CGUIMANAGER_H
#endif /* GUCEF_GUI_CGUIMANAGER_H ? */

#include "pluginglueOGRENEXT_COgreNextHlmsSetup.h"
#include "pluginglueOGRENEXT_COgreNextRenderContextScope.h"

#include "guidriverOgreNext_COgreNextWindowContext.h"
#include "guidriverImGuiOgreNext_CImGuiOgreNextRenderContext.h"

#include "AssetWorkbenchStageOGRENEXT_COgreNextWorkbenchStage.h"

#include "AssetWorkbenchStageOGRENEXT_COgreNextStageBackend.h"
#include "AssetWorkbenchStageOGRENEXT_COgreNextStagePreparedModel.h"
#include "AssetWorkbenchStageOGRENEXT_COgreNextStageCaptureTarget.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCHSTAGEOGRENEXT {

using namespace ASSETWORKBENCH;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                    //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** Whether the environment variable is set to a value that says no: "0", "false", "no" or "off" */
bool
IsSwitchedOff( const char* name )
{GUCEF_TRACE;

    const CORE::CString value = CORE::GetEnv( name );
    return !value.IsNULLOrEmpty() && !CORE::StringToBool( value, true );
}

}

/*-------------------------------------------------------------------------*/

const CORE::CString COgreNextStageBackend::CookTarget = "ogrenext";
const CORE::CString COgreNextStageBackend::WindowBackendName = "OgreNext";
const CORE::CString COgreNextStageBackend::GuiDriverName = "ImGuiOgreNext";
const char* const COgreNextStageBackend::SceneFilesSwitch = "GUCEF_ASSETWORKBENCH_OGRENEXT_SCENES";
const char* const COgreNextStageBackend::MaterialPreviewSwitch = "GUCEF_ASSETWORKBENCH_OGRENEXT_MATERIALS";
const char* const COgreNextStageBackend::ShadowsSwitch = "GUCEF_ASSETWORKBENCH_OGRENEXT_SHADOWS";

/*-------------------------------------------------------------------------*/

COgreNextStageBackend::COgreNextStageBackend( void )
    : CIWorkbenchStageBackend()
    , m_stages()
    , m_adapters()
    , m_queuedWorkspaces()
    , m_frameWindow( GUCEF_NULL )
    , m_inFrame( false )
    , m_capabilities()
    , m_resourceLocations()
    , m_imageDecoder()
{GUCEF_TRACE;

    // the stage divides its surface in views, shows orthographic views and a picture behind the content
    m_capabilities.Set( CStageCapabilities::CAPABILITY_MULTIVIEW, true );
    m_capabilities.Set( CStageCapabilities::CAPABILITY_ORTHOGRAPHIC, true );
    m_capabilities.Set( CStageCapabilities::CAPABILITY_BACKGROUNDIMAGE, true );
    m_capabilities.Set( CStageCapabilities::CAPABILITY_POSEEDITING, true );
    m_capabilities.Set( CStageCapabilities::CAPABILITY_SKINWEIGHTDISPLAY, true );
    // scenes of the SceneFormat, the material preview and the shadows are on; the variables switch them off
    m_capabilities.Set( CStageCapabilities::CAPABILITY_SCENEFILES, !IsSwitchedOff( SceneFilesSwitch ) );
    m_capabilities.Set( CStageCapabilities::CAPABILITY_MATERIALPREVIEW, !IsSwitchedOff( MaterialPreviewSwitch ) );
    m_capabilities.Set( CStageCapabilities::CAPABILITY_SHADOWS, !IsSwitchedOff( ShadowsSwitch ) );
}

/*-------------------------------------------------------------------------*/

COgreNextStageBackend::~COgreNextStageBackend()
{GUCEF_TRACE;

    TStageSet::iterator s = m_stages.begin();
    while ( s != m_stages.end() )
    {
        delete *s;
        ++s;
    }
    m_stages.clear();

    Ogre::Root* root = Ogre::Root::getSingletonPtr();
    TAdapterMap::iterator a = m_adapters.begin();
    while ( a != m_adapters.end() )
    {
        if ( GUCEF_NULL != root )
            root->removeFrameListener( a->second );
        delete a->second;
        ++a;
    }
    m_adapters.clear();
}

/*-------------------------------------------------------------------------*/

CORE::CString
COgreNextStageBackend::GetCookTarget( void ) const
{GUCEF_TRACE;

    return CookTarget;
}

/*-------------------------------------------------------------------------*/

CORE::CString
COgreNextStageBackend::GetDisplayName( void ) const
{GUCEF_TRACE;

    return "Ogre-Next";
}

/*-------------------------------------------------------------------------*/

bool
COgreNextStageBackend::CheckUsable( EStageUse use, CORE::CString& problem ) const
{GUCEF_TRACE;

    problem.Clear();
    Ogre::Root* root = Ogre::Root::getSingletonPtr();

    if ( STAGEUSE_CAPTURES == use && GUCEF_NULL != root && GUCEF_NULL != root->getRenderSystem() )
        return true;

    GUI::CGuiGlobal* gui = GUI::CGuiGlobal::Instance();
    if ( GUCEF_NULL == gui || gui->GetWindowManager().GetBackend( WindowBackendName ).IsNULL() )
    {
        problem = "the window backend " + WindowBackendName + " is not registered (is the plugin guidriverOgreNext loaded?)";
        return false;
    }
    if ( STAGEUSE_WINDOWS == use && GUCEF_NULL == gui->GetGuiManager().GetGuiDriver( GuiDriverName ) )
    {
        problem = "the GUI driver " + GuiDriverName + " is not registered (is the plugin guidriverImGuiOgreNext loaded?)";
        return false;
    }
    if ( GUCEF_NULL == root )
    {
        problem = "OgreNext has no Root (is the OgreNext support library loaded?)";
        return false;
    }
    if ( root->getAvailableRenderers().empty() )
    {
        problem = "OgreNext has no render system (is a plugin OgreNextRenderSystem_* loaded?)";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextStageBackend::CheckDataFiles( CORE::CString& problem ) const
{GUCEF_TRACE;

    problem.Clear();
    return CheckModuleData( PLUGINGLUE::OGRENEXT::COgreNextHlmsSetup::ModuleMain, problem ) &&
           CheckModuleData( PLUGINGLUE::OGRENEXT::COgreNextHlmsSetup::ModuleHlmsPbs, problem ) &&
           CheckModuleData( PLUGINGLUE::OGRENEXT::COgreNextHlmsSetup::ModuleHlmsUnlit, problem );
}

/*-------------------------------------------------------------------------*/

CORE::CString
COgreNextStageBackend::GetWindowBackendName( void ) const
{GUCEF_TRACE;

    return WindowBackendName;
}

/*-------------------------------------------------------------------------*/

CORE::CString
COgreNextStageBackend::GetGuiDriverName( void ) const
{GUCEF_TRACE;

    return GuiDriverName;
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageBackend::GetOffscreenWindowParameters( CORE::CValueList& params ) const
{GUCEF_TRACE;

    params.DeleteAll();
    params.Set( GUIDRIVEROGRENEXT::COgreNextWindowContext::PlatformBackendParameterName, GUIDRIVEROGRENEXT::COgreNextWindowContext::OffscreenPlatformBackend );
}

/*-------------------------------------------------------------------------*/

CORE::CString
COgreNextStageBackend::GetActiveRendererName( void ) const
{GUCEF_TRACE;

    Ogre::Root* root = Ogre::Root::getSingletonPtr();
    if ( GUCEF_NULL == root || GUCEF_NULL == root->getRenderSystem() )
        return CORE::CString::Empty;
    return CORE::CString( root->getRenderSystem()->getName() );
}

/*-------------------------------------------------------------------------*/

const CStageCapabilities&
COgreNextStageBackend::GetCapabilities( void ) const
{GUCEF_TRACE;

    return m_capabilities;
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageBackend::GetDirectModelExtensions( CORE::CString::StringSet& extensions ) const
{GUCEF_TRACE;

    extensions.clear();
    extensions.insert( "mesh" );
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageBackend::GetDirectSceneExtensions( CORE::CString::StringSet& extensions ) const
{GUCEF_TRACE;

    extensions.clear();
    extensions.insert( "json" );
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageBackend::GetMaterialExtensions( CORE::CString::StringSet& extensions ) const
{GUCEF_TRACE;

    extensions.clear();
    extensions.insert( "material.json" );
}

/*-------------------------------------------------------------------------*/

CIWorkbenchStage*
COgreNextStageBackend::CreateStage( const CORE::CString& name )
{GUCEF_TRACE;

    COgreNextWorkbenchStage* stage = GUCEF_NEW COgreNextWorkbenchStage( *this, name );
    m_stages.insert( stage );
    return stage;
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageBackend::DestroyStage( CIWorkbenchStage* stage )
{GUCEF_TRACE;

    if ( GUCEF_NULL == stage )
        return;
    TStageSet::iterator found = m_stages.find( stage );
    if ( m_stages.end() == found )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextStageBackend: A stage is given back that this backend did not make" );
        return;
    }
    m_stages.erase( found );
    delete stage;
}

/*-------------------------------------------------------------------------*/

CIStageResourceLocations&
COgreNextStageBackend::GetResourceLocations( void )
{GUCEF_TRACE;

    return m_resourceLocations;
}

/*-------------------------------------------------------------------------*/

CIStageImageDecoder&
COgreNextStageBackend::GetImageDecoder( void )
{GUCEF_TRACE;

    return m_imageDecoder;
}

/*-------------------------------------------------------------------------*/

CIStagePreparedModel*
COgreNextStageBackend::PrepareModel( const CORE::CString& group, const CORE::CString& name, const CAssetLoadControl* control )
{GUCEF_TRACE;

    return COgreNextStagePreparedModel::Prepare( group, name, control );
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageBackend::DiscardPrepared( CIStagePreparedModel* prepared )
{GUCEF_TRACE;

    if ( GUCEF_NULL == prepared )
        return;
    COgreNextStagePreparedModel* ogrePrepared = dynamic_cast< COgreNextStagePreparedModel* >( prepared );
    if ( GUCEF_NULL == ogrePrepared )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextStageBackend: A prepared model is given back that this backend did not make" );
        return;
    }
    ogrePrepared->Release();
    GUCEF_DELETE ogrePrepared;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextStageBackend::BindStageToSurface( GUI::CDrawSurface& surface, CIWorkbenchStage& stage, const GUI::CRect& area )
{GUCEF_TRACE;

    COgreNextWorkbenchStage* ogreNextStage = dynamic_cast< COgreNextWorkbenchStage* >( &stage );
    if ( GUCEF_NULL == ogreNextStage )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextStageBackend: The stage " << stage.GetName() << " is not a stage of this line and is not bound to a surface" );
        return false;
    }
    if ( GUCEF_NULL == ogreNextStage->GetRenderTexture() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextStageBackend: The stage " << stage.GetName() << " has no render texture and is not bound to a surface" );
        return false;
    }
    return GUIDRIVERIMGUIOGRENEXT::CImGuiOgreNextRenderContext::SetOgreNextTexture( surface, ogreNextStage->GetRenderTexture(), area );
}

/*-------------------------------------------------------------------------*/

bool
COgreNextStageBackend::UnbindSurface( GUI::CDrawSurface& surface )
{GUCEF_TRACE;

    return GUIDRIVERIMGUIOGRENEXT::CImGuiOgreNextRenderContext::ClearOgreNextTexture( surface );
}

/*-------------------------------------------------------------------------*/

bool
COgreNextStageBackend::DrawFrame( GUI::TWindowContextPtr window, CIStageFrameCallback& callback )
{GUCEF_TRACE;

    PLUGINGLUE::OGRENEXT::COgreNextRenderContextScope contextScope;

    Ogre::Root* root = Ogre::Root::getSingletonPtr();
    if ( GUCEF_NULL == root || GUCEF_NULL == root->getRenderSystem() )
        return false;
    if ( m_inFrame )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextStageBackend: A frame is drawn while another one of this backend is under way" );
        return false;
    }

    GUIDRIVEROGRENEXT::COgreNextWindowContext* ogreWindow = GUCEF_NULL;
    if ( !window.IsNULL() )
    {
        if ( GUIDRIVEROGRENEXT::COgreNextWindowContext::ClassTypeName != window->GetClassTypeName() )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextStageBackend: The frame cannot be drawn: the window " << window->GetName() << " is not an OgreNext window" );
            return false;
        }
        ogreWindow = static_cast< GUIDRIVEROGRENEXT::COgreNextWindowContext* >( window.GetPointerAlways() );
    }

    COgreNextFrameCallbackAdapter adapter( callback );
    root->addFrameListener( &adapter );
    m_frameWindow = ogreWindow;
    m_inFrame = true;
    bool framed = false;
    try
    {
        framed = GUCEF_NULL != ogreWindow ? ogreWindow->RenderFrame() : root->renderOneFrame();
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextStageBackend: The frame cannot be drawn: " << e.getFullDescription() );
    }
    root->removeFrameListener( &adapter );
    EndFrame();
    return framed;
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageBackend::EndFrame( void )
{GUCEF_TRACE;

    for ( size_t i=0; i<m_queuedWorkspaces.size(); ++i )
    {
        if ( GUCEF_NULL != m_frameWindow )
            m_frameWindow->RemoveFrameWorkspace( m_queuedWorkspaces[ i ] );
        else
            m_queuedWorkspaces[ i ]->setEnabled( false );
    }
    m_queuedWorkspaces.clear();
    m_frameWindow = GUCEF_NULL;
    m_inFrame = false;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextStageBackend::QueueWorkspaceForFrame( Ogre::CompositorWorkspace& workspace )
{GUCEF_TRACE;

    if ( !m_inFrame )
        return false;
    for ( size_t i=0; i<m_queuedWorkspaces.size(); ++i )
    {
        if ( m_queuedWorkspaces[ i ] == &workspace )
            return true;
    }
    if ( GUCEF_NULL != m_frameWindow )
        m_frameWindow->AddFrameWorkspace( &workspace );
    else
        workspace.setEnabled( true );
    m_queuedWorkspaces.push_back( &workspace );
    return true;
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageBackend::ForgetWorkspace( Ogre::CompositorWorkspace& workspace )
{GUCEF_TRACE;

    for ( TWorkspaceVector::iterator i=m_queuedWorkspaces.begin(); i!=m_queuedWorkspaces.end(); ++i )
    {
        if ( *i == &workspace )
        {
            m_queuedWorkspaces.erase( i );
            break;
        }
    }
    if ( GUCEF_NULL != m_frameWindow )
        m_frameWindow->RemoveFrameWorkspace( &workspace );
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageBackend::AddFrameCallback( CIStageFrameCallback* callback )
{GUCEF_TRACE;

    Ogre::Root* root = Ogre::Root::getSingletonPtr();
    if ( GUCEF_NULL == callback || GUCEF_NULL == root || m_adapters.end() != m_adapters.find( callback ) )
        return;
    COgreNextFrameCallbackAdapter* adapter = GUCEF_NEW COgreNextFrameCallbackAdapter( *callback );
    m_adapters[ callback ] = adapter;
    root->addFrameListener( adapter );
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageBackend::RemoveFrameCallback( CIStageFrameCallback* callback )
{GUCEF_TRACE;

    TAdapterMap::iterator found = m_adapters.find( callback );
    if ( m_adapters.end() == found )
        return;
    Ogre::Root* root = Ogre::Root::getSingletonPtr();
    if ( GUCEF_NULL != root )
        root->removeFrameListener( found->second );
    delete found->second;
    m_adapters.erase( found );
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextStageBackend::ProbeMaxRenderTile( UInt32 wanted )
{GUCEF_TRACE;

    Ogre::Root* root = Ogre::Root::getSingletonPtr();
    if ( GUCEF_NULL == root || GUCEF_NULL == root->getRenderSystem() || GUCEF_NULL == root->getRenderSystem()->getCapabilities() )
        return wanted;
    const UInt32 largest = root->getRenderSystem()->getCapabilities()->getMaximumResolution2D();
    const UInt32 limited = largest > 0 && largest < wanted ? largest : wanted;
    return COgreNextStageCaptureTarget::ProbeMaxTileSize( limited );
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageBackend::SetShadowTextureFormat( EStageShadowTextureFormat format )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
COgreNextStageBackend::SetShadowCasterDepthBias( Float32 constantBias, Float32 slopeScaleBias )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CIStageEffectsFeature*
COgreNextStageBackend::GetEffectsFeature( void )
{GUCEF_TRACE;

    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCHSTAGEOGRENEXT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
