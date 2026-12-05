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

#ifndef GUCEF_CORE_CLONEABLES_H
#include "cloneables.h"
#define GUCEF_CORE_CLONEABLES_H
#endif /* GUCEF_CORE_CLONEABLES_H ? */

#ifndef GUCEF_GUI_CFORMLAYOUT_H
#include "gucefGUI_CFormLayout.h"
#define GUCEF_GUI_CFORMLAYOUT_H
#endif /* GUCEF_GUI_CFORMLAYOUT_H ? */

#ifndef GUCEF_GUI_CGUICONTEXT_H
#include "gucefGUI_CGUIContext.h"
#define GUCEF_GUI_CGUICONTEXT_H
#endif /* GUCEF_GUI_CGUICONTEXT_H ? */

#ifndef GUCEF_GUI_CGUIGLOBAL_H
#include "gucefGUI_CGuiGlobal.h"
#define GUCEF_GUI_CGUIGLOBAL_H
#endif /* GUCEF_GUI_CGUIGLOBAL_H ? */

#ifndef GUCEF_GUI_CLOCALIZEDSTRINGS_H
#include "gucefGUI_CLocalizedStrings.h"
#define GUCEF_GUI_CLOCALIZEDSTRINGS_H
#endif /* GUCEF_GUI_CLOCALIZEDSTRINGS_H ? */

#ifndef GUCEF_PRODMAN_CCONTENTPRODUCTART_H
#include "gucefPRODMAN_CContentProductArt.h"
#define GUCEF_PRODMAN_CCONTENTPRODUCTART_H
#endif /* GUCEF_PRODMAN_CCONTENTPRODUCTART_H ? */

#ifndef GUCEF_PRODMAN_CCONTENTSELECTIONREQUEST_H
#include "gucefPRODMAN_CContentSelectionRequest.h"
#define GUCEF_PRODMAN_CCONTENTSELECTIONREQUEST_H
#endif /* GUCEF_PRODMAN_CCONTENTSELECTIONREQUEST_H ? */

#ifndef GUCEF_PRODMAN_CINSTALLEDPRODUCT_H
#include "gucefPRODMAN_CInstalledProduct.h"
#define GUCEF_PRODMAN_CINSTALLEDPRODUCT_H
#endif /* GUCEF_PRODMAN_CINSTALLEDPRODUCT_H ? */

#include "gucefPRODMANGUI_CPRODMANGuiGlobal.h"
#include "Launcher_CLauncherTexts.h"
#include "Launcher_CLauncherTheme.h"
#include "Launcher_CLauncherShellForm.h"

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

const CORE::CEvent CLauncherShellForm::ProductSelectedEvent = "GUCEF::LAUNCHER::CLauncherShellForm::ProductSelectedEvent";
const CORE::CEvent CLauncherShellForm::SettingsRequestedEvent = "GUCEF::LAUNCHER::CLauncherShellForm::SettingsRequestedEvent";
const CORE::CEvent CLauncherShellForm::AccountRequestedEvent = "GUCEF::LAUNCHER::CLauncherShellForm::AccountRequestedEvent";
const CORE::CEvent CLauncherShellForm::GearActionRequestedEvent = "GUCEF::LAUNCHER::CLauncherShellForm::GearActionRequestedEvent";
const CORE::CEvent CLauncherShellForm::SelfUpdateApplyRequestedEvent = "GUCEF::LAUNCHER::CLauncherShellForm::SelfUpdateApplyRequestedEvent";
const CORE::CEvent CLauncherShellForm::DownloadsToggledEvent = "GUCEF::LAUNCHER::CLauncherShellForm::DownloadsToggledEvent";

/** How long a line of toast stays */
static const UInt32 ToastDurationMs = 7000;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

CORE::CDataNode*
AddW( CORE::CDataNode& parent, const char* type, const char* name, const CORE::CString& position, const CORE::CString& size, const char* styleClass = GUCEF_NULL )
{GUCEF_TRACE;

    CORE::CDataNode* node = GUI::CFormLayout::AddWidgetNode( parent, type, name, position, size );
    if ( GUCEF_NULL != styleClass )
        GUI::CFormLayout::SetWidgetNodeProperty( *node, GUI::EWidgetProperty_StyleClass, styleClass );
    return node;
}

/*-------------------------------------------------------------------------*/

/** A UDim pair as the layout wants it: "xScale,xOffset yScale,yOffset" */
CORE::CString
UD( Float32 xScale, Int32 xOffset, Float32 yScale, Int32 yOffset )
{GUCEF_TRACE;

    return CORE::ToString( xScale ) + "," + CORE::ToString( xOffset ) + " " + CORE::ToString( yScale ) + "," + CORE::ToString( yOffset );
}

/*-------------------------------------------------------------------------*/

Int32
Scaled( Int32 pixels, Int32 lineHeight )
{GUCEF_TRACE;

    return pixels * lineHeight / 22;
}

}; /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
CLauncherShellForm::RegisterEvents( void )
{GUCEF_TRACE;

    ProductSelectedEvent.Initialize();
    SettingsRequestedEvent.Initialize();
    AccountRequestedEvent.Initialize();
    GearActionRequestedEvent.Initialize();
    SelfUpdateApplyRequestedEvent.Initialize();
    DownloadsToggledEvent.Initialize();
}

/*-------------------------------------------------------------------------*/

CLauncherShellForm::CLauncherShellForm( void )
    : GUI::CFormEx()
    , m_manager( GUCEF_NULL )
    , m_sink( GUCEF_NULL )
    , m_feed()
    , m_artBasePath()
    , m_injected()
    , m_hasInjected( false )
    , m_news()
    , m_newsInjected( false )
    , m_newsStore( "direct" )
    , m_newsLanguage( "en" )
    , m_newsFallbackLanguage( "en" )
    , m_newsReducedData( false )
    , m_preferredProduct()
    , m_selected()
    , m_loading( false )
    , m_offline( false )
    , m_offlineDetail()
    , m_catalogueError()
    , m_connection( CONNECTION_CONNECTING )
    , m_storeId( "direct" )
    , m_storeName()
    , m_selfUpdateView( SELFUPDATEVIEW_HIDDEN )
    , m_selfUpdateDetail()
    , m_accountAvailable( false )
    , m_reducedMotion( false )
    , m_newsAdvanceMs( 8000 )
    , m_selfTextWanted( false )
    , m_downloadsShown( false )
    , m_lineHeight( 22 )
    , m_toastRemainingMs( 0 )
    , m_frameSubscribed( false )
    , m_partsBuilt( false )
    , m_lastWidth( 0 )
    , m_lastHeight( 0 )
    , m_newsAreaShown( true )
    , m_lastNewsUtcMs( 0 )
    , m_gearMenu( GUCEF_NULL )
    , m_list()
    , m_action()
    , m_status()
    , m_hero()
    , m_newsForm()
    , m_queueForm()
    , m_queue()
{GUCEF_TRACE;

    Initialize();
}

/*-------------------------------------------------------------------------*/

