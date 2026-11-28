/*
 *  gucefGUI: GUCEF module providing a uniform interface towards GUI backends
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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_GUI_CFORMLAYOUT_H
#include "gucefGUI_CFormLayout.h"
#define GUCEF_GUI_CFORMLAYOUT_H
#endif /* GUCEF_GUI_CFORMLAYOUT_H ? */

#ifndef GUCEF_GUI_CCOMBOBOX_H
#include "gucefGUI_CCombobox.h"
#define GUCEF_GUI_CCOMBOBOX_H
#endif /* GUCEF_GUI_CCOMBOBOX_H ? */

#ifndef GUCEF_GUI_CLISTBOX_H
#include "gucefGUI_CListBox.h"
#define GUCEF_GUI_CLISTBOX_H
#endif /* GUCEF_GUI_CLISTBOX_H ? */

#ifndef GUCEF_GUI_CPATHFIELDFORM_H
#include "gucefGUI_CPathFieldForm.h"
#define GUCEF_GUI_CPATHFIELDFORM_H
#endif /* GUCEF_GUI_CPATHFIELDFORM_H ? */

#include "gucefGUI_CInstallSettingsForm.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUI {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The rows of the page: a label on the left, the control on the right */
const Int32 RowTop = 24;
const Int32 RowStep = 48;
const Int32 SourcesRow = 6;
const Int32 SourcesHeight = 120;

/** The largest number the limits and the number of downloads can be stepped to in the page */
const Float32 MaxLimitKiBPerSecond = 10000000.0f;
const Float32 MaxParallelDownloadsInPage = 64.0f;

CString
LabelPosition( Int32 row )
{
    return "0,24 0," + CORE::Int32ToString( RowTop + row * RowStep + 6 );
}

CString
ControlPosition( Int32 row )
{
    return "0,260 0," + CORE::Int32ToString( RowTop + row * RowStep );
}

const char* const LabelSize = "0,224 0,28";
const char* const ControlSize = "0,380 0,36";

bool
Contains( const CInstallSettingsForm::TStringVector& names, const CString& name )
{
    for ( UInt32 i=0; i<(UInt32) names.size(); ++i )
        if ( names[ i ] == name )
            return true;
    return false;
}

