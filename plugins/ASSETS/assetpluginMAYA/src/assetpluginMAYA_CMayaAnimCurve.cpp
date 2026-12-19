/*
 *  assetpluginMAYA: CMayaAnimCurve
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

#include "assetpluginMAYA_CMayaAnimCurve.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace MAYA {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CMayaAnimCurve::CMayaAnimCurve( void )
    : m_frames()
    , m_values()
    , m_inTangents()
    , m_outTangents()
    , m_infinity( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CMayaAnimCurve::~CMayaAnimCurve()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CMayaAnimCurve::AddKey( Float64 frame, Float64 value, Int32 inTangent, Int32 outTangent )
{GUCEF_TRACE;

    m_frames.push_back( frame );
    m_values.push_back( value );
    m_inTangents.push_back( inTangent );
    m_outTangents.push_back( outTangent );
}

/*-------------------------------------------------------------------------*/

UInt32 CMayaAnimCurve::GetKeyCount( void ) const {GUCEF_TRACE; return (UInt32) m_frames.size(); }
Float64 CMayaAnimCurve::GetFrame( UInt32 key ) const {GUCEF_TRACE; return m_frames[ key ]; }
Float64 CMayaAnimCurve::GetValue( UInt32 key ) const {GUCEF_TRACE; return m_values[ key ]; }
bool CMayaAnimCurve::HasInfinity( void ) const {GUCEF_TRACE; return m_infinity; }
void CMayaAnimCurve::SetInfinity( bool hasInfinity ) {GUCEF_TRACE; m_infinity = hasInfinity; }

/*-------------------------------------------------------------------------*/

bool
CMayaAnimCurve::IsSmooth( void ) const
{GUCEF_TRACE;

    for ( size_t k=0; k+1<m_frames.size(); ++k )
    {
        if ( TangentLinear != m_outTangents[ k ] || TangentLinear != m_inTangents[ k + 1 ] )
            return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

Float64
CMayaAnimCurve::Slope( UInt32 key, bool outgoing ) const
{GUCEF_TRACE;

    const size_t last = m_frames.size() - 1;
    const Int32 type = outgoing ? m_outTangents[ key ] : m_inTangents[ key ];
    if ( TangentFlat == type )
        return 0.0;
    if ( TangentLinear == type )
    {
        const size_t from = outgoing ? key : ( key > 0 ? key - 1 : 0 );
        const size_t to = outgoing ? ( key < last ? key + 1 : last ) : key;
        const Float64 span = m_frames[ to ] - m_frames[ from ];
        return span > 0.0 ? ( m_values[ to ] - m_values[ from ] ) / span : 0.0;
    }
    const size_t before = key > 0 ? key - 1 : 0;
    const size_t after = key < last ? key + 1 : last;
    if ( 0 != key && last != key && ( TangentAuto == type || 8 == type || 9 == type || 0 == type ) )
    {
        // a key that is no step of a monotone run keeps the curve from overshooting
        if ( ( m_values[ key ] - m_values[ before ] ) * ( m_values[ after ] - m_values[ key ] ) <= 0.0 )
            return 0.0;
    }
    const Float64 span = m_frames[ after ] - m_frames[ before ];
    return span > 0.0 ? ( m_values[ after ] - m_values[ before ] ) / span : 0.0;
}

/*-------------------------------------------------------------------------*/

Float64
CMayaAnimCurve::Evaluate( Float64 frame ) const
{GUCEF_TRACE;

    if ( m_frames.empty() )
        return 0.0;
    if ( frame <= m_frames[ 0 ] )
        return m_values[ 0 ];
    const size_t last = m_frames.size() - 1;
    if ( frame >= m_frames[ last ] )
        return m_values[ last ];

    size_t low = 0;
    size_t high = last;
    while ( high - low > 1 )
    {
        const size_t middle = ( low + high ) / 2;
        if ( m_frames[ middle ] <= frame )
            low = middle;
        else
            high = middle;
    }
    const Int32 out = m_outTangents[ low ];
    if ( TangentStep == out )
        return m_values[ low ];
    if ( TangentStepNext == out )
        return m_values[ high ];
    const Float64 span = m_frames[ high ] - m_frames[ low ];
    if ( span <= 0.0 )
        return m_values[ high ];
    const Float64 t = ( frame - m_frames[ low ] ) / span;
    if ( TangentLinear == out && TangentLinear == m_inTangents[ high ] )
        return m_values[ low ] + ( m_values[ high ] - m_values[ low ] ) * t;

    const Float64 m0 = Slope( (UInt32) low, true ) * span;
    const Float64 m1 = Slope( (UInt32) high, false ) * span;
    const Float64 t2 = t * t;
    const Float64 t3 = t2 * t;
    return ( 2.0 * t3 - 3.0 * t2 + 1.0 ) * m_values[ low ] + ( t3 - 2.0 * t2 + t ) * m0 + ( -2.0 * t3 + 3.0 * t2 ) * m_values[ high ] + ( t3 - t2 ) * m1;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace MAYA */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