CLauncherShellForm::CLauncherShellForm( GUI::CIGUIContext* context )
    : GUI::CFormEx( context )
    , m_manager( GUCEF_NULL )
    , m_sink( GUCEF_NULL )
    , m_feed()
    , m_artBasePath()
    , m_injected()
    , m_hasInjected( false )
    , m_news()
    , m_newsInjected( false )
    , m_newsStore( "direct" )
    , m_newsLanguage( "en" )
    , m_newsFallbackLanguage( "en" )
    , m_newsReducedData( false )
    , m_preferredProduct()
    , m_selected()
    , m_loading( false )
    , m_offline( false )
    , m_offlineDetail()
    , m_catalogueError()
    , m_connection( CONNECTION_CONNECTING )
    , m_storeId( "direct" )
    , m_storeName()
    , m_selfUpdateView( SELFUPDATEVIEW_HIDDEN )
    , m_selfUpdateDetail()
    , m_accountAvailable( false )
    , m_reducedMotion( false )
    , m_newsAdvanceMs( 8000 )
    , m_selfTextWanted( false )
    , m_downloadsShown( false )
    , m_lineHeight( 22 )
    , m_toastRemainingMs( 0 )
    , m_frameSubscribed( false )
    , m_partsBuilt( false )
    , m_lastWidth( 0 )
    , m_lastHeight( 0 )
    , m_newsAreaShown( true )
    , m_lastNewsUtcMs( 0 )
    , m_gearMenu( GUCEF_NULL )
    , m_list( context )
    , m_action( context )
    , m_status( context )
    , m_hero( context )
    , m_newsForm( context )
    , m_queueForm( context )
    , m_queue()
{GUCEF_TRACE;

    Initialize();
}

/*-------------------------------------------------------------------------*/

CLauncherShellForm::~CLauncherShellForm()
{GUCEF_TRACE;

    UnsubscribeAllFromObserver();
    m_queueForm.SetModel( GUCEF_NULL );
    m_queue.SetProductManager( GUCEF_NULL );
    GUI::CGUIContext* context = GetGUIContext();
    if ( GUCEF_NULL != context && GUCEF_NULL != m_gearMenu )
    {
        context->DestroyWidget( m_gearMenu );
        m_gearMenu = GUCEF_NULL;
    }
}

/*-------------------------------------------------------------------------*/

void
CLauncherShellForm::Initialize( void )
{GUCEF_TRACE;

    RegisterEvents();
    CLauncherTexts::RegisterDefaultTexts();
    GUI::CLocalizedStrings& strings = GUI::CGuiGlobal::Instance()->GetLocalizedStrings();
    TEventCallback texts( this, &CLauncherShellForm::OnTextsChanged );
    SubscribeTo( &strings, GUI::CLocalizedStrings::LanguageChangedEvent, texts );
    SubscribeTo( &strings, GUI::CLocalizedStrings::TextsChangedEvent, texts );
}

/*-------------------------------------------------------------------------*/

void
CLauncherShellForm::BuildLayout( CORE::CDataNode& layout )
{GUCEF_TRACE;

    const Int32 L = m_lineHeight;
    const Int32 topBar = L * 2 + 16;
    const Int32 bottomBar = L * 4 + 34;
    const Int32 railWidth = Scaled( 92, L );
    const Int32 buttonWidth = Scaled( 118, L );
    const Int32 actionWidth = Scaled( 270, L );
    const Int32 optionsWidth = Scaled( 110, L );
    const Int32 newsWidth = Scaled( 440, L );
    const Int32 newsHeight = Scaled( 300, L );
    const Int32 downloadsWidth = Scaled( 480, L );

    CORE::CDataNode* root = AddW( layout, "Panel", "LauncherShell", "0,0 0,0", "1,0 1,0", "Launcher" );

    // the rail, the hero and the news first: the bars are drawn over their edges
    AddW( *root, "Panel", "RailPlaceholder", UD( 0, 0, 0, topBar ), UD( 0, railWidth, 1, -( topBar + bottomBar ) ), "Rail" );
    AddW( *root, "Panel", "HeroPlaceholder", UD( 0, railWidth, 0, topBar ), UD( 1, -railWidth, 1, -( topBar + bottomBar ) ), "Hero" );
    CORE::CDataNode* news = AddW( *root, "Panel", "NewsPlaceholder", UD( 1, -( newsWidth + 20 ), 1, -( bottomBar + newsHeight + 20 ) ), UD( 0, newsWidth, 0, newsHeight ) );
    GUI::CFormLayout::SetWidgetNodeProperty( *news, GUI::EWidgetProperty_BackgroundColour, "0,0,0,0" );
    GUI::CFormLayout::SetWidgetNodeProperty( *news, GUI::EWidgetProperty_BorderWidth, "0" );

    // the top bar
    CORE::CDataNode* top = AddW( *root, "Panel", "TopBar", "0,0 0,0", UD( 1, 0, 0, topBar ), "Bar" );
    // the title is in the heading font, a third larger than the text
    AddW( *top, "Label", "AppTitle", UD( 0, 16, 0, ( topBar - ( L * 3 / 2 + 4 ) ) / 2 ), UD( 0, Scaled( 150, L ), 0, L * 3 / 2 + 4 ), "Heading" );
    AddW( *top, "Label", "ConnectionLabel", UD( 0, Scaled( 170, L ), 0, ( topBar - L - 4 ) / 2 ), UD( 0, Scaled( 150, L ), 0, L + 4 ), "Muted" );
    CORE::CDataNode* updateText = AddW( *top, "Label", "SelfUpdateText", UD( 0, Scaled( 330, L ), 0, ( topBar - L - 4 ) / 2 ), UD( 1, -( Scaled( 330, L ) + 3 * buttonWidth + 60 + Scaled( 250, L ) ), 0, L + 4 ), "Notice" );
    GUI::CFormLayout::SetWidgetNodeProperty( *updateText, GUI::EWidgetProperty_TextOverflow, "Ellipsis" );
    const Int32 buttonTop = ( topBar - ( L + 14 ) ) / 2;
    AddW( *top, "Button", "SelfUpdateApply", UD( 1, -( 3 * buttonWidth + 36 + Scaled( 250, L ) ), 0, buttonTop ), UD( 0, Scaled( 120, L ), 0, L + 14 ), "Primary" );
    AddW( *top, "Button", "SelfUpdateLater", UD( 1, -( 3 * buttonWidth + 36 + Scaled( 250, L ) - Scaled( 126, L ) ), 0, buttonTop ), UD( 0, Scaled( 80, L ), 0, L + 14 ) );
    AddW( *top, "Button", "AccountButton", UD( 1, -( 3 * buttonWidth + 36 ), 0, buttonTop ), UD( 0, buttonWidth, 0, L + 14 ) );
    AddW( *top, "Button", "DownloadsButton", UD( 1, -( 2 * buttonWidth + 24 ), 0, buttonTop ), UD( 0, buttonWidth, 0, L + 14 ) );
    AddW( *top, "Button", "SettingsButton", UD( 1, -( buttonWidth + 12 ), 0, buttonTop ), UD( 0, buttonWidth, 0, L + 14 ) );

    // the bottom bar
    CORE::CDataNode* bottom = AddW( *root, "Panel", "BottomBar", UD( 0, 0, 1, -bottomBar ), UD( 1, 0, 0, bottomBar ), "Bar" );
    AddW( *bottom, "Panel", "StatusPlaceholder", UD( 0, railWidth + 14, 0, 6 ), UD( 1, -( railWidth + 14 + actionWidth + optionsWidth + 48 ), 1, -12 ) );
    AddW( *bottom, "Button", "OptionsButton", UD( 1, -( actionWidth + optionsWidth + 28 ), 0.5f, -( L + 14 ) / 2 ), UD( 0, optionsWidth, 0, L + 14 ) );
    AddW( *bottom, "Panel", "ActionPlaceholder", UD( 1, -( actionWidth + 12 ), 0, 8 ), UD( 0, actionWidth, 1, -16 ) );

    // a refusal or a problem, over the bottom edge of the hero
    CORE::CDataNode* toast = AddW( *root, "Label", "Toast", UD( 0, railWidth + 16, 1, -( bottomBar + L + 14 ) ), UD( 1, -( railWidth + 32 ), 0, L + 6 ), "Notice" );
    GUI::CFormLayout::SetWidgetNodeProperty( *toast, GUI::EWidgetProperty_InputTransparent, "true" );
    GUI::CFormLayout::SetWidgetNodeProperty( *toast, GUI::EWidgetProperty_Visible, "false" );

    // the downloads over the right of the hero
    CORE::CDataNode* downloads = AddW( *root, "Panel", "DownloadsPanel", UD( 1, -( downloadsWidth + 12 ), 0, topBar + 12 ), UD( 0, downloadsWidth, 1, -( topBar + bottomBar + 24 ) ), "Downloads" );
    GUI::CFormLayout::SetWidgetNodeProperty( *downloads, GUI::EWidgetProperty_Visible, "false" );
    AddW( *downloads, "Panel", "DownloadsHost", "0,6 0,6", "1,-12 1,-12" );
}

