/*
 *  gucefGUI_TestApp: Application for testing gucefGUI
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

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "gucefGUI_TestAssetFormSupport.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

namespace {

using namespace GUITEST;

typedef CORE::CString TString;
typedef GUCEF::vector< TString > TStrings;

TStrings
Names( const char* a = GUCEF_NULL, const char* b = GUCEF_NULL, const char* c = GUCEF_NULL, const char* d = GUCEF_NULL, const char* e = GUCEF_NULL )
{
    TStrings names;
    if ( GUCEF_NULL != a ) names.push_back( a );
    if ( GUCEF_NULL != b ) names.push_back( b );
    if ( GUCEF_NULL != c ) names.push_back( c );
    if ( GUCEF_NULL != d ) names.push_back( d );
    if ( GUCEF_NULL != e ) names.push_back( e );
    return names;
}

/** A context for the settings form: large enough that the page has its room */
GUI::TGuiContextPtr
CreateInstallContext( void )
{
    GUI::TGuiContextPtr contextPtr = CreateFormContext();
    GUI::CGUIContext* context = contextPtr.IsNULL() ? GUCEF_NULL : contextPtr->AsGUIContext();
    if ( GUCEF_NULL != context )
        context->SetLogicalResolution( 1280, 960 );
    return contextPtr;
}

TStrings
ListItems( GUI::CSettingsPageForm* page, const TString& name )
{
    GUI::CListbox* list = page->GetWidgetAs< GUI::CListbox >( name );
    return GUCEF_NULL != list ? list->GetItems() : TStrings();
}

