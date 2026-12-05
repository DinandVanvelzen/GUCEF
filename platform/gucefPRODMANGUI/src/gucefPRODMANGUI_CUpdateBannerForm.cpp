/*
 *  gucefPRODMANGUI: GUCEF module providing the product forms of a launcher and updater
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

#ifndef GUCEF_GUI_CWIDGET_H
#include "gucefGUI_CWidget.h"
#define GUCEF_GUI_CWIDGET_H
#endif /* GUCEF_GUI_CWIDGET_H ? */

#ifndef GUCEF_GUI_CGUIGLOBAL_H
#include "gucefGUI_CGuiGlobal.h"
#define GUCEF_GUI_CGUIGLOBAL_H
#endif /* GUCEF_GUI_CGUIGLOBAL_H ? */

#ifndef GUCEF_GUI_CLOCALIZEDSTRINGS_H
#include "gucefGUI_CLocalizedStrings.h"
#define GUCEF_GUI_CLOCALIZEDSTRINGS_H
#endif /* GUCEF_GUI_CLOCALIZEDSTRINGS_H ? */

#ifndef GUCEF_PRODMANGUI_CPRODMANGUIGLOBAL_H
#include "gucefPRODMANGUI_CPRODMANGuiGlobal.h"
#define GUCEF_PRODMANGUI_CPRODMANGUIGLOBAL_H
#endif /* GUCEF_PRODMANGUI_CPRODMANGUIGLOBAL_H ? */

#include "gucefPRODMANGUI_CUpdateBannerForm.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PRODMANGUI {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef PRODMAN::CProductStatus TStatus;

const char* const BannerColour = "36,40,50,255";
const char* const BannerBorderColour = "70,76,90,255";
const char* const BannerTextColour = "235,238,244,255";
const char* const BannerFailedTextColour = "255,170,170,255";

/** Text equality that treats every empty text as the same */
bool
SameText( const CORE::CString& first, const CORE::CString& second )
{
    if ( first.IsNULLOrEmpty() || second.IsNULLOrEmpty() )
        return first.IsNULLOrEmpty() && second.IsNULLOrEmpty();
    return first == second;
}

