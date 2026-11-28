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

#ifndef GUCEF_PRODMAN_CINEWSTARGETINGPROVIDER_H
#define GUCEF_PRODMAN_CINEWSTARGETINGPROVIDER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef CTSHAREDPTR_H
#include "CTSharedPtr.h"
#define CTSHAREDPTR_H
#endif /* CTSHAREDPTR_H ? */

#ifndef GUCEF_PRODMAN_CTPROVIDERREGISTRY_H
#include "gucefPRODMAN_CTProviderRegistry.h"
#define GUCEF_PRODMAN_CTPROVIDERREGISTRY_H
#endif /* GUCEF_PRODMAN_CTPROVIDERREGISTRY_H ? */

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
 *  Per-player targeting of the news (gucefPRODMAN design sections 5 and 8, open question 5: the interface is public, the targeting
 *  implementation is private). The content feed hands the news it selected for the request to the provider in use, which may drop
 *  items and put the rest in another order (what suits this player first). It may not add anything: the feed keeps only the items it
 *  handed over, so a targeting plugin can never introduce content or links the signed pack does not carry, and the store filter
 *  of the pack stays in force whatever the provider does. The public default is CNullNewsTargetingProvider, which changes nothing.
 *
 *  Target() is called on the thread that asks the feed for news and has to be quick.
 */
class GUCEF_PRODMAN_PUBLIC_CPP CINewsTargetingProvider
{
    public:

    CINewsTargetingProvider( void );

    virtual ~CINewsTargetingProvider();

    /** The name the provider is registered under: an identifier, "null" for the built in one */
    virtual const CORE::CString& GetProviderId( void ) const = 0;

    /** Drops and orders the items for the player; items it adds are ignored by the caller */
    virtual void Target( const CContentSelectionRequest& request, CResolvedNewsItem::TVector& items ) = 0;

    private:

    CINewsTargetingProvider( const CINewsTargetingProvider& src );                /**< not implemented */
    CINewsTargetingProvider& operator=( const CINewsTargetingProvider& src );     /**< not implemented */
};

/*-------------------------------------------------------------------------*/

typedef CORE::CTSharedPtr< CINewsTargetingProvider, MT::CMutex > CNewsTargetingProviderPtr;

/** The providers by id and the one in use (default "null"), see CTProviderRegistry */
typedef CTProviderRegistry< CINewsTargetingProvider > CNewsTargetingProviderRegistry;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PRODMAN_CINEWSTARGETINGPROVIDER_H ? */
