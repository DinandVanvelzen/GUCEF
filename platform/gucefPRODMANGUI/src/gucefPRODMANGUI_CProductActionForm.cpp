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

#include "gucefPRODMANGUI_CProductActionForm.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PRODMANGUI {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CProductActionForm::ClassTypeName = "GUCEF::PRODMANGUI::CProductActionForm";
const CORE::CEvent CProductActionForm::ActionInvokedEvent = "GUCEF::PRODMANGUI::CProductActionForm::ActionInvokedEvent";
const CORE::CEvent CProductActionForm::ActionFailedEvent = "GUCEF::PRODMANGUI::CProductActionForm::ActionFailedEvent";

/*-------------------------------------------------------------------------*/

void
CProductActionForm::RegisterEvents( void )
{GUCEF_TRACE;

    ActionInvokedEvent.Initialize();
    ActionFailedEvent.Initialize();
}

/*-------------------------------------------------------------------------*/

CProductActionForm::CProductActionForm( void )
    : GUI::CFormEx()
    , m_manager( GUCEF_NULL )
    , m_sink( GUCEF_NULL )
    , m_managerSink()
    , m_productId()
    , m_status()
    , m_hasStatus( false )
    , m_view()
    , m_viewApplied( false )
    , m_accent()
    , m_hideWhenDisabled( false )
    , m_launching( false )
    , m_launchingMs( 0 )
    , m_launchTimeoutMs( DefaultLaunchTimeoutMs )
    , m_hovered( false )
    , m_pressed( false )
    , m_focused( false )
    , m_frameSubscribed( false )
    , m_fontLineHeight( 0 )
    , m_applyCount( 0 )
{GUCEF_TRACE;

    Initialize();
}

/*-------------------------------------------------------------------------*/

CProductActionForm::CProductActionForm( GUI::CIGUIContext* context )
    : GUI::CFormEx( context )
    , m_manager( GUCEF_NULL )
    , m_sink( GUCEF_NULL )
    , m_managerSink()
    , m_productId()
    , m_status()
    , m_hasStatus( false )
    , m_view()
    , m_viewApplied( false )
    , m_accent()
    , m_hideWhenDisabled( false )
    , m_launching( false )
    , m_launchingMs( 0 )
    , m_launchTimeoutMs( DefaultLaunchTimeoutMs )
    , m_hovered( false )
    , m_pressed( false )
    , m_focused( false )
    , m_frameSubscribed( false )
    , m_fontLineHeight( 0 )
    , m_applyCount( 0 )
{GUCEF_TRACE;

    Initialize();
}

/*-------------------------------------------------------------------------*/