/*-------------------------------------------------------------------------*/

bool
CLauncherShellForm::Build( void )
{GUCEF_TRACE;

    GUI::CGUIContext* context = GetGUIContext();
    if ( GUCEF_NULL == context )
        return false;

    const Int32 line = context->GetLineHeight( CLauncherTheme::FontName );
    m_lineHeight = line > 8 ? line : 22;

    CORE::CDataNode layout;
    GUI::CFormLayout::InitLayout( layout );
    BuildLayout( layout );
    if ( !LoadLayout( layout ) )
        return false;
    return Show();
}

/*-------------------------------------------------------------------------*/

void
CLauncherShellForm::OnPostLayoutLoad( void )
{GUCEF_TRACE;

    GUI::CFormEx::OnPostLayoutLoad();
    BuildParts();
}

/*-------------------------------------------------------------------------*/

void
CLauncherShellForm::BuildParts( void )
{GUCEF_TRACE;

    GUI::CGUIContext* context = GetGUIContext();
    if ( GUCEF_NULL == context || m_partsBuilt )
        return;
    m_partsBuilt = true;

    m_list.SetStyle( PRODMANGUI::CProductListForm::STYLE_RAIL );
    m_list.Build( GetWidget( "RailPlaceholder" ) );
    m_hero.SetLineHeight( m_lineHeight );
    m_hero.Build( GetWidget( "HeroPlaceholder" ) );
    m_newsForm.Build( GetWidget( "NewsPlaceholder" ) );
    m_status.Build( GetWidget( "StatusPlaceholder" ) );
    m_action.Build( GetWidget( "ActionPlaceholder" ) );
    m_queueForm.Build( GetWidget( "DownloadsHost" ) );
    m_queueForm.SetModel( &m_queue );

    TEventCallback selection( this, &CLauncherShellForm::OnRailSelection );
    SubscribeTo( &m_list, PRODMANGUI::CProductListForm::SelectionChangedEvent, selection );

    TEventCallback refused( this, &CLauncherShellForm::OnNewsRefused );
    SubscribeTo( &m_newsForm, CNewsCarouselForm::ActionRefusedEvent, refused );

    TEventCallback activated( this, &CLauncherShellForm::OnButtonActivated );
    static const char* const buttons[] = { "SelfUpdateApply", "SelfUpdateLater", "AccountButton", "DownloadsButton", "SettingsButton", "OptionsButton" };
    for ( UInt32 i=0; i<sizeof( buttons ) / sizeof( buttons[ 0 ] ); ++i )
    {
        GUI::CWidget* button = GetWidget( buttons[ i ] );
        if ( GUCEF_NULL != button )
        {
            button->SetProperty( GUI::EWidgetProperty_Focusable, "true" );
            SubscribeTo( button, GUI::CWidget::ActivatedEvent, activated );
        }
    }

    if ( !m_frameSubscribed )
    {
        m_frameSubscribed = true;
        TEventCallback frame( this, &CLauncherShellForm::OnFrameStarted );
        SubscribeTo( context, GUI::CGUIContext::FrameStartedEvent, frame );
    }

    m_newsForm.SetReducedMotion( m_reducedMotion );
    m_newsForm.SetAdvanceIntervalMs( m_newsAdvanceMs );
    ApplyTexts();
    ApplySelfUpdate();
    ApplyNotice();
    SetWidgetVisible( "AccountButton", m_accountAvailable );
}

/*-------------------------------------------------------------------------*/

void
CLauncherShellForm::SetWidgetVisible( const char* widgetName, bool visible )
{GUCEF_TRACE;

    GUI::CWidget* widget = GetWidget( widgetName );
    if ( GUCEF_NULL != widget )
        widget->SetProperty( GUI::EWidgetProperty_Visible, visible ? "true" : "false" );
}

/*-------------------------------------------------------------------------*/

void
CLauncherShellForm::SetWidgetTextOf( const char* widgetName, const CORE::CString& text )
{GUCEF_TRACE;

    GUI::CWidget* widget = GetWidget( widgetName );
    if ( GUCEF_NULL != widget )
        widget->SetProperty( GUI::EWidgetProperty_Text, text );
}

/*-------------------------------------------------------------------------*/

void
CLauncherShellForm::ApplyTexts( void )
{GUCEF_TRACE;

    SetWidgetTextOf( "AppTitle", CLauncherTexts::Get( CLauncherTexts::TEXT_TITLE ).Uppercase() );
    SetWidgetTextOf( "AccountButton", CLauncherTexts::Get( CLauncherTexts::TEXT_ACCOUNT ) );
    SetWidgetTextOf( "DownloadsButton", CLauncherTexts::Get( CLauncherTexts::TEXT_DOWNLOADS ) );
    SetWidgetTextOf( "SettingsButton", CLauncherTexts::Get( CLauncherTexts::TEXT_SETTINGS ) );
    SetWidgetTextOf( "OptionsButton", CLauncherTexts::Get( CLauncherTexts::TEXT_OPTIONS ) );
    SetWidgetTextOf( "SelfUpdateLater", CLauncherTexts::Get( CLauncherTexts::TEXT_LATER ) );

    CLauncherTexts::TTextId connection = CLauncherTexts::TEXT_CONNECTION_CONNECTING;
    if ( CONNECTION_ONLINE == m_connection )
        connection = CLauncherTexts::TEXT_CONNECTION_ONLINE;
    else
    if ( CONNECTION_OFFLINE == m_connection )
        connection = CLauncherTexts::TEXT_CONNECTION_OFFLINE;
    SetWidgetTextOf( "ConnectionLabel", CLauncherTexts::Get( connection ) );

    GUI::CWidget* title = GetWidget( "AppTitle" );
    if ( GUCEF_NULL != title )
        title->SetProperty( GUI::EWidgetProperty_Tooltip, CLauncherTexts::Get( CLauncherTexts::TEXT_TITLE ) );
    GUI::CWidget* downloads = GetWidget( "DownloadsButton" );
    if ( GUCEF_NULL != downloads )
        downloads->SetProperty( GUI::EWidgetProperty_Tooltip, CLauncherTexts::Get( CLauncherTexts::TEXT_DOWNLOADS ) );
    GUI::CWidget* options = GetWidget( "OptionsButton" );
    if ( GUCEF_NULL != options )
        options->SetProperty( GUI::EWidgetProperty_Tooltip, CLauncherTexts::Get( CLauncherTexts::TEXT_VERIFY_REPAIR ) + ", " + CLauncherTexts::Get( CLauncherTexts::TEXT_SHOW_FOLDER ) + ", " + CLauncherTexts::Get( CLauncherTexts::TEXT_UNINSTALL ) );

    ApplySelfUpdate();
    ApplyNotice();
    if ( !m_selected.IsNULLOrEmpty() )
        ApplyProductInfo();
}

