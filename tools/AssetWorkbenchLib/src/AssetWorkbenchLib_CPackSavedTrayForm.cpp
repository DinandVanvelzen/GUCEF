/*
 *  AssetWorkbenchLib: the assets that were saved for later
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

#ifndef GUCEF_GUI_CGRIDVIEW_H
#include "gucefGUI_CGridView.h"
#define GUCEF_GUI_CGRIDVIEW_H
#endif /* GUCEF_GUI_CGRIDVIEW_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTSAVEDLINK_H
#include "AssetConverterLib_CPackProjectSavedLink.h"
#define ASSETCONVERTERLIB_CPACKPROJECTSAVEDLINK_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTSAVEDLINK_H ? */

#ifndef ASSETWORKBENCHLIB_CPACKVALUETABLEMODEL_H
#include "AssetWorkbenchLib_CPackValueTableModel.h"
#define ASSETWORKBENCHLIB_CPACKVALUETABLEMODEL_H
#endif /* ASSETWORKBENCHLIB_CPACKVALUETABLEMODEL_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHWIDGETS_H
#include "AssetWorkbenchLib_CWorkbenchWidgets.h"
#define ASSETWORKBENCHLIB_CWORKBENCHWIDGETS_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHWIDGETS_H ? */

#ifndef ASSETWORKBENCHLIB_CPACKWORKSPACE_H
#include "AssetWorkbenchLib_CPackWorkspace.h"
#define ASSETWORKBENCHLIB_CPACKWORKSPACE_H
#endif /* ASSETWORKBENCHLIB_CPACKWORKSPACE_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#include "AssetWorkbenchLib_CPackSavedTrayForm.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

CPackSavedTrayForm::CPackSavedTrayForm( GUI::CIGUIContext* context, CPackProjectSession& session )
    : CPackPageForm( context, session )
    , m_grid( GUCEF_NULL )
    , m_hint( GUCEF_NULL )
    , m_model( GUCEF_NULL )
    , m_modelPtr()
{GUCEF_TRACE;

}
/*-------------------------------------------------------------------------*/

CPackSavedTrayForm::~CPackSavedTrayForm()
{GUCEF_TRACE;

}
/*-------------------------------------------------------------------------*/

bool
CPackSavedTrayForm::Build( GUI::CWidget* placeholder )
{GUCEF_TRACE;

    if ( !Begin( placeholder ) )
        return false;
    m_model = GUCEF_NEW CPackValueTableModel( GUCEF_NULL, "Asset", "Note", CORE::CString::Empty, CORE::CString::Empty );
    m_modelPtr = GUI::TTableViewModelPtr( m_model );
    m_grid = CWorkbenchWidgets::MakeGrid( *m_gui, "pack.Tray.Grid", placeholder, "0,4 0,22", "1,-8 1,-88", "The assets that were saved for later" );
    m_hint = CWorkbenchWidgets::MakeLabel( *m_gui, "pack.Tray.Hint", placeholder, "0,8 0,0", "1,-16 0,22", CORE::CString::Empty );
    if ( GUCEF_NULL == m_grid || GUCEF_NULL == m_hint )
        return false;
    m_grid->SetModel( m_modelPtr );
    GUI::CWidget* link = MakeActionButton( "pack.Tray.Link", placeholder, "0,4 1,-62", "0.5,-6 0,28", "Link to item", "Links this asset to the selected item of the project", CPackWorkspace::ActionLinkSaved );
    GUI::CWidget* add = MakeActionButton( "pack.Tray.Add", placeholder, "0.5,2 1,-62", "0.5,-6 0,28", "Add as item", "Makes a new item from this asset", CPackWorkspace::ActionAddSaved );
    GUI::CWidget* remove = MakeActionButton( "pack.Tray.Remove", placeholder, "0,4 1,-31", "0.5,-6 0,28", "Remove", "Removes this asset from the tray", CPackWorkspace::ActionRemoveSaved );
    GUI::CWidget* take = MakeActionButton( "pack.Tray.TakeOver", placeholder, "0.5,2 1,-31", "0.5,-6 0,28", "Take over", "Moves what was saved without a project into this one", CPackWorkspace::ActionTakeOver );
    if ( GUCEF_NULL == link || GUCEF_NULL == add || GUCEF_NULL == remove || GUCEF_NULL == take )
        return false;
    TEventCallback callback( this, &CPackSavedTrayForm::OnCursorChanged );
    SubscribeTo( m_grid, GUI::CGridView::CellCursorChangedEvent, callback );
    Refresh();
    return true;
}
/*-------------------------------------------------------------------------*/

void
CPackSavedTrayForm::Refresh( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_model )
        return;
    const ASSETCONVERTER::TPackProjectSavedLinkVector& tray = m_session->GetTray();
    m_model->Begin();
    for ( size_t t=0; t<tray.size(); ++t )
    {
        const CORE::CString& path = tray[ t ].GetLink().GetPickedPath().IsNULLOrEmpty() ? tray[ t ].GetLink().GetAssetPath() : tray[ t ].GetLink().GetPickedPath();
        m_model->AddRow( tray[ t ].GetId(), ASSETCONVERTER::CVfsPaths::NameOf( path ), tray[ t ].GetNote() );
    }
    m_model->End();
    const size_t waiting = m_session->IsOpen() ? m_session->GetUserTray().size() : 0;
    CORE::CString hint;
    if ( waiting > 0 )
        hint = CORE::UInt32ToString( (UInt32) waiting ) + " saved without a project: Take over";
    else
    if ( tray.empty() )
        hint = "Nothing saved yet";
    else
        hint = CORE::UInt32ToString( (UInt32) tray.size() ) + ( m_session->IsOpen() ? " in this project" : " without a project" );
    CWorkbenchWidgets::SetText( m_hint, hint );
    UpdateButtons();
}
/*-------------------------------------------------------------------------*/

CORE::CString
CPackSavedTrayForm::GetSelected( void ) const
{GUCEF_TRACE;

    const Int32 row = GUCEF_NULL != m_grid ? m_grid->GetCursorRow() : -1;
    return row >= 0 ? m_model->GetKey( (UInt32) row ) : CORE::CString();
}
/*-------------------------------------------------------------------------*/

bool
CPackSavedTrayForm::Select( const CORE::CString& savedId )
{GUCEF_TRACE;

    const Int32 row = GUCEF_NULL != m_model ? m_model->FindRow( savedId ) : -1;
    if ( row < 0 )
        return false;
    m_grid->SetCursor( row, 0 );
    UpdateButtons();
    return true;
}
/*-------------------------------------------------------------------------*/

void
CPackSavedTrayForm::OnCursorChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    UpdateButtons();
}
/*-------------------------------------------------------------------------*/

const CORE::CString&
CPackSavedTrayForm::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ASSETWORKBENCH::CPackSavedTrayForm";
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
