/*
 *  gucefMATERIAL: the CPU reference of the linearly transformed cosines (LTC) integral of a rect area light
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "gucefMATERIAL_CLtcAreaLight.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace MATERIAL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const double Pi = 3.14159265358979323846;

double Dot( const double a[ 3 ], const double b[ 3 ] ) { return a[ 0 ] * b[ 0 ] + a[ 1 ] * b[ 1 ] + a[ 2 ] * b[ 2 ]; }

void Cross( const double a[ 3 ], const double b[ 3 ], double r[ 3 ] )
{
    r[ 0 ] = a[ 1 ] * b[ 2 ] - a[ 2 ] * b[ 1 ];
    r[ 1 ] = a[ 2 ] * b[ 0 ] - a[ 0 ] * b[ 2 ];
    r[ 2 ] = a[ 0 ] * b[ 1 ] - a[ 1 ] * b[ 0 ];
}

bool Normalise( double v[ 3 ] )
{
    const double l = sqrt( Dot( v, v ) );
    if ( l < 1e-12 )
        return false;
    v[ 0 ] /= l; v[ 1 ] /= l; v[ 2 ] /= l;
    return true;
}

}

/*-------------------------------------------------------------------------*/

void
CLtcAreaLight::EdgeVector( const Float64 v1[ 3 ], const Float64 v2[ 3 ], Float64 result[ 3 ] )
{GUCEF_TRACE;

    double x = Dot( v1, v2 );
    if ( x > 1.0 ) x = 1.0;
    if ( x < -1.0 ) x = -1.0;
    const double sine = sqrt( 1.0 - x * x );
    const double factor = sine < 1e-7 ? 1.0 : acos( x ) / sine;
    double c[ 3 ];
    Cross( v1, v2, c );
    for ( UInt32 i=0; i<3; ++i )
        result[ i ] = c[ i ] * factor;
}

/*-------------------------------------------------------------------------*/

Float64
CLtcAreaLight::IntegratePolygon( const CLtcTable& table, const Float32* matrix, const Float64 normal[ 3 ], const Float64 view[ 3 ],
                                 const Float64 position[ 3 ], const Float64* corners, UInt32 count )
{GUCEF_TRACE;

    if ( count < 3 )
        return 0.0;
    // one sided: the point is in front when the vector to the first corner has a positive dot product with the facing
    double e1[ 3 ], e2[ 3 ], facing[ 3 ], toLight[ 3 ];
    for ( UInt32 i=0; i<3; ++i )
    {
        e1[ i ] = corners[ 3 + i ] - corners[ i ];
        e2[ i ] = corners[ 3 * ( count - 1 ) + i ] - corners[ i ];
        toLight[ i ] = corners[ i ] - position[ i ];
    }
    Cross( e1, e2, facing );
    if ( Dot( toLight, facing ) < 0.0 )
        return 0.0;

    // the frame of the point
    double t1[ 3 ] = { view[ 0 ] - normal[ 0 ] * Dot( view, normal ), view[ 1 ] - normal[ 1 ] * Dot( view, normal ), view[ 2 ] - normal[ 2 ] * Dot( view, normal ) };
    if ( !Normalise( t1 ) )
    {
        const double axis[ 3 ] = { fabs( normal[ 0 ] ) < 0.9 ? 1.0 : 0.0, fabs( normal[ 0 ] ) < 0.9 ? 0.0 : 1.0, 0.0 };
        const double d = Dot( axis, normal );
        for ( UInt32 i=0; i<3; ++i ) t1[ i ] = axis[ i ] - normal[ i ] * d;
        Normalise( t1 );
    }
    double t2[ 3 ];
    Cross( normal, t1, t2 );

    GUCEF::vector< Float64 > projected( (size_t) count * 3 );
    for ( UInt32 c=0; c<count; ++c )
    {
        const double d[ 3 ] = { corners[ 3 * c ] - position[ 0 ], corners[ 3 * c + 1 ] - position[ 1 ], corners[ 3 * c + 2 ] - position[ 2 ] };
        double local[ 3 ] = { Dot( t1, d ), Dot( t2, d ), Dot( normal, d ) };
        if ( GUCEF_NULL != matrix )
        {
            const double u[ 3 ] = { matrix[ 0 ] * local[ 0 ] + matrix[ 1 ] * local[ 2 ], local[ 1 ], matrix[ 2 ] * local[ 0 ] + matrix[ 3 ] * local[ 2 ] };
            local[ 0 ] = u[ 0 ]; local[ 1 ] = u[ 1 ]; local[ 2 ] = u[ 2 ];
        }
        if ( !Normalise( local ) )
            return 0.0;
        projected[ 3 * c ] = local[ 0 ]; projected[ 3 * c + 1 ] = local[ 1 ]; projected[ 3 * c + 2 ] = local[ 2 ];
    }
    double sum[ 3 ] = { 0.0, 0.0, 0.0 };
    for ( UInt32 c=0; c<count; ++c )
    {
        double e[ 3 ];
        EdgeVector( &projected[ 3 * c ], &projected[ 3 * ( ( c + 1 ) % count ) ], e );
        sum[ 0 ] += e[ 0 ]; sum[ 1 ] += e[ 1 ]; sum[ 2 ] += e[ 2 ];
    }
    for ( UInt32 i=0; i<3; ++i )
        sum[ i ] /= 2.0 * Pi;
    const double length = sqrt( Dot( sum, sum ) );
    if ( length < 1e-12 )
        return 0.0;
    double z = sum[ 2 ] / length;
    if ( z > 1.0 ) z = 1.0;
    if ( z < -1.0 ) z = -1.0;
    return length * table.LookupSphere( (Float32) z, (Float32) ( length > 1.0 ? 1.0 : length ) );
}

