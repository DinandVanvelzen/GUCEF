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

#ifndef GUCEF_GUI_CTRANSFERQUEUEFORM_H
#include "gucefGUI_CTransferQueueForm.h"
#define GUCEF_GUI_CTRANSFERQUEUEFORM_H
#endif /* GUCEF_GUI_CTRANSFERQUEUEFORM_H ? */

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

#include "gucefPRODMANGUI_CProductStatusBarForm.h"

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

/** Milliseconds as the duration the player reads, rounded up to whole seconds */
CORE::CString
DurationText( UInt64 milliseconds )
{
    return GUI::CTransferQueueForm::FormatDuration( ( milliseconds + 999 ) / 1000 );
}

/** Text equality that treats every empty text as the same */
bool
SameText( const CORE::CString& first, const CORE::CString& second )
{
    if ( first.IsNULLOrEmpty() || second.IsNULLOrEmpty() )
        return first.IsNULLOrEmpty() && second.IsNULLOrEmpty();
    return first == second;
}

const char* const NormalTextColour = "230,233,240,255";
const char* const DimTextColour = "170,176,190,255";
const char* const FailedTextColour = "255,150,150,255";

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CProductStatusBarForm::ClassTypeName = "GUCEF::PRODMANGUI::CProductStatusBarForm";

/*-------------------------------------------------------------------------*/

void
CProductStatusBarForm::RegisterEvents( void )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CProductStatusBarForm::CProductStatusBarForm( void )
    : GUI::CFormEx()
    , m_manager( GUCEF_NULL )
    , m_productId()
    , m_status()
    , m_hasStatus( false )
    , m_layoutMode( LAYOUT_FULL )
    , m_accent()
    , m_versionText()
    , m_sizeText()
    , m_messageText()
    , m_detailText()
    , m_progressShown( false )
    , m_progressValue( 0.0f )
    , m_failedLook( false )
    , m_frameSubscribed( false )
    , m_fontLineHeight( 0 )
    , m_applyCount( 0 )
{GUCEF_TRACE;

    RegisterEvents();
    SubscribeToTexts();
}

/*-------------------------------------------------------------------------*/

CProductStatusBarForm::CProductStatusBarForm( GUI::CIGUIContext* context )
    : GUI::CFormEx( context )
    , m_manager( GUCEF_NULL )
    , m_productId()
    , m_status()
    , m_hasStatus( false )
    , m_layoutMode( LAYOUT_FULL )
    , m_accent()
    , m_versionText()
    , m_sizeText()
    , m_messageText()
    , m_detailText()
    , m_progressShown( false )
    , m_progressValue( 0.0f )
    , m_failedLook( false )
    , m_frameSubscribed( false )
    , m_fontLineHeight( 0 )
    , m_applyCount( 0 )
{GUCEF_TRACE;

    RegisterEvents();
    SubscribeToTexts();
}

/*-------------------------------------------------------------------------*/

