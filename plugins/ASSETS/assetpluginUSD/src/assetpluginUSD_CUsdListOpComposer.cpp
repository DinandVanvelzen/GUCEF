/*
 *  assetpluginUSD: GUCEF asset converter plugin: USD import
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

#include "assetpluginUSD_CUsdListOpComposer.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace USD {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

static bool
FindItem( const CUsdListOpComposer::TItemVector& items, const CUsdValue& item, UInt32& index )
{GUCEF_TRACE;

    for ( size_t i=0; i<items.size(); ++i )
        if ( items[ i ] == item )
        {
            index = (UInt32) i;
            return true;
        }
    return false;
}

/*-------------------------------------------------------------------------*/

static void
EraseItem( CUsdListOpComposer::TItemVector& items, CUsdListOpComposer::TTagVector& tags, UInt32 index )
{GUCEF_TRACE;

    items.erase( items.begin() + index );
    tags.erase( tags.begin() + index );
}

/*-------------------------------------------------------------------------*/

void
CUsdListOpComposer::Apply( const CUsdValue& listOp, UInt32 tag, TItemVector& items, TTagVector& tags )
{GUCEF_TRACE;

    if ( CUsdValue::KIND_LIST_OP != listOp.GetKind() )
    {
        // a plain list is an explicit operation
        if ( CUsdValue::KIND_LIST == listOp.GetKind() )
        {
            items.clear();
            tags.clear();
            for ( UInt32 i=0; i<listOp.GetListItemCount(); ++i )
            {
                items.push_back( listOp.GetListItem( i ) );
                tags.push_back( tag );
            }
        }
        return;
    }

    if ( listOp.IsListOpExplicit() )
    {
        items.clear();
        tags.clear();
        for ( UInt32 i=0; i<listOp.GetListOpItemCount( CUsdValue::LISTOP_EXPLICIT ); ++i )
        {
            items.push_back( listOp.GetListOpItem( CUsdValue::LISTOP_EXPLICIT, i ) );
            tags.push_back( tag );
        }
        return;
    }

    UInt32 found = 0;
    for ( UInt32 i=0; i<listOp.GetListOpItemCount( CUsdValue::LISTOP_DELETED ); ++i )
        if ( FindItem( items, listOp.GetListOpItem( CUsdValue::LISTOP_DELETED, i ), found ) )
            EraseItem( items, tags, found );

    // prepended items go in front in their own order, the copies further on are removed
    const UInt32 prependCount = listOp.GetListOpItemCount( CUsdValue::LISTOP_PREPENDED );
    for ( UInt32 i=prependCount; i>0; --i )
    {
        const CUsdValue& item = listOp.GetListOpItem( CUsdValue::LISTOP_PREPENDED, i - 1 );
        if ( FindItem( items, item, found ) )
            EraseItem( items, tags, found );
        items.insert( items.begin(), item );
        tags.insert( tags.begin(), tag );
    }

    for ( UInt32 i=0; i<listOp.GetListOpItemCount( CUsdValue::LISTOP_APPENDED ); ++i )
    {
        const CUsdValue& item = listOp.GetListOpItem( CUsdValue::LISTOP_APPENDED, i );
        if ( FindItem( items, item, found ) )
            EraseItem( items, tags, found );
        items.push_back( item );
        tags.push_back( tag );
    }

    for ( UInt32 i=0; i<listOp.GetListOpItemCount( CUsdValue::LISTOP_ADDED ); ++i )
    {
        const CUsdValue& item = listOp.GetListOpItem( CUsdValue::LISTOP_ADDED, i );
        if ( !FindItem( items, item, found ) )
        {
            items.push_back( item );
            tags.push_back( tag );
        }
    }

    // the items of the order list go first in that order, the others follow in their order
    const UInt32 orderCount = listOp.GetListOpItemCount( CUsdValue::LISTOP_ORDERED );
    if ( orderCount > 0 )
    {
        TItemVector orderedItems;
        TTagVector orderedTags;
        for ( UInt32 i=0; i<orderCount; ++i )
            if ( FindItem( items, listOp.GetListOpItem( CUsdValue::LISTOP_ORDERED, i ), found ) )
            {
                orderedItems.push_back( items[ found ] );
                orderedTags.push_back( tags[ found ] );
                EraseItem( items, tags, found );
            }
        for ( size_t i=0; i<items.size(); ++i )
        {
            orderedItems.push_back( items[ i ] );
            orderedTags.push_back( tags[ i ] );
        }
        items = orderedItems;
        tags = orderedTags;
    }
}

/*-------------------------------------------------------------------------*/

void
CUsdListOpComposer::Apply( const CUsdValue& listOp, TItemVector& items )
{GUCEF_TRACE;

    TTagVector tags( items.size(), 0 );
    Apply( listOp, 0, items, tags );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace USD */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
