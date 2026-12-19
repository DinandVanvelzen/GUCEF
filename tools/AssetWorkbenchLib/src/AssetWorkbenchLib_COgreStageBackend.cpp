/*
 *  AssetWorkbenchLib: the stage backend of the Ogre 1.x line, cook target "ogre"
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

#include <Ogre.h>
#include <OgreCodec.h>
#include <OgreImageCodec.h>
#include <OgreFrameListener.h>

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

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

#ifndef GUIDRIVEROGRE_COGREWINDOWCONTEXT_H
#include "guidriverOgre_COgreWindowContext.h"
#define GUIDRIVEROGRE_COGREWINDOWCONTEXT_H
#endif /* GUIDRIVEROGRE_COGREWINDOWCONTEXT_H ? */

#ifndef GUIDRIVERIMGUIOGRE_CIMGUIOGRERENDERCONTEXT_H
#include "guidriverImGuiOgre_CImGuiOgreRenderContext.h"
#define GUIDRIVERIMGUIOGRE_CIMGUIOGRERENDERCONTEXT_H
#endif /* GUIDRIVERIMGUIOGRE_CIMGUIOGRERENDERCONTEXT_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHSTAGE_H
#include "AssetWorkbenchLib_CWorkbenchStage.h"
#define ASSETWORKBENCHLIB_CWORKBENCHSTAGE_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHSTAGE_H ? */

#ifndef ASSETWORKBENCHLIB_CSTAGECAPTURETARGET_H
#include "AssetWorkbenchLib_CStageCaptureTarget.h"
#define ASSETWORKBENCHLIB_CSTAGECAPTURETARGET_H
#endif /* ASSETWORKBENCHLIB_CSTAGECAPTURETARGET_H ? */

#ifndef ASSETWORKBENCHLIB_COGRESTAGEPREPAREDMODEL_H
#include "AssetWorkbenchLib_COgreStagePreparedModel.h"
#define ASSETWORKBENCHLIB_COGRESTAGEPREPAREDMODEL_H
#endif /* ASSETWORKBENCHLIB_COGRESTAGEPREPAREDMODEL_H ? */

#include "AssetWorkbenchLib_COgreStageBackend.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Tells a CIStageFrameCallback at the start of the frames of the Root that it is added to */
class COgreFrameCallbackAdapter : public Ogre::FrameListener
{
    public:

    explicit COgreFrameCallbackAdapter( CIStageFrameCallback& callback ) : m_callback( callback ) {}

    virtual bool frameStarted( const Ogre::FrameEvent& evt ) GUCEF_VIRTUAL_OVERRIDE
    {
        m_callback.OnStageFrameStarted( evt.timeSinceLastFrame );
        return true;
    }

    private:

