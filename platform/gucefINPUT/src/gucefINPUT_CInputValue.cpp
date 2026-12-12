/*
 *  gucefINPUT: GUCEF module providing input device interaction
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

#include <math.h>

#include "gucefINPUT_CInputValue.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace INPUT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CInputValue::CInputValue( void )
    : m_x( 0.0f )
    , m_y( 0.0f )
    , m_z( 0.0f )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CInputValue::CInputValue( const Float32 x )
    : m_x( x )
    , m_y( 0.0f )
    , m_z( 0.0f )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CInputValue::CInputValue( const Float32 x, const Float32 y )
    : m_x( x )
    , m_y( y )
    , m_z( 0.0f )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CInputValue::CInputValue( const Float32 x, const Float32 y, const Float32 z )
    : m_x( x )
    , m_y( y )
    , m_z( z )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

Float32
CInputValue::GetX( void ) const
{GUCEF_TRACE;

    return m_x;
}

/*-------------------------------------------------------------------------*/

Float32
CInputValue::GetY( void ) const
{GUCEF_TRACE;

    return m_y;
}

/*-------------------------------------------------------------------------*/

Float32
CInputValue::GetZ( void ) const
{GUCEF_TRACE;

    return m_z;
}

/*-------------------------------------------------------------------------*/

void
CInputValue::Set( const Float32 x, const Float32 y, const Float32 z )
{GUCEF_TRACE;

    m_x = x;
    m_y = y;
    m_z = z;
}

/*-------------------------------------------------------------------------*/

Float32
CInputValue::GetComponent( const UInt32 index ) const
{GUCEF_TRACE;

    switch ( index )
    {
        case 0: return m_x;
        case 1: return m_y;
        case 2: return m_z;
        default: return 0.0f;
    }
}

/*-------------------------------------------------------------------------*/

void
CInputValue::SetComponent( const UInt32 index, const Float32 value )
{GUCEF_TRACE;

    switch ( index )
    {
        case 0: m_x = value; break;
        case 1: m_y = value; break;
        case 2: m_z = value; break;
        default: break;
    }
}

/*-------------------------------------------------------------------------*/

Float32
CInputValue::GetMagnitudeSquared( void ) const
{GUCEF_TRACE;

    return m_x * m_x + m_y * m_y + m_z * m_z;
}

/*-------------------------------------------------------------------------*/

Float32
CInputValue::GetMagnitude( void ) const
{GUCEF_TRACE;

    return sqrtf( GetMagnitudeSquared() );
}

/*-------------------------------------------------------------------------*/

bool
CInputValue::IsNonZero( void ) const
{GUCEF_TRACE;

    return m_x != 0.0f || m_y != 0.0f || m_z != 0.0f;
}

/*-------------------------------------------------------------------------*/

CInputValue
CInputValue::Reshape( const UInt32 dimensions ) const
{GUCEF_TRACE;

    return CInputValue( dimensions > 0 ? m_x : 0.0f, dimensions > 1 ? m_y : 0.0f, dimensions > 2 ? m_z : 0.0f );
}

/*-------------------------------------------------------------------------*/

CInputValue
CInputValue::ConvertTo( const TInputValueType valueType ) const
{GUCEF_TRACE;

    if ( INPUTVALUETYPE_BOOL == valueType )
        return CInputValue( IsNonZero() ? 1.0f : 0.0f );
    return Reshape( GetDimensions( valueType ) );
}

/*-------------------------------------------------------------------------*/

UInt32
CInputValue::GetDimensions( const TInputValueType valueType )
{GUCEF_TRACE;

    switch ( valueType )
    {
        case INPUTVALUETYPE_AXIS2D: return 2;
        case INPUTVALUETYPE_AXIS3D: return 3;
        default: return 1;
    }
}

/*-------------------------------------------------------------------------*/

CInputValue
CInputValue::operator+( const CInputValue& other ) const
{GUCEF_TRACE;

    return CInputValue( m_x + other.m_x, m_y + other.m_y, m_z + other.m_z );
}

/*-------------------------------------------------------------------------*/

bool
CInputValue::operator==( const CInputValue& other ) const
{GUCEF_TRACE;

    return m_x == other.m_x && m_y == other.m_y && m_z == other.m_z;
}

/*-------------------------------------------------------------------------*/

bool
CInputValue::operator!=( const CInputValue& other ) const
{GUCEF_TRACE;

    return !( *this == other );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace INPUT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