CProductStatusBarForm::~CProductStatusBarForm()
{GUCEF_TRACE;

    UnsubscribeAllFromObserver();
    m_manager = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CProductStatusBarForm::BuildLayout( CORE::CDataNode& layout, bool asRoot )
{GUCEF_TRACE;

    CORE::CDataNode* root = GUI::CFormLayout::AddWidgetNode( layout, "Panel", "ProductStatusBarForm", "0,0 0,0", asRoot ? "0,480 0,72" : "1,0 1,0" );
    GUI::CFormLayout::SetWidgetNodeProperty( *root, GUI::EWidgetProperty_BackgroundColour, "0,0,0,0" );
    GUI::CFormLayout::SetWidgetNodeProperty( *root, GUI::EWidgetProperty_BorderColour, "0,0,0,0" );

    static const char* const labels[] = { "Version", "Size", "Message", "Detail" };
    for ( UInt32 i=0; i<4; ++i )
    {
        CORE::CDataNode* label = GUI::CFormLayout::AddWidgetNode( *root, "Label", labels[ i ], "0,0 0,0", "0,10 0,10" );
        GUI::CFormLayout::SetWidgetNodeProperty( *label, GUI::EWidgetProperty_VTextAlign, "Center" );
        GUI::CFormLayout::SetWidgetNodeProperty( *label, GUI::EWidgetProperty_TextOverflow, "Ellipsis" );
        GUI::CFormLayout::SetWidgetNodeProperty( *label, GUI::EWidgetProperty_InputTransparent, "true" );
        GUI::CFormLayout::SetWidgetNodeProperty( *label, GUI::EWidgetProperty_TextColour, 2 == i ? NormalTextColour : DimTextColour );
    }
    CORE::CDataNode* progress = GUI::CFormLayout::AddWidgetNode( *root, "ProgressBar", "Progress", "0,0 0,0", "0,10 0,6" );
    GUI::CFormLayout::SetWidgetNodeProperty( *progress, GUI::EWidgetProperty_InputTransparent, "true" );
    GUI::CFormLayout::SetWidgetNodeProperty( *progress, GUI::EWidgetProperty_Min, "0" );
    GUI::CFormLayout::SetWidgetNodeProperty( *progress, GUI::EWidgetProperty_Max, "100" );
    GUI::CFormLayout::SetWidgetNodeProperty( *progress, GUI::EWidgetProperty_Visible, "false" );
}

/*-------------------------------------------------------------------------*/

bool
CProductStatusBarForm::Build( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == GetContext() )
        return false;
    CORE::CDataNode layout;
    GUI::CFormLayout::InitLayout( layout );
    BuildLayout( layout, true );
    if ( !LoadLayout( layout ) )
        return false;
    return Show();
}

/*-------------------------------------------------------------------------*/

bool
CProductStatusBarForm::Build( GUI::CWidget* placeholder )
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
CProductStatusBarForm::OnPostLayoutLoad( void )
{GUCEF_TRACE;

    GUI::CFormEx::OnPostLayoutLoad();

    GUI::CGUIContext* context = GetGUIContext();
    if ( GUCEF_NULL != context && !m_frameSubscribed )
    {
        m_frameSubscribed = true;
        TEventCallback frame( this, &CProductStatusBarForm::OnFrameStarted );
        SubscribeTo( context, GUI::CGUIContext::FrameStartedEvent, frame );
    }
    m_fontLineHeight = 0;
    ApplyLayout();
    Refresh();
    ApplyTexts();
}

/*-------------------------------------------------------------------------*/

void
CProductStatusBarForm::OnFrameStarted( CORE::CNotifier* notifier    ,
                                       const CORE::CEvent& eventId  ,
                                       CORE::CICloneable* eventData )
{GUCEF_TRACE;

    // a change of the font of the theme changes the sizes
    GUI::CGUIContext* context = GetGUIContext();
    GUI::CWidget* message = GetWidget( "Message" );
    if ( GUCEF_NULL != context && GUCEF_NULL != message && context->GetLineHeight( message->GetPropertyRef( GUI::EWidgetProperty_Font ) ) != m_fontLineHeight )
        ApplyLayout();
}

/*-------------------------------------------------------------------------*/