/*-------------------------------------------------------------------------*/

void
CLauncherShellForm::ApplySelfUpdate( void )
{GUCEF_TRACE;

    CORE::CString text;
    bool apply = false;
    bool later = false;
    CORE::CString applyText = CLauncherTexts::Get( CLauncherTexts::TEXT_UPDATE_LAUNCHER );
    switch ( m_selfUpdateView )
    {
        case SELFUPDATEVIEW_AVAILABLE :
            text = CLauncherTexts::Format( CLauncherTexts::TEXT_SELFUPDATE_AVAILABLE, m_selfUpdateDetail );
            apply = true;
            later = true;
            applyText = PRODMANGUI::CPRODMANGuiGlobal::Instance()->GetTexts().Get( PRODMANGUI::CProductTexts::TEXT_UPDATE );
            break;
        case SELFUPDATEVIEW_PREPARING :
            text = CLauncherTexts::Get( CLauncherTexts::TEXT_SELFUPDATE_PREPARING );
            break;
        case SELFUPDATEVIEW_STAGED :
            text = CLauncherTexts::Format( CLauncherTexts::TEXT_SELFUPDATE_STAGED, m_selfUpdateDetail );
            apply = true;
            later = true;
            break;
        case SELFUPDATEVIEW_HANDED_OVER :
            text = CLauncherTexts::Get( CLauncherTexts::TEXT_SELFUPDATE_HANDED_OVER );
            break;
        case SELFUPDATEVIEW_FAILED :
            text = CLauncherTexts::Format( CLauncherTexts::TEXT_SELFUPDATE_FAILED, m_selfUpdateDetail );
            break;
        case SELFUPDATEVIEW_STORE :
            text = CLauncherTexts::Format( CLauncherTexts::TEXT_SELFUPDATE_STORE, m_selfUpdateDetail );
            break;
        default :
            break;
    }
    SetWidgetTextOf( "SelfUpdateText", text );
    m_selfTextWanted = !text.IsNULLOrEmpty();
    SetWidgetVisible( "SelfUpdateText", m_selfTextWanted );
    SetWidgetTextOf( "SelfUpdateApply", applyText );
    SetWidgetVisible( "SelfUpdateApply", apply );
    SetWidgetVisible( "SelfUpdateLater", later );
    GUI::CWidget* label = GetWidget( "SelfUpdateText" );
    if ( GUCEF_NULL != label )
        label->SetProperty( GUI::EWidgetProperty_StyleClass, SELFUPDATEVIEW_FAILED == m_selfUpdateView ? "Failure" : "Notice" );
    LayoutTopBar();
}

/*-------------------------------------------------------------------------*/

void
CLauncherShellForm::LayoutTopBar( void )
{GUCEF_TRACE;

    GUI::CWidget* root = GetRootWidget();
    if ( GUCEF_NULL == root || root->GetRect().width <= 0 )
        return;
    const Int32 L = m_lineHeight;
    const Int32 width = root->GetRect().width;
    const Int32 topBar = L * 2 + 16;
    const Int32 buttonWidth = Scaled( 118, L );
    const Int32 buttonTop = ( topBar - ( L + 14 ) ) / 2;
    const Int32 labelTop = ( topBar - ( L + 4 ) ) / 2;

    // from the right: the three buttons, then the answer to the update of the launcher (Update and Later); what is left between the
    // connection line and them is the sentence, which gives way when there is no room for it, and the connection line gives way before the buttons do
    const Int32 rightEdge = width - ( 3 * buttonWidth + 36 ) - 8;
    const Int32 laterWidth = Scaled( 80, L );
    const Int32 applyWidth = Scaled( 120, L );
    const bool buttonsShown = IsWidgetShown( "SelfUpdateApply" );
    const Int32 laterX = rightEdge - laterWidth;
    const Int32 applyX = laterX - 6 - applyWidth;
    const Int32 clusterX = ( IsWidgetShown( "SelfUpdateLater" ) ? applyX : ( buttonsShown ? laterX - 6 - applyWidth + laterWidth + 6 : rightEdge ) );
    Int32 connectionX = Scaled( 170, L );
    const Int32 connectionWidth = Scaled( 130, L );
    bool connectionShown = true;
    Int32 textX = connectionX + connectionWidth + 12;
    Int32 textWidth = clusterX - 8 - textX;
    if ( m_selfTextWanted && textWidth < Scaled( 180, L ) )
    {
        connectionShown = false;
        textX = connectionX;
        textWidth = clusterX - 8 - textX;
    }
    if ( connectionShown && clusterX - 8 < connectionX + connectionWidth )
        connectionShown = false;

    SetWidgetVisible( "ConnectionLabel", connectionShown );
    GUI::CWidget* connection = GetWidget( "ConnectionLabel" );
    if ( GUCEF_NULL != connection )
    {
        connection->SetProperty( GUI::EWidgetProperty_Position, "0," + CORE::ToString( connectionX ) + " 0," + CORE::ToString( labelTop ) );
        connection->SetProperty( GUI::EWidgetProperty_Size, "0," + CORE::ToString( connectionWidth ) + " 0," + CORE::ToString( L + 4 ) );
    }
    const bool textFits = m_selfTextWanted && textWidth >= Scaled( 120, L );
    SetWidgetVisible( "SelfUpdateText", textFits );
    GUI::CWidget* text = GetWidget( "SelfUpdateText" );
    if ( GUCEF_NULL != text )
    {
        text->SetProperty( GUI::EWidgetProperty_Position, "0," + CORE::ToString( textX ) + " 0," + CORE::ToString( labelTop ) );
        text->SetProperty( GUI::EWidgetProperty_Size, "0," + CORE::ToString( textWidth > 0 ? textWidth : 0 ) + " 0," + CORE::ToString( L + 4 ) );
    }
    GUI::CWidget* apply = GetWidget( "SelfUpdateApply" );
    if ( GUCEF_NULL != apply )
    {
        apply->SetProperty( GUI::EWidgetProperty_Position, "0," + CORE::ToString( applyX ) + " 0," + CORE::ToString( buttonTop ) );
        apply->SetProperty( GUI::EWidgetProperty_Size, "0," + CORE::ToString( applyWidth ) + " 0," + CORE::ToString( L + 14 ) );
    }
    GUI::CWidget* later = GetWidget( "SelfUpdateLater" );
    if ( GUCEF_NULL != later )
    {
        later->SetProperty( GUI::EWidgetProperty_Position, "0," + CORE::ToString( laterX ) + " 0," + CORE::ToString( buttonTop ) );
        later->SetProperty( GUI::EWidgetProperty_Size, "0," + CORE::ToString( laterWidth ) + " 0," + CORE::ToString( L + 14 ) );
    }
}

/*-------------------------------------------------------------------------*/

