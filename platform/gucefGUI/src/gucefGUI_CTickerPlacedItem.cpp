/*
 *  gucefGUI: GUCEF module providing a uniform interface towards GUI backends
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

#include "gucefGUI_CTickerPlacedItem.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUI {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CTickerPlacedItem::CTickerPlacedItem( void )
    : m_index( 0 )
    , m_rect()
    , m_iconRect()
    , m_textRect()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CTickerPlacedItem::CTickerPlacedItem( UInt32 index, const CRect& rect, const CRect& iconRect, const CRect& textRect )
    : m_index( index )
    , m_rect( rect )
    , m_iconRect( iconRect )
    , m_textRect( textRect )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

UInt32
CTickerPlacedItem::GetIndex( void ) const
{GUCEF_TRACE;

    return m_index;
}

/*-------------------------------------------------------------------------*/

const CRect&
CTickerPlacedItem::GetRect( void ) const
{GUCEF_TRACE;

    return m_rect;
}

/*-------------------------------------------------------------------------*/

const CRect&
CTickerPlacedItem::GetIconRect( void ) const
{GUCEF_TRACE;

    return m_iconRect;
}

/*-------------------------------------------------------------------------*/

void
CTickerPlacedItem::SetIconRect( const CRect& iconRect )
{GUCEF_TRACE;

    m_iconRect = iconRect;
}

/*-------------------------------------------------------------------------*/

const CRect&
CTickerPlacedItem::GetTextRect( void ) const
{GUCEF_TRACE;

    return m_textRect;
}

/*-------------------------------------------------------------------------*/

void
CTickerPlacedItem::SetTextRect( const CRect& textRect )
{GUCEF_TRACE;

    m_textRect = textRect;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
