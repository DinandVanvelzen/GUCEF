/*
 *  AssetWorkbenchLib: the base of the pages, bars and panels of the pack designer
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

#ifndef GUCEF_GUI_CGUICONTEXT_H
#include "gucefGUI_CGUIContext.h"
#define GUCEF_GUI_CGUICONTEXT_H
#endif /* GUCEF_GUI_CGUICONTEXT_H ? */

#ifndef GUCEF_GUI_CWIDGET_H
#include "gucefGUI_CWidget.h"
#define GUCEF_GUI_CWIDGET_H
#endif /* GUCEF_GUI_CWIDGET_H ? */

#ifndef ASSETWORKBENCHLIB_CIPACKPAGEHOST_H
#include "AssetWorkbenchLib_CIPackPageHost.h"
#define ASSETWORKBENCHLIB_CIPACKPAGEHOST_H
#endif /* ASSETWORKBENCHLIB_CIPACKPAGEHOST_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHWIDGETS_H
#include "AssetWorkbenchLib_CWorkbenchWidgets.h"
#define ASSETWORKBENCHLIB_CWORKBENCHWIDGETS_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHWIDGETS_H ? */

#include "AssetWorkbenchLib_CPackPageForm.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

CPackPageForm::CPackPageForm( GUI::CIGUIContext* context, CPackProjectSession& session )
    : GUI::CFormEx( context )
    , m_session( &session )
    , m_host( GUCEF_NULL )
    , m_gui( GUCEF_NULL )
    , m_place( GUCEF_NULL )
    , m_buttons()
{GUCEF_TRACE;

}
/*-------------------------------------------------------------------------*/

CPackPageForm::~CPackPageForm()
{GUCEF_TRACE;

    UnsubscribeAllFromObserver();
}
/*-------------------------------------------------------------------------*/

void
CPackPageForm::SetHost( CIPackPageHost* host )
{GUCEF_TRACE;

    m_host = host;
}
/*-------------------------------------------------------------------------*/

CIPackPageHost*
CPackPageForm::GetHost( void ) const
{GUCEF_TRACE;

    return m_host;
}
/*-------------------------------------------------------------------------*/

bool
CPackPageForm::Begin( GUI::CWidget* placeholder )
{GUCEF_TRACE;

    if ( GUCEF_NULL == placeholder || GUCEF_NULL != m_place )
        return false;
    m_gui = placeholder->GetContext();
    m_place = placeholder;
    return GUCEF_NULL != m_gui;
}
/*-------------------------------------------------------------------------*/

GUI::CWidget*
CPackPageForm::FindPart( const CORE::CString& name ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_place ? m_place->FindWidget( name ) : GUCEF_NULL;
}
/*-------------------------------------------------------------------------*/

GUI::CWidget*
CPackPageForm::MakeActionButton( const CORE::CString& name, GUI::CWidget* parent, const CORE::CString& position, const CORE::CString& size, const CORE::CString& text, const CORE::CString& tooltip, const CORE::CString& actionId )
{GUCEF_TRACE;

    GUI::CWidget* button = CWorkbenchWidgets::MakeButton( *m_gui, name, parent, position, size, text, tooltip );
    if ( GUCEF_NULL == button )
        return GUCEF_NULL;
    CActionButton entry;
    entry.SetWidget( button );
    entry.SetActionId( actionId );
    m_buttons.push_back( entry );
    TPageCallback callback( this, &CPackPageForm::OnActionButton );
    SubscribeTo( button, GUI::CWidget::ActivatedEvent, callback );
    return button;
}
/*-------------------------------------------------------------------------*/

void
CPackPageForm::UpdateButtons( void )
{GUCEF_TRACE;

    for ( size_t i=0; i<m_buttons.size(); ++i )
    {
        const bool isEnabled = GUCEF_NULL != m_host && m_host->IsPackActionEnabled( m_buttons[ i ].GetActionId() );
        if ( m_buttons[ i ].GetWidget()->IsEnabled() != isEnabled )
            m_buttons[ i ].GetWidget()->SetEnabled( isEnabled );
    }
}
/*-------------------------------------------------------------------------*/

CORE::CString
CPackPageForm::GetActionArgument( const CORE::CString& actionId ) const
{GUCEF_TRACE;

    return CORE::CString();
}
/*-------------------------------------------------------------------------*/

void
CPackPageForm::OnActionButton( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    for ( size_t i=0; i<m_buttons.size(); ++i )
    {
        if ( m_buttons[ i ].GetWidget() != notifier || GUCEF_NULL == m_host )
            continue;
        // the action may make buttons or end this form
        const CORE::CString actionId = m_buttons[ i ].GetActionId();
        m_host->RunPackAction( actionId, GetActionArgument( actionId ) );
        return;
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