UInt32
ToUInt32( Float32 value )
{
    return value <= 0.0f ? 0 : (UInt32) ( value + 0.5f );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CInstallSettingsForm::CInstallSettingsForm( void )
    : CSettingsPageForm()
    , m_settings()
    , m_availableSources()
    , m_sourceOrder()
    , m_locationField( GUCEF_NULL )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CInstallSettingsForm::~CInstallSettingsForm()
{GUCEF_TRACE;

    UnsubscribeAllFromObserver();
    GUCEF_DELETE m_locationField;
    m_locationField = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CInstallSettingsForm::SetInstallSettings( const CInstallSettings& settings )
{GUCEF_TRACE;

    m_settings = settings;
}

/*-------------------------------------------------------------------------*/

const CInstallSettings&
CInstallSettingsForm::GetInstallSettings( void ) const
{GUCEF_TRACE;

    return m_settings;
}

/*-------------------------------------------------------------------------*/

void
CInstallSettingsForm::SetAvailableSources( const TStringVector& sourceNames )
{GUCEF_TRACE;

    // what the list shows now stays in front, as far as it is still available
    TStringVector preferred = m_sourceOrder.empty() ? m_settings.GetSourceOrder() : m_sourceOrder;
    m_availableSources.clear();
    for ( UInt32 i=0; i<(UInt32) sourceNames.size(); ++i )
        if ( !sourceNames[ i ].IsNULLOrEmpty() && !Contains( m_availableSources, sourceNames[ i ] ) )
            m_availableSources.push_back( sourceNames[ i ] );
    m_sourceOrder = OrderSources( preferred );
    ShowSources( -1 );
    UpdateEnabledRows();
}

/*-------------------------------------------------------------------------*/

const CInstallSettingsForm::TStringVector&
CInstallSettingsForm::GetAvailableSources( void ) const
{GUCEF_TRACE;

    return m_availableSources;
}

/*-------------------------------------------------------------------------*/

void
CInstallSettingsForm::SetSourceOrder( const TStringVector& sourceNames )
{GUCEF_TRACE;

    m_sourceOrder = OrderSources( sourceNames );
    ShowSources( -1 );
    if ( !IsReadingSettings() )
    {
        SetHasChanges( true );
        NotifyObservers( PageChangedEvent );
    }
}

/*-------------------------------------------------------------------------*/

const CInstallSettingsForm::TStringVector&
CInstallSettingsForm::GetSourceOrder( void ) const
{GUCEF_TRACE;

    return m_sourceOrder;
}

/*-------------------------------------------------------------------------*/

CInstallSettingsForm::TStringVector
CInstallSettingsForm::OrderSources( const TStringVector& preferred ) const
{GUCEF_TRACE;

    TStringVector ordered;
    for ( UInt32 i=0; i<(UInt32) preferred.size(); ++i )
        if ( Contains( m_availableSources, preferred[ i ] ) && !Contains( ordered, preferred[ i ] ) )
            ordered.push_back( preferred[ i ] );
    for ( UInt32 i=0; i<(UInt32) m_availableSources.size(); ++i )
        if ( !Contains( ordered, m_availableSources[ i ] ) )
            ordered.push_back( m_availableSources[ i ] );
    return ordered;
}

/*-------------------------------------------------------------------------*/

bool
CInstallSettingsForm::MoveSource( UInt32 index, Int32 direction )
{GUCEF_TRACE;

    const Int32 target = (Int32) index + direction;
    if ( index >= (UInt32) m_sourceOrder.size() || target < 0 || target >= (Int32) m_sourceOrder.size() )
        return false;
    CString moved = m_sourceOrder[ index ];
    m_sourceOrder[ index ] = m_sourceOrder[ (UInt32) target ];
    m_sourceOrder[ (UInt32) target ] = moved;
    ShowSources( target );
    if ( !IsReadingSettings() )
    {
        SetHasChanges( true );
        NotifyObservers( PageChangedEvent );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CInstallSettingsForm::MoveSourceUp( UInt32 index )
{GUCEF_TRACE;

    return MoveSource( index, -1 );
}

/*-------------------------------------------------------------------------*/

bool
CInstallSettingsForm::MoveSourceDown( UInt32 index )
{GUCEF_TRACE;

    return MoveSource( index, 1 );
}

/*-------------------------------------------------------------------------*/

void
CInstallSettingsForm::ShowSources( Int32 selectedIndex )
{GUCEF_TRACE;

    CListbox* list = GetWidgetAs< CListbox >( "Sources" );
    if ( GUCEF_NULL == list )
        return;
    CReadingSettingsScope readingSettings( *this );
    list->SetItems( m_sourceOrder );
    list->SetSelectedIndex( selectedIndex );
    if ( selectedIndex >= 0 )
        list->ScrollToRow( selectedIndex );
    UpdateEnabledRows();
}

/*-------------------------------------------------------------------------*/

CPathFieldForm*
CInstallSettingsForm::GetInstallLocationField( void ) const
{GUCEF_TRACE;

    return m_locationField;
}

/*-------------------------------------------------------------------------*/

CString
CInstallSettingsForm::GetTitle( void ) const
{GUCEF_TRACE;

    return "Downloads & installs";
}

/*-------------------------------------------------------------------------*/

void
CInstallSettingsForm::BuildLayout( CORE::CDataNode& layout )
{GUCEF_TRACE;

    CORE::CDataNode* page = CFormLayout::AddWidgetNode( layout, "Panel", "InstallSettings", "0,0 0,0", "1,0 1,0" );

    struct SRow { const char* label; const char* type; const char* name; const char* tooltip; };
    static const SRow rows[] = { { "Install location", "Panel", "InstallLocation", "The folder content is installed in" },
                                 { "Download limit (KiB/s)", "Spinner", "DownloadLimit", "The most that is downloaded per second; 0 is no limit" },
                                 { "Upload limit (KiB/s)", "Spinner", "UploadLimit", "The most that is uploaded per second while sharing; 0 is no limit" },
                                 { "Parallel downloads", "Spinner", "ParallelDownloads", "How many downloads run side by side" },
                                 { "Updates", "Combobox", "AutoUpdate", "What happens when an update is available" },
                                 { "", "Checkbox", "AllowSeeding", "" } };
    for ( Int32 r=0; r<(Int32)( sizeof( rows ) / sizeof( rows[ 0 ] ) ); ++r )
    {
        if ( '\0' != rows[ r ].label[ 0 ] )
        {
            CORE::CDataNode* label = CFormLayout::AddWidgetNode( *page, "Label", CString( rows[ r ].name ) + "Label", LabelPosition( r ), LabelSize );
            CFormLayout::SetWidgetNodeProperty( *label, EWidgetProperty_Text, rows[ r ].label );
        }
        CORE::CDataNode* control = CFormLayout::AddWidgetNode( *page, rows[ r ].type, rows[ r ].name, ControlPosition( r ), ControlSize );
        if ( '\0' != rows[ r ].tooltip[ 0 ] )
            CFormLayout::SetWidgetNodeProperty( *control, EWidgetProperty_Tooltip, rows[ r ].tooltip );
        const CString type = rows[ r ].type;
        if ( type == "Combobox" )
            CFormLayout::SetWidgetNodeProperty( *control, EWidgetProperty_DropDownRows, "5" );
        else
        if ( type == "Spinner" )
        {
            const bool parallel = CString( rows[ r ].name ) == "ParallelDownloads";
            CFormLayout::SetWidgetNodeProperty( *control, EWidgetProperty_Min, parallel ? "1" : "0" );
            CFormLayout::SetWidgetNodeProperty( *control, EWidgetProperty_Max, CORE::UInt32ToString( (UInt32)( parallel ? MaxParallelDownloadsInPage : MaxLimitKiBPerSecond ) ) );
            CFormLayout::SetWidgetNodeProperty( *control, EWidgetProperty_Step, parallel ? "1" : "64" );
            CFormLayout::SetWidgetNodeProperty( *control, EWidgetProperty_Decimals, "0" );
        }
    }

    // sharing with others: the upload limit only means something with it
    CORE::CDataNode::iterator i = page->Begin();
    while ( i != page->End() )
    {
        CORE::CDataNode* node = (*i);
        ++i;
        const CString name = node->GetAttributeValue( "name" ).AsString();
        if ( name == "AllowSeeding" )
            CFormLayout::SetWidgetNodeProperty( *node, EWidgetProperty_Text, "Share downloaded content (seeding)" );
        else
        if ( name == "UploadLimit" || name == "UploadLimitLabel" )
            CFormLayout::SetWidgetNodeProperty( *node, EWidgetProperty_EnabledBy, "AllowSeeding" );
    }

    CORE::CDataNode* sourcesLabel = CFormLayout::AddWidgetNode( *page, "Label", "SourcesLabel", LabelPosition( SourcesRow ), LabelSize );
    CFormLayout::SetWidgetNodeProperty( *sourcesLabel, EWidgetProperty_Text, "Sources, asked in this order" );
    CORE::CDataNode* sources = CFormLayout::AddWidgetNode( *page, "Listbox", "Sources", ControlPosition( SourcesRow ), "0,290 0," + CORE::Int32ToString( SourcesHeight ) );
    CFormLayout::SetWidgetNodeProperty( *sources, EWidgetProperty_TextOverflow, "Ellipsis" );
    CORE::CDataNode* up = CFormLayout::AddWidgetNode( *page, "Button", "SourceUp", "0,558 0," + CORE::Int32ToString( RowTop + SourcesRow * RowStep ), "0,90 0,34" );
    CFormLayout::SetWidgetNodeProperty( *up, EWidgetProperty_Text, "Up" );
    CFormLayout::SetWidgetNodeProperty( *up, EWidgetProperty_Tooltip, "Ask the selected source earlier" );
    CORE::CDataNode* down = CFormLayout::AddWidgetNode( *page, "Button", "SourceDown", "0,558 0," + CORE::Int32ToString( RowTop + SourcesRow * RowStep + 42 ), "0,90 0,34" );
    CFormLayout::SetWidgetNodeProperty( *down, EWidgetProperty_Text, "Down" );
    CFormLayout::SetWidgetNodeProperty( *down, EWidgetProperty_Tooltip, "Ask the selected source later" );
}

/*-------------------------------------------------------------------------*/

void
CInstallSettingsForm::OnPostLayoutLoad( void )
{GUCEF_TRACE;

    CSettingsPageForm::OnPostLayoutLoad();

    CWidget* holder = GetWidget( "InstallLocation" );
    if ( GUCEF_NULL != holder && GUCEF_NULL == m_locationField )
    {
        m_locationField = GUCEF_NEW CPathFieldForm( GetContext(), CPathFieldForm::PATHKIND_DIRECTORY );
        if ( !m_locationField->Build( holder ) )
        {
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "InstallSettingsForm: The path field of the install location could not be made" );
            GUCEF_DELETE m_locationField;
            m_locationField = GUCEF_NULL;
        }
    }

    CWidget* widget = GetWidget( "SourceUp" );
    if ( GUCEF_NULL != widget )
    {
        TEventCallback callback( this, &CInstallSettingsForm::OnSourceUpActivated );
        SubscribeTo( widget, CWidget::ActivatedEvent, callback );
    }
    widget = GetWidget( "SourceDown" );
    if ( GUCEF_NULL != widget )
    {
        TEventCallback callback( this, &CInstallSettingsForm::OnSourceDownActivated );
        SubscribeTo( widget, CWidget::ActivatedEvent, callback );
    }
    widget = GetWidget( "Sources" );
    if ( GUCEF_NULL != widget )
    {
        TEventCallback callback( this, &CInstallSettingsForm::OnSourcesSelectionChanged );
        SubscribeTo( widget, CListbox::SelectionChangedEvent, callback );
    }
}

/*-------------------------------------------------------------------------*/

void
CInstallSettingsForm::OnSourceUpActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    CListbox* list = GetWidgetAs< CListbox >( "Sources" );
    if ( GUCEF_NULL != list && list->GetSelectedIndex() >= 0 )
        MoveSourceUp( (UInt32) list->GetSelectedIndex() );
}

/*-------------------------------------------------------------------------*/

void
CInstallSettingsForm::OnSourceDownActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    CListbox* list = GetWidgetAs< CListbox >( "Sources" );
    if ( GUCEF_NULL != list && list->GetSelectedIndex() >= 0 )
        MoveSourceDown( (UInt32) list->GetSelectedIndex() );
}

/*-------------------------------------------------------------------------*/

void
CInstallSettingsForm::OnSourcesSelectionChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    UpdateEnabledRows();
}

