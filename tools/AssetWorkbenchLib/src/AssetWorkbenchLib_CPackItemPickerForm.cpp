/*
 *  AssetWorkbenchLib: the dialog that picks an item of the project for an asset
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

#ifndef GUCEF_CORE_CLONEABLES_H
#include "cloneables.h"
#define GUCEF_CORE_CLONEABLES_H
#endif /* GUCEF_CORE_CLONEABLES_H ? */

#ifndef GUCEF_GUI_CFORMLAYOUT_H
#include "gucefGUI_CFormLayout.h"
#define GUCEF_GUI_CFORMLAYOUT_H
#endif /* GUCEF_GUI_CFORMLAYOUT_H ? */

#ifndef GUCEF_GUI_CGRIDVIEW_H
#include "gucefGUI_CGridView.h"
#define GUCEF_GUI_CGRIDVIEW_H
#endif /* GUCEF_GUI_CGRIDVIEW_H ? */

#ifndef GUCEF_GUI_CEDITBOX_H
#include "gucefGUI_CEditbox.h"
#define GUCEF_GUI_CEDITBOX_H
#endif /* GUCEF_GUI_CEDITBOX_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTITEM_H
#include "AssetConverterLib_CPackProjectItem.h"
#define ASSETCONVERTERLIB_CPACKPROJECTITEM_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTITEM_H ? */

#ifndef ASSETWORKBENCHLIB_CPACKPROJECTSESSION_H
#include "AssetWorkbenchLib_CPackProjectSession.h"
#define ASSETWORKBENCHLIB_CPACKPROJECTSESSION_H
#endif /* ASSETWORKBENCHLIB_CPACKPROJECTSESSION_H ? */

#ifndef ASSETWORKBENCHLIB_CPACKVALUETABLEMODEL_H
#include "AssetWorkbenchLib_CPackValueTableModel.h"
#define ASSETWORKBENCHLIB_CPACKVALUETABLEMODEL_H
#endif /* ASSETWORKBENCHLIB_CPACKVALUETABLEMODEL_H ? */

#include "AssetWorkbenchLib_CPackItemPickerForm.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

const CORE::CEvent CPackItemPickerForm::ItemChosenEvent = "GUCEF::ASSETWORKBENCH::CPackItemPickerForm::ItemChosenEvent";
/*-------------------------------------------------------------------------*/

void
CPackItemPickerForm::RegisterEvents( void )
{GUCEF_TRACE;

    ItemChosenEvent.Initialize();
}
/*-------------------------------------------------------------------------*/

CPackItemPickerForm::CPackItemPickerForm( GUI::CIGUIContext* context, CPackProjectSession& session )
    : GUI::CFormEx( context )
    , m_session( &session )
    , m_grid( GUCEF_NULL )
    , m_model( GUCEF_NULL )
    , m_modelPtr()
    , m_asset()
    , m_types()
    , m_filter()
    , m_open( false )
{GUCEF_TRACE;

    RegisterEvents();
}
/*-------------------------------------------------------------------------*/

CPackItemPickerForm::~CPackItemPickerForm()
{GUCEF_TRACE;

    UnsubscribeAllFromObserver();
}
/*-------------------------------------------------------------------------*/