/*-------------------------------------------------------------------------*/

void
CLtcAreaLight::MakeRectCorners( const Float64 centre[ 3 ], const Float64 halfWidth[ 3 ], const Float64 halfHeight[ 3 ], Float64 corners[ 12 ] )
{GUCEF_TRACE;

    static const double signs[ 4 ][ 2 ] = { { -1, -1 }, { 1, -1 }, { 1, 1 }, { -1, 1 } };
    for ( UInt32 c=0; c<4; ++c )
        for ( UInt32 i=0; i<3; ++i )
            corners[ 3 * c + i ] = centre[ i ] + signs[ c ][ 0 ] * halfWidth[ i ] + signs[ c ][ 1 ] * halfHeight[ i ];
}

/*-------------------------------------------------------------------------*/

void
CLtcAreaLight::ShadeRect( const CLtcTable& table, Float32 perceptualRoughness, const Float64 normal[ 3 ], const Float64 view[ 3 ],
                          const Float64 position[ 3 ], const Float64 centre[ 3 ], const Float64 halfWidth[ 3 ], const Float64 halfHeight[ 3 ],
                          const Float32 f0[ 3 ], const Float32 diffuseColour[ 3 ], Float64 diffuse[ 3 ], Float64 specular[ 3 ] )
{GUCEF_TRACE;

    double corners[ 12 ];
    MakeRectCorners( centre, halfWidth, halfHeight, corners );
    double nov = Dot( normal, view );
    if ( nov < 0.0 ) nov = 0.0;
    if ( nov > 1.0 ) nov = 1.0;
    const CLtcTable::SEntry entry = table.Lookup( perceptualRoughness, (Float32) nov );
    const double ltc = IntegratePolygon( table, entry.matrix, normal, view, position, corners, 4 );
    const double cosine = IntegratePolygon( table, GUCEF_NULL, normal, view, position, corners, 4 );
    const double reliability = CLtcTable::GetSpecularReliability( entry.error );
    for ( UInt32 i=0; i<3; ++i )
    {
        diffuse[ i ] = diffuseColour[ i ] * cosine;
        specular[ i ] = ( f0[ i ] * ( entry.magnitude - entry.fresnel ) + entry.fresnel ) * ltc * reliability;
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace MATERIAL */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
