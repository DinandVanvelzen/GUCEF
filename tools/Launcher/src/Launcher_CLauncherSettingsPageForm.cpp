/*
 *  Launcher: product launcher and updater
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

#ifndef GUCEF_GUI_CFORMLAYOUT_H
#include "gucefGUI_CFormLayout.h"
#define GUCEF_GUI_CFORMLAYOUT_H
#endif /* GUCEF_GUI_CFORMLAYOUT_H ? */

#ifndef GUCEF_GUI_CCOMBOBOX_H
#include "gucefGUI_CCombobox.h"
#define GUCEF_GUI_CCOMBOBOX_H
#endif /* GUCEF_GUI_CCOMBOBOX_H ? */

#ifndef GUCEF_GUI_CGUIGLOBAL_H
#include "gucefGUI_CGuiGlobal.h"
#define GUCEF_GUI_CGUIGLOBAL_H
#endif /* GUCEF_GUI_CGUIGLOBAL_H ? */

#ifndef GUCEF_GUI_CLOCALIZEDSTRINGS_H
#include "gucefGUI_CLocalizedStrings.h"
#define GUCEF_GUI_CLOCALIZEDSTRINGS_H
#endif /* GUCEF_GUI_CLOCALIZEDSTRINGS_H ? */

#include "Launcher_CLauncherTexts.h"
#include "Launcher_CLauncherSettingsPageForm.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace LAUNCHER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const char* const g_policies[] = { "manual", "download-only", "automatic" };
const UInt32 g_policyCount = (UInt32) ( sizeof( g_policies ) / sizeof( g_policies[ 0 ] ) );

}; /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CLauncherSettingsPageForm::CLauncherSettingsPageForm( void )
    : GUI::CSettingsPageForm()
    , m_settings( GUCEF_NULL )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CLauncherSettingsPageForm::CLauncherSettingsPageForm( CLauncherSettings* settings )
    : GUI::CSettingsPageForm()
    , m_settings( settings )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CLauncherSettingsPageForm::~CLauncherSettingsPageForm()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CLauncherSettingsPageForm::SetLauncherSettings( CLauncherSettings* settings )
{GUCEF_TRACE;

    m_settings = settings;
    ReadSettings();
}

/*-------------------------------------------------------------------------*/