    CIStageFrameCallback& m_callback;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString COgreStageBackend::CookTarget = "ogre";
const CORE::CString COgreStageBackend::WindowBackendName = "Ogre";
const CORE::CString COgreStageBackend::GuiDriverName = "ImGuiOgre";

/*-------------------------------------------------------------------------*/

COgreStageBackend::COgreStageBackend( void )
    : CIWorkbenchStageBackend()
    , m_capabilities()
    , m_resourceLocations()
    , m_imageDecoder()
    , m_adapters()
{GUCEF_TRACE;

    m_capabilities.SetAll();
}

/*-------------------------------------------------------------------------*/

COgreStageBackend::~COgreStageBackend()
{GUCEF_TRACE;

    Ogre::Root* root = Ogre::Root::getSingletonPtr();
    for ( TAdapterMap::iterator i = m_adapters.begin(); i != m_adapters.end(); ++i )
    {
        if ( GUCEF_NULL != root )
            root->removeFrameListener( i->second );
        GUCEF_DELETE i->second;
    }
    m_adapters.clear();
}

/*-------------------------------------------------------------------------*/

CORE::CString
COgreStageBackend::GetCookTarget( void ) const
{GUCEF_TRACE;

    return CookTarget;
}

/*-------------------------------------------------------------------------*/

CORE::CString
COgreStageBackend::GetDisplayName( void ) const
{GUCEF_TRACE;

    return "Ogre";
}

/*-------------------------------------------------------------------------*/

bool
COgreStageBackend::CheckUsable( EStageUse use, CORE::CString& problem ) const
{GUCEF_TRACE;

    problem.Clear();
    Ogre::Root* root = Ogre::Root::getSingletonPtr();

    if ( STAGEUSE_CAPTURES == use && GUCEF_NULL != root && GUCEF_NULL != root->getRenderSystem() )
        return true;

    GUI::CGuiGlobal* gui = GUI::CGuiGlobal::Instance();
    if ( GUCEF_NULL == gui || gui->GetWindowManager().GetBackend( WindowBackendName ).IsNULL() )
    {
        problem = "the window backend " + WindowBackendName + " is not registered (is the plugin guidriverOgre loaded?)";
        return false;
    }
    if ( STAGEUSE_WINDOWS == use && GUCEF_NULL == gui->GetGuiManager().GetGuiDriver( GuiDriverName ) )
    {
        problem = "the GUI driver " + GuiDriverName + " is not registered (is the plugin guidriverImGuiOgre loaded?)";
        return false;
    }
    if ( GUCEF_NULL == root )
    {
        problem = "Ogre has no Root (is the Ogre support library loaded?)";
        return false;
    }
    if ( root->getAvailableRenderers().empty() )
    {
        problem = "Ogre has no render system (is a plugin OgreRenderSystem_* loaded?)";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
COgreStageBackend::GetWindowBackendName( void ) const
{GUCEF_TRACE;

    return WindowBackendName;
}

/*-------------------------------------------------------------------------*/

CORE::CString
COgreStageBackend::GetGuiDriverName( void ) const
{GUCEF_TRACE;

    return GuiDriverName;
}

/*-------------------------------------------------------------------------*/

void
COgreStageBackend::GetOffscreenWindowParameters( CORE::CValueList& params ) const
{GUCEF_TRACE;

    params.Set( GUIDRIVEROGRE::COgreWindowContext::PlatformBackendParameterName, GUIDRIVEROGRE::COgreWindowContext::OffscreenPlatformBackend );
}

/*-------------------------------------------------------------------------*/

CORE::CString
COgreStageBackend::GetActiveRendererName( void ) const
{GUCEF_TRACE;

    Ogre::Root* root = Ogre::Root::getSingletonPtr();
    if ( GUCEF_NULL == root || GUCEF_NULL == root->getRenderSystem() )
        return CORE::CString::Empty;
    return CORE::CString( root->getRenderSystem()->getName() );
}

/*-------------------------------------------------------------------------*/

const CStageCapabilities&
COgreStageBackend::GetCapabilities( void ) const
{GUCEF_TRACE;

    return m_capabilities;
}

/*-------------------------------------------------------------------------*/

void
COgreStageBackend::GetDirectModelExtensions( CORE::CString::StringSet& extensions ) const
{GUCEF_TRACE;

    extensions.clear();
    extensions.insert( "mesh" );
    if ( GUCEF_NULL == Ogre::Root::getSingletonPtr() )
        return;

    // the codecs that are not picture codecs read models: the importers of the Assimp codec plugin
    Ogre::StringVector codecs = Ogre::Codec::getExtensions();
    for ( size_t i=0; i<codecs.size(); ++i )
    {
        Ogre::Codec* codec = Ogre::Codec::getCodec( codecs[ i ] );
        if ( GUCEF_NULL != codec && GUCEF_NULL == dynamic_cast< Ogre::ImageCodec* >( codec ) )
            extensions.insert( CORE::CString( codecs[ i ] ).Lowercase() );
    }
}

/*-------------------------------------------------------------------------*/

void
COgreStageBackend::GetDirectSceneExtensions( CORE::CString::StringSet& extensions ) const
{GUCEF_TRACE;

    extensions.clear();
    extensions.insert( "scene" );
}

/*-------------------------------------------------------------------------*/

void
COgreStageBackend::GetMaterialExtensions( CORE::CString::StringSet& extensions ) const
{GUCEF_TRACE;

    extensions.clear();
    extensions.insert( "material" );
}

/*-------------------------------------------------------------------------*/

CIWorkbenchStage*
COgreStageBackend::CreateStage( const CORE::CString& name )
{GUCEF_TRACE;

    return GUCEF_NEW CWorkbenchStage( name );
}

/*-------------------------------------------------------------------------*/

void
COgreStageBackend::DestroyStage( CIWorkbenchStage* stage )
{GUCEF_TRACE;

    GUCEF_DELETE stage;
}

/*-------------------------------------------------------------------------*/

CIStageResourceLocations&
COgreStageBackend::GetResourceLocations( void )
{GUCEF_TRACE;

    return m_resourceLocations;
}

/*-------------------------------------------------------------------------*/

CIStageImageDecoder&
COgreStageBackend::GetImageDecoder( void )
{GUCEF_TRACE;

    return m_imageDecoder;
}

/*-------------------------------------------------------------------------*/

CIStagePreparedModel*
COgreStageBackend::PrepareModel( const CORE::CString& group, const CORE::CString& name, const CAssetLoadControl* control )
{GUCEF_TRACE;

    return COgreStagePreparedModel::Prepare( group, name, control );
}

/*-------------------------------------------------------------------------*/

void
COgreStageBackend::DiscardPrepared( CIStagePreparedModel* prepared )
{GUCEF_TRACE;

    COgreStagePreparedModel* ogrePrepared = dynamic_cast< COgreStagePreparedModel* >( prepared );
    if ( GUCEF_NULL != ogrePrepared )
        ogrePrepared->Release();
    else
    if ( GUCEF_NULL != prepared )
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreStageBackend: A prepared model of another line is let go of without being released" );
    GUCEF_DELETE prepared;
}

/*-------------------------------------------------------------------------*/

bool
COgreStageBackend::BindStageToSurface( GUI::CDrawSurface& surface, CIWorkbenchStage& stage, const GUI::CRect& area )
{GUCEF_TRACE;

    CWorkbenchStage* ogreStage = dynamic_cast< CWorkbenchStage* >( &stage );
    if ( GUCEF_NULL == ogreStage )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreStageBackend: The stage " << stage.GetName() << " is not a stage of this line and is not bound to a surface" );
        return false;
    }
    return GUIDRIVERIMGUIOGRE::CImGuiOgreRenderContext::SetOgreTexture( surface, ogreStage->GetRenderTexture(), area );
}

/*-------------------------------------------------------------------------*/

bool
COgreStageBackend::UnbindSurface( GUI::CDrawSurface& surface )
{GUCEF_TRACE;

    return GUIDRIVERIMGUIOGRE::CImGuiOgreRenderContext::ClearOgreTexture( surface );
}

/*-------------------------------------------------------------------------*/

bool
COgreStageBackend::DrawFrame( GUI::TWindowContextPtr window, CIStageFrameCallback& callback )
{GUCEF_TRACE;

    if ( GUCEF_NULL == Ogre::Root::getSingletonPtr() )
        return false;
    GUIDRIVEROGRE::COgreWindowContext* ogreWindow = GUCEF_NULL;
    if ( !window.IsNULL() )
    {
        if ( GUIDRIVEROGRE::COgreWindowContext::ClassTypeName != window->GetClassTypeName() )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreStageBackend: The frame cannot be drawn: the window " << window->GetName() << " is not an Ogre window" );
            return false;
        }
        ogreWindow = static_cast< GUIDRIVEROGRE::COgreWindowContext* >( window.GetPointerAlways() );
    }

    Ogre::Root& root = Ogre::Root::getSingleton();
    COgreFrameCallbackAdapter adapter( callback );
    root.addFrameListener( &adapter );
    bool framed = false;
    try
    {
        framed = GUCEF_NULL != ogreWindow ? ogreWindow->RenderFrame() : root.renderOneFrame();
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreStageBackend: The frame cannot be drawn: " << e.getFullDescription() );
    }
    root.removeFrameListener( &adapter );
    return framed;
}

/*-------------------------------------------------------------------------*/

bool
COgreStageBackend::CaptureWindowFrame( GUI::TWindowContextPtr window, IMAGE::TPixelMapPtr& pixels )
{GUCEF_TRACE;

    pixels.Unlink();
    if ( window.IsNULL() || GUIDRIVEROGRE::COgreWindowContext::ClassTypeName != window->GetClassTypeName() )
        return false;
    GUIDRIVEROGRE::COgreWindowContext* ogreWindow = static_cast< GUIDRIVEROGRE::COgreWindowContext* >( window.GetPointerAlways() );
    return ogreWindow->RenderFrame( &pixels ) && !pixels.IsNULL();
}

/*-------------------------------------------------------------------------*/

void
COgreStageBackend::AddFrameCallback( CIStageFrameCallback* callback )
{GUCEF_TRACE;

    Ogre::Root* root = Ogre::Root::getSingletonPtr();
    if ( GUCEF_NULL == callback || GUCEF_NULL == root || m_adapters.end() != m_adapters.find( callback ) )
        return;
    COgreFrameCallbackAdapter* adapter = GUCEF_NEW COgreFrameCallbackAdapter( *callback );
    m_adapters[ callback ] = adapter;
    root->addFrameListener( adapter );
}

/*-------------------------------------------------------------------------*/

void
COgreStageBackend::RemoveFrameCallback( CIStageFrameCallback* callback )
{GUCEF_TRACE;

    TAdapterMap::iterator found = m_adapters.find( callback );
    if ( m_adapters.end() == found )
        return;
    Ogre::Root* root = Ogre::Root::getSingletonPtr();
    if ( GUCEF_NULL != root )
        root->removeFrameListener( found->second );
    GUCEF_DELETE found->second;
    m_adapters.erase( found );
}

/*-------------------------------------------------------------------------*/

UInt32
COgreStageBackend::ProbeMaxRenderTile( UInt32 wanted )
{GUCEF_TRACE;

    return CStageCaptureTarget::ProbeMaxTileSize( wanted );
}

/*-------------------------------------------------------------------------*/

void
COgreStageBackend::SetShadowTextureFormat( EStageShadowTextureFormat format )
{GUCEF_TRACE;

    switch ( format )
    {
        case STAGESHADOWFORMAT_DEPTH32F:    CWorkbenchStage::SetShadowTextureFormat( Ogre::PF_DEPTH32F ); break;
        case STAGESHADOWFORMAT_FLOAT32_R:   CWorkbenchStage::SetShadowTextureFormat( Ogre::PF_FLOAT32_R ); break;
        case STAGESHADOWFORMAT_FLOAT16_R:   CWorkbenchStage::SetShadowTextureFormat( Ogre::PF_FLOAT16_R ); break;
        default:                            CWorkbenchStage::SetShadowTextureFormat( Ogre::PF_DEPTH16 ); break;
    }
}

/*-------------------------------------------------------------------------*/

void
COgreStageBackend::SetShadowCasterDepthBias( Float32 constantBias, Float32 slopeScaleBias )
{GUCEF_TRACE;

    CWorkbenchStage::SetShadowCasterDepthBias( constantBias, slopeScaleBias );
}

/*-------------------------------------------------------------------------*/

CIStageEffectsFeature*
COgreStageBackend::GetEffectsFeature( void )
{GUCEF_TRACE;

    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
