/*
 *  gucefVECTORGFX: GUCEF module providing vector graphics: shapes, paints, rasterizing and drawings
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

#include "gucefVECTORGFX_CSphereColourRamp.h"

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

CSphereColourRamp::CSphereColourRamp( void )
    : m_positions()
    , m_colours()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CSphereColourRamp::Clear( void )
{GUCEF_TRACE;

    m_positions.clear();
    m_colours.clear();
}

/*-------------------------------------------------------------------------*/

void
CSphereColourRamp::AddStop( Float64 position, const TSphereColour& colour )
{GUCEF_TRACE;

    m_positions.push_back( position );
    m_colours.push_back( colour );
}

/*-------------------------------------------------------------------------*/

bool
CSphereColourRamp::IsEmpty( void ) const
{GUCEF_TRACE;

    return m_positions.empty();
}

/*-------------------------------------------------------------------------*/

UInt32
CSphereColourRamp::GetStopCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_positions.size();
}

/*-------------------------------------------------------------------------*/

Float64
CSphereColourRamp::GetStopPosition( UInt32 stop ) const
{GUCEF_TRACE;

    return m_positions[ stop ];
}

/*-------------------------------------------------------------------------*/

const TSphereColour&
CSphereColourRamp::GetStopColour( UInt32 stop ) const
{GUCEF_TRACE;

    return m_colours[ stop ];
}

/*-------------------------------------------------------------------------*/

TSphereColour
CSphereColourRamp::Sample( Float64 x ) const
{GUCEF_TRACE;

    if ( m_positions.empty() )
        return MakeSphereColour( 0.0, 0.0, 0.0 );
    if ( x <= m_positions[ 0 ] )
        return m_colours[ 0 ];
    for ( size_t k=1; k<m_positions.size(); ++k )
    {
        if ( x <= m_positions[ k ] )
        {
            const Float64 span = m_positions[ k ] - m_positions[ k - 1 ];
            if ( span <= 0.0 )
                return m_colours[ k ];
            const Float64 t = ( x - m_positions[ k - 1 ] ) / span;
            const TSphereColour& a = m_colours[ k - 1 ];
            const TSphereColour& b = m_colours[ k ];
            return MakeSphereColour( a.r + t * ( b.r - a.r ), a.g + t * ( b.g - a.g ), a.b + t * ( b.b - a.b ) );
        }
    }
    return m_colours[ m_colours.size() - 1 ];
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