void
CProductStatusBarForm::ApplyLayout( void )
{GUCEF_TRACE;

    GUI::CGUIContext* context = GetGUIContext();
    GUI::CWidget* version = GetWidget( "Version" );
    GUI::CWidget* size = GetWidget( "Size" );
    GUI::CWidget* message = GetWidget( "Message" );
    GUI::CWidget* detail = GetWidget( "Detail" );
    GUI::CWidget* progress = GetWidget( "Progress" );
    if ( GUCEF_NULL == context || GUCEF_NULL == version || GUCEF_NULL == size || GUCEF_NULL == message || GUCEF_NULL == detail || GUCEF_NULL == progress )
        return;

    const Int32 line = context->GetLineHeight( message->GetPropertyRef( GUI::EWidgetProperty_Font ) );
    m_fontLineHeight = line;
    const Int32 row = line + 4;
    Int32 strip = line / 2;
    if ( strip < 6 )
        strip = 6;
    const CORE::CString lineText = CORE::Int32ToString( line );
    const CORE::CString stripText = CORE::Int32ToString( strip );

    if ( LAYOUT_COMPACT == m_layoutMode )
    {
        message->SetProperty( GUI::EWidgetProperty_Position, "0,6 0,4" );
        message->SetProperty( GUI::EWidgetProperty_Size, "0.45,-6 0," + lineText );
        progress->SetProperty( GUI::EWidgetProperty_Position, "0.45,6 0," + CORE::Int32ToString( 4 + ( line - strip ) / 2 ) );
        progress->SetProperty( GUI::EWidgetProperty_Size, "0.25,-8 0," + stripText );
        detail->SetProperty( GUI::EWidgetProperty_Position, "0.7,0 0,4" );
        detail->SetProperty( GUI::EWidgetProperty_Size, "0.3,-6 0," + lineText );
        detail->SetProperty( GUI::EWidgetProperty_HTextAlign, "Right" );
    }
    else
    {
        version->SetProperty( GUI::EWidgetProperty_Position, "0,6 0,4" );
        version->SetProperty( GUI::EWidgetProperty_Size, "0.5,-6 0," + lineText );
        size->SetProperty( GUI::EWidgetProperty_Position, "0.5,0 0,4" );
        size->SetProperty( GUI::EWidgetProperty_Size, "0.5,-6 0," + lineText );
        size->SetProperty( GUI::EWidgetProperty_HTextAlign, "Right" );
        message->SetProperty( GUI::EWidgetProperty_Position, "0,6 0," + CORE::Int32ToString( 4 + row ) );
        message->SetProperty( GUI::EWidgetProperty_Size, "1,-12 0," + lineText );
        progress->SetProperty( GUI::EWidgetProperty_Position, "0,6 0," + CORE::Int32ToString( 4 + 2 * row ) );
        progress->SetProperty( GUI::EWidgetProperty_Size, "1,-12 0," + stripText );
        detail->SetProperty( GUI::EWidgetProperty_Position, "0,6 0," + CORE::Int32ToString( 4 + 2 * row + strip + 4 ) );
        detail->SetProperty( GUI::EWidgetProperty_Size, "1,-12 0," + lineText );
        detail->SetProperty( GUI::EWidgetProperty_HTextAlign, "Left" );
    }
}

/*-------------------------------------------------------------------------*/

Int32
CProductStatusBarForm::GetPreferredHeight( void )
{GUCEF_TRACE;

    if ( 0 == m_fontLineHeight )
        return 0;
    if ( LAYOUT_COMPACT == m_layoutMode )
        return m_fontLineHeight + 8;
    Int32 strip = m_fontLineHeight / 2;
    if ( strip < 6 )
        strip = 6;
    return 4 + 2 * ( m_fontLineHeight + 4 ) + strip + 4 + m_fontLineHeight + 4;
}

/*-------------------------------------------------------------------------*/

void
CProductStatusBarForm::SetLayoutMode( TLayoutMode mode )
{GUCEF_TRACE;

    if ( mode == m_layoutMode )
        return;
    m_layoutMode = mode;
    ApplyLayout();
    m_detailText = ComposeDetail( m_status, CPRODMANGuiGlobal::Instance()->GetTexts(), LAYOUT_COMPACT == m_layoutMode );
    ApplyTexts();
}

/*-------------------------------------------------------------------------*/

CProductStatusBarForm::TLayoutMode
CProductStatusBarForm::GetLayoutMode( void ) const
{GUCEF_TRACE;

    return m_layoutMode;
}

/*-------------------------------------------------------------------------*/

void
CProductStatusBarForm::SetProductManager( PRODMAN::CProductManager* manager )
{GUCEF_TRACE;

    if ( manager == m_manager )
        return;
    if ( GUCEF_NULL != m_manager )
        UnsubscribeFrom( m_manager );
    m_manager = manager;
    if ( GUCEF_NULL != m_manager )
    {
        TEventCallback statusCallback( this, &CProductStatusBarForm::OnProductStatusChanged );
        SubscribeTo( m_manager, PRODMAN::CProductManager::ProductStatusChangedEvent, statusCallback );
        TEventCallback listCallback( this, &CProductStatusBarForm::OnProductListChanged );
        SubscribeTo( m_manager, PRODMAN::CProductManager::ProductListChangedEvent, listCallback );
    }
    PullStatus();
}

