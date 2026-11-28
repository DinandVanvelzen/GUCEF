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

#include "gucefGUI_CTickerItem.h"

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

CTickerItem::CTickerItem( void )
    : m_text()
    , m_bold( false )
    , m_icon()
    , m_colour()
    , m_hasColour( false )
    , m_link()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CTickerItem::CTickerItem( const CString& text )
    : m_text( text )
    , m_bold( false )
    , m_icon()
    , m_colour()
    , m_hasColour( false )
    , m_link()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CTickerItem::CTickerItem( const CTickerItem& src )
    : m_text( src.m_text )
    , m_bold( src.m_bold )
    , m_icon( src.m_icon )
    , m_colour( src.m_colour )
    , m_hasColour( src.m_hasColour )
    , m_link( src.m_link )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CTickerItem::~CTickerItem()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CTickerItem&
CTickerItem::operator=( const CTickerItem& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        m_text = src.m_text;
        m_bold = src.m_bold;
        m_icon = src.m_icon;
        m_colour = src.m_colour;
        m_hasColour = src.m_hasColour;
        m_link = src.m_link;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

bool
CTickerItem::operator==( const CTickerItem& other ) const
{GUCEF_TRACE;

    return m_text == other.m_text && m_bold == other.m_bold && m_icon == other.m_icon && m_hasColour == other.m_hasColour &&
           ( !m_hasColour || m_colour == other.m_colour ) && m_link == other.m_link;
}

/*-------------------------------------------------------------------------*/

bool
CTickerItem::operator!=( const CTickerItem& other ) const
{GUCEF_TRACE;

    return !( *this == other );
}

/*-------------------------------------------------------------------------*/

void
CTickerItem::SetText( const CString& text )
{GUCEF_TRACE;

    m_text = text;
}

/*-------------------------------------------------------------------------*/

const CString&
CTickerItem::GetText( void ) const
{GUCEF_TRACE;

    return m_text;
}

/*-------------------------------------------------------------------------*/

void
CTickerItem::SetBold( bool bold )
{GUCEF_TRACE;

    m_bold = bold;
}

/*-------------------------------------------------------------------------*/

bool
CTickerItem::IsBold( void ) const
{GUCEF_TRACE;

    return m_bold;
}

/*-------------------------------------------------------------------------*/

void
CTickerItem::SetIcon( const CString& iconAlias )
{GUCEF_TRACE;

    m_icon = iconAlias;
}

/*-------------------------------------------------------------------------*/

const CString&
CTickerItem::GetIcon( void ) const
{GUCEF_TRACE;

    return m_icon;
}

/*-------------------------------------------------------------------------*/

void
CTickerItem::SetColour( const CColour& colour )
{GUCEF_TRACE;

    m_colour = colour;
    m_hasColour = true;
}

/*-------------------------------------------------------------------------*/

void
CTickerItem::ClearColour( void )
{GUCEF_TRACE;

    m_colour = CColour();
    m_hasColour = false;
}

/*-------------------------------------------------------------------------*/

bool
CTickerItem::HasColour( void ) const
{GUCEF_TRACE;

    return m_hasColour;
}

/*-------------------------------------------------------------------------*/

const CColour&
CTickerItem::GetColour( void ) const
{GUCEF_TRACE;

    return m_colour;
}

/*-------------------------------------------------------------------------*/

void
CTickerItem::SetLink( const CString& link )
{GUCEF_TRACE;

    m_link = link;
}

/*-------------------------------------------------------------------------*/

const CString&
CTickerItem::GetLink( void ) const
{GUCEF_TRACE;

    return m_link;
}

/*-------------------------------------------------------------------------*/

bool
CTickerItem::HasLink( void ) const
{GUCEF_TRACE;

    return !m_link.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