/*-------------------------------------------------------------------------*/

void
CInstallSettingsForm::UpdateEnabledRows( void )
{GUCEF_TRACE;

    CListbox* list = GetWidgetAs< CListbox >( "Sources" );
    if ( GUCEF_NULL == list )
        return;
    const Int32 selected = list->GetSelectedIndex();
    const bool hasSources = !m_sourceOrder.empty();
    list->SetEnabled( hasSources );
    CWidget* label = GetWidget( "SourcesLabel" );
    if ( GUCEF_NULL != label )
        label->SetEnabled( hasSources );
    CWidget* up = GetWidget( "SourceUp" );
    if ( GUCEF_NULL != up )
        up->SetEnabled( selected > 0 );
    CWidget* down = GetWidget( "SourceDown" );
    if ( GUCEF_NULL != down )
        down->SetEnabled( selected >= 0 && selected + 1 < (Int32) m_sourceOrder.size() );
}

/*-------------------------------------------------------------------------*/

void
CInstallSettingsForm::ReadSettings( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == GetRootWidget() )
        return;

    {
        CReadingSettingsScope readingSettings( *this );

        if ( GUCEF_NULL != m_locationField )
            m_locationField->SetPath( m_settings.GetInstallLocation() );
        SetWidgetProperty( "DownloadLimit", EWidgetProperty_Value, CORE::UInt32ToString( m_settings.GetDownloadLimitKiBPerSecond() ) );
        SetWidgetProperty( "UploadLimit", EWidgetProperty_Value, CORE::UInt32ToString( m_settings.GetUploadLimitKiBPerSecond() ) );
        SetWidgetProperty( "ParallelDownloads", EWidgetProperty_Value, CORE::UInt32ToString( m_settings.GetParallelDownloads() ) );

        CCombobox* autoUpdate = GetWidgetAs< CCombobox >( "AutoUpdate" );
        if ( GUCEF_NULL != autoUpdate )
        {
            CCombobox::TStringVector items;
            for ( UInt32 i=0; i<(UInt32) AUTOUPDATEMODE_COUNT; ++i )
                items.push_back( AutoUpdateModeToDisplayString( (EAutoUpdateMode) i ) );
            autoUpdate->SetListItems( items );
            autoUpdate->SetSelectedIndex( (Int32) m_settings.GetAutoUpdateMode() );
        }
        SetWidgetProperty( "AllowSeeding", EWidgetProperty_Checked, CORE::BoolToString( m_settings.GetAllowSeeding() ) );

        m_sourceOrder = OrderSources( m_settings.GetSourceOrder() );
        ShowSources( -1 );
    }
    SetHasChanges( false );
}

