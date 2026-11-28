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

#ifndef GUCEF_GUI_CGUICONTEXT_H
#include "gucefGUI_CGUIContext.h"
#define GUCEF_GUI_CGUICONTEXT_H
#endif /* GUCEF_GUI_CGUICONTEXT_H ? */

#ifndef GUCEF_GUI_CRICHTEXTVIEW_H
#include "gucefGUI_CRichTextView.h"
#define GUCEF_GUI_CRICHTEXTVIEW_H
#endif /* GUCEF_GUI_CRICHTEXTVIEW_H ? */

#ifndef GUCEF_PRODMAN_CNEWSACTION_H
#include "gucefPRODMAN_CNewsAction.h"
#define GUCEF_PRODMAN_CNEWSACTION_H
#endif /* GUCEF_PRODMAN_CNEWSACTION_H ? */

#include "Launcher_CLauncherTexts.h"
#include "Launcher_CNewsCarouselModel.h"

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

const CORE::CEvent CNewsCarouselModel::ActionRequestedEvent = "GUCEF::LAUNCHER::CNewsCarouselModel::ActionRequestedEvent";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
CNewsCarouselModel::RegisterEvents( void )
{GUCEF_TRACE;

    ActionRequestedEvent.Initialize();
}

/*-------------------------------------------------------------------------*/

CNewsCarouselModel::CNewsCarouselModel( void )
    : GUI::CICarouselModel()
    , m_items()
    , m_artBasePath()
    , m_buttons()
{GUCEF_TRACE;

    RegisterEvents();
}

/*-------------------------------------------------------------------------*/

CNewsCarouselModel::~CNewsCarouselModel()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CNewsCarouselModel::SetItems( const PRODMAN::CResolvedNewsItem::TVector& items )
{GUCEF_TRACE;

    if ( items == m_items )
        return;
    m_items = items;
    NotifyObservers( SlidesChangedEvent );
}

/*-------------------------------------------------------------------------*/

const PRODMAN::CResolvedNewsItem::TVector&
CNewsCarouselModel::GetItems( void ) const
{GUCEF_TRACE;

    return m_items;
}

/*-------------------------------------------------------------------------*/