CORE::CString
Pixels( Int32 value )
{
    return CORE::Int32ToString( value );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CUpdateBannerForm::ClassTypeName = "GUCEF::PRODMANGUI::CUpdateBannerForm";
const CORE::CEvent CUpdateBannerForm::WhatsNewRequestedEvent = "GUCEF::PRODMANGUI::CUpdateBannerForm::WhatsNewRequestedEvent";
const CORE::CEvent CUpdateBannerForm::RestartRequestedEvent = "GUCEF::PRODMANGUI::CUpdateBannerForm::RestartRequestedEvent";
const CORE::CEvent CUpdateBannerForm::LaterChosenEvent = "GUCEF::PRODMANGUI::CUpdateBannerForm::LaterChosenEvent";
const CORE::CEvent CUpdateBannerForm::ActionInvokedEvent = "GUCEF::PRODMANGUI::CUpdateBannerForm::ActionInvokedEvent";
const CORE::CEvent CUpdateBannerForm::ActionFailedEvent = "GUCEF::PRODMANGUI::CUpdateBannerForm::ActionFailedEvent";
const CORE::CEvent CUpdateBannerForm::BannerChangedEvent = "GUCEF::PRODMANGUI::CUpdateBannerForm::BannerChangedEvent";

/*-------------------------------------------------------------------------*/

void
CUpdateBannerForm::RegisterEvents( void )
{GUCEF_TRACE;

    WhatsNewRequestedEvent.Initialize();
    RestartRequestedEvent.Initialize();
    LaterChosenEvent.Initialize();
    ActionInvokedEvent.Initialize();
    ActionFailedEvent.Initialize();
    BannerChangedEvent.Initialize();
}

/*-------------------------------------------------------------------------*/

CUpdateBannerForm::CUpdateBannerForm( void )
    : GUI::CFormEx()
    , m_actionForm()
    , m_statusForm()
    , m_manager( GUCEF_NULL )
    , m_productId()
    , m_status()
    , m_hasStatus( false )
    , m_runningVersion()
    , m_staged( false )
    , m_stagedByApplication( false )
    , m_sawDownload( false )
    , m_state( BANNER_HIDDEN )
    , m_shown( false )
    , m_laterActive( false )
    , m_laterUntilMs( 0 )
    , m_laterAvailableSequence( 0 )
    , m_laterDurationMs( DefaultLaterDurationMs )
    , m_clock( GUCEF_NULL )
    , m_messageText()
    , m_frameSubscribed( false )
    , m_fontLineHeight( 0 )
    , m_partsBuilt( false )
{GUCEF_TRACE;

    RegisterEvents();
    SubscribeToTexts();
    m_statusForm.SetLayoutMode( CProductStatusBarForm::LAYOUT_COMPACT );
    m_actionForm.SetHideWhenDisabled( true );
    m_actionForm.SetTextOverride( TStatus::PRODUCTACTION_UPDATE, CPRODMANGuiGlobal::Instance()->GetTexts().Get( CProductTexts::TEXT_UPDATE_NOW ) );
}

/*-------------------------------------------------------------------------*/

CUpdateBannerForm::CUpdateBannerForm( GUI::CIGUIContext* context )
    : GUI::CFormEx( context )
    , m_actionForm( context )
    , m_statusForm( context )
    , m_manager( GUCEF_NULL )
    , m_productId()
    , m_status()
    , m_hasStatus( false )
    , m_runningVersion()
    , m_staged( false )
    , m_stagedByApplication( false )
    , m_sawDownload( false )
    , m_state( BANNER_HIDDEN )
    , m_shown( false )
    , m_laterActive( false )
    , m_laterUntilMs( 0 )
    , m_laterAvailableSequence( 0 )
    , m_laterDurationMs( DefaultLaterDurationMs )
    , m_clock( GUCEF_NULL )
    , m_messageText()
    , m_frameSubscribed( false )
    , m_fontLineHeight( 0 )
    , m_partsBuilt( false )
{GUCEF_TRACE;

    RegisterEvents();
    SubscribeToTexts();
    m_statusForm.SetLayoutMode( CProductStatusBarForm::LAYOUT_COMPACT );
    m_actionForm.SetHideWhenDisabled( true );
    m_actionForm.SetTextOverride( TStatus::PRODUCTACTION_UPDATE, CPRODMANGuiGlobal::Instance()->GetTexts().Get( CProductTexts::TEXT_UPDATE_NOW ) );
}

/*-------------------------------------------------------------------------*/

CUpdateBannerForm::~CUpdateBannerForm()
{GUCEF_TRACE;

    UnsubscribeAllFromObserver();
    m_manager = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CUpdateBannerForm::BuildLayout( CORE::CDataNode& layout, bool asRoot )
{GUCEF_TRACE;

    CORE::CDataNode* root = GUI::CFormLayout::AddWidgetNode( layout, "Panel", "UpdateBannerForm", "0,0 0,0", asRoot ? "0,720 0,48" : "1,0 1,0" );
    GUI::CFormLayout::SetWidgetNodeProperty( *root, GUI::EWidgetProperty_BackgroundColour, BannerColour );
    GUI::CFormLayout::SetWidgetNodeProperty( *root, GUI::EWidgetProperty_BorderColour, BannerBorderColour );
    GUI::CFormLayout::SetWidgetNodeProperty( *root, GUI::EWidgetProperty_BorderWidth, "1" );
    GUI::CFormLayout::SetWidgetNodeProperty( *root, GUI::EWidgetProperty_Visible, "false" );

    CORE::CDataNode* message = GUI::CFormLayout::AddWidgetNode( *root, "Label", "Message", "0,10 0,6", "0,100 0,30" );
    GUI::CFormLayout::SetWidgetNodeProperty( *message, GUI::EWidgetProperty_VTextAlign, "Center" );
    GUI::CFormLayout::SetWidgetNodeProperty( *message, GUI::EWidgetProperty_TextOverflow, "Ellipsis" );
    GUI::CFormLayout::SetWidgetNodeProperty( *message, GUI::EWidgetProperty_InputTransparent, "true" );
    GUI::CFormLayout::SetWidgetNodeProperty( *message, GUI::EWidgetProperty_TextColour, BannerTextColour );

    CORE::CDataNode* status = GUI::CFormLayout::AddWidgetNode( *root, "Panel", "StatusHolder", "0,6 0,6", "0,100 0,30" );
    GUI::CFormLayout::SetWidgetNodeProperty( *status, GUI::EWidgetProperty_BackgroundColour, "0,0,0,0" );
    GUI::CFormLayout::SetWidgetNodeProperty( *status, GUI::EWidgetProperty_BorderColour, "0,0,0,0" );
    GUI::CFormLayout::SetWidgetNodeProperty( *status, GUI::EWidgetProperty_Visible, "false" );

    CORE::CDataNode* action = GUI::CFormLayout::AddWidgetNode( *root, "Panel", "ActionHolder", "1,-120 0,6", "0,110 0,30" );
    GUI::CFormLayout::SetWidgetNodeProperty( *action, GUI::EWidgetProperty_BackgroundColour, "0,0,0,0" );
    GUI::CFormLayout::SetWidgetNodeProperty( *action, GUI::EWidgetProperty_BorderColour, "0,0,0,0" );

    static const char* const buttons[] = { "Later", "WhatsNew", "Restart" };
    for ( UInt32 i=0; i<3; ++i )
    {
        CORE::CDataNode* button = GUI::CFormLayout::AddWidgetNode( *root, "Button", buttons[ i ], "1,-120 0,6", "0,100 0,30" );
        GUI::CFormLayout::SetWidgetNodeProperty( *button, GUI::EWidgetProperty_Focusable, "true" );
        GUI::CFormLayout::SetWidgetNodeProperty( *button, GUI::EWidgetProperty_Visible, "false" );
        if ( 2 == i )
            GUI::CFormLayout::SetWidgetNodeProperty( *button, GUI::EWidgetProperty_StyleClass, "Primary" );
    }
}

/*-------------------------------------------------------------------------*/

bool
CUpdateBannerForm::Build( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == GetContext() )
        return false;
    CORE::CDataNode layout;
    GUI::CFormLayout::InitLayout( layout );
    BuildLayout( layout, true );
    if ( !LoadLayout( layout ) )
        return false;
    const bool shown = Show();
    Refresh( true );        // a strip that has nothing to say is not shown
    return shown;
}

/*-------------------------------------------------------------------------*/

bool
CUpdateBannerForm::Build( GUI::CWidget* placeholder )
{GUCEF_TRACE;

    if ( GUCEF_NULL == placeholder )
        return false;
    SetContext( placeholder->GetContext() );
    SetParent( placeholder );
    CORE::CDataNode layout;
    GUI::CFormLayout::InitLayout( layout );
    BuildLayout( layout, false );
    return LoadLayout( layout );
}

/*-------------------------------------------------------------------------*/

void
CUpdateBannerForm::OnPostLayoutLoad( void )
{GUCEF_TRACE;

    GUI::CFormEx::OnPostLayoutLoad();

    static const char* const buttons[] = { "Later", "WhatsNew", "Restart" };
    for ( UInt32 i=0; i<3; ++i )
    {
        GUI::CWidget* button = GetWidget( buttons[ i ] );
        if ( GUCEF_NULL != button )
        {
            TEventCallback callback( this, &CUpdateBannerForm::OnButtonActivated );
            SubscribeTo( button, GUI::CWidget::ActivatedEvent, callback );
        }
    }

    // the forms of the banner fill their places
    GUI::CWidget* actionHolder = GetWidget( "ActionHolder" );
    GUI::CWidget* statusHolder = GetWidget( "StatusHolder" );
    if ( GUCEF_NULL != actionHolder && GUCEF_NULL != statusHolder )
    {
        if ( !m_partsBuilt )
        {
            TEventCallback invoked( this, &CUpdateBannerForm::OnPartAction );
            SubscribeTo( &m_actionForm, CProductActionForm::ActionInvokedEvent, invoked );
            SubscribeTo( &m_actionForm, CProductActionForm::ActionFailedEvent, invoked );
        }
        m_actionForm.Build( actionHolder );
        m_statusForm.Build( statusHolder );
        m_partsBuilt = true;
    }

    GUI::CGUIContext* context = GetGUIContext();
    if ( GUCEF_NULL != context && !m_frameSubscribed )
    {
        m_frameSubscribed = true;
        TEventCallback frame( this, &CUpdateBannerForm::OnFrameStarted );
        SubscribeTo( context, GUI::CGUIContext::FrameStartedEvent, frame );
    }
    m_fontLineHeight = 0;
    Refresh( true );
}

/*-------------------------------------------------------------------------*/

UInt64
CUpdateBannerForm::Now( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_clock ? m_clock->GetMonotonicTimeInMs() : CORE::CSystemMonotonicClock::Instance().GetMonotonicTimeInMs();
}

/*-------------------------------------------------------------------------*/

Int32
CUpdateBannerForm::TextWidth( GUI::CWidget* widget, const CORE::CString& text ) const
{GUCEF_TRACE;

    GUI::CGUIContext* context = const_cast< CUpdateBannerForm* >( this )->GetGUIContext();
    Int32 width = 0, height = 0;
    if ( GUCEF_NULL != context && GUCEF_NULL != widget && context->MeasureText( widget->GetPropertyRef( GUI::EWidgetProperty_Font ), text, 0, width, height ) )
        return width;
    return (Int32) text.Length() * 8;
}

/*-------------------------------------------------------------------------*/

CUpdateBannerForm::TBannerState
CUpdateBannerForm::ComputeBannerState( const PRODMAN::CProductStatus& status, const CORE::CString& runningVersion, bool staged )
{GUCEF_TRACE;

    if ( status.GetProductId().IsNULLOrEmpty() )
        return BANNER_HIDDEN;
    const TStatus::TProductState state = status.GetState();
    if ( TStatus::PRODUCTSTATE_FAILED == state )
        return BANNER_FAILED;
    if ( staged )
        return BANNER_READY;

    // the update is applied under a program that still runs the old version
    if ( !runningVersion.IsNULLOrEmpty() && !status.GetInstalledVersion().IsNULLOrEmpty() && !( runningVersion == status.GetInstalledVersion() ) )
        return BANNER_READY;

    if ( TStatus::IsBusyState( state ) )
        return BANNER_DOWNLOADING;
    const bool newer = status.GetAvailableSequence() > status.GetInstalledSequence();
    switch ( state )
    {
        case TStatus::PRODUCTSTATE_NOT_INSTALLED:
        case TStatus::PRODUCTSTATE_UPDATE_AVAILABLE:
        {
            if ( status.IsPaused() )
                return BANNER_DOWNLOADING;
            return TStatus::PRODUCTSTATE_UPDATE_AVAILABLE == state ? BANNER_AVAILABLE : BANNER_HIDDEN;
        }
        case TStatus::PRODUCTSTATE_READY:
        case TStatus::PRODUCTSTATE_RUNNING:
            return newer ? BANNER_AVAILABLE : BANNER_HIDDEN;
        case TStatus::PRODUCTSTATE_UNAVAILABLE:
            return TStatus::PRODUCTSTATE_UPDATE_AVAILABLE == status.GetLastKnownState() ? BANNER_AVAILABLE : BANNER_HIDDEN;
        default:
            return BANNER_HIDDEN;
    }
}

/*-------------------------------------------------------------------------*/

void
CUpdateBannerForm::StatusTaken( void )
{GUCEF_TRACE;

    // follows the download to its end: a newer release that was fetched and waits is staged
    if ( m_status.IsBusy() )
        m_sawDownload = true;
    else
    if ( m_sawDownload && TStatus::PRODUCTSTATE_UNAVAILABLE != m_status.GetState() )
    {
        m_sawDownload = false;
        const TStatus::TProductState state = m_status.GetState();
        if ( m_status.GetAvailableSequence() > m_status.GetInstalledSequence() && !m_status.IsPaused() &&
             ( TStatus::PRODUCTSTATE_UPDATE_AVAILABLE == state || TStatus::PRODUCTSTATE_READY == state || TStatus::PRODUCTSTATE_RUNNING == state ) )
            m_staged = true;
    }
    if ( m_status.GetAvailableSequence() <= m_status.GetInstalledSequence() )
        m_staged = false;

    if ( GUCEF_NULL == m_manager )
    {
        m_actionForm.SetStatus( m_status );
        m_statusForm.SetStatus( m_status );
    }
    Refresh( false );
}

/*-------------------------------------------------------------------------*/

void
CUpdateBannerForm::PullStatus( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_manager )
        return;
    TStatus status;
    if ( !m_productId.IsNULLOrEmpty() && m_manager->GetStatus( m_productId, status ) )
        SetStatus( status );
    else
        ClearStatus();
}