CProductActionForm::~CProductActionForm()
{GUCEF_TRACE;

    UnsubscribeAllFromObserver();
    m_manager = GUCEF_NULL;
    m_sink = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CProductActionForm::Initialize( void )
{GUCEF_TRACE;

    RegisterEvents();
    SubscribeToTexts();
    m_view = CProductActionView::ForNoProduct( CPRODMANGuiGlobal::Instance()->GetTexts() );
}

/*-------------------------------------------------------------------------*/

void
CProductActionForm::BuildLayout( CORE::CDataNode& layout, bool asRoot )
{GUCEF_TRACE;

    CORE::CDataNode* root = GUI::CFormLayout::AddWidgetNode( layout, "Panel", "ProductActionForm", asRoot ? "0,0 0,0" : "0,0 0,0", asRoot ? "0,260 0,56" : "1,0 1,0" );
    GUI::CFormLayout::SetWidgetNodeProperty( *root, GUI::EWidgetProperty_BackgroundColour, "0,0,0,0" );
    GUI::CFormLayout::SetWidgetNodeProperty( *root, GUI::EWidgetProperty_BorderColour, "0,0,0,0" );

    // the ring that marks the keyboard focus is drawn by the form, so it is there with every theme and accent
    CORE::CDataNode* ring = GUI::CFormLayout::AddWidgetNode( *root, "Panel", "FocusRing", "0,0 0,0", "1,0 1,0" );
    GUI::CFormLayout::SetWidgetNodeProperty( *ring, GUI::EWidgetProperty_BackgroundColour, "0,0,0,0" );
    GUI::CFormLayout::SetWidgetNodeProperty( *ring, GUI::EWidgetProperty_BorderWidth, "2" );
    GUI::CFormLayout::SetWidgetNodeProperty( *ring, GUI::EWidgetProperty_BorderColour, "255,255,255,255" );
    GUI::CFormLayout::SetWidgetNodeProperty( *ring, GUI::EWidgetProperty_InputTransparent, "true" );
    GUI::CFormLayout::SetWidgetNodeProperty( *ring, GUI::EWidgetProperty_Visible, "false" );

    CORE::CDataNode* action = GUI::CFormLayout::AddWidgetNode( *root, "Button", "Action", "0,3 0,3", "1,-6 1,-6" );
    GUI::CFormLayout::SetWidgetNodeProperty( *action, GUI::EWidgetProperty_StyleClass, "Primary" );
    GUI::CFormLayout::SetWidgetNodeProperty( *action, GUI::EWidgetProperty_Focusable, "true" );

    CORE::CDataNode* progress = GUI::CFormLayout::AddWidgetNode( *root, "ProgressBar", "Progress", "0,8 1,-14", "1,-16 0,6" );
    GUI::CFormLayout::SetWidgetNodeProperty( *progress, GUI::EWidgetProperty_InputTransparent, "true" );
    GUI::CFormLayout::SetWidgetNodeProperty( *progress, GUI::EWidgetProperty_Visible, "false" );
    GUI::CFormLayout::SetWidgetNodeProperty( *progress, GUI::EWidgetProperty_Min, "0" );
    GUI::CFormLayout::SetWidgetNodeProperty( *progress, GUI::EWidgetProperty_Max, "100" );
}

/*-------------------------------------------------------------------------*/

bool
CProductActionForm::Build( void )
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
CProductActionForm::Build( GUI::CWidget* placeholder )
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
CProductActionForm::OnPostLayoutLoad( void )
{GUCEF_TRACE;

    GUI::CFormEx::OnPostLayoutLoad();

    GUI::CWidget* button = GetWidget( "Action" );
    if ( GUCEF_NULL != button )
    {
        TEventCallback activated( this, &CProductActionForm::OnButtonActivated );
        SubscribeTo( button, GUI::CWidget::ActivatedEvent, activated );
        TEventCallback interaction( this, &CProductActionForm::OnButtonInteraction );
        SubscribeTo( button, GUI::CWidget::MouseFocusReceivedEvent, interaction );
        SubscribeTo( button, GUI::CWidget::MouseFocusLostEvent, interaction );
        SubscribeTo( button, GUI::CWidget::MouseDownEvent, interaction );
        SubscribeTo( button, GUI::CWidget::MouseUpEvent, interaction );
        SubscribeTo( button, GUI::CWidget::MouseCaptureLostEvent, interaction );
        SubscribeTo( button, GUI::CWidget::KeyboardFocusReceivedEvent, interaction );
        SubscribeTo( button, GUI::CWidget::KeyboardFocusLostEvent, interaction );
    }

    GUI::CGUIContext* context = GetGUIContext();
    if ( GUCEF_NULL != context && !m_frameSubscribed )
    {
        m_frameSubscribed = true;
        TEventCallback frame( this, &CProductActionForm::OnFrameStarted );
        SubscribeTo( context, GUI::CGUIContext::FrameStartedEvent, frame );
    }

    m_fontLineHeight = 0;
    m_hovered = false;
    m_pressed = false;
    m_focused = false;
    UpdateMetrics();
    Refresh( true );
}

/*-------------------------------------------------------------------------*/

void
CProductActionForm::UpdateMetrics( void )
{GUCEF_TRACE;

    GUI::CGUIContext* context = GetGUIContext();
    GUI::CWidget* button = GetWidget( "Action" );
    GUI::CWidget* progress = GetWidget( "Progress" );
    if ( GUCEF_NULL == context || GUCEF_NULL == button || GUCEF_NULL == progress )
        return;
    const Int32 line = context->GetLineHeight( button->GetPropertyRef( GUI::EWidgetProperty_Font ) );
    if ( line == m_fontLineHeight )
        return;
    m_fontLineHeight = line;

    // the strip follows the text size of the theme; it sits on the lower edge of the button, inside it
    Int32 strip = line / 3;
    if ( strip < 4 )
        strip = 4;
    progress->SetProperty( GUI::EWidgetProperty_Position, "0,8 1,-" + CORE::Int32ToString( strip + 8 ) );
    progress->SetProperty( GUI::EWidgetProperty_Size, "1,-16 0," + CORE::Int32ToString( strip ) );
}

/*-------------------------------------------------------------------------*/

void
CProductActionForm::SetProductManager( PRODMAN::CProductManager* manager )
{GUCEF_TRACE;

    if ( manager == m_manager )
        return;
    if ( GUCEF_NULL != m_manager )
        UnsubscribeFrom( m_manager );
    m_manager = manager;
    m_managerSink.SetManager( manager );
    if ( GUCEF_NULL != m_manager )
    {
        TEventCallback statusCallback( this, &CProductActionForm::OnProductStatusChanged );
        SubscribeTo( m_manager, PRODMAN::CProductManager::ProductStatusChangedEvent, statusCallback );
        TEventCallback listCallback( this, &CProductActionForm::OnProductListChanged );
        SubscribeTo( m_manager, PRODMAN::CProductManager::ProductListChangedEvent, listCallback );
        TEventCallback launchedCallback( this, &CProductActionForm::OnProductLaunched );
        SubscribeTo( m_manager, PRODMAN::CProductManager::ProductLaunchedEvent, launchedCallback );
        TEventCallback failedCallback( this, &CProductActionForm::OnProductLaunchFailed );
        SubscribeTo( m_manager, PRODMAN::CProductManager::ProductLaunchFailedEvent, failedCallback );
    }
    PullStatus();
}

/*-------------------------------------------------------------------------*/

PRODMAN::CProductManager*
CProductActionForm::GetProductManager( void ) const
{GUCEF_TRACE;

    return m_manager;
}

/*-------------------------------------------------------------------------*/

void
CProductActionForm::SetProductId( const CORE::CString& productId )
{GUCEF_TRACE;

    if ( !productId.IsNULLOrEmpty() && !m_productId.IsNULLOrEmpty() && productId == m_productId )
        return;
    if ( productId.IsNULLOrEmpty() && m_productId.IsNULLOrEmpty() )
        return;
    m_productId = productId;
    m_launching = false;
    m_launchingMs = 0;
    if ( GUCEF_NULL != m_manager )
        PullStatus();
    else
    if ( m_hasStatus && !( !m_productId.IsNULLOrEmpty() && m_status.GetProductId() == m_productId ) )
        ClearStatus();
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CProductActionForm::GetProductId( void ) const
{GUCEF_TRACE;

    return m_productId;
}

/*-------------------------------------------------------------------------*/

void
CProductActionForm::PullStatus( void )
{GUCEF_TRACE;

    // without a manager the status is the one the application gave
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
CProductActionForm::SetStatus( const PRODMAN::CProductStatus& status )
{GUCEF_TRACE;

    m_status = status;
    m_hasStatus = true;
    m_productId = status.GetProductId();
    if ( PRODMAN::CProductStatus::PRODUCTSTATE_RUNNING == status.GetState() )
    {
        m_launching = false;
        m_launchingMs = 0;
    }
    Refresh( false );
}

/*-------------------------------------------------------------------------*/

void
CProductActionForm::ClearStatus( void )
{GUCEF_TRACE;

    m_status = PRODMAN::CProductStatus();
    m_hasStatus = false;
    m_launching = false;
    m_launchingMs = 0;
    Refresh( false );
}

/*-------------------------------------------------------------------------*/

const PRODMAN::CProductStatus&
CProductActionForm::GetStatus( void ) const
{GUCEF_TRACE;

    return m_status;
}

/*-------------------------------------------------------------------------*/

const CProductActionView&
CProductActionForm::GetView( void ) const
{GUCEF_TRACE;

    return m_view;
}

/*-------------------------------------------------------------------------*/

void
CProductActionForm::Refresh( bool force )
{GUCEF_TRACE;

    const CProductTexts& texts = CPRODMANGuiGlobal::Instance()->GetTexts();
    const CProductActionView view = m_hasStatus ? CProductActionView::FromStatus( m_status, m_launching, texts ) : CProductActionView::ForNoProduct( texts );
    if ( !force && m_viewApplied && view == m_view )
        return;
    m_view = view;
    ApplyView();
}

/*-------------------------------------------------------------------------*/

void
CProductActionForm::ApplyView( void )
{GUCEF_TRACE;

    GUI::CWidget* button = GetWidget( "Action" );
    GUI::CWidget* progress = GetWidget( "Progress" );
    if ( GUCEF_NULL == button || GUCEF_NULL == progress )
        return;
    m_viewApplied = true;
    ++m_applyCount;

    const bool enabled = m_view.IsEnabled();
    const bool shown = m_view.IsVisible() && ( enabled || !m_hideWhenDisabled );

    CORE::CString label = m_view.GetLabel();
    if ( m_view.HasAction() && (UInt32) m_view.GetAction() < 8 && !m_overrides[ m_view.GetAction() ].IsNULLOrEmpty() )
        label = m_overrides[ m_view.GetAction() ];

    button->SetProperty( GUI::EWidgetProperty_Text, label );
    button->SetProperty( GUI::EWidgetProperty_Tooltip, m_view.GetTooltip() );
    button->SetEnabled( enabled );
    button->SetBoolProperty( GUI::EWidgetProperty_Visible, shown );
    progress->SetBoolProperty( GUI::EWidgetProperty_Visible, shown && m_view.ShowsProgress() );
    progress->SetFloatProperty( GUI::EWidgetProperty_Value, m_view.GetProgress() * 100.0f );
    if ( !shown )
        m_focused = false;
    GUI::CWidget* ring = GetWidget( "FocusRing" );
    if ( GUCEF_NULL != ring )
        ring->SetBoolProperty( GUI::EWidgetProperty_Visible, shown && m_focused );
    ApplyColours();
}

/*-------------------------------------------------------------------------*/

void
CProductActionForm::ApplyColours( void )
{GUCEF_TRACE;

    GUI::CWidget* button = GetWidget( "Action" );
    GUI::CWidget* progress = GetWidget( "Progress" );
    GUI::CWidget* ring = GetWidget( "FocusRing" );
    if ( GUCEF_NULL == button || GUCEF_NULL == progress )
        return;

    const bool enabled = m_view.IsEnabled();
    GUI::CColour text;
    if ( m_accent.IsSet() )
    {
        GUI::CColour fill = m_accent.GetColour();
        if ( !enabled )
            fill = m_accent.GetDisabledColour();
        else
        if ( m_pressed )
            fill = m_accent.GetPressedColour();
        else
        if ( m_hovered )
            fill = m_accent.GetHoverColour();
        text = enabled ? m_accent.GetTextColour() : CAccentColour::GetReadableTextColour( fill );
        button->SetColourProperty( GUI::EWidgetProperty_BackgroundColour, fill );
        button->SetColourProperty( GUI::EWidgetProperty_BorderColour, CAccentColour::Mix( fill, text, 0.4f ) );

        GUI::CColour track;
        if ( !progress->TryGetColourProperty( GUI::EWidgetProperty_BackgroundColour, track ) )
            track = GUI::CColour( 34, 37, 45, 255 );
        progress->SetColourProperty( GUI::EWidgetProperty_BarColour, m_accent.GetBarColour( track ) );
    }
    else
    {
        // the fill is the theme's; the text of a state that offers no action is still readable (4.5 to 1), which the dim text of a disabled control of the theme is not
        text = enabled ? GUI::CColour( 255, 255, 255, 255 ) : GUI::CColour( 235, 238, 244, 255 );
    }
    button->SetColourProperty( GUI::EWidgetProperty_TextColour, text );

    if ( GUCEF_NULL != ring )
    {
        // the ring is the black or white that stands out from the fill the button has
        const GUI::CColour surface = m_accent.IsSet() ? m_accent.GetColour() : GUI::CColour( 24, 26, 32, 255 );
        ring->SetColourProperty( GUI::EWidgetProperty_BorderColour, CAccentColour::GetFocusRingColour( surface ) );
    }
}

/*-------------------------------------------------------------------------*/

void
CProductActionForm::SetAccentColour( const CAccentColour& accent )
{GUCEF_TRACE;

    m_accent = accent;
    ApplyColours();
}

/*-------------------------------------------------------------------------*/

bool
CProductActionForm::SetAccentColourText( const CORE::CString& text )
{GUCEF_TRACE;

    CAccentColour accent;
    if ( !accent.SetFromText( text ) )
        return false;
    SetAccentColour( accent );
    return true;
}

/*-------------------------------------------------------------------------*/

const CAccentColour&
CProductActionForm::GetAccentColour( void ) const
{GUCEF_TRACE;

    return m_accent;
}

/*-------------------------------------------------------------------------*/

void
CProductActionForm::SetTextOverride( PRODMAN::CProductStatus::TProductAction action, const CORE::CString& text )
{GUCEF_TRACE;

    if ( (UInt32) action >= 8 )
        return;
    m_overrides[ action ] = text;
    if ( m_viewApplied )
        ApplyView();
}

/*-------------------------------------------------------------------------*/

void
CProductActionForm::SetHideWhenDisabled( bool hide )
{GUCEF_TRACE;

    m_hideWhenDisabled = hide;
    if ( m_viewApplied )
        ApplyView();
}

/*-------------------------------------------------------------------------*/

bool
CProductActionForm::GetHideWhenDisabled( void ) const
{GUCEF_TRACE;

    return m_hideWhenDisabled;
}

/*-------------------------------------------------------------------------*/

void
CProductActionForm::SetActionSink( CIProductActionSink* sink )
{GUCEF_TRACE;

    m_sink = sink;
}

/*-------------------------------------------------------------------------*/

CIProductActionSink*
CProductActionForm::GetActionSink( void ) const
{GUCEF_TRACE;

    return m_sink;
}

/*-------------------------------------------------------------------------*/

CIProductActionSink*
CProductActionForm::GetEffectiveSink( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_sink )
        return m_sink;
    if ( GUCEF_NULL != m_manager )
        return &m_managerSink;
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CProductActionForm::Invoke( void )
{GUCEF_TRACE;

    if ( !m_view.HasAction() )
        return false;

    // copies: what the observers and the sink do may change the form
    const CORE::CString productId = m_view.GetProductId();
    const PRODMAN::CProductStatus::TProductAction action = m_view.GetAction();

    CProductActionEventData invoked( productId, action );
    NotifyObservers( ActionInvokedEvent, &invoked );

    CIProductActionSink* sink = GetEffectiveSink();
    if ( GUCEF_NULL == sink )
        return true;

    CORE::CString reason;
    if ( !sink->Invoke( productId, action, reason ) )
    {
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CProductActionForm: The action " << PRODMAN::CProductStatus::ActionToString( action ) << " of product \"" << productId << "\" was refused: " << reason );
        CProductActionEventData failed( productId, action, reason.IsNULLOrEmpty() ? CORE::CString( "refused" ) : reason );
        NotifyObservers( ActionFailedEvent, &failed );
        return false;
    }
    if ( PRODMAN::CProductStatus::PRODUCTACTION_PLAY == action )
        SetLaunching( true );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CProductActionForm::IsLaunching( void ) const
{GUCEF_TRACE;

    return m_launching;
}

/*-------------------------------------------------------------------------*/

void
CProductActionForm::SetLaunching( bool launching )
{GUCEF_TRACE;

    if ( launching == m_launching )
        return;
    m_launching = launching;
    m_launchingMs = 0;
    Refresh( false );
}

/*-------------------------------------------------------------------------*/

void
CProductActionForm::SetLaunchTimeoutMs( UInt32 timeoutMs )
{GUCEF_TRACE;

    m_launchTimeoutMs = timeoutMs;
}

/*-------------------------------------------------------------------------*/

UInt32
CProductActionForm::GetLaunchTimeoutMs( void ) const
{GUCEF_TRACE;

    return m_launchTimeoutMs;
}

/*-------------------------------------------------------------------------*/

void
CProductActionForm::Update( UInt32 deltaInMs )
{GUCEF_TRACE;

    UpdateMetrics();
    if ( m_launching )
    {
        m_launchingMs += deltaInMs;
        if ( m_launchingMs >= m_launchTimeoutMs )
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CProductActionForm: Gave up waiting for product \"" << m_productId << "\" to run" );
            SetLaunching( false );
        }
    }
}

/*-------------------------------------------------------------------------*/

GUI::CWidget*
CProductActionForm::GetButton( void )
{GUCEF_TRACE;

    return GetWidget( "Action" );
}

/*-------------------------------------------------------------------------*/

GUI::CWidget*
CProductActionForm::GetProgressBar( void )
{GUCEF_TRACE;

    return GetWidget( "Progress" );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CProductActionForm::GetButtonText( void )
{GUCEF_TRACE;

    GUI::CWidget* button = GetWidget( "Action" );
    return GUCEF_NULL != button ? button->GetProperty( GUI::EWidgetProperty_Text ) : CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

bool
CProductActionForm::IsButtonEnabled( void )
{GUCEF_TRACE;

    GUI::CWidget* button = GetWidget( "Action" );
    return GUCEF_NULL != button && button->IsEnabled();
}

/*-------------------------------------------------------------------------*/

bool
CProductActionForm::IsButtonVisible( void )
{GUCEF_TRACE;

    GUI::CWidget* button = GetWidget( "Action" );
    return GUCEF_NULL != button && button->GetBoolProperty( GUI::EWidgetProperty_Visible );
}

/*-------------------------------------------------------------------------*/

bool
CProductActionForm::IsProgressVisible( void )
{GUCEF_TRACE;

    GUI::CWidget* progress = GetWidget( "Progress" );
    return GUCEF_NULL != progress && progress->GetBoolProperty( GUI::EWidgetProperty_Visible );
}

/*-------------------------------------------------------------------------*/

Float32
CProductActionForm::GetProgressValue( void )
{GUCEF_TRACE;

    GUI::CWidget* progress = GetWidget( "Progress" );
    return GUCEF_NULL != progress ? progress->GetFloatProperty( GUI::EWidgetProperty_Value ) : 0.0f;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CProductActionForm::GetButtonTooltip( void )
{GUCEF_TRACE;

    GUI::CWidget* button = GetWidget( "Action" );
    return GUCEF_NULL != button ? button->GetProperty( GUI::EWidgetProperty_Tooltip ) : CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

bool
CProductActionForm::IsFocusRingShown( void )
{GUCEF_TRACE;

    GUI::CWidget* ring = GetWidget( "FocusRing" );
    return GUCEF_NULL != ring && ring->GetBoolProperty( GUI::EWidgetProperty_Visible );
}

/*-------------------------------------------------------------------------*/

UInt32
CProductActionForm::GetApplyCount( void ) const
{GUCEF_TRACE;

    return m_applyCount;
}

/*-------------------------------------------------------------------------*/

void
CProductActionForm::OnButtonActivated( CORE::CNotifier* notifier    ,
                                       const CORE::CEvent& eventId  ,
                                       CORE::CICloneable* eventData )
{GUCEF_TRACE;

    Invoke();
}

/*-------------------------------------------------------------------------*/

void
CProductActionForm::OnButtonInteraction( CORE::CNotifier* notifier    ,
                                         const CORE::CEvent& eventId  ,
                                         CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( eventId == GUI::CWidget::MouseFocusReceivedEvent )
        m_hovered = true;
    else
    if ( eventId == GUI::CWidget::MouseFocusLostEvent )
    {
        m_hovered = false;
        m_pressed = false;
    }
    else
    if ( eventId == GUI::CWidget::MouseDownEvent )
        m_pressed = true;
    else
    if ( eventId == GUI::CWidget::MouseUpEvent || eventId == GUI::CWidget::MouseCaptureLostEvent )
        m_pressed = false;
    else
    if ( eventId == GUI::CWidget::KeyboardFocusReceivedEvent )
        m_focused = true;
    else
    if ( eventId == GUI::CWidget::KeyboardFocusLostEvent )
        m_focused = false;

    GUI::CWidget* ring = GetWidget( "FocusRing" );
    if ( GUCEF_NULL != ring )
        ring->SetBoolProperty( GUI::EWidgetProperty_Visible, m_focused && IsButtonVisible() );
    ApplyColours();
}

/*-------------------------------------------------------------------------*/

void
CProductActionForm::OnProductStatusChanged( CORE::CNotifier* notifier    ,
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
CProductActionForm::OnProductListChanged( CORE::CNotifier* notifier    ,
                                          const CORE::CEvent& eventId  ,
                                          CORE::CICloneable* eventData )
{GUCEF_TRACE;

    PullStatus();
}

/*-------------------------------------------------------------------------*/

void
CProductActionForm::OnProductLaunched( CORE::CNotifier* notifier    ,
                                       const CORE::CEvent& eventId  ,
                                       CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( GUCEF_NULL == eventData || m_productId.IsNULLOrEmpty() )
        return;
    const CORE::CString& id = static_cast< CORE::TCloneableString* >( eventData )->GetData();
    if ( !id.IsNULLOrEmpty() && id == m_productId )
    {
        // the product runs: the status says Playing as soon as the probe sees the process, until then the button is not offered again
        m_launchingMs = 0;
        PullStatus();
    }
}

/*-------------------------------------------------------------------------*/

void
CProductActionForm::OnProductLaunchFailed( CORE::CNotifier* notifier    ,
                                           const CORE::CEvent& eventId  ,
                                           CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( GUCEF_NULL == eventData || m_productId.IsNULLOrEmpty() )
        return;
    const CORE::CString& id = static_cast< CORE::TCloneableString* >( eventData )->GetData();
    if ( !id.IsNULLOrEmpty() && id == m_productId )
    {
        const PRODMAN::CProductStatus::TProductAction action = PRODMAN::CProductStatus::PRODUCTACTION_PLAY;
        SetLaunching( false );
        CProductActionEventData failed( m_productId, action, "launch failed" );
        NotifyObservers( ActionFailedEvent, &failed );
    }
}

/*-------------------------------------------------------------------------*/

void
CProductActionForm::OnFrameStarted( CORE::CNotifier* notifier    ,
                                    const CORE::CEvent& eventId  ,
                                    CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( GUCEF_NULL != eventData )
        Update( static_cast< CORE::TCloneableUInt32* >( eventData )->GetData() );
}

/*-------------------------------------------------------------------------*/

void
CProductActionForm::SubscribeToTexts( void )
{GUCEF_TRACE;

    // the forms show their texts again when the language changes or texts are loaded
    GUI::CLocalizedStrings& strings = GUI::CGuiGlobal::Instance()->GetLocalizedStrings();
    TEventCallback callback( this, &CProductActionForm::OnTextsChanged );
    SubscribeTo( &strings, GUI::CLocalizedStrings::LanguageChangedEvent, callback );
    SubscribeTo( &strings, GUI::CLocalizedStrings::TextsChangedEvent, callback );
}

/*-------------------------------------------------------------------------*/

void
CProductActionForm::OnTextsChanged( CORE::CNotifier* notifier    ,
                                    const CORE::CEvent& eventId  ,
                                    CORE::CICloneable* eventData )
{GUCEF_TRACE;

    Refresh( true );
}

/*-------------------------------------------------------------------------*/

void
CProductActionForm::OnNotify( CORE::CNotifier* notifier    ,
                              const CORE::CEvent& eventId  ,
                              CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( CORE::CNotifier::DestructionEvent == eventId && GUCEF_NULL != notifier && notifier == m_manager )
    {
        m_manager = GUCEF_NULL;
        m_managerSink.SetManager( GUCEF_NULL );
        return;
    }
    GUI::CFormEx::OnNotify( notifier, eventId, eventData );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CProductActionForm::GetClassTypeName( void ) const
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
