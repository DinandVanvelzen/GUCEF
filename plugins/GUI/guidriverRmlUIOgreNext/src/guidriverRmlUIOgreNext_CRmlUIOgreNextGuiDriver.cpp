/*
 *  guidriverRmlUIOgreNext: gucefGUI driver drawing RmlUi through OgreNext, over the 3D scene of an OgreNext window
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
//      INCLUDES                                                              //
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

#include "guidriverRmlUIOgreNext_CRmlUIOgreNextRenderInterface.h"
#include "guidriverRmlUIOgreNext_CRmlUIOgreNextContext.h"
#include "guidriverRmlUIOgreNext_CRmlUIOgreNextGuiDriver.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUIDRIVERRMLUIOGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CONSTANTS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

const char* CRmlUIOgreNextGuiDriver::RegistrationName = "RmlUiOgreNext";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

CRmlUIOgreNextGuiDriver::CRmlUIOgreNextGuiDriver( void )
    : guidriverRmlUI::CRmlUIDriver()
    , m_rendererDescription()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CRmlUIOgreNextGuiDriver::~CRmlUIOgreNextGuiDriver()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

GUI::TGuiContextPtr
CRmlUIOgreNextGuiDriver::CreateGUIContext( GUI::TWindowContextPtr windowContext )
{GUCEF_TRACE;

    if ( !IsRmlUiReady() )
        return GUI::TGuiContextPtr();
    if ( windowContext.IsNULL() || GUIDRIVEROGRENEXT::COgreNextWindowContext::ClassTypeName != windowContext->GetClassTypeName() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "RmlUIOgreNextGuiDriver: A context needs a window of the window backend OgreNext" );
        return GUI::TGuiContextPtr();
    }
    GUIDRIVEROGRENEXT::COgreNextWindowContext* window = static_cast< GUIDRIVEROGRENEXT::COgreNextWindowContext* >( windowContext.GetPointerAlways() );
    Ogre::Root* root = window->GetOgreNextRoot();
    if ( GUCEF_NULL == window->GetOgreNextWindow() || GUCEF_NULL == root || GUCEF_NULL == root->getRenderSystem() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "RmlUIOgreNextGuiDriver: The OgreNext window has no window or render system" );
        return GUI::TGuiContextPtr();
    }
    if ( !window->HasStencil() )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "RmlUIOgreNextGuiDriver: The OgreNext window has no stencil bits, clip masks of RmlUi will not clip" );
    }

    CRmlUIOgreNextRenderInterface* renderer = GUCEF_NEW CRmlUIOgreNextRenderInterface();
    if ( !renderer->Initialize( root->getRenderSystem() ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "RmlUIOgreNextGuiDriver: The OgreNext render interface could not be made (GUI material)" );
        GUCEF_DELETE renderer;
        return GUI::TGuiContextPtr();
    }
    if ( m_rendererDescription.IsNULLOrEmpty() )
        m_rendererDescription = CORE::CString( "OgreNext " ) + root->getRenderSystem()->getName().c_str();

    CRmlUIOgreNextContext* context = GUCEF_NEW CRmlUIOgreNextContext( this, windowContext, renderer );
    GUI::TGuiContextPtr contextPtr( context );
    if ( !context->IsValid() || !context->IsRegisteredWithWindow() )
        return GUI::TGuiContextPtr();
    if ( renderer->AreEffectsAvailable() )
        context->SetGpuEffectsSupported( true, renderer->GetEffectNote() );
    AddContext( contextPtr );
    return contextPtr;
}

/*-------------------------------------------------------------------------*/

CRmlUIOgreNextGuiDriver::TStringSet
CRmlUIOgreNextGuiDriver::GetCapabilities( void )
{GUCEF_TRACE;

    TStringSet capabilities = guidriverRmlUI::CRmlUIDriver::GetCapabilities();
    capabilities.insert( "CaptureFrame" );
    return capabilities;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CRmlUIOgreNextGuiDriver::GetDriverProperty( const CORE::CString& propertyName ) const
{GUCEF_TRACE;

    if ( "Renderer" == propertyName )
        return m_rendererDescription;
    return guidriverRmlUI::CRmlUIDriver::GetDriverProperty( propertyName );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CRmlUIOgreNextGuiDriver::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::GUIDRIVERRMLUIOGRENEXT::CRmlUIOgreNextGuiDriver";
    return classTypeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUIDRIVERRMLUIOGRENEXT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