void
CLauncherShellForm::ApplyNotice( void )
{GUCEF_TRACE;

    // what the hero says when there is something to say: loading, a product list that could not be loaded, offline
    if ( m_loading )
        m_hero.SetNotice( CLauncherTexts::Get( CLauncherTexts::TEXT_LOADING ), false );
    else
    if ( !m_catalogueError.IsNULLOrEmpty() )
        m_hero.SetNotice( CLauncherTexts::Format( CLauncherTexts::TEXT_CATALOGUE_FAILED, m_catalogueError ), true );
    else
    if ( m_offline )
        m_hero.SetNotice( CLauncherTexts::Get( CLauncherTexts::TEXT_OFFLINE ) + ( m_offlineDetail.IsNULLOrEmpty() ? CORE::CString::Empty : " (" + m_offlineDetail + ")" ), false );
    else
    if ( m_selected.IsNULLOrEmpty() )
        m_hero.SetNotice( CLauncherTexts::Get( CLauncherTexts::TEXT_NO_PRODUCTS ), false );
    else
        m_hero.SetNotice( CORE::CString::Empty, false );

    // no news area while there is nothing to attach it to, and no options for no product
    SetWidgetVisible( "NewsPlaceholder", m_newsAreaShown && !m_loading && !m_selected.IsNULLOrEmpty() );
    GUI::CWidget* options = GetWidget( "OptionsButton" );
    if ( GUCEF_NULL != options )
        options->SetEnabled( !m_selected.IsNULLOrEmpty() );
}

/*-------------------------------------------------------------------------*/

void
CLauncherShellForm::SetProductManager( PRODMAN::CProductManager* manager )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_manager )
        UnsubscribeFrom( m_manager );
    m_manager = manager;
    m_hasInjected = false;
    m_injected.clear();
    if ( GUCEF_NULL != m_manager )
    {
        TEventCallback changed( this, &CLauncherShellForm::OnManagerChanged );
        SubscribeTo( m_manager, PRODMAN::CProductManager::ProductStatusChangedEvent, changed );
        SubscribeTo( m_manager, PRODMAN::CProductManager::ProductListChangedEvent, changed );
        SubscribeTo( m_manager, PRODMAN::CProductManager::CatalogueRefreshedEvent, changed );
    }
    m_list.SetProductManager( m_manager );
    m_queue.SetProductManager( m_manager );
    m_action.SetProductManager( m_manager );
    m_status.SetProductManager( m_manager );
    if ( !m_selected.IsNULLOrEmpty() )
    {
        const CORE::CString keep = m_selected;
        m_selected.Clear();
        if ( !SelectProduct( keep ) )
            ApplySelection();
    }
    else
        OnManagerChanged( GUCEF_NULL, PRODMAN::CProductManager::ProductListChangedEvent, GUCEF_NULL );
}

/*-------------------------------------------------------------------------*/

PRODMAN::CProductManager*
CLauncherShellForm::GetProductManager( void ) const
{GUCEF_TRACE;

    return m_manager;
}

/*-------------------------------------------------------------------------*/

void
CLauncherShellForm::SetInjectedProducts( const PRODMAN::CProductStatus::TVector& statuses )
{GUCEF_TRACE;

    m_injected = statuses;
    m_hasInjected = true;
    m_list.SetProducts( m_injected );
    m_queue.SetStatuses( m_injected );
    if ( !m_selected.IsNULLOrEmpty() )
    {
        PRODMAN::CProductStatus status;
        if ( !FindStatus( m_selected, status ) )
            m_selected.Clear();
    }
    if ( m_selected.IsNULLOrEmpty() )
    {
        OnManagerChanged( GUCEF_NULL, PRODMAN::CProductManager::ProductListChangedEvent, GUCEF_NULL );
    }
    else
        ApplySelection();
}

/*-------------------------------------------------------------------------*/

bool
CLauncherShellForm::FindStatus( const CORE::CString& productId, PRODMAN::CProductStatus& status ) const
{GUCEF_TRACE;

    if ( m_hasInjected )
    {
        for ( size_t i=0; i<m_injected.size(); ++i )
        {
            if ( m_injected[ i ].GetProductId() == productId )
            {
                status = m_injected[ i ];
                return true;
            }
        }
        return false;
    }
    return GUCEF_NULL != m_manager && m_manager->GetStatus( productId, status );
}

/*-------------------------------------------------------------------------*/

void
CLauncherShellForm::SetContentFeed( const PRODMAN::CContentFeedPtr& feed, const CORE::CString& artBasePath )
{GUCEF_TRACE;

    if ( !m_feed.IsNULL() )
        UnsubscribeFrom( m_feed.GetPointerAlways() );
    m_feed = feed;
    m_artBasePath = artBasePath;
    if ( !m_feed.IsNULL() )
    {
        TEventCallback changed( this, &CLauncherShellForm::OnManagerChanged );
        SubscribeTo( m_feed.GetPointerAlways(), PRODMAN::CIContentFeed::ContentChangedEvent, changed );
    }
    m_hero.SetArtBasePath( artBasePath );
    m_hero.SetContentFeed( feed );
    m_newsForm.SetArtBasePath( artBasePath );
    m_list.SetContentFeed( feed, artBasePath );
    ApplyProductInfo();
}

/*-------------------------------------------------------------------------*/

void
CLauncherShellForm::SetActionSink( PRODMANGUI::CIProductActionSink* sink )
{GUCEF_TRACE;

    m_sink = sink;
    m_action.SetActionSink( sink );
    m_queue.SetActionSink( sink );
}

/*-------------------------------------------------------------------------*/

void
CLauncherShellForm::SetNewsActionRunner( CNewsActionRunner* runner )
{GUCEF_TRACE;

    m_newsForm.SetActionRunner( runner );
}

/*-------------------------------------------------------------------------*/

void
CLauncherShellForm::SetNewsRequest( const CORE::CString& storeId, const CORE::CString& language, const CORE::CString& fallbackLanguage, bool reducedData )
{GUCEF_TRACE;

    m_newsStore = storeId.IsNULLOrEmpty() ? CORE::CString( "direct" ) : storeId;
    m_newsLanguage = language;
    m_newsFallbackLanguage = fallbackLanguage;
    m_newsReducedData = reducedData;
}

/*-------------------------------------------------------------------------*/

void
CLauncherShellForm::RefreshNews( UInt64 nowUtcMs )
{GUCEF_TRACE;

    m_lastNewsUtcMs = nowUtcMs;
    m_newsInjected = false;
    PRODMAN::CResolvedNewsItem::TVector items;
    if ( !m_feed.IsNULL() )
    {
        PRODMAN::CContentSelectionRequest request;
        request.SetNowUtc( nowUtcMs );
        request.SetStore( m_newsStore );
        request.SetLanguage( m_newsLanguage );
        request.SetFallbackLanguage( m_newsFallbackLanguage );
        request.SetProductId( m_selected );
        request.SetReducedData( m_newsReducedData );
        m_feed->GetNews( request, items );
    }
    m_news = items;
    m_newsForm.SetItems( m_news );
}

/*-------------------------------------------------------------------------*/

void
CLauncherShellForm::SetNewsItems( const PRODMAN::CResolvedNewsItem::TVector& items )
{GUCEF_TRACE;

    m_newsInjected = true;
    m_news = items;
    m_newsForm.SetItems( m_news );
}

/*-------------------------------------------------------------------------*/