/*-------------------------------------------------------------------------*/

void
CUpdateBannerForm::SetProductManager( PRODMAN::CProductManager* manager )
{GUCEF_TRACE;

    if ( manager == m_manager )
        return;
    if ( GUCEF_NULL != m_manager )
        UnsubscribeFrom( m_manager );
    m_manager = manager;
    if ( GUCEF_NULL != m_manager )
    {
        TEventCallback statusCallback( this, &CUpdateBannerForm::OnProductStatusChanged );
        SubscribeTo( m_manager, PRODMAN::CProductManager::ProductStatusChangedEvent, statusCallback );
        TEventCallback listCallback( this, &CUpdateBannerForm::OnProductListChanged );
        SubscribeTo( m_manager, PRODMAN::CProductManager::ProductListChangedEvent, listCallback );
    }
    m_actionForm.SetProductManager( manager );
    m_statusForm.SetProductManager( manager );
    PullStatus();
}

/*-------------------------------------------------------------------------*/

PRODMAN::CProductManager*
CUpdateBannerForm::GetProductManager( void ) const
{GUCEF_TRACE;

    return m_manager;
}

/*-------------------------------------------------------------------------*/

void
CUpdateBannerForm::SetProductId( const CORE::CString& productId )
{GUCEF_TRACE;

    if ( productId.IsNULLOrEmpty() && m_productId.IsNULLOrEmpty() )
        return;
    if ( !productId.IsNULLOrEmpty() && !m_productId.IsNULLOrEmpty() && productId == m_productId )
        return;
    m_productId = productId;
    m_laterActive = false;
    m_staged = false;
    m_sawDownload = false;
    m_actionForm.SetProductId( productId );
    m_statusForm.SetProductId( productId );
    if ( GUCEF_NULL != m_manager )
        PullStatus();
    else
    if ( m_hasStatus && !( !m_productId.IsNULLOrEmpty() && m_status.GetProductId() == m_productId ) )
        ClearStatus();
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CUpdateBannerForm::GetProductId( void ) const
{GUCEF_TRACE;

    return m_productId;
}

/*-------------------------------------------------------------------------*/

void
CUpdateBannerForm::SetStatus( const PRODMAN::CProductStatus& status )
{GUCEF_TRACE;

    m_status = status;
    m_hasStatus = true;
    m_productId = status.GetProductId();
    StatusTaken();
}

/*-------------------------------------------------------------------------*/

void
CUpdateBannerForm::ClearStatus( void )
{GUCEF_TRACE;

    m_status = TStatus();
    m_hasStatus = false;
    m_staged = false;
    m_sawDownload = false;
    if ( GUCEF_NULL == m_manager )
    {
        m_actionForm.ClearStatus();
        m_statusForm.ClearStatus();
    }
    Refresh( false );
}

/*-------------------------------------------------------------------------*/

const PRODMAN::CProductStatus&
CUpdateBannerForm::GetStatus( void ) const
{GUCEF_TRACE;

    return m_status;
}

/*-------------------------------------------------------------------------*/

void
CUpdateBannerForm::SetRunningVersion( const CORE::CString& version )
{GUCEF_TRACE;

    m_runningVersion = version;
    Refresh( false );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CUpdateBannerForm::GetRunningVersion( void ) const
{GUCEF_TRACE;

    return m_runningVersion;
}

/*-------------------------------------------------------------------------*/

void
CUpdateBannerForm::SetUpdateStaged( bool staged )
{GUCEF_TRACE;

    m_stagedByApplication = staged;
    Refresh( false );
}

/*-------------------------------------------------------------------------*/

bool
CUpdateBannerForm::IsUpdateStaged( void ) const
{GUCEF_TRACE;

    return m_stagedByApplication || m_staged;
}

/*-------------------------------------------------------------------------*/

void
CUpdateBannerForm::SetActionSink( CIProductActionSink* sink )
{GUCEF_TRACE;

    m_actionForm.SetActionSink( sink );
}

/*-------------------------------------------------------------------------*/

CIProductActionSink*
CUpdateBannerForm::GetActionSink( void ) const
{GUCEF_TRACE;

    return m_actionForm.GetActionSink();
}

/*-------------------------------------------------------------------------*/

void
CUpdateBannerForm::SetAccentColour( const CAccentColour& accent )
{GUCEF_TRACE;

    m_actionForm.SetAccentColour( accent );
    m_statusForm.SetAccentColour( accent );
}

/*-------------------------------------------------------------------------*/

bool
CUpdateBannerForm::SetAccentColourText( const CORE::CString& text )
{GUCEF_TRACE;

    CAccentColour accent;
    if ( !accent.SetFromText( text ) )
        return false;
    SetAccentColour( accent );
    return true;
}

/*-------------------------------------------------------------------------*/

CUpdateBannerForm::TBannerState
CUpdateBannerForm::GetBannerState( void ) const
{GUCEF_TRACE;

    return m_state;
}

/*-------------------------------------------------------------------------*/

bool
CUpdateBannerForm::IsBannerShown( void ) const
{GUCEF_TRACE;

    return m_shown;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CUpdateBannerForm::GetMessageText( void ) const
{GUCEF_TRACE;

    return m_messageText;
}

/*-------------------------------------------------------------------------*/

void
CUpdateBannerForm::Refresh( bool force )
{GUCEF_TRACE;

    const CProductTexts& texts = CPRODMANGuiGlobal::Instance()->GetTexts();

    TBannerState state = m_hasStatus ? ComputeBannerState( m_status, m_runningVersion, IsUpdateStaged() ) : BANNER_HIDDEN;
    // a source that went away in the middle of the download is still the download
    if ( BANNER_HIDDEN == state && m_hasStatus && m_sawDownload && TStatus::PRODUCTSTATE_UNAVAILABLE == m_status.GetState() )
        state = BANNER_DOWNLOADING;

    // what Later hid comes back: after its time, with a newer release, or when the update is not the offer any more
    if ( m_laterActive && ( BANNER_AVAILABLE != state || Now() >= m_laterUntilMs || m_status.GetAvailableSequence() > m_laterAvailableSequence ) )
        m_laterActive = false;

    const bool shown = BANNER_HIDDEN != state && !( BANNER_AVAILABLE == state && m_laterActive );

    CORE::CString message;
    switch ( state )
    {
        case BANNER_AVAILABLE:
            message = m_status.GetAvailableVersion().IsNULLOrEmpty() ? texts.Get( CProductTexts::TEXT_BANNER_AVAILABLE ) : texts.Format( CProductTexts::TEXT_BANNER_AVAILABLE_V, m_status.GetAvailableVersion() );
            break;
        case BANNER_DOWNLOADING:
            message = m_status.IsPaused() ? texts.Get( CProductTexts::TEXT_BANNER_PAUSED ) : texts.Get( CProductTexts::TEXT_BANNER_DOWNLOADING );
            break;
        case BANNER_READY:
            message = texts.Get( CProductTexts::TEXT_BANNER_READY );
            break;
        case BANNER_FAILED:
            message = m_status.GetLastError().IsNULLOrEmpty() ? texts.Get( CProductTexts::TEXT_BANNER_FAILED_PLAIN ) : texts.Format( CProductTexts::TEXT_BANNER_FAILED, m_status.GetLastError() );
            break;
        default:
            break;
    }

    const bool changed = force || state != m_state || shown != m_shown || !SameText( message, m_messageText );
    m_state = state;
    m_shown = shown;
    m_messageText = message;
    if ( changed )
    {
        ApplyLayout();
        NotifyObservers( BannerChangedEvent );
    }
}

/*-------------------------------------------------------------------------*/

void
CUpdateBannerForm::ApplyLayout( void )
{GUCEF_TRACE;

    GUI::CGUIContext* context = GetGUIContext();
    GUI::CWidget* root = GetRootWidget();
    GUI::CWidget* message = GetWidget( "Message" );
    GUI::CWidget* statusHolder = GetWidget( "StatusHolder" );
    GUI::CWidget* actionHolder = GetWidget( "ActionHolder" );
    GUI::CWidget* later = GetWidget( "Later" );
    GUI::CWidget* whatsNew = GetWidget( "WhatsNew" );
    GUI::CWidget* restart = GetWidget( "Restart" );
    if ( GUCEF_NULL == context || GUCEF_NULL == root || GUCEF_NULL == message || GUCEF_NULL == statusHolder || GUCEF_NULL == actionHolder ||
         GUCEF_NULL == later || GUCEF_NULL == whatsNew || GUCEF_NULL == restart )
        return;

    const CProductTexts& texts = CPRODMANGuiGlobal::Instance()->GetTexts();
    const Int32 line = context->GetLineHeight( message->GetPropertyRef( GUI::EWidgetProperty_Font ) );
    m_fontLineHeight = line;
    const Int32 buttonHeight = line + 14 > 30 ? line + 14 : 30;
    const Int32 bannerHeight = buttonHeight + 12;
    const Int32 pad = 14;

    later->SetProperty( GUI::EWidgetProperty_Text, texts.Get( CProductTexts::TEXT_LATER ) );
    whatsNew->SetProperty( GUI::EWidgetProperty_Text, texts.Get( CProductTexts::TEXT_WHATS_NEW ) );
    restart->SetProperty( GUI::EWidgetProperty_Text, texts.Get( CProductTexts::TEXT_RESTART_NOW ) );

    // the widest word an action button of the banner says, so the strip does not move when the action changes
    Int32 actionWidth = 0;
    static const CProductTexts::TTextId actionTexts[] = { CProductTexts::TEXT_UPDATE_NOW, CProductTexts::TEXT_PAUSE, CProductTexts::TEXT_RESUME, CProductTexts::TEXT_RETRY };
    for ( UInt32 i=0; i<4; ++i )
    {
        const Int32 width = TextWidth( message, texts.Get( actionTexts[ i ] ) );
        if ( width > actionWidth )
            actionWidth = width;
    }
    actionWidth += 2 * pad;
    if ( actionWidth < 96 )
        actionWidth = 96;
    Int32 laterWidth = TextWidth( message, texts.Get( CProductTexts::TEXT_LATER ) ) + 2 * pad;
    if ( laterWidth < 80 )
        laterWidth = 80;
    Int32 whatsNewWidth = TextWidth( message, texts.Get( CProductTexts::TEXT_WHATS_NEW ) ) + 2 * pad;
    if ( whatsNewWidth < 96 )
        whatsNewWidth = 96;
    Int32 restartWidth = TextWidth( message, texts.Get( CProductTexts::TEXT_RESTART_NOW ) ) + 2 * pad;
    if ( restartWidth < 112 )
        restartWidth = 112;

    const bool showMessage = BANNER_AVAILABLE == m_state || BANNER_READY == m_state || BANNER_FAILED == m_state;
    const bool showStatus = BANNER_DOWNLOADING == m_state;
    const bool showAction = BANNER_AVAILABLE == m_state || BANNER_DOWNLOADING == m_state || BANNER_FAILED == m_state;
    const bool showLater = BANNER_AVAILABLE == m_state;
    const bool showRestart = BANNER_READY == m_state;

    // the buttons from the right edge
    Int32 taken = 10;
    const CORE::CString top = "0,6";
    if ( showLater )
    {
        whatsNew->SetProperty( GUI::EWidgetProperty_Position, "1," + Pixels( -( taken + whatsNewWidth ) ) + " " + top );
        whatsNew->SetProperty( GUI::EWidgetProperty_Size, "0," + Pixels( whatsNewWidth ) + " 0," + Pixels( buttonHeight ) );
        taken += whatsNewWidth + 8;
        later->SetProperty( GUI::EWidgetProperty_Position, "1," + Pixels( -( taken + laterWidth ) ) + " " + top );
        later->SetProperty( GUI::EWidgetProperty_Size, "0," + Pixels( laterWidth ) + " 0," + Pixels( buttonHeight ) );
        taken += laterWidth + 8;
    }
    if ( showRestart )
    {
        restart->SetProperty( GUI::EWidgetProperty_Position, "1," + Pixels( -( taken + restartWidth ) ) + " " + top );
        restart->SetProperty( GUI::EWidgetProperty_Size, "0," + Pixels( restartWidth ) + " 0," + Pixels( buttonHeight ) );
        taken += restartWidth + 8;
    }
    if ( showAction )
    {
        actionHolder->SetProperty( GUI::EWidgetProperty_Position, "1," + Pixels( -( taken + actionWidth ) ) + " " + top );
        actionHolder->SetProperty( GUI::EWidgetProperty_Size, "0," + Pixels( actionWidth ) + " 0," + Pixels( buttonHeight ) );
        taken += actionWidth + 8;
    }
    const CORE::CString textSize = "1," + Pixels( -( taken + 18 ) ) + " 0," + Pixels( buttonHeight );
    message->SetProperty( GUI::EWidgetProperty_Position, "0,10 " + top );
    message->SetProperty( GUI::EWidgetProperty_Size, textSize );
    message->SetProperty( GUI::EWidgetProperty_Text, m_messageText );
    message->SetProperty( GUI::EWidgetProperty_Tooltip, m_messageText );
    GUI::CColour textColour;
    GUI::CColour::FromString( BANNER_FAILED == m_state ? BannerFailedTextColour : BannerTextColour, textColour );
    message->SetColourProperty( GUI::EWidgetProperty_TextColour, textColour );
    statusHolder->SetProperty( GUI::EWidgetProperty_Position, "0,6 " + top );
    statusHolder->SetProperty( GUI::EWidgetProperty_Size, textSize );

    message->SetBoolProperty( GUI::EWidgetProperty_Visible, showMessage );
    statusHolder->SetBoolProperty( GUI::EWidgetProperty_Visible, showStatus );
    actionHolder->SetBoolProperty( GUI::EWidgetProperty_Visible, showAction );
    later->SetBoolProperty( GUI::EWidgetProperty_Visible, showLater );
    whatsNew->SetBoolProperty( GUI::EWidgetProperty_Visible, showLater );
    restart->SetBoolProperty( GUI::EWidgetProperty_Visible, showRestart );

    // the strip is as high as its buttons need
    root->SetBoolProperty( GUI::EWidgetProperty_Visible, m_shown );
    if ( GUCEF_NULL == GetParent() )
        root->SetProperty( GUI::EWidgetProperty_Size, "1,0 0," + Pixels( bannerHeight ) );
}

/*-------------------------------------------------------------------------*/

bool
CUpdateBannerForm::Later( void )
{GUCEF_TRACE;

    if ( BANNER_AVAILABLE != m_state || m_laterActive )
        return false;
    m_laterActive = true;
    m_laterUntilMs = Now() + m_laterDurationMs;
    m_laterAvailableSequence = m_status.GetAvailableSequence();
    const CORE::CString id = m_status.GetProductId();
    Refresh( false );
    CORE::TCloneableString data( id );
    NotifyObservers( LaterChosenEvent, &data );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUpdateBannerForm::WhatsNew( void )
{GUCEF_TRACE;

    if ( !m_hasStatus || m_status.GetProductId().IsNULLOrEmpty() )
        return false;
    CORE::TCloneableString data( m_status.GetProductId() );
    NotifyObservers( WhatsNewRequestedEvent, &data );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUpdateBannerForm::RestartNow( void )
{GUCEF_TRACE;

    if ( BANNER_READY != m_state )
        return false;
    CORE::TCloneableString data( m_status.GetProductId() );
    NotifyObservers( RestartRequestedEvent, &data );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CUpdateBannerForm::SetLaterDurationMs( UInt64 durationMs )
{GUCEF_TRACE;

    m_laterDurationMs = durationMs;
}

/*-------------------------------------------------------------------------*/

UInt64
CUpdateBannerForm::GetLaterDurationMs( void ) const
{GUCEF_TRACE;

    return m_laterDurationMs;
}

/*-------------------------------------------------------------------------*/

bool
CUpdateBannerForm::IsLaterActive( void ) const
{GUCEF_TRACE;

    return m_laterActive;
}

/*-------------------------------------------------------------------------*/

void
CUpdateBannerForm::SetClock( const CORE::CIMonotonicClock* clock )
{GUCEF_TRACE;

    m_clock = clock;
}

/*-------------------------------------------------------------------------*/

void
CUpdateBannerForm::Update( UInt32 deltaInMs )
{GUCEF_TRACE;

    if ( m_laterActive )
        Refresh( false );
}

/*-------------------------------------------------------------------------*/

CProductActionForm&
CUpdateBannerForm::GetActionForm( void )
{GUCEF_TRACE;

    return m_actionForm;
}

/*-------------------------------------------------------------------------*/

CProductStatusBarForm&
CUpdateBannerForm::GetStatusBarForm( void )
{GUCEF_TRACE;

    return m_statusForm;
}

/*-------------------------------------------------------------------------*/

bool
CUpdateBannerForm::IsWidgetShown( const CORE::CString& widgetName )
{GUCEF_TRACE;

    GUI::CWidget* widget = GetWidget( widgetName );
    return GUCEF_NULL != widget && widget->GetBoolProperty( GUI::EWidgetProperty_Visible );
}

/*-------------------------------------------------------------------------*/

GUI::CWidget*
CUpdateBannerForm::GetButton( const CORE::CString& widgetName )
{GUCEF_TRACE;

    return GetWidget( widgetName );
}

/*-------------------------------------------------------------------------*/

void
CUpdateBannerForm::OnButtonActivated( CORE::CNotifier* notifier    ,
                                      const CORE::CEvent& eventId  ,
                                      CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( notifier == static_cast< CORE::CNotifier* >( GetWidget( "Later" ) ) )
        Later();
    else
    if ( notifier == static_cast< CORE::CNotifier* >( GetWidget( "WhatsNew" ) ) )
        WhatsNew();
    else
    if ( notifier == static_cast< CORE::CNotifier* >( GetWidget( "Restart" ) ) )
        RestartNow();
}

/*-------------------------------------------------------------------------*/

void
CUpdateBannerForm::OnPartAction( CORE::CNotifier* notifier    ,
                                 const CORE::CEvent& eventId  ,
                                 CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( GUCEF_NULL == eventData )
        return;
    if ( eventId == CProductActionForm::ActionInvokedEvent )
        NotifyObservers( ActionInvokedEvent, eventData );
    else
    if ( eventId == CProductActionForm::ActionFailedEvent )
        NotifyObservers( ActionFailedEvent, eventData );
}

/*-------------------------------------------------------------------------*/

void
CUpdateBannerForm::OnFrameStarted( CORE::CNotifier* notifier    ,
                                   const CORE::CEvent& eventId  ,
                                   CORE::CICloneable* eventData )
{GUCEF_TRACE;

    Update( GUCEF_NULL != eventData ? static_cast< CORE::TCloneableUInt32* >( eventData )->GetData() : 0 );
}

/*-------------------------------------------------------------------------*/

void
CUpdateBannerForm::OnProductStatusChanged( CORE::CNotifier* notifier    ,
                                           const CORE::CEvent& eventId  ,
                                           CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( GUCEF_NULL == eventData || m_productId.IsNULLOrEmpty() )
        return;
    const CORE::CString& id = static_cast< CORE::TCloneableString* >( eventData )->GetData();
    if ( !id.IsNULLOrEmpty() && id == m_productId )
        PullStatus();
}

/*-------------------------------------------------------------------------*/

void
CUpdateBannerForm::OnProductListChanged( CORE::CNotifier* notifier    ,
                                         const CORE::CEvent& eventId  ,
                                         CORE::CICloneable* eventData )
{GUCEF_TRACE;

    PullStatus();
}

/*-------------------------------------------------------------------------*/

void
CUpdateBannerForm::SubscribeToTexts( void )
{GUCEF_TRACE;

    // the forms show their texts again when the language changes or texts are loaded
    GUI::CLocalizedStrings& strings = GUI::CGuiGlobal::Instance()->GetLocalizedStrings();
    TEventCallback callback( this, &CUpdateBannerForm::OnTextsChanged );
    SubscribeTo( &strings, GUI::CLocalizedStrings::LanguageChangedEvent, callback );
    SubscribeTo( &strings, GUI::CLocalizedStrings::TextsChangedEvent, callback );
}

/*-------------------------------------------------------------------------*/

void
CUpdateBannerForm::OnTextsChanged( CORE::CNotifier* notifier    ,
                                   const CORE::CEvent& eventId  ,
                                   CORE::CICloneable* eventData )
{GUCEF_TRACE;

    Refresh( true );
}

/*-------------------------------------------------------------------------*/

void
CUpdateBannerForm::OnNotify( CORE::CNotifier* notifier    ,
                             const CORE::CEvent& eventId  ,
                             CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( CORE::CNotifier::DestructionEvent == eventId && GUCEF_NULL != notifier && notifier == m_manager )
    {
        m_manager = GUCEF_NULL;
        return;
    }
    GUI::CFormEx::OnNotify( notifier, eventId, eventData );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CUpdateBannerForm::GetClassTypeName( void ) const
{GUCEF_TRACE;

    return ClassTypeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMANGUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
