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

#include "Launcher_CLauncherTexts.h"
#include "Launcher_CNewsCarouselForm.h"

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

const CORE::CEvent CNewsCarouselForm::ActionInvokedEvent = "GUCEF::LAUNCHER::CNewsCarouselForm::ActionInvokedEvent";
const CORE::CEvent CNewsCarouselForm::ActionRefusedEvent = "GUCEF::LAUNCHER::CNewsCarouselForm::ActionRefusedEvent";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
CNewsCarouselForm::RegisterEvents( void )
{GUCEF_TRACE;

    ActionInvokedEvent.Initialize();
    ActionRefusedEvent.Initialize();
}

/*-------------------------------------------------------------------------*/

CNewsCarouselForm::CNewsCarouselForm( void )
    : GUI::CFormEx()
    , m_model()
    , m_runner( GUCEF_NULL )
    , m_reducedMotion( false )
    , m_advanceIntervalMs( 8000 )
    , m_paused( false )
{GUCEF_TRACE;

    RegisterEvents();
    TEventCallback requested( this, &CNewsCarouselForm::OnActionRequested );
    SubscribeTo( &m_model, CNewsCarouselModel::ActionRequestedEvent, requested );
    TEventCallback changed( this, &CNewsCarouselForm::OnSlidesChanged );
    SubscribeTo( &m_model, GUI::CICarouselModel::SlidesChangedEvent, changed );
    TEventCallback texts( this, &CNewsCarouselForm::OnTextsChanged );
    SubscribeTo( &GUI::CGuiGlobal::Instance()->GetLocalizedStrings(), GUI::CLocalizedStrings::LanguageChangedEvent, texts );
    SubscribeTo( &GUI::CGuiGlobal::Instance()->GetLocalizedStrings(), GUI::CLocalizedStrings::TextsChangedEvent, texts );
}

/*-------------------------------------------------------------------------*/

CNewsCarouselForm::CNewsCarouselForm( GUI::CIGUIContext* context )
    : GUI::CFormEx( context )
    , m_model()
    , m_runner( GUCEF_NULL )
    , m_reducedMotion( false )
    , m_advanceIntervalMs( 8000 )
    , m_paused( false )
{GUCEF_TRACE;

    RegisterEvents();
    TEventCallback requested( this, &CNewsCarouselForm::OnActionRequested );
    SubscribeTo( &m_model, CNewsCarouselModel::ActionRequestedEvent, requested );
    TEventCallback changed( this, &CNewsCarouselForm::OnSlidesChanged );
    SubscribeTo( &m_model, GUI::CICarouselModel::SlidesChangedEvent, changed );
    TEventCallback texts( this, &CNewsCarouselForm::OnTextsChanged );
    SubscribeTo( &GUI::CGuiGlobal::Instance()->GetLocalizedStrings(), GUI::CLocalizedStrings::LanguageChangedEvent, texts );
    SubscribeTo( &GUI::CGuiGlobal::Instance()->GetLocalizedStrings(), GUI::CLocalizedStrings::TextsChangedEvent, texts );
}

/*-------------------------------------------------------------------------*/

CNewsCarouselForm::~CNewsCarouselForm()
{GUCEF_TRACE;

    // the carousel lets go of the model before the model is gone
    GUI::CCarousel* carousel = GetCarousel();
    if ( GUCEF_NULL != carousel )
        carousel->SetModel( GUCEF_NULL );
    UnsubscribeAllFromObserver();
}

/*-------------------------------------------------------------------------*/

