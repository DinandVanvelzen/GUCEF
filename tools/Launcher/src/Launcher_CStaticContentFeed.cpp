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

#ifndef GUCEF_PRODMAN_CCONTENTSELECTIONREQUEST_H
#include "gucefPRODMAN_CContentSelectionRequest.h"
#define GUCEF_PRODMAN_CCONTENTSELECTIONREQUEST_H
#endif /* GUCEF_PRODMAN_CCONTENTSELECTIONREQUEST_H ? */

#include "Launcher_CStaticContentFeed.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace LAUNCHER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CStaticContentFeed::CStaticContentFeed( void )
    : PRODMAN::CIContentFeed()
    , m_source( CONTENTSOURCE_PLAIN )
    , m_revision( 1 )
    , m_products()
    , m_news()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CStaticContentFeed::~CStaticContentFeed()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CStaticContentFeed::SetContentSource( TContentSource source )
{GUCEF_TRACE;

    m_source = source;
    ++m_revision;
    NotifyObservers( ContentChangedEvent );
}

/*-------------------------------------------------------------------------*/

void
CStaticContentFeed::SetProducts( const PRODMAN::CContentProductArt::TVector& products )
{GUCEF_TRACE;

    m_products = products;
    ++m_revision;
    NotifyObservers( ContentChangedEvent );
}

/*-------------------------------------------------------------------------*/

void
CStaticContentFeed::SetNews( const PRODMAN::CResolvedNewsItem::TVector& news )
{GUCEF_TRACE;

    m_news = news;
    ++m_revision;
    NotifyObservers( ContentChangedEvent );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CStaticContentFeed::GetFeedId( void ) const
{GUCEF_TRACE;

    static const CORE::CString feedId = "static";
    return feedId;
}

/*-------------------------------------------------------------------------*/

CStaticContentFeed::TContentSource
CStaticContentFeed::GetContentSource( void ) const
{GUCEF_TRACE;

    return m_source;
}

/*-------------------------------------------------------------------------*/

UInt64
CStaticContentFeed::GetRevision( void ) const
{GUCEF_TRACE;

    return m_revision;
}

/*-------------------------------------------------------------------------*/

void
CStaticContentFeed::GetProducts( PRODMAN::CContentProductArt::TVector& products ) const
{GUCEF_TRACE;

    products = m_products;
}

/*-------------------------------------------------------------------------*/

bool
CStaticContentFeed::GetProductArt( const CORE::CString& productId, PRODMAN::CContentProductArt& art ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<m_products.size(); ++i )
    {
        if ( m_products[ i ].GetProductId() == productId )
        {
            art = m_products[ i ];
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CStaticContentFeed::GetHeroImage( const CORE::CString& productId, UInt32 panelWidth, UInt32 panelHeight, PRODMAN::CContentHeroImage& hero ) const
{GUCEF_TRACE;

    PRODMAN::CContentProductArt art;
    return GetProductArt( productId, art ) && art.FindNearestHero( panelWidth, panelHeight, hero );
}

/*-------------------------------------------------------------------------*/

void
CStaticContentFeed::GetNews( const PRODMAN::CContentSelectionRequest& request, PRODMAN::CResolvedNewsItem::TVector& items ) const
{GUCEF_TRACE;

    items.clear();
    for ( size_t i=0; i<m_news.size(); ++i )
        items.push_back( m_news[ i ] );
    if ( request.GetMaxItems() > 0 && items.size() > request.GetMaxItems() )
        items.resize( request.GetMaxItems() );
}

/*-------------------------------------------------------------------------*/

void
CStaticContentFeed::RequestRefresh( void )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CStaticContentFeed::Update( UInt64 nowMonotonicMs, UInt64 nowUtcMs )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CStaticContentFeed::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString typeName = "GUCEF::LAUNCHER::CStaticContentFeed";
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

