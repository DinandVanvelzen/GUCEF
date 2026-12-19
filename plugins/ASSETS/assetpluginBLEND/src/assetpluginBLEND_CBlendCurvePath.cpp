/*
 *  assetpluginBLEND: One evaluated spline of a Blender curve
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

#include <math.h>

#include "assetpluginBLEND_CBlendCurvePath.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace BLEND {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CBlendCurvePath::CBlendCurvePath( void )
    : m_positions()
    , m_radii()
    , m_tilts()
    , m_isCyclic( false )
    , m_materialSlot( 0 )
    , m_kind()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CBlendCurvePath::AddPoint( Float32 x, Float32 y, Float32 z, Float32 radius, Float32 tilt )
{GUCEF_TRACE;

    m_positions.push_back( x );
    m_positions.push_back( y );
    m_positions.push_back( z );
    m_radii.push_back( radius );
    m_tilts.push_back( tilt );
}

/*-------------------------------------------------------------------------*/

UInt32
CBlendCurvePath::GetPointCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_radii.size();
}

/*-------------------------------------------------------------------------*/

void
CBlendCurvePath::GetPosition( UInt32 index, Float32& x, Float32& y, Float32& z ) const
{GUCEF_TRACE;

    if ( index >= m_radii.size() )
        return;
    x = m_positions[ (size_t) index * 3 ];
    y = m_positions[ (size_t) index * 3 + 1 ];
    z = m_positions[ (size_t) index * 3 + 2 ];
}

/*-------------------------------------------------------------------------*/

Float32
CBlendCurvePath::GetRadius( UInt32 index ) const
{GUCEF_TRACE;

    return index < m_radii.size() ? m_radii[ index ] : 1.0f;
}

/*-------------------------------------------------------------------------*/

Float32
CBlendCurvePath::GetTilt( UInt32 index ) const
{GUCEF_TRACE;

    return index < m_tilts.size() ? m_tilts[ index ] : 0.0f;
}

/*-------------------------------------------------------------------------*/

bool
CBlendCurvePath::IsCyclic( void ) const
{GUCEF_TRACE;

    return m_isCyclic;
}

/*-------------------------------------------------------------------------*/

void
CBlendCurvePath::SetCyclic( bool isCyclic )
{GUCEF_TRACE;

    m_isCyclic = isCyclic;
}

/*-------------------------------------------------------------------------*/

Int32
CBlendCurvePath::GetMaterialSlot( void ) const
{GUCEF_TRACE;

    return m_materialSlot;
}

/*-------------------------------------------------------------------------*/

void
CBlendCurvePath::SetMaterialSlot( Int32 slot )
{GUCEF_TRACE;

    m_materialSlot = slot;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CBlendCurvePath::GetKind( void ) const
{GUCEF_TRACE;

    return m_kind;
}

/*-------------------------------------------------------------------------*/

void
CBlendCurvePath::SetKind( const CORE::CString& kind )
{GUCEF_TRACE;

    m_kind = kind;
}

/*-------------------------------------------------------------------------*/

Float32
CBlendCurvePath::GetLength( void ) const
{GUCEF_TRACE;

    const UInt32 count = GetPointCount();
    Float64 length = 0.0;
    const UInt32 segments = m_isCyclic ? count : ( count > 0 ? count - 1 : 0 );
    for ( UInt32 s=0; s<segments; ++s )
    {
        const size_t a = (size_t) s * 3;
        const size_t b = (size_t) ( ( s + 1 ) % count ) * 3;
        const Float64 dx = m_positions[ b ] - m_positions[ a ], dy = m_positions[ b + 1 ] - m_positions[ a + 1 ], dz = m_positions[ b + 2 ] - m_positions[ a + 2 ];
        length += sqrt( dx * dx + dy * dy + dz * dz );
    }
    return (Float32) length;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace BLEND */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