void
CNewsCarouselForm::BuildLayout( CORE::CDataNode& layout, bool asRoot )
{GUCEF_TRACE;

    CORE::CDataNode* root = GUI::CFormLayout::AddWidgetNode( layout, "Panel", "NewsCarouselForm", "0,0 0,0", asRoot ? "0,420 0,260" : "1,0 1,0" );
    GUI::CFormLayout::SetWidgetNodeProperty( *root, GUI::EWidgetProperty_BackgroundColour, "0,0,0,0" );
    GUI::CFormLayout::SetWidgetNodeProperty( *root, GUI::EWidgetProperty_BorderColour, "0,0,0,0" );

    CORE::CDataNode* carousel = GUI::CFormLayout::AddWidgetNode( *root, "Carousel", "Carousel", "0,0 0,0", "1,0 1,0" );
    GUI::CFormLayout::SetWidgetNodeProperty( *carousel, GUI::EWidgetProperty_ShowArrows, "true" );
    GUI::CFormLayout::SetWidgetNodeProperty( *carousel, GUI::EWidgetProperty_ShowDots, "true" );
    GUI::CFormLayout::SetWidgetNodeProperty( *carousel, GUI::EWidgetProperty_Loop, "true" );
    GUI::CFormLayout::SetWidgetNodeProperty( *carousel, GUI::EWidgetProperty_Transition, "Slide" );
    GUI::CFormLayout::SetWidgetNodeProperty( *carousel, GUI::EWidgetProperty_Focusable, "true" );

    CORE::CDataNode* empty = GUI::CFormLayout::AddWidgetNode( *root, "Label", "EmptyLabel", "0,12 0,12", "1,-24 0,32" );
    GUI::CFormLayout::SetWidgetNodeProperty( *empty, GUI::EWidgetProperty_StyleClass, "Muted" );
    GUI::CFormLayout::SetWidgetNodeProperty( *empty, GUI::EWidgetProperty_InputTransparent, "true" );
    GUI::CFormLayout::SetWidgetNodeProperty( *empty, GUI::EWidgetProperty_Visible, "false" );
}

/*-------------------------------------------------------------------------*/

bool
CNewsCarouselForm::Build( void )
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
CNewsCarouselForm::Build( GUI::CWidget* placeholder )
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
CNewsCarouselForm::OnPostLayoutLoad( void )
{GUCEF_TRACE;

    GUI::CFormEx::OnPostLayoutLoad();

    GUI::CCarousel* carousel = GetCarousel();
    if ( GUCEF_NULL != carousel )
        carousel->SetModel( &m_model );
    ApplyState();
}

/*-------------------------------------------------------------------------*/

GUI::CCarousel*
CNewsCarouselForm::GetCarousel( void )
{GUCEF_TRACE;

    return GetWidgetAs< GUI::CCarousel >( "Carousel" );
}

/*-------------------------------------------------------------------------*/

void
CNewsCarouselForm::ApplyState( void )
{GUCEF_TRACE;

    GUI::CCarousel* carousel = GetCarousel();
    const bool hasNews = m_model.GetSlideCount() > 0;
    if ( GUCEF_NULL != carousel )
    {
        carousel->SetProperty( GUI::EWidgetProperty_Visible, hasNews ? "true" : "false" );
        carousel->SetProperty( GUI::EWidgetProperty_ReducedMotion, m_reducedMotion ? "true" : "false" );
        carousel->SetProperty( GUI::EWidgetProperty_AdvanceInterval, CORE::ToString( m_reducedMotion ? 0 : m_advanceIntervalMs ) );
        carousel->SetProperty( GUI::EWidgetProperty_Paused, m_paused ? "true" : "false" );
        carousel->SetProperty( GUI::EWidgetProperty_Transition, m_reducedMotion ? "None" : "Slide" );
    }
    GUI::CWidget* empty = GetWidget( "EmptyLabel" );
    if ( GUCEF_NULL != empty )
    {
        empty->SetProperty( GUI::EWidgetProperty_Text, CLauncherTexts::Get( CLauncherTexts::TEXT_NO_NEWS ) );
        empty->SetProperty( GUI::EWidgetProperty_Visible, hasNews ? "false" : "true" );
    }
}

/*-------------------------------------------------------------------------*/

void
CNewsCarouselForm::SetItems( const PRODMAN::CResolvedNewsItem::TVector& items )
{GUCEF_TRACE;

    m_model.SetItems( items );
    ApplyState();
}

/*-------------------------------------------------------------------------*/

UInt32
CNewsCarouselForm::GetItemCount( void ) const
{GUCEF_TRACE;

    return m_model.GetSlideCount();
}

/*-------------------------------------------------------------------------*/

