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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_GUI_CWIDGET_H
#include "gucefGUI_CWidget.h"
#define GUCEF_GUI_CWIDGET_H
#endif /* GUCEF_GUI_CWIDGET_H ? */

#include "gucefGUI_CLayoutSlot.h"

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

CLayoutSlot::CLayoutSlot( void )
    : m_fill( 0.0f )
    , m_left( 0 )
    , m_top( 0 )
    , m_right( 0 )
    , m_bottom( 0 )
    , m_horizontal( ALIGN_UNSET )
    , m_vertical( ALIGN_UNSET )
    , m_isSet( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CLayoutSlot::CLayoutSlot( const CWidget& child, Float32 scaleX, Float32 scaleY )
    : m_fill( 0.0f )
    , m_left( 0 )
    , m_top( 0 )
    , m_right( 0 )
    , m_bottom( 0 )
    , m_horizontal( ALIGN_UNSET )
    , m_vertical( ALIGN_UNSET )
    , m_isSet( false )
{GUCEF_TRACE;

    if ( child.HasProperty( EWidgetProperty_SlotFill ) )
    {
        m_fill = child.GetFloatProperty( EWidgetProperty_SlotFill );
        if ( m_fill < 0.0f )
            m_fill = 0.0f;
        m_isSet = m_isSet || m_fill > 0.0f;
    }

    if ( child.HasProperty( EWidgetProperty_SlotPadding ) )
    {
        // one number for all four sides, or "left,top,right,bottom"
        CString::StringVector parts = child.GetPropertyRef( EWidgetProperty_SlotPadding ).ParseElements( ',', false );
        if ( 1 == parts.size() )
        {
            const Int32 all = CORE::StringToInt32( parts[ 0 ], 0 );
            m_left = m_right = CLayoutSlot::ScaleLength( all, scaleX );
            m_top = m_bottom = CLayoutSlot::ScaleLength( all, scaleY );
            m_isSet = true;
        }
        else
        if ( 4 == parts.size() )
        {
            m_left = CLayoutSlot::ScaleLength( CORE::StringToInt32( parts[ 0 ], 0 ), scaleX );
            m_top = CLayoutSlot::ScaleLength( CORE::StringToInt32( parts[ 1 ], 0 ), scaleY );
            m_right = CLayoutSlot::ScaleLength( CORE::StringToInt32( parts[ 2 ], 0 ), scaleX );
            m_bottom = CLayoutSlot::ScaleLength( CORE::StringToInt32( parts[ 3 ], 0 ), scaleY );
            m_isSet = true;
        }
    }

    if ( child.HasProperty( EWidgetProperty_SlotHAlign ) )
    {
        m_horizontal = ParseAlign( child.GetPropertyRef( EWidgetProperty_SlotHAlign ) );
        m_isSet = m_isSet || ALIGN_UNSET != m_horizontal;
    }
    if ( child.HasProperty( EWidgetProperty_SlotVAlign ) )
    {
        m_vertical = ParseAlign( child.GetPropertyRef( EWidgetProperty_SlotVAlign ) );
        m_isSet = m_isSet || ALIGN_UNSET != m_vertical;
    }
}

/*-------------------------------------------------------------------------*/

Float32
CLayoutSlot::GetFill( void ) const
{GUCEF_TRACE;

    return m_fill;
}

/*-------------------------------------------------------------------------*/

bool
CLayoutSlot::IsFilling( void ) const
{GUCEF_TRACE;

    return m_fill > 0.0f;
}

/*-------------------------------------------------------------------------*/

Int32
CLayoutSlot::GetPaddingLeft( void ) const
{GUCEF_TRACE;

    return m_left;
}

/*-------------------------------------------------------------------------*/

Int32
CLayoutSlot::GetPaddingTop( void ) const
{GUCEF_TRACE;

    return m_top;
}

/*-------------------------------------------------------------------------*/

Int32
CLayoutSlot::GetPaddingRight( void ) const
{GUCEF_TRACE;

    return m_right;
}

/*-------------------------------------------------------------------------*/

Int32
CLayoutSlot::GetPaddingBottom( void ) const
{GUCEF_TRACE;

    return m_bottom;
}

/*-------------------------------------------------------------------------*/

CLayoutSlot::EAlign
CLayoutSlot::GetHorizontalAlign( void ) const
{GUCEF_TRACE;

    return m_horizontal;
}

/*-------------------------------------------------------------------------*/

CLayoutSlot::EAlign
CLayoutSlot::GetVerticalAlign( void ) const
{GUCEF_TRACE;

    return m_vertical;
}

/*-------------------------------------------------------------------------*/

bool
CLayoutSlot::IsSet( void ) const
{GUCEF_TRACE;

    return m_isSet;
}

/*-------------------------------------------------------------------------*/

Int32
CLayoutSlot::ScaleLength( Int32 pixels, Float32 scale )
{GUCEF_TRACE;

    const Float32 value = (Float32) pixels * scale;
    return (Int32) ( value < 0.0f ? value - 0.5f : value + 0.5f );
}

/*-------------------------------------------------------------------------*/

void
CLayoutSlot::AlignAxis( EAlign align, Int32 cellStart, Int32 cellLength, Int32 before, Int32 after, Int32 contentLength, Int32& start, Int32& length )
{GUCEF_TRACE;

    Int32 room = cellLength - before - after;
    if ( room < 0 )
        room = 0;
    const Int32 roomStart = cellStart + before;
    if ( ALIGN_FILL == align )
    {
        start = roomStart;
        length = room;
        return;
    }
    length = contentLength;
    if ( ALIGN_CENTER == align )
        start = roomStart + ( room - contentLength ) / 2;
    else
    if ( ALIGN_END == align )
        start = roomStart + room - contentLength;
    else
        start = roomStart;
}

/*-------------------------------------------------------------------------*/

CLayoutSlot::EAlign
CLayoutSlot::ParseAlign( const CString& word )
{GUCEF_TRACE;

    if ( word == "Fill" )
        return ALIGN_FILL;
    if ( word == "Left" || word == "Top" )
        return ALIGN_BEGIN;
    if ( word == "Center" )
        return ALIGN_CENTER;
    if ( word == "Right" || word == "Bottom" )
        return ALIGN_END;
    return ALIGN_UNSET;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
