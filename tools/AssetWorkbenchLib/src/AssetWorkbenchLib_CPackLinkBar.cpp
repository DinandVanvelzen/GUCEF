/*
 *  AssetWorkbenchLib: the bar that says which item a source is looked for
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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_GUI_CWIDGET_H
#include "gucefGUI_CWidget.h"
#define GUCEF_GUI_CWIDGET_H
#endif /* GUCEF_GUI_CWIDGET_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTITEM_H
#include "AssetConverterLib_CPackProjectItem.h"
#define ASSETCONVERTERLIB_CPACKPROJECTITEM_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTITEM_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHWIDGETS_H
#include "AssetWorkbenchLib_CWorkbenchWidgets.h"
#define ASSETWORKBENCHLIB_CWORKBENCHWIDGETS_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHWIDGETS_H ? */

#ifndef ASSETWORKBENCHLIB_CPACKWORKSPACE_H
#include "AssetWorkbenchLib_CPackWorkspace.h"
#define ASSETWORKBENCHLIB_CPACKWORKSPACE_H
#endif /* ASSETWORKBENCHLIB_CPACKWORKSPACE_H ? */

#include "AssetWorkbenchLib_CPackLinkBar.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

CPackLinkBar::CPackLinkBar( GUI::CIGUIContext* context, CPackProjectSession& session )
    : CPackPageForm( context, session )
    , m_text( GUCEF_NULL )
    , m_count( GUCEF_NULL )
    , m_link( GUCEF_NULL )
    , m_undo( GUCEF_NULL )
    , m_shownAsset()
    , m_message()
    , m_messageItem()
{GUCEF_TRACE;

}
/*-------------------------------------------------------------------------*/

CPackLinkBar::~CPackLinkBar()
{GUCEF_TRACE;

}
/*-------------------------------------------------------------------------*/

bool
CPackLinkBar::Build( GUI::CWidget* placeholder )
{GUCEF_TRACE;

    if ( !Begin( placeholder ) )
        return false;
    m_text = CWorkbenchWidgets::MakeTitle( *m_gui, "packbar.Text", placeholder, "0,10 0,0", "1,-570 1,0", CORE::CString::Empty );
    m_count = CWorkbenchWidgets::MakeLabel( *m_gui, "packbar.Count", placeholder, "1,-552 0,0", "0,118 1,0", CORE::CString::Empty );
    GUI::CWidget* previous = MakeActionButton( "packbar.Previous", placeholder, "1,-430 0,2", "0,30 0,26", "<", "The item without a source before this one", CPackWorkspace::ActionPreviousOpen );
    GUI::CWidget* next = MakeActionButton( "packbar.Next", placeholder, "1,-396 0,2", "0,30 0,26", ">", "The next item without a source", CPackWorkspace::ActionNextOpen );
    m_link = MakeActionButton( "packbar.Link", placeholder, "1,-358 0,2", "0,64 0,26", "Link", "Link the asset that is shown to this item, and go on with the next one", CPackWorkspace::ActionLinkShown );
    m_undo = MakeActionButton( "packbar.Undo", placeholder, "1,-290 0,2", "0,64 0,26", "Undo", "Take back the last change of the project", CPackWorkspace::ActionUndo );
    GUI::CWidget* back = MakeActionButton( "packbar.Back", placeholder, "1,-222 0,2", "0,120 0,26", "Back to item", "The pack designer, on the row of this item", CPackWorkspace::ActionShowItem );
    GUI::CWidget* close = MakeActionButton( "packbar.Close", placeholder, "1,-98 0,2", "0,92 0,26", "Stop", "Stop looking for a source; the item stays open", CPackWorkspace::ActionStopLooking );
    if ( GUCEF_NULL == m_text || GUCEF_NULL == m_count || GUCEF_NULL == previous || GUCEF_NULL == next || GUCEF_NULL == m_link || GUCEF_NULL == m_undo || GUCEF_NULL == back || GUCEF_NULL == close )
        return false;
    Refresh();
    return true;
}
/*-------------------------------------------------------------------------*/

void
CPackLinkBar::SetShownAsset( const CORE::CString& vfsPath )
{GUCEF_TRACE;

    if ( vfsPath == m_shownAsset )
        return;
    m_shownAsset = vfsPath;
    if ( GUCEF_NULL != m_link )
        m_link->SetProperty( GUI::EWidgetProperty_Tooltip, vfsPath.IsNULLOrEmpty() ? CORE::CString( "Open an asset first: it is linked to this item" ) :
                                                           "Link " + vfsPath + " to this item, and go on with the next one" );
    UpdateButtons();
}
/*-------------------------------------------------------------------------*/

void
CPackLinkBar::SetMessage( const CORE::CString& message )
{GUCEF_TRACE;

    m_message = message;
    m_messageItem = m_session->GetLookingFor();
    Refresh();
}
/*-------------------------------------------------------------------------*/

CORE::CString
CPackLinkBar::GetText( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_text ? m_text->GetProperty( GUI::EWidgetProperty_Text ) : CORE::CString();
}
/*-------------------------------------------------------------------------*/

void
CPackLinkBar::Refresh( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_text )
        return;
    const CORE::CString& itemId = m_session->GetLookingFor();
    const ASSETCONVERTER::CPackProjectItem* item = m_session->GetProject().FindItem( itemId );
    CORE::CString text;
    if ( GUCEF_NULL != item )
    {
        text = "Looking for: " + item->GetId() + " (" + item->GetType() + ")";
        if ( !item->GetNotes().IsNULLOrEmpty() )
            text += "  \"" + item->GetNotes() + "\"";
    }
    else
        text = "Pack project " + m_session->GetProject().GetName();
    if ( !m_message.IsNULLOrEmpty() )
        text = m_message + "   " + text;
    CORE::CString::StringVector open;
    m_session->GetOpenItems( open );
    CWorkbenchWidgets::SetText( m_text, text );
    if ( m_text->GetProperty( GUI::EWidgetProperty_Tooltip ) != text )
        m_text->SetProperty( GUI::EWidgetProperty_Tooltip, text );
    CWorkbenchWidgets::SetText( m_count, CORE::UInt32ToString( (UInt32) open.size() ) + " of " + CORE::UInt32ToString( (UInt32) m_session->GetProject().GetItems().size() ) + " open" );
    UpdateButtons();
}
/*-------------------------------------------------------------------------*/

const CORE::CString&
CPackLinkBar::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ASSETWORKBENCH::CPackLinkBar";
    return classTypeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
