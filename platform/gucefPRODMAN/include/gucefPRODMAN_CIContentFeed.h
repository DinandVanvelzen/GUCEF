/*
 *  gucefPRODMAN: GUCEF module providing product management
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

#ifndef GUCEF_PRODMAN_CICONTENTFEED_H
#define GUCEF_PRODMAN_CICONTENTFEED_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CTSGNOTIFIER_H
#include "CTSGNotifier.h"
#define GUCEF_CORE_CTSGNOTIFIER_H
#endif /* GUCEF_CORE_CTSGNOTIFIER_H ? */

#ifndef GUCEF_CORE_CTSHAREDPTR_H
#include "CTSharedPtr.h"
#define GUCEF_CORE_CTSHAREDPTR_H
#endif /* GUCEF_CORE_CTSHAREDPTR_H ? */

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_PRODMAN_CCONTENTPRODUCTART_H
#include "gucefPRODMAN_CContentProductArt.h"
#define GUCEF_PRODMAN_CCONTENTPRODUCTART_H
#endif /* GUCEF_PRODMAN_CCONTENTPRODUCTART_H ? */

#ifndef GUCEF_PRODMAN_CCONTENTSELECTIONREQUEST_H
#include "gucefPRODMAN_CContentSelectionRequest.h"
#define GUCEF_PRODMAN_CCONTENTSELECTIONREQUEST_H
#endif /* GUCEF_PRODMAN_CCONTENTSELECTIONREQUEST_H ? */

#ifndef GUCEF_PRODMAN_CRESOLVEDNEWSITEM_H
#include "gucefPRODMAN_CResolvedNewsItem.h"
#define GUCEF_PRODMAN_CRESOLVEDNEWSITEM_H
#endif /* GUCEF_PRODMAN_CRESOLVEDNEWSITEM_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PRODMAN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The interface the GUI consumes for art and news (gucefPRODMAN design section 5): the art of the products, the hero
 *  image that fits a panel, the news chosen for a request, and a change event. The default implementation reads the
 *  signed pack of the art mount (CPackContentFeed); a feed with per-player targeting is an implementation in a
 *  private plugin, registered in the CContentFeedRegistry.
 *
 *  A feed always answers: when its source is gone it falls back (the last verified pack, then the bundled one, then
 *  a plain feed without art or news), and says which one it is serving in GetContentSource(), so the GUI can show
 *  the neutral theme when nothing better is there. A news item carries no way to run anything: the actions are the
 *  fixed set of CNewsAction.
 *
 *  Threading: the queries are safe from any thread. ContentChangedEvent is mailed to the pulse generator given to the
 *  constructor (the one of the GUI), so observers run on that pulse. Update() is for the owner's pulse and starts the
 *  work of a refresh on a pool, it never blocks.
 */
class GUCEF_PRODMAN_PUBLIC_CPP CIContentFeed : public CORE::CTSGNotifier
{
    public:

    static const CORE::CEvent ContentChangedEvent;      /**< no data: the art or the news changed, ask again */

    static void RegisterEvents( void );

    /** What the feed serves from */
    enum EContentSource
    {
        CONTENTSOURCE_PLAIN = 0 ,   /**< nothing: no art and no news */
        CONTENTSOURCE_BUNDLED   ,   /**< the pack that is shipped with the program */
        CONTENTSOURCE_VERIFIED  ,   /**< the latest pack that was fetched and verified */
        CONTENTSOURCE_REMOTE        /**< a feed that is not a pack (the cloud feed of a plugin) */
    };
    typedef enum EContentSource TContentSource;

    explicit CIContentFeed( CORE::PulseGeneratorPtr pulseGenerator );

    CIContentFeed( void );

    virtual ~CIContentFeed();

    /** The name the feed is registered under: an identifier, "pack" for the built in one */
    virtual const CORE::CString& GetFeedId( void ) const = 0;

    virtual TContentSource GetContentSource( void ) const = 0;

    /** A number that changes with every change of what the feed serves */
    virtual UInt64 GetRevision( void ) const = 0;

    /** The art of every product the feed has art for */
    virtual void GetProducts( CContentProductArt::TVector& products ) const = 0;

    /** The art of the product; false when there is none (the GUI uses the neutral theme) */
    virtual bool GetProductArt( const CORE::CString& productId, CContentProductArt& art ) const = 0;

    /** The hero image whose aspect ratio is nearest to the one of the panel; false when the product has none */
    virtual bool GetHeroImage( const CORE::CString& productId, UInt32 panelWidth, UInt32 panelHeight, CContentHeroImage& hero ) const = 0;

    /** The news chosen for the request: the window of time, the store filter, the product, the language with its fallback, the data saving mode */
    virtual void GetNews( const CContentSelectionRequest& request, CResolvedNewsItem::TVector& items ) const = 0;

    /** Asks for a refresh at the next Update(), whatever the schedule says */
    virtual void RequestRefresh( void ) = 0;

    /**
     *  The scheduling hook, called on the owner's pulse: starts a refresh when one is due. Both times are given by the
     *  caller, so a test can drive it: the monotonic time in milliseconds and the UTC time in milliseconds since 1970
     */
    virtual void Update( UInt64 nowMonotonicMs, UInt64 nowUtcMs ) = 0;

    static const char* ContentSourceToString( TContentSource source );

    private:

    CIContentFeed( const CIContentFeed& src );                  /**< not implemented */
    CIContentFeed& operator=( const CIContentFeed& src );       /**< not implemented */
};

/*-------------------------------------------------------------------------*/

typedef CORE::CTSharedPtr< CIContentFeed, MT::CMutex > CContentFeedPtr;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PRODMAN_CICONTENTFEED_H ? */