void
CLauncherShellForm::SetPreferredProduct( const CORE::CString& productId )
{GUCEF_TRACE;

    m_preferredProduct = productId;
    if ( m_selected.IsNULLOrEmpty() && !productId.IsNULLOrEmpty() )
        SelectProduct( productId );
}

/*-------------------------------------------------------------------------*/

bool
CLauncherShellForm::SelectProduct( const CORE::CString& productId )
{GUCEF_TRACE;

    PRODMAN::CProductStatus status;
    if ( productId.IsNULLOrEmpty() || !FindStatus( productId, status ) )
        return false;
    if ( m_selected == productId )
        return true;
    m_selected = productId;
    if ( m_list.GetSelectedProductId() != productId )
        m_list.SelectProduct( productId );
    ApplySelection();
    return true;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CLauncherShellForm::GetSelectedProductId( void ) const
{GUCEF_TRACE;

    return m_selected;
}

/*-------------------------------------------------------------------------*/

void
CLauncherShellForm::ApplySelection( void )
{GUCEF_TRACE;

    PRODMAN::CProductStatus status;
    const bool found = !m_selected.IsNULLOrEmpty() && FindStatus( m_selected, status );
    if ( !found )
    {
        m_action.ClearStatus();
        m_status.ClearStatus();
        m_hero.SetProduct( CORE::CString::Empty, CORE::CString::Empty, CORE::CString::Empty );
        ApplyNotice();
        return;
    }

    if ( m_hasInjected || GUCEF_NULL == m_manager )
    {
        m_action.SetStatus( status );
        m_status.SetStatus( status );
    }
    else
    {
        m_action.SetProductId( m_selected );
        m_status.SetProductId( m_selected );
    }
    ApplyProductInfo();
    ApplyNotice();
    RefreshNews( m_lastNewsUtcMs );

    CORE::TCloneableString id( m_selected );
    NotifyObservers( ProductSelectedEvent, &id );
}

/*-------------------------------------------------------------------------*/

void
CLauncherShellForm::ApplyProductInfo( void )
{GUCEF_TRACE;

    PRODMAN::CProductStatus status;
    if ( m_selected.IsNULLOrEmpty() || !FindStatus( m_selected, status ) )
        return;

    m_hero.SetProduct( m_selected, status.GetName(), status.GetDescription() );
    if ( status.IsStoreManaged() )
    {
        const CORE::CString storeName = !m_storeName.IsNULLOrEmpty() ? m_storeName : status.GetStoreId();
        m_hero.SetStoreBadge( CLauncherTexts::Format( CLauncherTexts::TEXT_STORE_BADGE, storeName ) );
    }
    else
        m_hero.SetStoreBadge( CORE::CString::Empty );

    // the accent colour of the art tints the primary button and the progress
    CORE::CString accent;
    PRODMAN::CContentProductArt art;
    if ( !m_feed.IsNULL() && m_feed->GetProductArt( m_selected, art ) )
        accent = art.GetAccentColour();
    m_action.SetAccentColourText( accent );
    m_status.SetAccentColourText( accent );
}

/*-------------------------------------------------------------------------*/

void
CLauncherShellForm::SetLoading( bool loading )
{GUCEF_TRACE;

    m_loading = loading;
    ApplyNotice();
}

/*-------------------------------------------------------------------------*/

bool
CLauncherShellForm::IsLoading( void ) const
{GUCEF_TRACE;

    return m_loading;
}

/*-------------------------------------------------------------------------*/

void
CLauncherShellForm::SetOffline( bool offline, const CORE::CString& detail )
{GUCEF_TRACE;

    m_offline = offline;
    m_offlineDetail = detail;
    m_connection = offline ? CONNECTION_OFFLINE : CONNECTION_ONLINE;
    SetWidgetTextOf( "ConnectionLabel", CLauncherTexts::Get( offline ? CLauncherTexts::TEXT_CONNECTION_OFFLINE : CLauncherTexts::TEXT_CONNECTION_ONLINE ) );
    ApplyNotice();
}

/*-------------------------------------------------------------------------*/

bool
CLauncherShellForm::IsOffline( void ) const
{GUCEF_TRACE;

    return m_offline;
}

/*-------------------------------------------------------------------------*/

void
CLauncherShellForm::SetCatalogueError( const CORE::CString& reason )
{GUCEF_TRACE;

    m_catalogueError = reason;
    ApplyNotice();
}

/*-------------------------------------------------------------------------*/

void
CLauncherShellForm::SetConnection( TConnection connection )
{GUCEF_TRACE;

    m_connection = connection;
    ApplyTexts();
}

/*-------------------------------------------------------------------------*/

void
CLauncherShellForm::SetStore( const CORE::CString& storeId, const CORE::CString& storeName )
{GUCEF_TRACE;

    m_storeId = storeId.IsNULLOrEmpty() ? CORE::CString( "direct" ) : storeId;
    m_storeName = storeName;
    ApplyProductInfo();
}

/*-------------------------------------------------------------------------*/

void
CLauncherShellForm::SetSelfUpdate( TSelfUpdateView view, const CORE::CString& detail )
{GUCEF_TRACE;

    m_selfUpdateView = view;
    m_selfUpdateDetail = detail;
    ApplySelfUpdate();
}

/*-------------------------------------------------------------------------*/

CLauncherShellForm::TSelfUpdateView
CLauncherShellForm::GetSelfUpdateView( void ) const
{GUCEF_TRACE;

    return m_selfUpdateView;
}

/*-------------------------------------------------------------------------*/

void
CLauncherShellForm::SetAccountAvailable( bool available )
{GUCEF_TRACE;

    m_accountAvailable = available;
    SetWidgetVisible( "AccountButton", available );
}

/*-------------------------------------------------------------------------*/

void
CLauncherShellForm::SetReducedMotion( bool reduced )
{GUCEF_TRACE;

    m_reducedMotion = reduced;
    m_newsForm.SetReducedMotion( reduced );
}

/*-------------------------------------------------------------------------*/

void
CLauncherShellForm::SetNewsAdvanceMs( UInt32 intervalMs )
{GUCEF_TRACE;

    m_newsAdvanceMs = intervalMs;
    m_newsForm.SetAdvanceIntervalMs( intervalMs );
}

/*-------------------------------------------------------------------------*/

void
CLauncherShellForm::ShowToast( const CORE::CString& text, bool failure )
{GUCEF_TRACE;

    GUI::CWidget* toast = GetWidget( "Toast" );
    if ( GUCEF_NULL == toast )
        return;
    toast->SetProperty( GUI::EWidgetProperty_StyleClass, failure ? "Failure" : "Notice" );
    toast->SetProperty( GUI::EWidgetProperty_Text, text );
    toast->SetProperty( GUI::EWidgetProperty_Visible, text.IsNULLOrEmpty() ? "false" : "true" );
    m_toastRemainingMs = text.IsNULLOrEmpty() ? 0 : ToastDurationMs;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CLauncherShellForm::GetToastText( void )
{GUCEF_TRACE;

    return GetWidgetText( "Toast" );
}

/*-------------------------------------------------------------------------*/

void
CLauncherShellForm::ShowDownloads( bool show )
{GUCEF_TRACE;

    if ( m_downloadsShown == show )
        return;
    m_downloadsShown = show;
    SetWidgetVisible( "DownloadsPanel", show );
    if ( show )
        m_queueForm.Refresh();
    Raise( DownloadsToggledEvent );
}

/*-------------------------------------------------------------------------*/

bool
CLauncherShellForm::AreDownloadsShown( void ) const
{GUCEF_TRACE;

    return m_downloadsShown;
}

/*-------------------------------------------------------------------------*/

bool
CLauncherShellForm::IsGearActionAvailable( TGearAction action ) const
{GUCEF_TRACE;

    PRODMAN::CProductStatus status;
    if ( m_selected.IsNULLOrEmpty() || !FindStatus( m_selected, status ) )
        return false;
    const PRODMAN::CProductStatus::TProductState state = status.GetState();
    const bool installed = PRODMAN::CProductStatus::PRODUCTSTATE_NOT_INSTALLED != state && !status.GetInstalledVersion().IsNULLOrEmpty();
    switch ( action )
    {
        case GEAR_VERIFY_REPAIR :
            return installed && status.HasAction( PRODMAN::CProductStatus::PRODUCTACTION_REPAIR );
        case GEAR_SHOW_FOLDER :
            return installed;
        case GEAR_UNINSTALL :
            return installed && !status.IsStoreManaged() && PRODMAN::CProductStatus::PRODUCTSTATE_RUNNING != state &&
                   PRODMAN::CProductStatus::PRODUCTSTATE_DOWNLOADING != state && PRODMAN::CProductStatus::PRODUCTSTATE_APPLYING != state &&
                   PRODMAN::CProductStatus::PRODUCTSTATE_VERIFYING != state && PRODMAN::CProductStatus::PRODUCTSTATE_REPAIRING != state;
        default :
            return false;
    }
}

/*-------------------------------------------------------------------------*/

bool
CLauncherShellForm::ShowGearMenu( void )
{GUCEF_TRACE;

    GUI::CGUIContext* context = GetGUIContext();
    GUI::CWidget* button = GetWidget( "OptionsButton" );
    if ( GUCEF_NULL == context || GUCEF_NULL == button || m_selected.IsNULLOrEmpty() )
        return false;
    if ( GUCEF_NULL == m_gearMenu )
    {
        m_gearMenu = context->CreateWidget( "PopupMenu", "GearMenu", GUCEF_NULL );
        if ( GUCEF_NULL == m_gearMenu )
            return false;
        TEventCallback activated( this, &CLauncherShellForm::OnGearItemActivated );
        SubscribeTo( m_gearMenu, GUI::CWidget::ItemActivatedEvent, activated );
    }
    GUI::CPopupMenu::TStringVector items;
    items.push_back( CLauncherTexts::Get( CLauncherTexts::TEXT_VERIFY_REPAIR ) );
    items.push_back( CLauncherTexts::Get( CLauncherTexts::TEXT_SHOW_FOLDER ) );
    items.push_back( CLauncherTexts::Get( CLauncherTexts::TEXT_UNINSTALL ) );
    GUI::CPopupMenu* menu = static_cast< GUI::CPopupMenu* >( m_gearMenu );
    menu->SetItems( items );
    GUCEF::vector< Int32 > disabled;
    for ( Int32 i=0; i<3; ++i )
        if ( !IsGearActionAvailable( (TGearAction) i ) )
            disabled.push_back( i );
    m_gearMenu->SetIntListProperty( GUI::EWidgetProperty_DisabledItems, disabled );
    context->FlushChanges();
    const GUI::CRect& rect = button->GetRect();
    // the menu opens upward from the options button: the button is at the bottom edge of the window
    const Int32 menuHeight = menu->GetRowHeight() * 3 + 8;
    return menu->ShowAt( rect.left, rect.top - menuHeight );
}

/*-------------------------------------------------------------------------*/

bool
CLauncherShellForm::InvokeGearAction( TGearAction action, CORE::CString& reason )
{GUCEF_TRACE;

    PRODMAN::CProductStatus status;
    if ( m_selected.IsNULLOrEmpty() || !FindStatus( m_selected, status ) )
    {
        reason = "no product is selected";
        return false;
    }
    if ( !IsGearActionAvailable( action ) )
    {
        reason = "the option is not offered for this product now";
        return false;
    }
    switch ( action )
    {
        case GEAR_VERIFY_REPAIR :
        {
            if ( GUCEF_NULL == m_sink )
            {
                reason = "no action sink is set";
                return false;
            }
            return m_sink->Invoke( m_selected, PRODMAN::CProductStatus::PRODUCTACTION_REPAIR, reason );
        }
        case GEAR_SHOW_FOLDER :
        {
            if ( GUCEF_NULL == m_sink )
            {
                reason = "no action sink is set";
                return false;
            }
            CORE::CString folder;
            if ( GUCEF_NULL != m_manager )
            {
                PRODMAN::CInstalledProduct record;
                if ( m_manager->GetInstalledProduct( m_selected, record ) )
                    folder = record.GetNativePath();
            }
            return m_sink->OpenFolder( m_selected, folder, reason );
        }
        case GEAR_UNINSTALL :
        {
            CORE::TCloneableString request( "uninstall:" + m_selected );
            NotifyObservers( GearActionRequestedEvent, &request );
            return true;
        }
        default :
            reason = "unknown option";
            return false;
    }
}

/*-------------------------------------------------------------------------*/

PRODMANGUI::CProductListForm&
CLauncherShellForm::GetProductList( void )
{GUCEF_TRACE;

    return m_list;
}

/*-------------------------------------------------------------------------*/

PRODMANGUI::CProductActionForm&
CLauncherShellForm::GetActionForm( void )
{GUCEF_TRACE;

    return m_action;
}

/*-------------------------------------------------------------------------*/

PRODMANGUI::CProductStatusBarForm&
CLauncherShellForm::GetStatusBar( void )
{GUCEF_TRACE;

    return m_status;
}

/*-------------------------------------------------------------------------*/

CHeroPanelForm&
CLauncherShellForm::GetHeroPanel( void )
{GUCEF_TRACE;

    return m_hero;
}

/*-------------------------------------------------------------------------*/

CNewsCarouselForm&
CLauncherShellForm::GetNewsForm( void )
{GUCEF_TRACE;

    return m_newsForm;
}

/*-------------------------------------------------------------------------*/

GUI::CTransferQueueForm&
CLauncherShellForm::GetQueueForm( void )
{GUCEF_TRACE;

    return m_queueForm;
}

/*-------------------------------------------------------------------------*/

PRODMANGUI::CUpdateQueueModel&
CLauncherShellForm::GetQueueModel( void )
{GUCEF_TRACE;

    return m_queue;
}

/*-------------------------------------------------------------------------*/

GUI::CPopupMenu*
CLauncherShellForm::GetGearMenu( void )
{GUCEF_TRACE;

    return static_cast< GUI::CPopupMenu* >( m_gearMenu );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CLauncherShellForm::GetWidgetText( const CORE::CString& widgetName )
{GUCEF_TRACE;

    GUI::CWidget* widget = GetWidget( widgetName );
    return GUCEF_NULL != widget && widget->GetBoolProperty( GUI::EWidgetProperty_Visible ) ? widget->GetProperty( GUI::EWidgetProperty_Text ) : CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

bool
CLauncherShellForm::IsWidgetShown( const CORE::CString& widgetName )
{GUCEF_TRACE;

    GUI::CWidget* widget = GetWidget( widgetName );
    return GUCEF_NULL != widget && widget->GetBoolProperty( GUI::EWidgetProperty_Visible );
}

/*-------------------------------------------------------------------------*/

bool
CLauncherShellForm::IsNewsAreaShown( void )
{GUCEF_TRACE;

    return m_newsAreaShown && IsWidgetShown( "NewsPlaceholder" );
}

/*-------------------------------------------------------------------------*/

Int32
CLauncherShellForm::GetLineHeight( void ) const
{GUCEF_TRACE;

    return m_lineHeight;
}

/*-------------------------------------------------------------------------*/

void
CLauncherShellForm::Raise( const CORE::CEvent& eventId )
{GUCEF_TRACE;

    NotifyObservers( eventId );
}

/*-------------------------------------------------------------------------*/

void
CLauncherShellForm::ApplyResponsiveLayout( void )
{GUCEF_TRACE;

    GUI::CWidget* root = GetRootWidget();
    if ( GUCEF_NULL == root )
        return;
    const GUI::CRect& rect = root->GetRect();
    if ( rect.width <= 0 || rect.height <= 0 )
        return;
    if ( (UInt32) rect.width == m_lastWidth && (UInt32) rect.height == m_lastHeight )
        return;
    m_lastWidth = (UInt32) rect.width;
    m_lastHeight = (UInt32) rect.height;

    // the news give way to the text of the hero when the window is narrow or low: the hero needs room for its text too
    const Int32 L = m_lineHeight;
    const Int32 needWidth = Scaled( 92, L ) + Scaled( 440, L ) + Scaled( 520, L );
    const Int32 needHeight = L * 2 + 16 + L * 4 + 34 + Scaled( 300, L ) + L * 12;
    // the downloads panel is as wide as a transfer row needs for its sentence (the state, the percentage, the sizes, the rate and the time left),
    // a share of the window within bounds
    GUI::CWidget* downloads = GetWidget( "DownloadsPanel" );
    if ( GUCEF_NULL != downloads )
    {
        const Int32 topBar = L * 2 + 16;
        const Int32 bottomBar = L * 4 + 34;
        Int32 width = rect.width * 6 / 10;
        const Int32 least = Scaled( 480, L );
        const Int32 most = Scaled( 820, L );
        if ( width > most )
            width = most;
        if ( width < least )
            width = least;
        if ( width > rect.width - Scaled( 92, L ) - 24 )
            width = rect.width - Scaled( 92, L ) - 24;
        downloads->SetProperty( GUI::EWidgetProperty_Position, "0," + CORE::ToString( rect.width - width - 12 ) + " 0," + CORE::ToString( topBar + 12 ) );
        downloads->SetProperty( GUI::EWidgetProperty_Size, "0," + CORE::ToString( width ) + " 1,-" + CORE::ToString( topBar + bottomBar + 24 ) );
    }
    LayoutTopBar();
    m_newsAreaShown = rect.width >= needWidth && rect.height >= needHeight;
    SetWidgetVisible( "NewsPlaceholder", m_newsAreaShown && !m_loading && !m_selected.IsNULLOrEmpty() );
}

/*-------------------------------------------------------------------------*/

void
CLauncherShellForm::OnRailSelection( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    CORE::TCloneableString* id = static_cast< CORE::TCloneableString* >( eventData );
    if ( GUCEF_NULL == id )
        return;
    if ( id->GetData().IsNULLOrEmpty() || id->GetData() == m_selected )
        return;
    SelectProduct( id->GetData() );
}

/*-------------------------------------------------------------------------*/

void
CLauncherShellForm::OnButtonActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    GUI::CWidget* button = static_cast< GUI::CWidget* >( notifier );
    if ( GUCEF_NULL == button )
        return;
    const CORE::CString& name = button->GetName();
    if ( name == "SettingsButton" )
        Raise( SettingsRequestedEvent );
    else
    if ( name == "AccountButton" )
        Raise( AccountRequestedEvent );
    else
    if ( name == "DownloadsButton" )
        ShowDownloads( !m_downloadsShown );
    else
    if ( name == "OptionsButton" )
        ShowGearMenu();
    else
    if ( name == "SelfUpdateApply" )
        Raise( SelfUpdateApplyRequestedEvent );
    else
    if ( name == "SelfUpdateLater" )
        SetSelfUpdate( SELFUPDATEVIEW_HIDDEN, CORE::CString::Empty );
}

/*-------------------------------------------------------------------------*/

void
CLauncherShellForm::OnNewsRefused( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    // what a news item asked for and did not get: the player is told why
    CORE::TCloneableString* reason = static_cast< CORE::TCloneableString* >( eventData );
    ShowToast( CLauncherTexts::Format( CLauncherTexts::TEXT_NEWS_REFUSED, GUCEF_NULL != reason ? reason->GetData() : CORE::CString::Empty ), true );
}

/*-------------------------------------------------------------------------*/

void
CLauncherShellForm::OnGearItemActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    GUI::CItemEventData* item = static_cast< GUI::CItemEventData* >( eventData );
    if ( GUCEF_NULL == item || item->index < 0 || item->index > 2 )
        return;
    CORE::CString reason;
    if ( !InvokeGearAction( (TGearAction) item->index, reason ) && !reason.IsNULLOrEmpty() )
        ShowToast( reason, true );
}

/*-------------------------------------------------------------------------*/

void
CLauncherShellForm::OnManagerChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( !m_feed.IsNULL() && notifier == m_feed.GetPointerAlways() )
    {
        RefreshNews( m_lastNewsUtcMs );
        ApplyProductInfo();
        return;
    }

    // a product that comes into view: the first one, or the one that was asked for
    if ( m_selected.IsNULLOrEmpty() )
    {
        if ( !m_preferredProduct.IsNULLOrEmpty() && SelectProduct( m_preferredProduct ) )
            return;
        CORE::CString::StringVector roots;
        if ( m_hasInjected )
        {
            for ( size_t i=0; i<m_injected.size(); ++i )
                if ( m_injected[ i ].GetParentId().IsNULLOrEmpty() )
                    roots.push_back( m_injected[ i ].GetProductId() );
        }
        else
        if ( GUCEF_NULL != m_manager )
            m_manager->GetRootProductIds( roots );
        if ( !roots.empty() )
            SelectProduct( roots[ 0 ] );
        else
            ApplyNotice();
        return;
    }
    PRODMAN::CProductStatus status;
    if ( !FindStatus( m_selected, status ) )
    {
        m_selected.Clear();
        OnManagerChanged( notifier, eventId, eventData );
        return;
    }
    if ( PRODMAN::CProductManager::ProductStatusChangedEvent == eventId )
    {
        CORE::TCloneableString* id = static_cast< CORE::TCloneableString* >( eventData );
        if ( GUCEF_NULL == id || id->GetData() == m_selected )
            ApplyProductInfo();
    }
    else
        ApplyProductInfo();
}

/*-------------------------------------------------------------------------*/

void
CLauncherShellForm::OnFrameStarted( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    UInt32 delta = 0;
    if ( GUCEF_NULL != eventData )
        delta = static_cast< CORE::TCloneableUInt32* >( eventData )->GetData();
    if ( m_toastRemainingMs > 0 )
    {
        if ( delta >= m_toastRemainingMs )
        {
            m_toastRemainingMs = 0;
            SetWidgetVisible( "Toast", false );
        }
        else
            m_toastRemainingMs -= delta;
    }
    ApplyResponsiveLayout();
}

/*-------------------------------------------------------------------------*/

void
CLauncherShellForm::OnTextsChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    ApplyTexts();
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CLauncherShellForm::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString typeName = "GUCEF::LAUNCHER::CLauncherShellForm";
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