CLauncherSettings*
CLauncherSettingsPageForm::GetLauncherSettings( void ) const
{GUCEF_TRACE;

    return m_settings;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CLauncherSettingsPageForm::GetTitle( void ) const
{GUCEF_TRACE;

    return CLauncherTexts::Get( CLauncherTexts::TEXT_PAGE_LAUNCHER );
}

/*-------------------------------------------------------------------------*/

CORE::CString::StringVector
CLauncherSettingsPageForm::GetLanguageChoices( void ) const
{GUCEF_TRACE;

    CORE::CString::StringVector choices = GUI::CGuiGlobal::Instance()->GetLocalizedStrings().GetAvailableLanguages();
    const CORE::CString current = GUI::CGuiGlobal::Instance()->GetLocalizedStrings().GetLanguage();
    bool found = false;
    for ( size_t i=0; i<choices.size(); ++i )
        if ( choices[ i ] == current )
            found = true;
    if ( !found && !current.IsNULLOrEmpty() )
        choices.push_back( current );
    return choices;
}

/*-------------------------------------------------------------------------*/

void
CLauncherSettingsPageForm::BuildLayout( CORE::CDataNode& layout )
{GUCEF_TRACE;

    CORE::CDataNode* page = GUI::CFormLayout::AddWidgetNode( layout, "Panel", "LauncherSettings", "0,0 0,0", "1,0 1,0" );
    CORE::CDataNode* groups = GUI::CFormLayout::AddWidgetNode( *page, "VBox", "Groups", "0,24 0,24", "1,-48 1,-48" );
    GUI::CFormLayout::SetWidgetNodeProperty( *groups, GUI::EWidgetProperty_Spacing, "10" );

    struct SRow
    {
        const char* name;
        const char* type;
        CLauncherTexts::TTextId text;
    };
    static const SRow rows[] =
    {
        { "Language", "Combobox", CLauncherTexts::TEXT_PAGE_LANGUAGE },
        { "CloseAfterLaunch", "Checkbox", CLauncherTexts::TEXT_PAGE_CLOSE_AFTER_LAUNCH },
        { "ReducedMotion", "Checkbox", CLauncherTexts::TEXT_PAGE_REDUCED_MOTION },
        { "ReducedData", "Checkbox", CLauncherTexts::TEXT_PAGE_REDUCED_DATA },
        { "TextSize", "Spinner", CLauncherTexts::TEXT_PAGE_TEXT_SIZE },
        { "NewsSeconds", "Spinner", CLauncherTexts::TEXT_PAGE_NEWS_SECONDS },
        { "UpdatePolicy", "Combobox", CLauncherTexts::TEXT_PAGE_UPDATE_POLICY }
    };
    for ( UInt32 i=0; i<sizeof( rows ) / sizeof( rows[ 0 ] ); ++i )
    {
        if ( CORE::CString( "Checkbox" ) == rows[ i ].type )
        {
            CORE::CDataNode* box = GUI::CFormLayout::AddWidgetNode( *groups, "Checkbox", rows[ i ].name, "0,0 0,0", "1,0 0,32" );
            GUI::CFormLayout::SetWidgetNodeProperty( *box, GUI::EWidgetProperty_Text, CLauncherTexts::Get( rows[ i ].text ) );
            continue;
        }
        CORE::CDataNode* row = GUI::CFormLayout::AddWidgetNode( *groups, "Panel", CORE::CString( rows[ i ].name ) + "Row", "0,0 0,0", "1,0 0,34" );
        GUI::CFormLayout::SetWidgetNodeProperty( *row, GUI::EWidgetProperty_BackgroundColour, "0,0,0,0" );
        GUI::CFormLayout::SetWidgetNodeProperty( *row, GUI::EWidgetProperty_BorderWidth, "0" );
        CORE::CDataNode* label = GUI::CFormLayout::AddWidgetNode( *row, "Label", CORE::CString( rows[ i ].name ) + "Label", "0,0 0,4", "0.55,-8 0,26" );
        GUI::CFormLayout::SetWidgetNodeProperty( *label, GUI::EWidgetProperty_Text, CLauncherTexts::Get( rows[ i ].text ) );
        GUI::CFormLayout::SetWidgetNodeProperty( *label, GUI::EWidgetProperty_TextOverflow, "Ellipsis" );
        CORE::CDataNode* control = GUI::CFormLayout::AddWidgetNode( *row, rows[ i ].type, rows[ i ].name, "0.55,0 0,0", "0.45,0 0,32" );
        if ( CORE::CString( "Spinner" ) == rows[ i ].type )
        {
            GUI::CFormLayout::SetWidgetNodeProperty( *control, GUI::EWidgetProperty_Min, CORE::CString( "TextSize" ) == rows[ i ].name ? "50" : "0" );
            GUI::CFormLayout::SetWidgetNodeProperty( *control, GUI::EWidgetProperty_Max, CORE::CString( "TextSize" ) == rows[ i ].name ? "300" : "120" );
            GUI::CFormLayout::SetWidgetNodeProperty( *control, GUI::EWidgetProperty_Step, CORE::CString( "TextSize" ) == rows[ i ].name ? "10" : "1" );
        }
    }
    CORE::CDataNode* note = GUI::CFormLayout::AddWidgetNode( *groups, "Label", "RestartNote", "0,0 0,0", "1,0 0,32" );
    GUI::CFormLayout::SetWidgetNodeProperty( *note, GUI::EWidgetProperty_StyleClass, "Muted" );
    GUI::CFormLayout::SetWidgetNodeProperty( *note, GUI::EWidgetProperty_Text, CLauncherTexts::Get( CLauncherTexts::TEXT_PAGE_RESTART_NOTE ) );
}

/*-------------------------------------------------------------------------*/

void
CLauncherSettingsPageForm::ReadSettings( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == GetRootWidget() || GUCEF_NULL == m_settings )
        return;

    SetReadingSettings( true );

    GUI::CCombobox* language = GetWidgetAs< GUI::CCombobox >( "Language" );
    if ( GUCEF_NULL != language )
    {
        const CORE::CString::StringVector choices = GetLanguageChoices();
        GUI::CCombobox::TStringVector items;
        Int32 selected = 0;
        for ( size_t i=0; i<choices.size(); ++i )
        {
            items.push_back( choices[ i ] );
            if ( choices[ i ] == m_settings->GetLanguage() )
                selected = (Int32) i;
        }
        language->SetListItems( items );
        language->SetSelectedIndex( selected );
    }
    GUI::CCombobox* policy = GetWidgetAs< GUI::CCombobox >( "UpdatePolicy" );
    if ( GUCEF_NULL != policy )
    {
        GUI::CCombobox::TStringVector items;
        Int32 selected = 0;
        for ( UInt32 i=0; i<g_policyCount; ++i )
        {
            items.push_back( g_policies[ i ] );
            if ( m_settings->GetDefaultUpdatePolicy() == g_policies[ i ] )
                selected = (Int32) i;
        }
        policy->SetListItems( items );
        policy->SetSelectedIndex( selected );
    }
    SetWidgetProperty( "CloseAfterLaunch", GUI::EWidgetProperty_Checked, CORE::BoolToString( m_settings->GetCloseAfterLaunch() ) );
    SetWidgetProperty( "ReducedMotion", GUI::EWidgetProperty_Checked, CORE::BoolToString( m_settings->GetReducedMotion() ) );
    SetWidgetProperty( "ReducedData", GUI::EWidgetProperty_Checked, CORE::BoolToString( m_settings->GetReducedData() ) );
    SetWidgetProperty( "TextSize", GUI::EWidgetProperty_Value, CORE::ToString( m_settings->GetTextScalePercent() ) );
    SetWidgetProperty( "NewsSeconds", GUI::EWidgetProperty_Value, CORE::ToString( m_settings->GetNewsAdvanceMs() / 1000 ) );

    SetReadingSettings( false );
    SetHasChanges( false );
}