bool
IsEnabled( GUI::CForm* form, const TString& name )
{
    GUI::CWidget* widget = form->GetWidget( name );
    return GUCEF_NULL != widget && widget->GetBoolProperty( "Enabled" ) && widget->IsEffectivelyEnabled();
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformGuiInstallSettingsTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefGUI.InstallSettings" );

    GUCEF_TESTFW_TESTCASE( "InstallSettings: the values, the lower limit of the parallel downloads, the order of sources without empty names and repeats, copy, assignment and comparison" )
    try
    {
        GUI::CInstallSettings settings;
        ASSERT_TRUE( settings.GetInstallLocation().IsNULLOrEmpty() && 0 == settings.GetDownloadLimitKiBPerSecond() && 0 == settings.GetUploadLimitKiBPerSecond() );
        ASSERT_TRUE( (UInt32) GUI::CInstallSettings::DEFAULT_PARALLEL_DOWNLOADS == settings.GetParallelDownloads() && GUI::AUTOUPDATEMODE_DOWNLOAD_ONLY == settings.GetAutoUpdateMode() );
        ASSERT_TRUE( !settings.GetAllowSeeding() && settings.GetSourceOrder().empty() );
        ASSERT_TRUE( "GUCEF::GUI::CInstallSettings" == settings.GetClassTypeName() && "InstallSettings" == GUI::CInstallSettings::ConfigSectionName );

        settings.SetInstallLocation( "/games" );
        settings.SetDownloadLimitKiBPerSecond( 2048 );
        settings.SetUploadLimitKiBPerSecond( 256 );
        settings.SetParallelDownloads( 0 );
        ASSERT_TRUE( (UInt32) GUI::CInstallSettings::MIN_PARALLEL_DOWNLOADS == settings.GetParallelDownloads() );
        settings.SetParallelDownloads( 12 );
        settings.SetAutoUpdateMode( GUI::AUTOUPDATEMODE_INSTALL );
        settings.SetAutoUpdateMode( (GUI::EAutoUpdateMode) 99 );
        settings.SetAllowSeeding( true );
        TStrings order = Names( "lan", "", "cdn", "lan", "peers" );
        settings.SetSourceOrder( order );
        ASSERT_TRUE( 3 == settings.GetSourceOrder().size() && "lan" == settings.GetSourceOrder()[ 0 ] && "cdn" == settings.GetSourceOrder()[ 1 ] && "peers" == settings.GetSourceOrder()[ 2 ] );
        ASSERT_TRUE( "/games" == settings.GetInstallLocation() && 2048 == settings.GetDownloadLimitKiBPerSecond() && 256 == settings.GetUploadLimitKiBPerSecond() );
        ASSERT_TRUE( 12 == settings.GetParallelDownloads() && GUI::AUTOUPDATEMODE_INSTALL == settings.GetAutoUpdateMode() && settings.GetAllowSeeding() );

        GUI::CInstallSettings copy( settings );
        ASSERT_TRUE( copy == settings && !( copy != settings ) );
        GUI::CInstallSettings assigned;
        ASSERT_TRUE( assigned != settings );
        assigned = settings;
        ASSERT_TRUE( assigned == settings && 3 == assigned.GetSourceOrder().size() );
        assigned = assigned;
        ASSERT_TRUE( assigned == settings );
        copy.SetAllowSeeding( false );
        ASSERT_TRUE( copy != settings && settings.GetAllowSeeding() );
        copy = settings;
        TStrings other = Names( "peers", "lan" );
        copy.SetSourceOrder( other );
        ASSERT_TRUE( copy != settings && 3 == settings.GetSourceOrder().size() );

        // the words of the auto update modes
        ASSERT_TRUE( "off" == GUI::AutoUpdateModeToString( GUI::AUTOUPDATEMODE_OFF ) && "downloadOnly" == GUI::AutoUpdateModeToString( GUI::AUTOUPDATEMODE_DOWNLOAD_ONLY ) );
        ASSERT_TRUE( "install" == GUI::AutoUpdateModeToString( GUI::AUTOUPDATEMODE_INSTALL ) && GUI::AutoUpdateModeToString( GUI::AUTOUPDATEMODE_COUNT ).IsNULLOrEmpty() );
        ASSERT_TRUE( "Off" == GUI::AutoUpdateModeToDisplayString( GUI::AUTOUPDATEMODE_OFF ) && "Download only" == GUI::AutoUpdateModeToDisplayString( GUI::AUTOUPDATEMODE_DOWNLOAD_ONLY ) );
        ASSERT_TRUE( "Download and install" == GUI::AutoUpdateModeToDisplayString( GUI::AUTOUPDATEMODE_INSTALL ) );
        ASSERT_TRUE( GUI::AUTOUPDATEMODE_INSTALL == GUI::StringToAutoUpdateMode( "INSTALL", GUI::AUTOUPDATEMODE_OFF ) && GUI::AUTOUPDATEMODE_DOWNLOAD_ONLY == GUI::StringToAutoUpdateMode( "downloadonly", GUI::AUTOUPDATEMODE_OFF ) );
        ASSERT_TRUE( GUI::AUTOUPDATEMODE_OFF == GUI::StringToAutoUpdateMode( "sometimes", GUI::AUTOUPDATEMODE_OFF ) && GUI::AUTOUPDATEMODE_INSTALL == GUI::StringToAutoUpdateMode( "", GUI::AUTOUPDATEMODE_INSTALL ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "InstallSettings: the configuration round trip, a tree without the section, what the section lacks stays as it is" )
    try
    {
        GUI::CInstallSettings settings;
        settings.SetInstallLocation( "D:/Games/Launcher" );
        settings.SetDownloadLimitKiBPerSecond( 4096 );
        settings.SetUploadLimitKiBPerSecond( 512 );
        settings.SetParallelDownloads( 7 );
        settings.SetAutoUpdateMode( GUI::AUTOUPDATEMODE_OFF );
        settings.SetAllowSeeding( true );
        settings.SetSourceOrder( Names( "peers", "cdn", "lan" ) );

        CORE::CDataNode tree( "Config" );
        ASSERT_TRUE( settings.SaveConfig( tree ) );
        ASSERT_TRUE( GUCEF_NULL != tree.FindChild( GUI::CInstallSettings::ConfigSectionName ) );
        GUI::CInstallSettings loaded;
        ASSERT_TRUE( loaded.LoadConfig( tree ) );
        ASSERT_TRUE( loaded == settings );
        ASSERT_TRUE( "peers" == loaded.GetSourceOrder()[ 0 ] && "lan" == loaded.GetSourceOrder()[ 2 ] && GUI::AUTOUPDATEMODE_OFF == loaded.GetAutoUpdateMode() );

        // the section itself is read as well, and saving again over the same tree replaces the sources
        const CORE::CDataNode* section = tree.FindChild( GUI::CInstallSettings::ConfigSectionName );
        GUI::CInstallSettings fromSection;
        ASSERT_TRUE( GUCEF_NULL != section && fromSection.LoadConfig( *section ) && fromSection == settings );
        settings.SetSourceOrder( Names( "lan" ) );
        ASSERT_TRUE( settings.SaveConfig( tree ) );
        GUI::CInstallSettings again;
        ASSERT_TRUE( again.LoadConfig( tree ) && 1 == again.GetSourceOrder().size() && "lan" == again.GetSourceOrder()[ 0 ] );

        // no section: nothing is read; a section with some of the values leaves the others as they are
        GUI::CInstallSettings untouched;
        untouched.SetInstallLocation( "/keep" );
        CORE::CDataNode empty( "Config" );
        ASSERT_FALSE( untouched.LoadConfig( empty ) );
        ASSERT_TRUE( "/keep" == untouched.GetInstallLocation() );
        CORE::CDataNode partialTree( "Config" );
        CORE::CDataNode* partial = partialTree.Structure( GUI::CInstallSettings::ConfigSectionName, '/' );
        partial->SetAttribute( "parallelDownloads", 0 );
        partial->SetAttribute( "autoUpdate", "install" );
        ASSERT_TRUE( untouched.LoadConfig( partialTree ) );
        ASSERT_TRUE( "/keep" == untouched.GetInstallLocation() && 1 == untouched.GetParallelDownloads() && GUI::AUTOUPDATEMODE_INSTALL == untouched.GetAutoUpdateMode() );
        ASSERT_TRUE( !untouched.GetAllowSeeding() && untouched.GetSourceOrder().empty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "InstallSettingsForm: registered as the page Install, titled Downloads & installs; the settings in the widgets and back, Apply notifies" )
    try
    {
        GUI::TGuiContextPtr contextPtr = CreateInstallContext();
        GUI::CGUIContext* context = static_cast< GUI::CGUIContext* >( contextPtr.GetPointerAlways() );
        ASSERT_TRUE( GUCEF_NULL != context );
        ASSERT_TRUE( GUI::CSettingsForm::GetPageFactory().IsConstructible( "Install" ) );

        GUI::CSettingsForm form( context );
        GUI::CInstallSettingsForm* page = static_cast< GUI::CInstallSettingsForm* >( form.AddPage( "Install" ) );
        ASSERT_TRUE( GUCEF_NULL != page && "Downloads & installs" == page->GetTitle() && "GUCEF::GUI::CInstallSettingsForm" == page->GetClassTypeName() );
        ASSERT_TRUE( page == form.GetPage( "Downloads & installs" ) );

        GUI::CInstallSettings settings;
        settings.SetInstallLocation( "/home/dl/Games" );
        settings.SetDownloadLimitKiBPerSecond( 1500 );
        settings.SetUploadLimitKiBPerSecond( 300 );
        settings.SetParallelDownloads( 5 );
        settings.SetAutoUpdateMode( GUI::AUTOUPDATEMODE_INSTALL );
        settings.SetAllowSeeding( true );
        settings.SetSourceOrder( Names( "lan", "cdn", "peers" ) );
        page->SetInstallSettings( settings );
        page->SetAvailableSources( Names( "lan", "cdn", "peers" ) );

        CEventRecorder pageApplied( page, GUI::CSettingsPageForm::SettingsAppliedEvent );
        CEventRecorder pageChanged( page, GUI::CSettingsPageForm::PageChangedEvent );
        ASSERT_TRUE( form.Build() && form.Open() && form.SelectPage( "Downloads & installs" ) );
        context->FlushChanges();

        // the widgets show the settings
        ASSERT_TRUE( GUCEF_NULL != page->GetInstallLocationField() && "/home/dl/Games" == page->GetInstallLocationField()->GetPath() );
        ASSERT_TRUE( 1500 == (Int32) page->GetWidget( "DownloadLimit" )->GetFloatProperty( "Value" ) && 300 == (Int32) page->GetWidget( "UploadLimit" )->GetFloatProperty( "Value" ) );
        ASSERT_TRUE( 5 == (Int32) page->GetWidget( "ParallelDownloads" )->GetFloatProperty( "Value" ) && page->GetWidget( "AllowSeeding" )->GetBoolProperty( "Checked" ) );
        GUI::CCombobox* autoUpdate = page->GetWidgetAs< GUI::CCombobox >( "AutoUpdate" );
        ASSERT_TRUE( GUCEF_NULL != autoUpdate && 2 == autoUpdate->GetSelectedIndex() && "Download and install" == autoUpdate->GetText() );
        GUI::CCombobox::TStringVector modes;
        autoUpdate->GetListItems( modes );
        ASSERT_TRUE( 3 == modes.size() && "Off" == modes[ 0 ] && "Download only" == modes[ 1 ] );
        ASSERT_FALSE( page->HasChanges() );
        ASSERT_TRUE( page->GetSettingsFromWidgets() == settings );

        // the user changes values: the page has changes; nothing is in the settings before Apply
        ASSERT_TRUE( page->GetWidget( "DownloadLimit" )->ChangeValueByUser( "Value", "0" ) );
        ASSERT_TRUE( page->HasChanges() && pageChanged.count >= 1 );
        page->GetInstallLocationField()->SetPath( "/mnt/games" );
        ASSERT_TRUE( page->GetWidget( "ParallelDownloads" )->ChangeValueByUser( "Value", "2" ) );
        autoUpdate->SetSelectedIndex( 1 );
        ClickWidget( context, page->GetWidget( "AllowSeeding" ) );
        ASSERT_FALSE( page->GetWidget( "AllowSeeding" )->GetBoolProperty( "Checked" ) );
        ASSERT_TRUE( 1500 == page->GetInstallSettings().GetDownloadLimitKiBPerSecond() );

        // a spinner holds the lowest number of downloads it can be given
        ASSERT_TRUE( page->GetWidget( "ParallelDownloads" )->ChangeValueByUser( "Value", "0" ) );
        ASSERT_TRUE( (UInt32) GUI::CInstallSettings::MIN_PARALLEL_DOWNLOADS == page->GetSettingsFromWidgets().GetParallelDownloads() );
        ASSERT_TRUE( page->GetWidget( "ParallelDownloads" )->ChangeValueByUser( "Value", "2" ) );

        const GUI::CInstallSettings fromWidgets = page->GetSettingsFromWidgets();
        ASSERT_TRUE( "/mnt/games" == fromWidgets.GetInstallLocation() && 0 == fromWidgets.GetDownloadLimitKiBPerSecond() && 300 == fromWidgets.GetUploadLimitKiBPerSecond() );
        ASSERT_TRUE( 2 == fromWidgets.GetParallelDownloads() && GUI::AUTOUPDATEMODE_DOWNLOAD_ONLY == fromWidgets.GetAutoUpdateMode() && !fromWidgets.GetAllowSeeding() );

        ASSERT_TRUE( page->ApplySettings() );
        ASSERT_TRUE( 1 == pageApplied.count && !page->HasChanges() && page->GetInstallSettings() == fromWidgets );

        // reading again puts the applied settings in the widgets, and a settings object of the application replaces them
        page->ReadSettings();
        ASSERT_TRUE( "/mnt/games" == page->GetInstallLocationField()->GetPath() && 1 == autoUpdate->GetSelectedIndex() && !page->HasChanges() );
        GUI::CInstallSettings replaced;
        replaced.SetInstallLocation( "/srv" );
        replaced.SetAutoUpdateMode( GUI::AUTOUPDATEMODE_OFF );
        page->SetInstallSettings( replaced );
        page->ReadSettings();
        ASSERT_TRUE( "/srv" == page->GetInstallLocationField()->GetPath() && 0 == autoUpdate->GetSelectedIndex() && !page->GetWidget( "AllowSeeding" )->GetBoolProperty( "Checked" ) );

        // the upload limit follows the sharing option
        ASSERT_FALSE( IsEnabled( page, "UploadLimit" ) );
        ClickWidget( context, page->GetWidget( "AllowSeeding" ) );
        ASSERT_TRUE( page->GetWidget( "AllowSeeding" )->GetBoolProperty( "Checked" ) && IsEnabled( page, "UploadLimit" ) );

        // as a page of the settings form: Apply applies the page that has changes and calls the application
        CEventRecorder formApplied( &form, GUI::CSettingsForm::SettingsAppliedEvent );
        ASSERT_TRUE( page->HasChanges() && IsEnabled( &form, "Apply" ) );
        ClickWidget( context, form.GetWidget( "Apply" ) );
        ASSERT_TRUE( 1 == formApplied.count && 2 == pageApplied.count && page->GetInstallSettings().GetAllowSeeding() && "/srv" == page->GetInstallSettings().GetInstallLocation() );
        ASSERT_FALSE( page->HasChanges() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "InstallSettingsForm: the sources in the order of the settings, the available ones that are not in it behind them, up and down, what is not available keeps its place behind the others" )
    try
    {
        GUI::TGuiContextPtr contextPtr = CreateInstallContext();
        GUI::CGUIContext* context = static_cast< GUI::CGUIContext* >( contextPtr.GetPointerAlways() );
        ASSERT_TRUE( GUCEF_NULL != context );

        GUI::CSettingsForm form( context );
        GUI::CInstallSettingsForm* page = static_cast< GUI::CInstallSettingsForm* >( form.AddPage( "Install" ) );
        ASSERT_TRUE( GUCEF_NULL != page );
        GUI::CInstallSettings settings;
        settings.SetSourceOrder( Names( "peers", "gone", "lan" ) );
        page->SetInstallSettings( settings );
        page->SetAvailableSources( Names( "lan", "cdn", "peers" ) );
        CEventRecorder pageChanged( page, GUI::CSettingsPageForm::PageChangedEvent );

        // without a widget yet the order is known
        ASSERT_TRUE( 3 == page->GetAvailableSources().size() && "lan" == page->GetAvailableSources()[ 0 ] );
        ASSERT_TRUE( form.Build() && form.Open() && form.SelectPage( "Downloads & installs" ) );
        context->FlushChanges();

        // the settings first as far as they are available, then what the settings do not mention, in the order of the application
        ASSERT_TRUE( 3 == page->GetSourceOrder().size() && "peers" == page->GetSourceOrder()[ 0 ] && "lan" == page->GetSourceOrder()[ 1 ] && "cdn" == page->GetSourceOrder()[ 2 ] );
        TStrings items = ListItems( page, "Sources" );
        ASSERT_TRUE( 3 == items.size() && "peers" == items[ 0 ] && "lan" == items[ 1 ] && "cdn" == items[ 2 ] );
        ASSERT_FALSE( IsEnabled( page, "SourceUp" ) || IsEnabled( page, "SourceDown" ) );
        ASSERT_TRUE( IsEnabled( page, "Sources" ) );

        // select a source: its neighbours decide which buttons work; the buttons move it
        GUI::CListbox* list = page->GetWidgetAs< GUI::CListbox >( "Sources" );
        list->SetSelectedIndex( 0 );
        context->FlushChanges();
        ASSERT_FALSE( IsEnabled( page, "SourceUp" ) );
        ASSERT_TRUE( IsEnabled( page, "SourceDown" ) );
        ASSERT_FALSE( page->HasChanges() );
        ClickWidget( context, page->GetWidget( "SourceDown" ) );
        items = ListItems( page, "Sources" );
        ASSERT_TRUE( "lan" == items[ 0 ] && "peers" == items[ 1 ] && "cdn" == items[ 2 ] && 1 == list->GetSelectedIndex() );
        ASSERT_TRUE( page->HasChanges() && pageChanged.count >= 1 );
        ASSERT_TRUE( IsEnabled( page, "SourceUp" ) && IsEnabled( page, "SourceDown" ) );
        ClickWidget( context, page->GetWidget( "SourceDown" ) );
        ASSERT_TRUE( 2 == list->GetSelectedIndex() && !IsEnabled( page, "SourceDown" ) );
        ClickWidget( context, page->GetWidget( "SourceUp" ) );
        ClickWidget( context, page->GetWidget( "SourceUp" ) );
        items = ListItems( page, "Sources" );
        ASSERT_TRUE( "peers" == items[ 0 ] && "lan" == items[ 1 ] && "cdn" == items[ 2 ] && 0 == list->GetSelectedIndex() );

        // the ends of the list and an index that is no source
        ASSERT_FALSE( page->MoveSourceUp( 0 ) || page->MoveSourceDown( 2 ) || page->MoveSourceUp( 7 ) || page->MoveSourceDown( 7 ) );
        ASSERT_TRUE( page->MoveSourceUp( 2 ) && "cdn" == page->GetSourceOrder()[ 1 ] && "lan" == page->GetSourceOrder()[ 2 ] );
        ASSERT_TRUE( page->MoveSourceDown( 0 ) && "cdn" == page->GetSourceOrder()[ 0 ] && "peers" == page->GetSourceOrder()[ 1 ] );

        // Apply: the order of the list, then the source the application does not have now
        ASSERT_TRUE( page->ApplySettings() );
        const GUI::CInstallSettings::TStringVector& applied = page->GetInstallSettings().GetSourceOrder();
        ASSERT_TRUE( 4 == applied.size() && "cdn" == applied[ 0 ] && "peers" == applied[ 1 ] && "lan" == applied[ 2 ] && "gone" == applied[ 3 ] );

        // the order set by the application, with sources that are not there and sources that are not mentioned
        page->SetSourceOrder( Names( "cdn", "nothing", "lan" ) );
        ASSERT_TRUE( 3 == page->GetSourceOrder().size() && "cdn" == page->GetSourceOrder()[ 0 ] && "lan" == page->GetSourceOrder()[ 1 ] && "peers" == page->GetSourceOrder()[ 2 ] );
        ASSERT_TRUE( page->HasChanges() );
        items = ListItems( page, "Sources" );
        ASSERT_TRUE( 3 == items.size() && "cdn" == items[ 0 ] && "peers" == items[ 2 ] );

        // the sources the application has change while the page is open: the order that was made stays as far as it can
        page->SetAvailableSources( Names( "peers", "relay", "cdn" ) );
        ASSERT_TRUE( 3 == page->GetSourceOrder().size() && "cdn" == page->GetSourceOrder()[ 0 ] && "peers" == page->GetSourceOrder()[ 1 ] && "relay" == page->GetSourceOrder()[ 2 ] );
        items = ListItems( page, "Sources" );
        ASSERT_TRUE( 3 == items.size() && "relay" == items[ 2 ] );

        // no sources: nothing to pick, the sources of the settings stay
        page->SetAvailableSources( TStrings() );
        ASSERT_TRUE( page->GetSourceOrder().empty() && ListItems( page, "Sources" ).empty() && !IsEnabled( page, "Sources" ) );
        ASSERT_TRUE( page->GetSettingsFromWidgets().GetSourceOrder().size() == page->GetInstallSettings().GetSourceOrder().size() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