bool
CPackItemPickerForm::Build( void )
{GUCEF_TRACE;

    CORE::CDataNode layout;
    GUI::CFormLayout::InitLayout( layout );
    CORE::CDataNode* window = GUI::CFormLayout::AddWidgetNode( layout, "Window", "PackItemPicker", "0.5,-360 0.12,0", "0,720 0.72,0" );
    window->SetAttribute( "Title", CORE::CString( "Link to item" ) );
    window->SetAttribute( "TitleHeight", CORE::CString( "28" ) );
    CORE::CDataNode* content = GUI::CFormLayout::AddWidgetNode( *window, "Panel", "Content", "0,0 0,28", "1,0 1,-28" );
    content->SetAttribute( "BackgroundColour", CORE::CString( "30,32,40,255" ) );
    CORE::CDataNode* label = GUI::CFormLayout::AddWidgetNode( *content, "Label", "Asset", "0,10 0,6", "1,-20 0,24" );
    label->SetAttribute( "TextOverflow", CORE::CString( "Ellipsis" ) );
    label->SetAttribute( "BackgroundColour", CORE::CString( "0,0,0,0" ) );
    CORE::CDataNode* filter = GUI::CFormLayout::AddWidgetNode( *content, "Editbox", "Filter", "0,10 0,36", "1,-20 0,28" );
    filter->SetAttribute( "Tooltip", CORE::CString( "Words that the item, its path or its note has" ) );
    filter->SetAttribute( "EmptyText", CORE::CString( "Filter" ) );
    CORE::CDataNode* grid = GUI::CFormLayout::AddWidgetNode( *content, "GridView", "Items", "0,10 0,72", "1,-20 1,-116" );
    grid->SetAttribute( "TextOverflow", CORE::CString( "Ellipsis" ) );
    grid->SetAttribute( "FitMode", CORE::CString( "Fill" ) );
    grid->SetAttribute( "ResizableColumns", CORE::CString( "true" ) );
    grid->SetAttribute( "Tooltip", CORE::CString( "The items of the project: those without a source that fit the asset come first" ) );
    CORE::CDataNode* link = GUI::CFormLayout::AddWidgetNode( *content, "Button", "Link", "1,-230 1,-38", "0,106 0,30" );
    link->SetAttribute( "Text", CORE::CString( "Link" ) );
    link->SetAttribute( "Tooltip", CORE::CString( "Links the asset to the selected item" ) );
    CORE::CDataNode* cancel = GUI::CFormLayout::AddWidgetNode( *content, "Button", "Cancel", "1,-116 1,-38", "0,106 0,30" );
    cancel->SetAttribute( "Text", CORE::CString( "Cancel" ) );
    return LoadLayout( layout );
}
/*-------------------------------------------------------------------------*/

void
CPackItemPickerForm::OnPostLayoutLoad( void )
{GUCEF_TRACE;

    GUI::CFormEx::OnPostLayoutLoad();
    m_grid = GetWidgetAs< GUI::CGridView >( "Items" );
    if ( GUCEF_NULL == m_grid )
        return;
    m_model = GUCEF_NEW CPackValueTableModel( GUCEF_NULL, "Item", "Kind", "Status", "Source" );
    m_modelPtr = GUI::TTableViewModelPtr( m_model );
    m_grid->SetModel( m_modelPtr );
    TEventCallback buttonCallback( this, &CPackItemPickerForm::OnButton );
    static const char* const buttons[] = { "Link", "Cancel" };
    for ( size_t b=0; b<2; ++b )
        if ( GUCEF_NULL != GetWidget( buttons[ b ] ) )
            SubscribeTo( GetWidget( buttons[ b ] ), GUI::CWidget::ActivatedEvent, buttonCallback );
    TEventCallback itemCallback( this, &CPackItemPickerForm::OnItemActivated );
    SubscribeTo( m_grid, GUI::CWidget::ItemActivatedEvent, itemCallback );
    TEventCallback filterCallback( this, &CPackItemPickerForm::OnFilterChanged );
    if ( GUCEF_NULL != GetWidget( "Filter" ) )
        SubscribeTo( GetWidget( "Filter" ), GUI::CEditbox::TextChangedEvent, filterCallback );
}
/*-------------------------------------------------------------------------*/

bool
CPackItemPickerForm::Open( const CORE::CString& asset, const CORE::CString::StringVector& types )
{GUCEF_TRACE;

    if ( !m_session->IsOpen() || ( GUCEF_NULL == GetRootWidget() && !Build() ) || GUCEF_NULL == m_model )
        return false;
    m_asset = asset;
    m_types = types;
    m_filter.Clear();
    GetWidget( "Asset" )->SetProperty( GUI::EWidgetProperty_Text, asset );
    GetWidget( "Filter" )->SetProperty( GUI::EWidgetProperty_Text, CORE::CString::Empty );
    ShowItems();
    if ( !Show() )
        return false;
    m_open = true;
    m_grid->SetSelectedRow( m_model->GetRowCount() > 0 ? 0 : -1 );
    GetWidget( "Filter" )->SetFocus();
    return true;
}
/*-------------------------------------------------------------------------*/

void
CPackItemPickerForm::Close( void )
{GUCEF_TRACE;

    if ( !m_open )
        return;
    m_open = false;
    Hide();
}
/*-------------------------------------------------------------------------*/