/*-------------------------------------------------------------------------*/

CLauncherSettings
CLauncherSettingsPageForm::GetSettingsFromWidgets( void )
{GUCEF_TRACE;

    CLauncherSettings values;
    if ( GUCEF_NULL != m_settings )
        values = *m_settings;
    if ( GUCEF_NULL == GetRootWidget() )
        return values;

    GUI::CCombobox* language = GetWidgetAs< GUI::CCombobox >( "Language" );
    if ( GUCEF_NULL != language )
    {
        GUI::CCombobox::TStringVector items;
        language->GetListItems( items );
        const Int32 index = language->GetSelectedIndex();
        if ( index >= 0 && (UInt32) index < items.size() )
            values.SetLanguage( items[ (UInt32) index ] );
    }
    GUI::CCombobox* policy = GetWidgetAs< GUI::CCombobox >( "UpdatePolicy" );
    if ( GUCEF_NULL != policy )
    {
        const Int32 index = policy->GetSelectedIndex();
        if ( index >= 0 && (UInt32) index < g_policyCount )
            values.SetDefaultUpdatePolicy( g_policies[ index ] );
    }
    values.SetCloseAfterLaunch( CORE::StringToBool( GetWidgetProperty( "CloseAfterLaunch", GUI::EWidgetProperty_Checked ), values.GetCloseAfterLaunch() ) );
    values.SetReducedMotion( CORE::StringToBool( GetWidgetProperty( "ReducedMotion", GUI::EWidgetProperty_Checked ), values.GetReducedMotion() ) );
    values.SetReducedData( CORE::StringToBool( GetWidgetProperty( "ReducedData", GUI::EWidgetProperty_Checked ), values.GetReducedData() ) );
    values.SetTextScalePercent( CORE::StringToUInt32( GetWidgetProperty( "TextSize", GUI::EWidgetProperty_Value ), values.GetTextScalePercent() ) );
    values.SetNewsAdvanceMs( CORE::StringToUInt32( GetWidgetProperty( "NewsSeconds", GUI::EWidgetProperty_Value ), values.GetNewsAdvanceMs() / 1000 ) * 1000 );
    return values;
}

/*-------------------------------------------------------------------------*/

bool
CLauncherSettingsPageForm::ApplySettings( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_settings )
        return false;
    const CLauncherSettings values = GetSettingsFromWidgets();
    m_settings->SetLanguage( values.GetLanguage() );
    m_settings->SetDefaultUpdatePolicy( values.GetDefaultUpdatePolicy() );
    m_settings->SetCloseAfterLaunch( values.GetCloseAfterLaunch() );
    m_settings->SetReducedMotion( values.GetReducedMotion() );
    m_settings->SetReducedData( values.GetReducedData() );
    m_settings->SetTextScalePercent( values.GetTextScalePercent() );
    m_settings->SetNewsAdvanceMs( values.GetNewsAdvanceMs() );
    SetHasChanges( false );
    NotifyObservers( SettingsAppliedEvent );
    return true;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CLauncherSettingsPageForm::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString typeName = "GUCEF::LAUNCHER::CLauncherSettingsPageForm";
    return typeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace LAUNCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

