/*
 *  guidriverImGuiOgreNext: gucefGUI driver ImGuiOgreNext: Dear ImGui drawn through OgreNext over the 3D scene of an OgreNext window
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

#include "OgreRoot.h"
#include "OgreRenderSystem.h"

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUIDRIVEROGRENEXT_COGRENEXTWINDOWCONTEXT_H
#include "guidriverOgreNext_COgreNextWindowContext.h"
#define GUIDRIVEROGRENEXT_COGRENEXTWINDOWCONTEXT_H
#endif /* GUIDRIVEROGRENEXT_COGRENEXTWINDOWCONTEXT_H ? */

#include "guidriverImGuiOgreNext_CImGuiOgreNextContext.h"
#include "guidriverImGuiOgreNext_CImGuiOgreNextDriver.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUIDRIVERIMGUIOGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

const char* CImGuiOgreNextDriver::RegistrationName = "ImGuiOgreNext";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CImGuiOgreNextDriver::CImGuiOgreNextDriver( void )
    : GUIDRIVERIMGUI::CImGuiDriver()
    , m_rendererDescription()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CImGuiOgreNextDriver::~CImGuiOgreNextDriver()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

GUI::TGuiContextPtr
CImGuiOgreNextDriver::CreateGUIContext( GUI::TWindowContextPtr windowContext )
{GUCEF_TRACE;

    if ( !CanCreateContext() )
        return GUI::TGuiContextPtr();
    if ( windowContext.IsNULL() || GUIDRIVEROGRENEXT::COgreNextWindowContext::ClassTypeName != windowContext->GetClassTypeName() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "ImGuiOgreNextDriver: A context needs a window of the window backend OgreNext" );
        return GUI::TGuiContextPtr();
    }
    GUIDRIVEROGRENEXT::COgreNextWindowContext* window = static_cast< GUIDRIVEROGRENEXT::COgreNextWindowContext* >( windowContext.GetPointerAlways() );
    Ogre::Root* root = window->GetOgreNextRoot();
    if ( GUCEF_NULL == window->GetOgreNextWindow() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "ImGuiOgreNextDriver: The OgreNext window has no window" );
        return GUI::TGuiContextPtr();
    }
    if ( m_rendererDescription.IsNULLOrEmpty() && GUCEF_NULL != root && GUCEF_NULL != root->getRenderSystem() )
        m_rendererDescription = CORE::CString( "OgreNext " ) + root->getRenderSystem()->getName().c_str();

    CImGuiOgreNextContext* context = GUCEF_NEW CImGuiOgreNextContext( this, windowContext );
    if ( !context->IsReady() || !context->IsRendererReady() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "ImGuiOgreNextDriver: The OgreNext renderer could not be made (see the entries before this one)" );
        // the context goes with its owner pointer; a context that is not ready cannot be given away
        GUI::TGuiContextPtr discard( context );
        return GUI::TGuiContextPtr();
    }
    return AddContext( context );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CImGuiOgreNextDriver::GetDriverName( void )
{GUCEF_TRACE;

    return RegistrationName;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CImGuiOgreNextDriver::GetDriverProperty( const CORE::CString& propertyName ) const
{GUCEF_TRACE;

    if ( "Renderer" == propertyName )
        return m_rendererDescription;
    return GUIDRIVERIMGUI::CImGuiDriver::GetDriverProperty( propertyName );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CImGuiOgreNextDriver::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::GUIDRIVERIMGUIOGRENEXT::CImGuiOgreNextDriver";
    return classTypeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUIDRIVERIMGUIOGRENEXT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
