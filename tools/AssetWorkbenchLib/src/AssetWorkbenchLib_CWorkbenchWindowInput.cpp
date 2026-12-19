/*
 *  AssetWorkbenchLib: the keyboard and pointer input of a workbench window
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

#ifndef GUCEF_PLATFORM_H
#include "gucef_platform.h"
#define GUCEF_PLATFORM_H
#endif /* GUCEF_PLATFORM_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEFINPUT_H
#include "gucefINPUT.h"
#define GUCEFINPUT_H
#endif /* GUCEFINPUT_H ? */

#ifndef GUCEF_INPUT_CINPUTGLOBAL_H
#include "gucefINPUT_CInputGlobal.h"
#define GUCEF_INPUT_CINPUTGLOBAL_H
#endif /* GUCEF_INPUT_CINPUTGLOBAL_H ? */

#ifndef GUCEF_INPUT_CINPUTCONTROLLER_H
#include "CInputController.h"
#define GUCEF_INPUT_CINPUTCONTROLLER_H
#endif /* GUCEF_INPUT_CINPUTCONTROLLER_H ? */

#ifndef GUCEF_INPUT_CINPUTCONTEXT_H
#include "CInputContext.h"
#define GUCEF_INPUT_CINPUTCONTEXT_H
#endif /* GUCEF_INPUT_CINPUTCONTEXT_H ? */

#ifndef GUCEF_GUI_CGUIINPUTADAPTER_H
#include "gucefGUI_CGUIInputAdapter.h"
#define GUCEF_GUI_CGUIINPUTADAPTER_H
#endif /* GUCEF_GUI_CGUIINPUTADAPTER_H ? */

#include "AssetWorkbenchLib_CWorkbenchWindowInput.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CWorkbenchWindowInput::CWorkbenchWindowInput( void )
    : m_input( GUCEF_NULL )
    , m_adapter( GUCEF_NULL )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CWorkbenchWindowInput::~CWorkbenchWindowInput()
{GUCEF_TRACE;

    Detach();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CWorkbenchWindowInput::GetPlatformDriverName( void )
{GUCEF_TRACE;

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )
    return "XWINMSG";
    #elif ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )
    return "MSWINMSG";
    #else
    return CORE::CString::Empty;
    #endif
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchWindowInput::Attach( GUI::CGUIContext& context, const GUI::TWindowContextPtr& window )
{GUCEF_TRACE;

    Detach();
    const CORE::CString driverName = GetPlatformDriverName();
    if ( driverName.IsNULLOrEmpty() || window.IsNULL() )
        return false;

    // the input of the platform window that the render window forwards its native handle of
    CORE::CValueList params;
    params.Set( "WINDOW", window->GetProperty( "WINDOW" ) );
    m_input = INPUT::CInputGlobal::Instance()->GetInputController().CreateContext( driverName, params );
    if ( GUCEF_NULL == m_input )
        return false;
    m_adapter = GUCEF_NEW GUI::CGUIInputAdapter( context, m_input->GetID() );
    m_adapter->Attach();
    return true;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchWindowInput::Detach( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_adapter )
    {
        m_adapter->Detach();
        GUCEF_DELETE m_adapter;
        m_adapter = GUCEF_NULL;
    }
    if ( GUCEF_NULL != m_input )
    {
        INPUT::CInputGlobal::Instance()->GetInputController().DestroyContext( m_input );
        m_input = GUCEF_NULL;
    }
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchWindowInput::IsAttached( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_input;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