/*-------------------------------------------------------------------------*/

CInstallSettings
CInstallSettingsForm::GetSettingsFromWidgets( void )
{GUCEF_TRACE;

    CInstallSettings settings( m_settings );
    if ( GUCEF_NULL == GetRootWidget() )
        return settings;

    if ( GUCEF_NULL != m_locationField )
        settings.SetInstallLocation( m_locationField->GetPath() );
    settings.SetDownloadLimitKiBPerSecond( ToUInt32( CORE::StringToFloat( GetWidgetProperty( "DownloadLimit", EWidgetProperty_Value ), 0.0f ) ) );
    settings.SetUploadLimitKiBPerSecond( ToUInt32( CORE::StringToFloat( GetWidgetProperty( "UploadLimit", EWidgetProperty_Value ), 0.0f ) ) );
    settings.SetParallelDownloads( ToUInt32( CORE::StringToFloat( GetWidgetProperty( "ParallelDownloads", EWidgetProperty_Value ), (Float32) m_settings.GetParallelDownloads() ) ) );

    CCombobox* autoUpdate = GetWidgetAs< CCombobox >( "AutoUpdate" );
    if ( GUCEF_NULL != autoUpdate && autoUpdate->GetSelectedIndex() >= 0 )
        settings.SetAutoUpdateMode( (EAutoUpdateMode) autoUpdate->GetSelectedIndex() );
    settings.SetAllowSeeding( CORE::StringToBool( GetWidgetProperty( "AllowSeeding", EWidgetProperty_Checked ), false ) );

    // the sources as listed, then the ones of the settings the application does not have now
    TStringVector order = m_sourceOrder;
    const TStringVector& known = m_settings.GetSourceOrder();
    for ( UInt32 i=0; i<(UInt32) known.size(); ++i )
        if ( !Contains( m_availableSources, known[ i ] ) )
            order.push_back( known[ i ] );
    settings.SetSourceOrder( order );
    return settings;
}

/*-------------------------------------------------------------------------*/

bool
CInstallSettingsForm::ApplySettings( void )
{GUCEF_TRACE;

    m_settings = GetSettingsFromWidgets();
    SetHasChanges( false );
    NotifyObservers( SettingsAppliedEvent );
    return true;
}

/*-------------------------------------------------------------------------*/

const CString&
CInstallSettingsForm::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CString classTypeName = "GUCEF::GUI::CInstallSettingsForm";
    return classTypeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
