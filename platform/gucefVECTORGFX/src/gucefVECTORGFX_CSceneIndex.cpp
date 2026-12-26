/*
 *  gucefVECTORGFX: finds the elements in a part of a scene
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

#ifndef GUCEF_VECTORGFX_CSCENERECT_H
#include "gucefVECTORGFX_CSceneRect.h"
#define GUCEF_VECTORGFX_CSCENERECT_H
#endif /* GUCEF_VECTORGFX_CSCENERECT_H ? */

#include "gucefVECTORGFX_CSceneIndex.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VECTORGFX {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef GEOMETRY::CTDynamicAabbTree< Float64, UInt32 > TIndexTree;

/*-------------------------------------------------------------------------*/

TIndexTree::TBox
MakeBox( const CSceneRect& rect )
{
    return TIndexTree::TBox( TIndexTree::TPoint( rect.GetX(), rect.GetY(), 0.0 ), TIndexTree::TPoint( rect.GetX() + rect.GetWidth(), rect.GetY() + rect.GetHeight(), 0.0 ) );
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------*/

/** Collects the slots of the boxes that the tree gives */
class CSlotCollector
{
    public:

    CSlotCollector( const TIndexTree& tree, GUCEF::vector< UInt32 >& slots )
        : m_tree( tree )
        , m_slots( slots )
    {
    }

    bool Visit( Int32 boxId )
    {
        m_slots.push_back( m_tree.GetUserData( boxId ) );
        return true;
    }

    private:

    CSlotCollector( const CSlotCollector& src );              /**< not implemented */
    CSlotCollector& operator=( const CSlotCollector& src );   /**< not implemented */

    const TIndexTree& m_tree;
    GUCEF::vector< UInt32 >& m_slots;
};

/*-------------------------------------------------------------------------*/

}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------*/

CSceneIndex::CSceneIndex( void )
    : m_tree( 8.0 )
    , m_slotOfId()
    , m_ids()
    , m_boxes()
    , m_rects()
    , m_freeSlots()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSceneIndex::~CSceneIndex()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CSceneIndex::Update( UInt64 id, const CSceneRect& rect )
{GUCEF_TRACE;

    UInt32 slot = 0;
    TSlotMap::const_iterator i = m_slotOfId.find( id );
    if ( i == m_slotOfId.end() )
    {
        if ( m_freeSlots.empty() )
        {
            slot = (UInt32) m_ids.size();
            m_ids.push_back( 0 );
            m_boxes.push_back( TTree::NullProxy );
            m_rects.resize( m_rects.size() + 4, 0.0 );
        }
        else
        {
            slot = m_freeSlots.back();
            m_freeSlots.pop_back();
        }
        m_ids[ slot ] = id;
        m_slotOfId[ id ] = slot;
        m_boxes[ slot ] = m_tree.CreateProxy( MakeBox( rect ), slot );
    }
    else
    {
        slot = (*i).second;
        m_tree.MoveProxy( m_boxes[ slot ], MakeBox( rect ), TTree::TVector( 0.0, 0.0, 0.0 ) );
    }
    Float64* stored = &m_rects[ (size_t) slot * 4 ];
    stored[ 0 ] = rect.GetX();
    stored[ 1 ] = rect.GetY();
    stored[ 2 ] = rect.GetWidth();
    stored[ 3 ] = rect.GetHeight();
}

/*-------------------------------------------------------------------------*/

void
CSceneIndex::Remove( UInt64 id )
{GUCEF_TRACE;

    TSlotMap::iterator i = m_slotOfId.find( id );
    if ( i == m_slotOfId.end() )
        return;
    const UInt32 slot = (*i).second;
    m_tree.DestroyProxy( m_boxes[ slot ] );
    m_boxes[ slot ] = TTree::NullProxy;
    m_ids[ slot ] = 0;
    m_freeSlots.push_back( slot );
    m_slotOfId.erase( i );
}

/*-------------------------------------------------------------------------*/

void
CSceneIndex::Clear( void )
{GUCEF_TRACE;

    m_tree.Clear();
    m_slotOfId.clear();
    m_ids.clear();
    m_boxes.clear();
    m_rects.clear();
    m_freeSlots.clear();
}

/*-------------------------------------------------------------------------*/

void
CSceneIndex::Query( const CSceneRect& rect, GUCEF::vector< UInt64 >& ids ) const
{GUCEF_TRACE;

    ids.clear();
    GUCEF::vector< UInt32 > slots;
    CSlotCollector collector( m_tree, slots );
    m_tree.Query( MakeBox( rect ), collector );
    for ( size_t i=0; i<slots.size(); ++i )
    {
        // the boxes of the tree are wider than the elements
        const Float64* stored = &m_rects[ (size_t) slots[ i ] * 4 ];
        if ( rect.Intersects( CSceneRect::Make( stored[ 0 ], stored[ 1 ], stored[ 2 ], stored[ 3 ] ) ) )
            ids.push_back( m_ids[ slots[ i ] ] );
    }
    std::sort( ids.begin(), ids.end() );
}

/*-------------------------------------------------------------------------*/

UInt32
CSceneIndex::GetCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_slotOfId.size();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
