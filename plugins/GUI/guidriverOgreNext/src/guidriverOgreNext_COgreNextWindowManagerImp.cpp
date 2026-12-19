/*
 *  guidriverOgreNext: gucefGUI window backend that gives OgreNext windows on the platform windows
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_GUI_CVIDEOSETTINGS_H
#include "gucefGUI_CVideoSettings.h"
#define GUCEF_GUI_CVIDEOSETTINGS_H
#endif /* GUCEF_GUI_CVIDEOSETTINGS_H ? */

#ifndef GUIDRIVEROGRENEXT_COGRENEXTPLATFORMWINDOWSUPPORT_H
#include "guidriverOgreNext_COgreNextPlatformWindowSupport.h"
#define GUIDRIVEROGRENEXT_COGRENEXTPLATFORMWINDOWSUPPORT_H
#endif /* GUIDRIVEROGRENEXT_COGRENEXTPLATFORMWINDOWSUPPORT_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGLOBAL_H
#include "pluginglueOGRENEXT_COgreNextGlobal.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGLOBAL_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGLOBAL_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTROOTSETUP_H
#include "pluginglueOGRENEXT_COgreNextRootSetup.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTROOTSETUP_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTROOTSETUP_H ? */

#ifndef GUIDRIVEROGRENEXT_COGRENEXTWINDOWCONTEXT_H
#include "guidriverOgreNext_COgreNextWindowContext.h"
#define GUIDRIVEROGRENEXT_COGRENEXTWINDOWCONTEXT_H
#endif /* GUIDRIVEROGRENEXT_COGRENEXTWINDOWCONTEXT_H ? */

#include "guidriverOgreNext_COgreNextWindowManagerImp.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUIDRIVEROGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString COgreNextWindowManagerImp::BackendName = "OgreNext";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

COgreNextWindowManagerImp::COgreNextWindowManagerImp( void )
    : GUI::CWindowManagerBackend()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COgreNextWindowManagerImp::~COgreNextWindowManagerImp()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

GUI::TWindowContextPtr
COgreNextWindowManagerImp::CreateWindowContext( const GUI::CString& title ,
                                                const GUI::UInt32 width   ,
                                                const GUI::UInt32 height  ,
                                                const bool fullscreen     )
{GUCEF_TRACE;

    GUI::CVideoSettings videoSettings;
    videoSettings.SetFullscreenState( fullscreen );
    videoSettings.SetResolution( width, height, 32 );
    return CreateWindowContext( title, videoSettings, GUCEF_NULL );
}

/*-------------------------------------------------------------------------*/

GUI::TWindowContextPtr
COgreNextWindowManagerImp::CreateWindowContext( const GUI::CString& title           ,
                                                const GUI::CVideoSettings& settings ,
                                                const CORE::CValueList* params      )
{GUCEF_TRACE;

    if ( !IsRequestedGraphicsApiSupported( BackendName, params ) )
        return GUI::TWindowContextPtr();

    // the requests the backend cannot serve are refused before anything is made, with the reason in the log
    const CORE::CString platformBackend = COgreNextPlatformWindowSupport::SelectPlatformBackend( params, COgreNextPlatformWindowSupport::GetDefaultPlatformBackend() );
    CORE::CString reason;
    if ( !COgreNextPlatformWindowSupport::IsPlatformBackendSupported( platformBackend, reason ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextWindowManagerImp: No window \"" << title << "\" made on the platform backend \"" << platformBackend << "\": " << reason );
        return GUI::TWindowContextPtr();
    }

    const CORE::CString renderer = settings.GetWindowRenderer();
    if ( !renderer.IsNULLOrEmpty() )
    {
        const COgreNextPlatformWindowSupport::ERenderSystemKind renderSystem = COgreNextPlatformWindowSupport::GetRenderSystemKind( renderer );
        if ( !COgreNextPlatformWindowSupport::IsRenderSystemSupported( platformBackend, renderSystem, reason ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextWindowManagerImp: No window \"" << title << "\" made with the renderer \"" << renderer << "\" on the platform backend \"" << platformBackend << "\": " << reason );
            return GUI::TWindowContextPtr();
        }
    }

    TOgreNextWindowContextPtr windowContext( GUCEF_NEW COgreNextWindowContext() );
    if ( windowContext->Initialize( title, settings, params ) )
        return windowContext;
    return GUI::TWindowContextPtr();
}

/*-------------------------------------------------------------------------*/

GUI::TWindowContextPtr
COgreNextWindowManagerImp::CreateWindowContext( const GUI::CString& title      ,
                                                const GUI::UInt32 width        ,
                                                const GUI::UInt32 height       ,
                                                const bool fullscreen          ,
                                                const CORE::CValueList& params )
{GUCEF_TRACE;

    GUI::CVideoSettings videoSettings;
    videoSettings.SetFullscreenState( fullscreen );
    videoSettings.SetResolution( width, height, 32 );
    return CreateWindowContext( title, videoSettings, &params );
}

/*-------------------------------------------------------------------------*/

void
COgreNextWindowManagerImp::DestroyWindowContext( GUI::TWindowContextPtr& windowContext )
{GUCEF_TRACE;

    if ( windowContext.IsNULL() || COgreNextWindowContext::ClassTypeName != windowContext->GetClassTypeName() )
        return;
    static_cast< COgreNextWindowContext* >( windowContext.GetPointerAlways() )->Shutdown();
}

/*-------------------------------------------------------------------------*/

bool
COgreNextWindowManagerImp::ApplyVideoSettings( GUI::TWindowContextPtr& windowContext ,
                                               const GUI::CVideoSettings& settings   )
{GUCEF_TRACE;

    if ( windowContext.IsNULL() || COgreNextWindowContext::ClassTypeName != windowContext->GetClassTypeName() )
        return false;
    return static_cast< COgreNextWindowContext* >( windowContext.GetPointerAlways() )->ApplyVideoSettings( settings );
}

/*-------------------------------------------------------------------------*/

bool
COgreNextWindowManagerImp::IsGraphicsApiSupported( const GUI::CString& graphicsApi ) const
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

void
COgreNextWindowManagerImp::GetAvailableRenderers( CORE::CString::StringVector& rendererNames ) const
{GUCEF_TRACE;

    // the render system plugins are loaded into the Root, which the support library makes when the first plugin needs it
    PLUGINGLUE::OGRENEXT::COgreNextRootSetup& rootSetup = PLUGINGLUE::OGRENEXT::COgreNextGlobal::Instance()->GetRootSetup();
    rendererNames.clear();
    if ( rootSetup.CreateRoot() )
        rootSetup.GetAvailableRenderers( rendererNames );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
COgreNextWindowManagerImp::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::GUIDRIVEROGRENEXT::COgreNextWindowManagerImp";
    return classTypeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUIDRIVEROGRENEXT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
