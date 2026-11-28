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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <algorithm>

#ifndef GUCEF_PATCHER_CRELEASEDOCUMENTRULES_H
#include "gucefPATCHER_CReleaseDocumentRules.h"
#define GUCEF_PATCHER_CRELEASEDOCUMENTRULES_H
#endif /* GUCEF_PATCHER_CRELEASEDOCUMENTRULES_H ? */

#ifndef GUCEF_PRODMAN_CPRODUCTDOCUMENTRULES_H
#include "gucefPRODMAN_CProductDocumentRules.h"
#define GUCEF_PRODMAN_CPRODUCTDOCUMENTRULES_H
#endif /* GUCEF_PRODMAN_CPRODUCTDOCUMENTRULES_H ? */

#include "gucefPRODMAN_CContentSelector.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PRODMAN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CContentSelector::DirectStoreId = "direct";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The order the news is shown in */
bool
IsShownBefore( const CNewsItem* a, const CNewsItem* b )
{GUCEF_TRACE;

    if ( a->GetPriority() != b->GetPriority() )
        return a->GetPriority() > b->GetPriority();
    if ( a->GetStartUtc() != b->GetStartUtc() )
        return a->GetStartUtc() > b->GetStartUtc();
    return PATCHER::CReleaseDocumentRules::ComparePaths( a->GetId(), b->GetId() ) < 0;
}

}

/*-------------------------------------------------------------------------*/

bool
CContentSelector::IsItemAllowedForStore( const CNewsItem& item, const CORE::CString& storeId )
{GUCEF_TRACE;

    if ( !item.IsForStore( storeId ) )
        return false;
    if ( storeId == DirectStoreId )
        return true;

    const CNewsAction& action = item.GetAction();
    switch ( action.GetActionKind() )
    {
        case CNewsAction::ACTION_OPEN_STORE_PAGE:
            return action.GetStore() == storeId;
        case CNewsAction::ACTION_OPEN_URL:
            // a free link under a store is the publisher's explicit word for that store, never the default
            return !item.GetStoreFilter().empty();
        default:
            return true;
    }
}

/*-------------------------------------------------------------------------*/

void
CContentSelector::SelectNews( const CContentPack& pack, const CContentSelectionRequest& request, CResolvedNewsItem::TVector& items )
{GUCEF_TRACE;

    items.clear();
    GUCEF::vector< const CNewsItem* > chosen;
    const CNewsItem::TVector& news = pack.GetNews();
    for ( size_t i=0; i<news.size(); ++i )
    {
        const CNewsItem& item = news[ i ];
        if ( !item.IsActiveAt( request.GetNowUtc() ) || !item.IsForProduct( request.GetProductId() ) || !IsItemAllowedForStore( item, request.GetStore() ) )
            continue;
        CORE::CString title;
        if ( !item.GetTitle().Resolve( request.GetLanguage(), request.GetFallbackLanguage(), title ) )
            continue;
        chosen.push_back( &item );
    }
    std::sort( chosen.begin(), chosen.end(), IsShownBefore );

    for ( size_t i=0; i<chosen.size(); ++i )
    {
        if ( request.GetMaxItems() > 0 && items.size() >= request.GetMaxItems() )
            break;
        const CNewsItem& item = *chosen[ i ];
        CResolvedNewsItem resolved;
        CORE::CString text;
        resolved.SetId( item.GetId() );
        item.GetTitle().Resolve( request.GetLanguage(), request.GetFallbackLanguage(), text );
        resolved.SetTitle( text );
        text.Clear();
        item.GetBody().Resolve( request.GetLanguage(), request.GetFallbackLanguage(), text );
        resolved.SetBody( text );
        resolved.SetImagePath( request.GetReducedData() ? item.GetThumbnailPath() : item.GetImagePath() );
        resolved.SetPriority( item.GetPriority() );
        resolved.SetStartUtc( item.GetStartUtc() );
        resolved.SetEndUtc( item.GetEndUtc() );
        resolved.SetActionKind( item.GetAction().GetKind() );
        resolved.SetActionTarget( item.GetAction().GetTarget() );
        resolved.SetActionStore( item.GetAction().GetStore() );
        items.push_back( resolved );
    }
}

/*-------------------------------------------------------------------------*/

bool
CContentSelector::SelectHero( const CContentPack& pack, const CORE::CString& productId, UInt32 panelWidth, UInt32 panelHeight, CContentHeroImage& hero )
{GUCEF_TRACE;

    const CContentProductArt* art = pack.FindProductArt( productId );
    return GUCEF_NULL != art && art->FindNearestHero( panelWidth, panelHeight, hero );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