bool
CNewsCarouselModel::FindItem( const CORE::CString& itemId, PRODMAN::CResolvedNewsItem& item ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<m_items.size(); ++i )
    {
        if ( m_items[ i ].GetId() == itemId )
        {
            item = m_items[ i ];
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

void
CNewsCarouselModel::RaiseSlidesChanged( void )
{GUCEF_TRACE;

    NotifyObservers( SlidesChangedEvent );
}

/*-------------------------------------------------------------------------*/

void
CNewsCarouselModel::SetArtBasePath( const CORE::CString& vfsFolder )
{GUCEF_TRACE;

    if ( m_artBasePath == vfsFolder )
        return;
    m_artBasePath = vfsFolder;
    NotifyObservers( SlidesChangedEvent );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CNewsCarouselModel::GetArtBasePath( void ) const
{GUCEF_TRACE;

    return m_artBasePath;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CNewsCarouselModel::GetActionLabel( const CORE::CString& actionKind )
{GUCEF_TRACE;

    PRODMAN::CNewsAction::TActionKind kind = PRODMAN::CNewsAction::ACTION_NONE;
    if ( !PRODMAN::CNewsAction::TryParseActionKind( actionKind, kind ) )
        return CORE::CString::Empty;
    switch ( kind )
    {
        case PRODMAN::CNewsAction::ACTION_SELECT_PRODUCT :          return CLauncherTexts::Get( CLauncherTexts::TEXT_NEWS_SELECT );
        case PRODMAN::CNewsAction::ACTION_INSTALL_PRODUCT :         return CLauncherTexts::Get( CLauncherTexts::TEXT_NEWS_INSTALL );
        case PRODMAN::CNewsAction::ACTION_OPEN_URL :                return CLauncherTexts::Get( CLauncherTexts::TEXT_NEWS_OPEN_URL );
        case PRODMAN::CNewsAction::ACTION_OPEN_STORE_PAGE :         return CLauncherTexts::Get( CLauncherTexts::TEXT_NEWS_STORE_PAGE );
        case PRODMAN::CNewsAction::ACTION_OPEN_RELEASE_NOTES :      return CLauncherTexts::Get( CLauncherTexts::TEXT_NEWS_RELEASE_NOTES );
        default :                                                   return CORE::CString::Empty;
    }
}

/*-------------------------------------------------------------------------*/

UInt32
CNewsCarouselModel::GetSlideCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_items.size();
}

/*-------------------------------------------------------------------------*/

GUI::CWidget*
CNewsCarouselModel::CreateSlideWidget( UInt32 index, GUI::CGUIContext& context )
{GUCEF_TRACE;

    if ( index >= m_items.size() )
        return GUCEF_NULL;
    const PRODMAN::CResolvedNewsItem& item = m_items[ index ];

    GUI::CWidget* card = context.CreateWidget( "Panel", "NewsCard" + CORE::ToString( index ), GUCEF_NULL );
    if ( GUCEF_NULL == card )
        return GUCEF_NULL;
    card->SetProperty( GUI::EWidgetProperty_StyleClass, "Card" );
    card->SetProperty( GUI::EWidgetProperty_InputTransparent, "false" );

    const bool hasImage = !item.GetImagePath().IsNULLOrEmpty() && !m_artBasePath.IsNULLOrEmpty();
    if ( hasImage )
    {
        GUI::CWidget* image = context.CreateWidget( "ImageFrame", "Image", card );
        if ( GUCEF_NULL != image )
        {
            image->SetProperty( GUI::EWidgetProperty_Position, "0,0 0,0" );
            image->SetProperty( GUI::EWidgetProperty_Size, "1,0 0.42,0" );
            image->SetProperty( GUI::EWidgetProperty_ScaleMode, "Fit" );
            image->SetProperty( GUI::EWidgetProperty_Image, CORE::CombinePath( m_artBasePath, item.GetImagePath() ).ReplaceChar( '\\', '/' ) );
            image->SetProperty( GUI::EWidgetProperty_InputTransparent, "true" );
        }
    }

    // the room of the text starts below the image when there is one
    const char* const textTop = hasImage ? "0.42,6" : "0,8";
    const char* const bodyTop = hasImage ? "0.42,38" : "0,40";

    GUI::CWidget* title = context.CreateWidget( "Label", "Title", card );
    if ( GUCEF_NULL != title )
    {
        title->SetProperty( GUI::EWidgetProperty_StyleClass, "Heading" );
        title->SetProperty( GUI::EWidgetProperty_Position, CORE::CString( "0,12 " ) + textTop );
        title->SetProperty( GUI::EWidgetProperty_Size, "1,-24 0,28" );
        title->SetProperty( GUI::EWidgetProperty_Text, item.GetTitle() );
        title->SetProperty( GUI::EWidgetProperty_TextOverflow, "Ellipsis" );
        title->SetProperty( GUI::EWidgetProperty_InputTransparent, "true" );
    }

    const CORE::CString actionLabel = GetActionLabel( item.GetActionKind() );
    const bool hasButton = !actionLabel.IsNULLOrEmpty();

    GUI::CWidget* body = context.CreateWidget( "RichTextView", "Body", card );
    if ( GUCEF_NULL != body )
    {
        body->SetProperty( GUI::EWidgetProperty_Position, CORE::CString( "0,12 " ) + bodyTop );
        // below the title and above the button, down to the foot of the card
        const Int32 reserved = 38 + ( hasButton ? 54 : 12 );
        body->SetProperty( GUI::EWidgetProperty_Size, CORE::CString( "1,-24 " ) + ( hasImage ? "0.58" : "1" ) + ",-" + CORE::ToString( reserved ) );
        static_cast< GUI::CRichTextView* >( body )->SetMarkup( item.GetBody() );
    }

    if ( hasButton )
    {
        GUI::CWidget* button = context.CreateWidget( "Button", "Action", card );
        if ( GUCEF_NULL != button )
        {
            button->SetProperty( GUI::EWidgetProperty_StyleClass, "Primary" );
            button->SetProperty( GUI::EWidgetProperty_Position, "1,-152 1,-46" );
            button->SetProperty( GUI::EWidgetProperty_Size, "0,140 0,36" );
            button->SetProperty( GUI::EWidgetProperty_Text, actionLabel );
            button->SetProperty( GUI::EWidgetProperty_Focusable, "true" );
            m_buttons[ button ] = index;
            TEventCallback activated( this, &CNewsCarouselModel::OnButtonActivated );
            SubscribeTo( button, GUI::CWidget::ActivatedEvent, activated );
        }
    }
    return card;
}

/*-------------------------------------------------------------------------*/

void
CNewsCarouselModel::ReleaseSlideWidget( UInt32 index, GUI::CWidget* widget )
{GUCEF_TRACE;

    // the buttons of the card go with it
    for ( TButtonMap::iterator i = m_buttons.begin(); i != m_buttons.end(); )
    {
        if ( (*i).second == index )
        {
            UnsubscribeFrom( (*i).first );
            m_buttons.erase( i++ );
        }
        else
            ++i;
    }
    GUI::CICarouselModel::ReleaseSlideWidget( index, widget );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CNewsCarouselModel::GetSlideTitle( UInt32 index ) const
{GUCEF_TRACE;

    return index < m_items.size() ? m_items[ index ].GetTitle() : CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

void
CNewsCarouselModel::OnButtonActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    TButtonMap::const_iterator i = m_buttons.find( static_cast< GUI::CWidget* >( notifier ) );
    if ( i == m_buttons.end() || (*i).second >= m_items.size() )
        return;
    CORE::TCloneableString id( m_items[ (*i).second ].GetId() );
    NotifyObservers( ActionRequestedEvent, &id );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CNewsCarouselModel::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString typeName = "GUCEF::LAUNCHER::CNewsCarouselModel";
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