bool
CPackItemPickerForm::IsOpen( void ) const
{GUCEF_TRACE;

    return m_open;
}
/*-------------------------------------------------------------------------*/

const CORE::CString&
CPackItemPickerForm::GetAsset( void ) const
{GUCEF_TRACE;

    return m_asset;
}
/*-------------------------------------------------------------------------*/

void
CPackItemPickerForm::SetFilter( const CORE::CString& words )
{GUCEF_TRACE;

    if ( words == m_filter )
        return;
    m_filter = words;
    ShowItems();
}
/*-------------------------------------------------------------------------*/

void
CPackItemPickerForm::ShowItems( void )
{GUCEF_TRACE;

    const ASSETCONVERTER::TPackProjectItemVector& items = m_session->GetProject().GetItems();
    const CORE::CString::StringVector words = m_filter.Lowercase().ParseElements( ' ', false );
    m_model->Begin();
    // open and fitting, linked and fitting, open, the others
    for ( UInt32 pass=0; pass<4; ++pass )
    {
        for ( size_t i=0; i<items.size(); ++i )
        {
            const ASSETCONVERTER::CPackProjectItem& item = items[ i ];
            bool fits = m_types.empty();
            for ( size_t t=0; t<m_types.size() && !fits; ++t )
                fits = m_types[ t ] == item.GetType();
            const bool isOpen = !item.GetLink().IsLinked();
            if ( ( fits ? ( isOpen ? 0u : 1u ) : ( isOpen ? 2u : 3u ) ) != pass )
                continue;
            const CORE::CString path = item.GetPlacements().empty() ? CORE::CString() : item.GetPlacements()[ 0 ].GetPath();
            const CORE::CString all = ( item.GetId() + " " + path + " " + item.GetType() + " " + item.GetNotes() ).Lowercase();
            bool matches = true;
            for ( size_t w=0; w<words.size() && matches; ++w )
                matches = all.HasSubstr( words[ w ], true ) >= 0;
            if ( !matches )
                continue;
            m_model->AddRow( item.GetId(), path.IsNULLOrEmpty() ? item.GetId() : path, item.GetType(), ASSETCONVERTER::PackItemStatusToString( m_session->GetItemStatus( item.GetId() ) ), item.GetLink().GetAssetPath() );
            if ( !fits )
                m_model->SetStatus( GUI::SCellContent::STATUS_MUTED );
        }
    }
    m_model->End();
}
/*-------------------------------------------------------------------------*/

void
CPackItemPickerForm::GetItems( CORE::CString::StringVector& itemIds ) const
{GUCEF_TRACE;

    itemIds.clear();
    for ( UInt32 r=0; GUCEF_NULL != m_model && r<m_model->GetRowCount(); ++r )
        itemIds.push_back( m_model->GetKey( r ) );
}
/*-------------------------------------------------------------------------*/

bool
CPackItemPickerForm::Choose( const CORE::CString& itemId )
{GUCEF_TRACE;

    if ( !m_open || itemId.IsNULLOrEmpty() || m_model->FindRow( itemId ) < 0 )
        return false;
    Close();
    CORE::TCloneableString chosen( itemId );
    NotifyObservers( ItemChosenEvent, &chosen );
    return true;
}
/*-------------------------------------------------------------------------*/

void
CPackItemPickerForm::OnButton( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( notifier == GetWidget( "Cancel" ) )
        Close();
    else
    if ( m_grid->GetSelectedRow() >= 0 )
        Choose( m_model->GetKey( (UInt32) m_grid->GetSelectedRow() ) );
}
/*-------------------------------------------------------------------------*/

void
CPackItemPickerForm::OnItemActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( m_grid->GetSelectedRow() >= 0 )
        Choose( m_model->GetKey( (UInt32) m_grid->GetSelectedRow() ) );
}
/*-------------------------------------------------------------------------*/

void
CPackItemPickerForm::OnFilterChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    SetFilter( GetWidget( "Filter" )->GetProperty( GUI::EWidgetProperty_Text ) );
}
/*-------------------------------------------------------------------------*/

const CORE::CString&
CPackItemPickerForm::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ASSETWORKBENCH::CPackItemPickerForm";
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