bool
CNewsCarouselForm::GetItem( const CORE::CString& itemId, PRODMAN::CResolvedNewsItem& item ) const
{GUCEF_TRACE;

    return m_model.FindItem( itemId, item );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CNewsCarouselForm::GetActiveItemId( void ) const
{GUCEF_TRACE;

    GUI::CCarousel* carousel = const_cast< CNewsCarouselForm* >( this )->GetCarousel();
    if ( GUCEF_NULL == carousel )
        return CORE::CString::Empty;
    const Int32 active = carousel->GetActiveSlide();
    if ( active < 0 || (UInt32) active >= m_model.GetItems().size() )
        return CORE::CString::Empty;
    return m_model.GetItems()[ (UInt32) active ].GetId();
}

/*-------------------------------------------------------------------------*/

void
CNewsCarouselForm::SetArtBasePath( const CORE::CString& vfsFolder )
{GUCEF_TRACE;

    m_model.SetArtBasePath( vfsFolder );
}

/*-------------------------------------------------------------------------*/

void
CNewsCarouselForm::SetActionRunner( CNewsActionRunner* runner )
{GUCEF_TRACE;

    m_runner = runner;
}

/*-------------------------------------------------------------------------*/

CNewsActionRunner*
CNewsCarouselForm::GetActionRunner( void ) const
{GUCEF_TRACE;

    return m_runner;
}

/*-------------------------------------------------------------------------*/

void
CNewsCarouselForm::SetReducedMotion( bool reduced )
{GUCEF_TRACE;

    m_reducedMotion = reduced;
    ApplyState();
}

/*-------------------------------------------------------------------------*/

bool
CNewsCarouselForm::GetReducedMotion( void ) const
{GUCEF_TRACE;

    return m_reducedMotion;
}

/*-------------------------------------------------------------------------*/

void
CNewsCarouselForm::SetAdvanceIntervalMs( UInt32 intervalMs )
{GUCEF_TRACE;

    m_advanceIntervalMs = intervalMs;
    ApplyState();
}

/*-------------------------------------------------------------------------*/

UInt32
CNewsCarouselForm::GetAdvanceIntervalMs( void ) const
{GUCEF_TRACE;

    return m_advanceIntervalMs;
}

/*-------------------------------------------------------------------------*/

void
CNewsCarouselForm::SetPaused( bool paused )
{GUCEF_TRACE;

    m_paused = paused;
    ApplyState();
}

/*-------------------------------------------------------------------------*/

bool
CNewsCarouselForm::InvokeAction( const CORE::CString& itemId, CORE::CString& reason )
{GUCEF_TRACE;

    PRODMAN::CResolvedNewsItem item;
    if ( !m_model.FindItem( itemId, item ) )
    {
        reason = "the news item \"" + itemId + "\" is not shown";
        return false;
    }
    bool accepted = false;
    if ( GUCEF_NULL == m_runner )
        reason = "no action is wired for the news";
    else
        accepted = m_runner->Run( item, reason );

    if ( accepted )
    {
        CORE::TCloneableString id( itemId );
        NotifyObservers( ActionInvokedEvent, &id );
    }
    else
    {
        GUCEF_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "NewsCarousel: The action of the news item \"" << itemId << "\" was refused: " << reason );
        CORE::TCloneableString why( reason );
        NotifyObservers( ActionRefusedEvent, &why );
    }
    return accepted;
}

/*-------------------------------------------------------------------------*/

bool
CNewsCarouselForm::IsEmptyStateShown( void )
{GUCEF_TRACE;

    GUI::CWidget* empty = GetWidget( "EmptyLabel" );
    return GUCEF_NULL != empty && empty->GetBoolProperty( GUI::EWidgetProperty_Visible );
}

/*-------------------------------------------------------------------------*/

const CNewsCarouselModel&
CNewsCarouselForm::GetModel( void ) const
{GUCEF_TRACE;

    return m_model;
}

/*-------------------------------------------------------------------------*/

void
CNewsCarouselForm::OnActionRequested( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    CORE::TCloneableString* id = static_cast< CORE::TCloneableString* >( eventData );
    if ( GUCEF_NULL == id )
        return;
    CORE::CString reason;
    InvokeAction( id->GetData(), reason );
}

/*-------------------------------------------------------------------------*/

void
CNewsCarouselForm::OnSlidesChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    ApplyState();
}

/*-------------------------------------------------------------------------*/

void
CNewsCarouselForm::OnTextsChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    // the cards are made again with the words of the new language
    m_model.RaiseSlidesChanged();
    ApplyState();
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CNewsCarouselForm::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString typeName = "GUCEF::LAUNCHER::CNewsCarouselForm";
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

