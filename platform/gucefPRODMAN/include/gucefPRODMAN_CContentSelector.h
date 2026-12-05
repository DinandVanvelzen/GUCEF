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

#ifndef GUCEF_PRODMAN_CCONTENTSELECTOR_H
#define GUCEF_PRODMAN_CCONTENTSELECTOR_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PRODMAN_CCONTENTPACK_H
#include "gucefPRODMAN_CContentPack.h"
#define GUCEF_PRODMAN_CCONTENTPACK_H
#endif /* GUCEF_PRODMAN_CCONTENTPACK_H ? */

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
 *  Picks from a content pack what is to be shown (gucefPRODMAN design sections 5 and 6.4). A pure function of the pack
 *  and the request: no clock, no I/O, the same inputs give the same list in the same order.
 *
 *  An item is selected when
 *  - the time of the request is inside its window (startUtc inclusive, endUtc exclusive, 0 for open ended),
 *  - it is for the product of the request (an empty product filter is for every product, a request without a product
 *    asks for all),
 *  - the store rules let it through for the store of the request (IsItemAllowedForStore()),
 *  - it has a title in some language.
 *
 *  The store rules are data, enforced here and not by launcher code: an item with a store filter is shown under the
 *  listed stores only; under a store other than "direct" a news action that opens the page of another store is never
 *  shown, and a news action that opens an arbitrary link only when the item lists that store in its store filter (the
 *  publisher has judged the link fit for it). So a build under a store shows that store's purchase links and no other
 *  store or payment links.
 *
 *  Order: priority high to low, then the window start, newest first, then the id (byte order). The text is resolved for
 *  the language of the request with its fallback (CLocalizedText::Resolve()); in the data saving mode the image is
 *  replaced by the thumbnail of the item, or by nothing.
 */
class GUCEF_PRODMAN_PUBLIC_CPP CContentSelector
{
    public:

    /** The id of the store of a build that is under no store */
    static const CORE::CString DirectStoreId;

    /** The news items of the pack chosen for the request, in the order they are shown; up to request.GetMaxItems() when that is not 0 */
    static void SelectNews( const CContentPack& pack, const CContentSelectionRequest& request, CResolvedNewsItem::TVector& items );

    /** Whether the store filter of the item and the rules for the links of the item let it through under the store */
    static bool IsItemAllowedForStore( const CNewsItem& item, const CORE::CString& storeId );

    /** The hero image of the product whose aspect ratio is nearest to the one of the panel; false when the pack has none for the product */
    static bool SelectHero( const CContentPack& pack, const CORE::CString& productId, UInt32 panelWidth, UInt32 panelHeight, CContentHeroImage& hero );

    private:

    CContentSelector( void );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PRODMAN_CCONTENTSELECTOR_H ? */