/*-------------------------------------------------------------------------*/

PRODMAN::CProductManager*
CProductStatusBarForm::GetProductManager( void ) const
{GUCEF_TRACE;

    return m_manager;
}

/*-------------------------------------------------------------------------*/

void
CProductStatusBarForm::SetProductId( const CORE::CString& productId )
{GUCEF_TRACE;

    if ( productId.IsNULLOrEmpty() && m_productId.IsNULLOrEmpty() )
        return;
    if ( !productId.IsNULLOrEmpty() && !m_productId.IsNULLOrEmpty() && productId == m_productId )
        return;
    m_productId = productId;
    if ( GUCEF_NULL != m_manager )
        PullStatus();
    else
    if ( m_hasStatus && !( !m_productId.IsNULLOrEmpty() && m_status.GetProductId() == m_productId ) )
        ClearStatus();
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CProductStatusBarForm::GetProductId( void ) const
{GUCEF_TRACE;

    return m_productId;
}

/*-------------------------------------------------------------------------*/

void
CProductStatusBarForm::PullStatus( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_manager )
        return;
    PRODMAN::CProductStatus status;
    if ( !m_productId.IsNULLOrEmpty() && m_manager->GetStatus( m_productId, status ) )
        SetStatus( status );
    else
        ClearStatus();
}

/*-------------------------------------------------------------------------*/

void
CProductStatusBarForm::SetStatus( const PRODMAN::CProductStatus& status )
{GUCEF_TRACE;

    m_status = status;
    m_hasStatus = true;
    m_productId = status.GetProductId();
    Refresh();
}

/*-------------------------------------------------------------------------*/

void
CProductStatusBarForm::ClearStatus( void )
{GUCEF_TRACE;

    m_status = PRODMAN::CProductStatus();
    m_hasStatus = false;
    Refresh();
}

/*-------------------------------------------------------------------------*/

const PRODMAN::CProductStatus&
CProductStatusBarForm::GetStatus( void ) const
{GUCEF_TRACE;

    return m_status;
}

/*-------------------------------------------------------------------------*/

void
CProductStatusBarForm::SetAccentColour( const CAccentColour& accent )
{GUCEF_TRACE;

    m_accent = accent;
    ApplyTexts();
}

/*-------------------------------------------------------------------------*/

