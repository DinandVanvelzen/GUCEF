/*
 *  pluginglueOGRE: Picks the baked reflection probes that light an object and their blend weights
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

#ifndef GUCEF_MATH_SCALARFUNCTIONS_H
#include "gucefMATH_ScalarFunctions.h"
#define GUCEF_MATH_SCALARFUNCTIONS_H
#endif /* GUCEF_MATH_SCALARFUNCTIONS_H ? */

#include "pluginglueOGRE_CReflectionProbeSelector.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CReflectionProbeSelector::CProbe::CProbe( void )
    : isBox( false )
    , radius( 1.0f )
    , blend( 0.0f )
    , priority( 0 )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<3; ++i )
    {
        centre[ i ] = 0.0f;
        halfExtents[ i ] = 0.5f;
    }
    for ( UInt32 i=0; i<9; ++i )
        rotation[ i ] = 0 == i % 4 ? 1.0f : 0.0f;
}

/*-------------------------------------------------------------------------*/

CReflectionProbeSelector::CReflectionProbeSelector( void )
    : m_probes()
    , m_order( ORDER_UNITY )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CReflectionProbeSelector::SetOrder( EOrder order )
{GUCEF_TRACE;

    m_order = order;
}

/*-------------------------------------------------------------------------*/

CReflectionProbeSelector::EOrder
CReflectionProbeSelector::GetOrder( void ) const
{GUCEF_TRACE;

    return m_order;
}

/*-------------------------------------------------------------------------*/

void
CReflectionProbeSelector::Clear( void )
{GUCEF_TRACE;

    m_probes.clear();
}

/*-------------------------------------------------------------------------*/

UInt32
CReflectionProbeSelector::AddProbe( const CProbe& probe )
{GUCEF_TRACE;

    m_probes.push_back( probe );
    return (UInt32) m_probes.size() - 1;
}

/*-------------------------------------------------------------------------*/

UInt32
CReflectionProbeSelector::GetProbeCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_probes.size();
}

/*-------------------------------------------------------------------------*/

const CReflectionProbeSelector::CProbe&
CReflectionProbeSelector::GetProbe( UInt32 index ) const
{GUCEF_TRACE;

    return m_probes[ index ];
}

/*-------------------------------------------------------------------------*/

Float32
CReflectionProbeSelector::GetInfluence( const CProbe& probe, const Float32 point[ 3 ] )
{GUCEF_TRACE;

    const Float32 d[ 3 ] = { point[ 0 ] - probe.centre[ 0 ], point[ 1 ] - probe.centre[ 1 ], point[ 2 ] - probe.centre[ 2 ] };
    if ( probe.isBox )
    {
        // the depth inside the nearest face, in the frame of the box (the transpose of its rotation)
        Float32 depth = 0.0f;
        for ( UInt32 a=0; a<3; ++a )
        {
            const Float32 local = probe.rotation[ a ] * d[ 0 ] + probe.rotation[ 3 + a ] * d[ 1 ] + probe.rotation[ 6 + a ] * d[ 2 ];
            const Float32 inside = probe.halfExtents[ a ] - fabsf( local );
            depth = 0 == a || inside < depth ? inside : depth;
        }
        if ( depth <= 0.0f )
            return 0.0f;
        return probe.blend > 0.0f ? MATH::Clamp( depth / probe.blend, 0.0f, 1.0f ) : 1.0f;
    }

    const Float32 distance = sqrtf( d[ 0 ] * d[ 0 ] + d[ 1 ] * d[ 1 ] + d[ 2 ] * d[ 2 ] );
    if ( probe.radius <= 0.0f || distance >= probe.radius )
        return 0.0f;
    if ( probe.blend > 0.0f )
        return MATH::Clamp( ( probe.radius - distance ) / probe.blend, 0.0f, 1.0f );
    const Float32 x = MATH::Clamp( 2.5f * distance / probe.radius - 1.5f, 0.0f, 1.0f );
    return 1.0f - x * x * ( 3.0f - 2.0f * x );
}

/*-------------------------------------------------------------------------*/

bool
CReflectionProbeSelector::IsBefore( UInt32 a, Float32 influenceA, UInt32 b, Float32 influenceB ) const
{GUCEF_TRACE;

    const CProbe& pa = m_probes[ a ];
    const CProbe& pb = m_probes[ b ];
    if ( ORDER_UNREAL == m_order )
    {
        const Float32 ra = pa.isBox ? sqrtf( pa.halfExtents[ 0 ] * pa.halfExtents[ 0 ] + pa.halfExtents[ 1 ] * pa.halfExtents[ 1 ] + pa.halfExtents[ 2 ] * pa.halfExtents[ 2 ] ) : pa.radius;
        const Float32 rb = pb.isBox ? sqrtf( pb.halfExtents[ 0 ] * pb.halfExtents[ 0 ] + pb.halfExtents[ 1 ] * pb.halfExtents[ 1 ] + pb.halfExtents[ 2 ] * pb.halfExtents[ 2 ] ) : pb.radius;
        if ( ra != rb )
            return ra < rb;
        return a < b;
    }
    if ( pa.priority != pb.priority )
        return pa.priority > pb.priority;
    if ( influenceA != influenceB )
        return influenceA > influenceB;
    return a < b;
}

/*-------------------------------------------------------------------------*/

UInt32
CReflectionProbeSelector::Select( const Float32 point[ 3 ], Int32 indices[ 2 ], Float32 weights[ 2 ] ) const
{GUCEF_TRACE;

    indices[ 0 ] = indices[ 1 ] = -1;
    weights[ 0 ] = weights[ 1 ] = 0.0f;
    Float32 influences[ 2 ] = { 0.0f, 0.0f };
    for ( UInt32 p=0; p<(UInt32) m_probes.size(); ++p )
    {
        const Float32 influence = GetInfluence( m_probes[ p ], point );
        if ( influence <= 0.0f )
            continue;
        if ( indices[ 0 ] < 0 || IsBefore( p, influence, (UInt32) indices[ 0 ], influences[ 0 ] ) )
        {
            indices[ 1 ] = indices[ 0 ];
            influences[ 1 ] = influences[ 0 ];
            indices[ 0 ] = (Int32) p;
            influences[ 0 ] = influence;
        }
        else
        if ( indices[ 1 ] < 0 || IsBefore( p, influence, (UInt32) indices[ 1 ], influences[ 1 ] ) )
        {
            indices[ 1 ] = (Int32) p;
            influences[ 1 ] = influence;
        }
    }
    if ( indices[ 0 ] < 0 )
        return 0;
    weights[ 0 ] = influences[ 0 ];
    if ( indices[ 1 ] < 0 )
        return 1;
    weights[ 1 ] = ( 1.0f - influences[ 0 ] ) * influences[ 1 ];
    return 2;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
