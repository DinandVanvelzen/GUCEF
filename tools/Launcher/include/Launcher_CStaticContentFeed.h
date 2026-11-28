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

#ifndef LAUNCHER_CSTATICCONTENTFEED_H
#define LAUNCHER_CSTATICCONTENTFEED_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PRODMAN_CICONTENTFEED_H
#include "gucefPRODMAN_CIContentFeed.h"
#define GUCEF_PRODMAN_CICONTENTFEED_H
#endif /* GUCEF_PRODMAN_CICONTENTFEED_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace LAUNCHER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A content feed that serves the art and the news it was given: no pack, no signature, no refresh. It is for the captures of
 *  --shot and for the tests of the forms, where the art is made in the process; the launcher itself reads the signed pack
 *  (PRODMAN::CPackContentFeed). Changing what it serves raises ContentChangedEvent like any feed.
 */
class CStaticContentFeed : public PRODMAN::CIContentFeed
{
    public:

    CStaticContentFeed( void );

    virtual ~CStaticContentFeed() GUCEF_VIRTUAL_OVERRIDE;

    /** What the feed serves from; the plain source by default */
    void SetContentSource( TContentSource source );

    void SetProducts( const PRODMAN::CContentProductArt::TVector& products );

    void SetNews( const PRODMAN::CResolvedNewsItem::TVector& news );

    virtual const CORE::CString& GetFeedId( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual TContentSource GetContentSource( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual UInt64 GetRevision( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual void GetProducts( PRODMAN::CContentProductArt::TVector& products ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual bool GetProductArt( const CORE::CString& productId, PRODMAN::CContentProductArt& art ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual bool GetHeroImage( const CORE::CString& productId, UInt32 panelWidth, UInt32 panelHeight, PRODMAN::CContentHeroImage& hero ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual void GetNews( const PRODMAN::CContentSelectionRequest& request, PRODMAN::CResolvedNewsItem::TVector& items ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual void RequestRefresh( void ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void Update( UInt64 nowMonotonicMs, UInt64 nowUtcMs ) GUCEF_VIRTUAL_OVERRIDE;
    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    CStaticContentFeed( const CStaticContentFeed& src );                /**< not implemented */
    CStaticContentFeed& operator=( const CStaticContentFeed& src );     /**< not implemented */

    TContentSource m_source;
    UInt64 m_revision;
    PRODMAN::CContentProductArt::TVector m_products;
    PRODMAN::CResolvedNewsItem::TVector m_news;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace LAUNCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* LAUNCHER_CSTATICCONTENTFEED_H ? */