bool
CProductStatusBarForm::SetAccentColourText( const CORE::CString& text )
{GUCEF_TRACE;

    CAccentColour accent;
    if ( !accent.SetFromText( text ) )
        return false;
    SetAccentColour( accent );
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CProductStatusBarForm::ComposeVersion( const PRODMAN::CProductStatus& status, const CProductTexts& texts )
{GUCEF_TRACE;

    if ( status.GetInstalledVersion().IsNULLOrEmpty() )
    {
        if ( status.GetChannel().IsNULLOrEmpty() || status.GetProductId().IsNULLOrEmpty() )
            return CORE::CString::Empty;
        return texts.Format( CProductTexts::TEXT_CHANNEL, status.GetChannel() );
    }
    if ( status.GetChannel().IsNULLOrEmpty() )
        return texts.Format( CProductTexts::TEXT_VERSION, status.GetInstalledVersion() );
    return texts.Format( CProductTexts::TEXT_VERSION_CHANNEL, status.GetInstalledVersion(), status.GetChannel() );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CProductStatusBarForm::ComposeSize( const PRODMAN::CProductStatus& status, const CProductTexts& texts )
{GUCEF_TRACE;

    if ( 0 == status.GetBytesTotal() )
        return CORE::CString::Empty;
    const TStatus::TProductState state = status.GetState();
    if ( TStatus::PRODUCTSTATE_NOT_INSTALLED != state && TStatus::PRODUCTSTATE_UPDATE_AVAILABLE != state && !TStatus::IsBusyState( state ) )
        return CORE::CString::Empty;
    return texts.Format( CProductTexts::TEXT_DOWNLOAD_SIZE, GUI::CTransferQueueForm::FormatSize( status.GetBytesTotal() ) );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CProductStatusBarForm::ComposeMessage( const PRODMAN::CProductStatus& status, const CProductTexts& texts )
{GUCEF_TRACE;

    if ( status.GetProductId().IsNULLOrEmpty() )
        return texts.Get( CProductTexts::TEXT_MSG_NO_PRODUCT );

    const CORE::CString& phase = status.GetPhaseText();
    switch ( status.GetState() )
    {
        case TStatus::PRODUCTSTATE_NOT_INSTALLED:
        {
            if ( status.IsPaused() )
                return texts.Get( CProductTexts::TEXT_MSG_PAUSED );
            if ( PRODMAN::CIEntitlementProvider::ENTITLEMENT_PURCHASABLE == status.GetEntitlement() )
                return status.GetPriceText().IsNULLOrEmpty() ? texts.Get( CProductTexts::TEXT_FOR_SALE ) : texts.Format( CProductTexts::TEXT_MSG_FOR_SALE, status.GetPriceText() );
            if ( PRODMAN::CIEntitlementProvider::ENTITLEMENT_LOCKED == status.GetEntitlement() )
                return texts.Get( CProductTexts::TEXT_MSG_LOCKED );
            return texts.Get( CProductTexts::TEXT_MSG_NOT_INSTALLED );
        }
        case TStatus::PRODUCTSTATE_UPDATE_AVAILABLE:
        {
            if ( status.IsPaused() )
                return texts.Get( CProductTexts::TEXT_MSG_PAUSED );
            if ( !status.GetAvailableVersion().IsNULLOrEmpty() )
                return texts.Format( CProductTexts::TEXT_NEW_VERSION, status.GetAvailableVersion() );
            return texts.Get( CProductTexts::TEXT_UPDATE_AVAILABLE );
        }
        case TStatus::PRODUCTSTATE_QUEUED:
        case TStatus::PRODUCTSTATE_DOWNLOADING:
        case TStatus::PRODUCTSTATE_VERIFYING:
        case TStatus::PRODUCTSTATE_APPLYING:
        case TStatus::PRODUCTSTATE_REPAIRING:
        {
            // the phase the engine reports is the better word when there is one
            if ( phase == "checking" )
                return texts.Get( CProductTexts::TEXT_MSG_CHECKING );
            if ( phase == "downloading" )
                return texts.Get( CProductTexts::TEXT_MSG_DOWNLOADING );
            if ( phase == "verifying" )
                return texts.Get( CProductTexts::TEXT_MSG_VERIFYING );
            if ( phase == "applying" )
                return texts.Get( CProductTexts::TEXT_MSG_APPLYING );
            if ( phase == "waiting" )
                return texts.Get( CProductTexts::TEXT_MSG_QUEUED );
            switch ( status.GetState() )
            {
                case TStatus::PRODUCTSTATE_QUEUED:      return texts.Get( CProductTexts::TEXT_MSG_QUEUED );
                case TStatus::PRODUCTSTATE_DOWNLOADING: return texts.Get( CProductTexts::TEXT_MSG_DOWNLOADING );
                case TStatus::PRODUCTSTATE_VERIFYING:   return texts.Get( CProductTexts::TEXT_MSG_VERIFYING );
                case TStatus::PRODUCTSTATE_APPLYING:    return texts.Get( CProductTexts::TEXT_MSG_APPLYING );
                default:                                return texts.Get( CProductTexts::TEXT_MSG_REPAIRING );
            }
        }
        case TStatus::PRODUCTSTATE_READY:
            return texts.Get( CProductTexts::TEXT_MSG_UP_TO_DATE );
        case TStatus::PRODUCTSTATE_RUNNING:
            return texts.Get( CProductTexts::TEXT_MSG_RUNNING );
        case TStatus::PRODUCTSTATE_FAILED:
        {
            if ( status.GetLastError().IsNULLOrEmpty() )
                return texts.Get( CProductTexts::TEXT_MSG_FAILED_PLAIN );
            if ( status.GetRetryInMs() > 0 )
                return texts.Format( CProductTexts::TEXT_MSG_FAILED_RETRY, status.GetLastError(), DurationText( status.GetRetryInMs() ) );
            return texts.Format( CProductTexts::TEXT_MSG_FAILED, status.GetLastError() );
        }
        case TStatus::PRODUCTSTATE_UNAVAILABLE:
        default:
        {
            if ( status.GetRetryInMs() > 0 )
                return texts.Format( CProductTexts::TEXT_MSG_WAITING_RETRY, DurationText( status.GetRetryInMs() ) );
            return texts.Get( CProductTexts::TEXT_MSG_WAITING_SOURCE );
        }
    }
}

/*-------------------------------------------------------------------------*/

CORE::CString
CProductStatusBarForm::ComposeDetail( const PRODMAN::CProductStatus& status, const CProductTexts& texts, bool compact )
{GUCEF_TRACE;

    if ( !status.IsBusy() )
        return CORE::CString::Empty;

    CORE::CString detail;
    if ( !compact && status.GetBytesTotal() > 0 )
        detail = texts.Format( CProductTexts::TEXT_PROGRESS_OF, GUI::CTransferQueueForm::FormatSize( status.GetBytesDone() ), GUI::CTransferQueueForm::FormatSize( status.GetBytesTotal() ) );
    if ( status.GetBytesPerSecond() >= 1.0 )
    {
        if ( !detail.IsNULLOrEmpty() )
            detail += ", ";
        detail += GUI::CTransferQueueForm::FormatRate( (UInt64) status.GetBytesPerSecond() );
    }
    if ( status.GetEtaMs() >= 0 && status.GetBytesPerSecond() >= 1.0 )
    {
        if ( !detail.IsNULLOrEmpty() )
            detail += ", ";
        detail += texts.Format( CProductTexts::TEXT_TIME_LEFT, DurationText( (UInt64) status.GetEtaMs() ) );
    }
    return detail;
}

/*-------------------------------------------------------------------------*/

void
CProductStatusBarForm::Refresh( void )
{GUCEF_TRACE;

    const CProductTexts& texts = CPRODMANGuiGlobal::Instance()->GetTexts();
    CORE::CString version, size, message, detail;
    bool progressShown = false;
    Float32 progressValue = 0.0f;
    bool failed = false;
    if ( m_hasStatus )
    {
        version = ComposeVersion( m_status, texts );
        size = ComposeSize( m_status, texts );
        message = ComposeMessage( m_status, texts );
        detail = ComposeDetail( m_status, texts, LAYOUT_COMPACT == m_layoutMode );
        progressShown = m_status.IsBusy();
        progressValue = progressShown ? m_status.GetProgress() * 100.0f : 0.0f;
        failed = TStatus::PRODUCTSTATE_FAILED == m_status.GetState();
    }
    else
        message = texts.Get( CProductTexts::TEXT_MSG_NO_PRODUCT );

    const bool changed = !SameText( version, m_versionText ) || !SameText( size, m_sizeText ) || !SameText( message, m_messageText ) ||
                         !SameText( detail, m_detailText ) || progressShown != m_progressShown || progressValue != m_progressValue || failed != m_failedLook;
    m_versionText = version;
    m_sizeText = size;
    m_messageText = message;
    m_detailText = detail;
    m_progressShown = progressShown;
    m_progressValue = progressValue;
    m_failedLook = failed;
    if ( changed )
        ApplyTexts();
}

/*-------------------------------------------------------------------------*/

void
CProductStatusBarForm::SetLabel( const char* widgetName, const CORE::CString& text, bool shown )
{GUCEF_TRACE;

    GUI::CWidget* label = GetWidget( widgetName );
    if ( GUCEF_NULL == label )
        return;
    label->SetProperty( GUI::EWidgetProperty_Text, text );
    label->SetProperty( GUI::EWidgetProperty_Tooltip, text );
    label->SetBoolProperty( GUI::EWidgetProperty_Visible, shown );
}

/*-------------------------------------------------------------------------*/

void
CProductStatusBarForm::ApplyTexts( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == GetRootWidget() )
        return;
    ++m_applyCount;

    const bool full = LAYOUT_FULL == m_layoutMode;
    SetLabel( "Version", m_versionText, full );
    SetLabel( "Size", m_sizeText, full );
    SetLabel( "Message", m_messageText, true );
    SetLabel( "Detail", m_detailText, true );

    GUI::CWidget* message = GetWidget( "Message" );
    if ( GUCEF_NULL != message )
    {
        GUI::CColour colour;
        GUI::CColour::FromString( m_failedLook ? FailedTextColour : NormalTextColour, colour );
        message->SetColourProperty( GUI::EWidgetProperty_TextColour, colour );
    }

    GUI::CWidget* progress = GetWidget( "Progress" );
    if ( GUCEF_NULL != progress )
    {
        progress->SetBoolProperty( GUI::EWidgetProperty_Visible, m_progressShown );
        progress->SetFloatProperty( GUI::EWidgetProperty_Value, m_progressValue );
        if ( m_accent.IsSet() )
        {
            GUI::CColour track;
            if ( !progress->TryGetColourProperty( GUI::EWidgetProperty_BackgroundColour, track ) )
                track = GUI::CColour( 34, 37, 45, 255 );
            progress->SetColourProperty( GUI::EWidgetProperty_BarColour, m_accent.GetBarColour( track ) );
        }
    }
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CProductStatusBarForm::GetVersionText( void ) const
{GUCEF_TRACE;

    return m_versionText;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CProductStatusBarForm::GetSizeText( void ) const
{GUCEF_TRACE;

    return m_sizeText;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CProductStatusBarForm::GetMessageText( void ) const
{GUCEF_TRACE;

    return m_messageText;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CProductStatusBarForm::GetDetailText( void ) const
{GUCEF_TRACE;

    return m_detailText;
}

/*-------------------------------------------------------------------------*/

bool
CProductStatusBarForm::IsProgressShown( void )
{GUCEF_TRACE;

    GUI::CWidget* progress = GetWidget( "Progress" );
    return GUCEF_NULL != progress && progress->GetBoolProperty( GUI::EWidgetProperty_Visible );
}

/*-------------------------------------------------------------------------*/

Float32
CProductStatusBarForm::GetProgressValue( void )
{GUCEF_TRACE;

    GUI::CWidget* progress = GetWidget( "Progress" );
    return GUCEF_NULL != progress ? progress->GetFloatProperty( GUI::EWidgetProperty_Value ) : 0.0f;
}

/*-------------------------------------------------------------------------*/

UInt32
CProductStatusBarForm::GetApplyCount( void ) const
{GUCEF_TRACE;

    return m_applyCount;
}

/*-------------------------------------------------------------------------*/

void
CProductStatusBarForm::OnProductStatusChanged( CORE::CNotifier* notifier    ,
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
CProductStatusBarForm::OnProductListChanged( CORE::CNotifier* notifier    ,
                                             const CORE::CEvent& eventId  ,
                                             CORE::CICloneable* eventData )
{GUCEF_TRACE;

    PullStatus();
}

/*-------------------------------------------------------------------------*/

void
CProductStatusBarForm::SubscribeToTexts( void )
{GUCEF_TRACE;

    // the forms show their texts again when the language changes or texts are loaded
    GUI::CLocalizedStrings& strings = GUI::CGuiGlobal::Instance()->GetLocalizedStrings();
    TEventCallback callback( this, &CProductStatusBarForm::OnTextsChanged );
    SubscribeTo( &strings, GUI::CLocalizedStrings::LanguageChangedEvent, callback );
    SubscribeTo( &strings, GUI::CLocalizedStrings::TextsChangedEvent, callback );
}

/*-------------------------------------------------------------------------*/

void
CProductStatusBarForm::OnTextsChanged( CORE::CNotifier* notifier    ,
                                       const CORE::CEvent& eventId  ,
                                       CORE::CICloneable* eventData )
{GUCEF_TRACE;

    Refresh();
}

/*-------------------------------------------------------------------------*/

void
CProductStatusBarForm::OnNotify( CORE::CNotifier* notifier    ,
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
CProductStatusBarForm::GetClassTypeName( void ) const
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
