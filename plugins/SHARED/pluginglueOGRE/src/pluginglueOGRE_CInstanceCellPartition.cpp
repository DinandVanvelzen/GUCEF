/*
 *  pluginglueOGRE: The arithmetic of drawing instance batches in spatial cells: cell sorting, instance matrices and visibility ranges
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

#include "pluginglueOGRE_CInstanceCellPartition.h"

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

CInstanceCellPartition::SCellKey::SCellKey( void )
    : x( 0 )
    , y( 0 )
    , z( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CInstanceCellPartition::SCellKey::SCellKey( Int32 kx, Int32 ky, Int32 kz )
    : x( kx )
    , y( ky )
    , z( kz )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CInstanceCellPartition::SCellKey::operator<( const SCellKey& other ) const
{GUCEF_TRACE;

    if ( x != other.x )
        return x < other.x;
    if ( y != other.y )
        return y < other.y;
    return z < other.z;
}

/*-------------------------------------------------------------------------*/

bool
CInstanceCellPartition::SCellKey::operator==( const SCellKey& other ) const
{GUCEF_TRACE;

    return x == other.x && y == other.y && z == other.z;
}

/*-------------------------------------------------------------------------*/

namespace {

Int32
CellIndexOf( Float32 value, Float32 cellSize )
{GUCEF_TRACE;

    const Float64 index = floor( (Float64) value / (Float64) cellSize );
    if ( index > 2147483647.0 )
        return 2147483647;
    if ( index < -2147483647.0 )
        return -2147483647;
    return (Int32) index;
}

}

/*-------------------------------------------------------------------------*/

bool
CInstanceCellPartition::GetCellKey( const Float32 position[ 3 ], Float32 cellSize, SCellKey& key )
{GUCEF_TRACE;

    if ( !( cellSize > 0.0f ) )
        return false;
    key.x = CellIndexOf( position[ 0 ], cellSize );
    key.y = CellIndexOf( position[ 1 ], cellSize );
    key.z = CellIndexOf( position[ 2 ], cellSize );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CInstanceCellPartition::GetCellCentre( const SCellKey& key, Float32 cellSize, Float32 centre[ 3 ] )
{GUCEF_TRACE;

    centre[ 0 ] = ( (Float32) key.x + 0.5f ) * cellSize;
    centre[ 1 ] = ( (Float32) key.y + 0.5f ) * cellSize;
    centre[ 2 ] = ( (Float32) key.z + 0.5f ) * cellSize;
}

/*-------------------------------------------------------------------------*/

bool
CInstanceCellPartition::SortIntoCells( const CInstanceBatchFile::SBatch& batch, Float32 cellSize, TCellMap& cells )
{GUCEF_TRACE;

    cells.clear();
    if ( !( cellSize > 0.0f ) )
        return false;
    const UInt32 count = batch.GetInstanceCount();
    for ( UInt32 i=0; i<count; ++i )
    {
        SCellKey key;
        GetCellKey( &batch.transforms[ (size_t) i * CInstanceBatchFile::FloatsPerInstance ], cellSize, key );
        cells[ key ].push_back( i );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CInstanceCellPartition::MakeRows( const Float32 position[ 3 ], const Float32 rotation[ 4 ], const Float32 scale[ 3 ], Float32 rows[ 12 ] )
{GUCEF_TRACE;

    const Float32 x = rotation[ 0 ], y = rotation[ 1 ], z = rotation[ 2 ], w = rotation[ 3 ];
    const Float32 tx = x + x, ty = y + y, tz = z + z;
    const Float32 twx = tx * w, twy = ty * w, twz = tz * w;
    const Float32 txx = tx * x, txy = tx * y, txz = tx * z;
    const Float32 tyy = ty * y, tyz = ty * z, tzz = tz * z;

    rows[ 0 ] = ( 1.0f - ( tyy + tzz ) ) * scale[ 0 ];
    rows[ 1 ] = ( txy - twz ) * scale[ 1 ];
    rows[ 2 ] = ( txz + twy ) * scale[ 2 ];
    rows[ 3 ] = position[ 0 ];
    rows[ 4 ] = ( txy + twz ) * scale[ 0 ];
    rows[ 5 ] = ( 1.0f - ( txx + tzz ) ) * scale[ 1 ];
    rows[ 6 ] = ( tyz - twx ) * scale[ 2 ];
    rows[ 7 ] = position[ 1 ];
    rows[ 8 ] = ( txz - twy ) * scale[ 0 ];
    rows[ 9 ] = ( tyz + twx ) * scale[ 1 ];
    rows[ 10 ] = ( 1.0f - ( txx + tyy ) ) * scale[ 2 ];
    rows[ 11 ] = position[ 2 ];
}

/*-------------------------------------------------------------------------*/

void
CInstanceCellPartition::MultiplyRows( const Float32 a[ 12 ], const Float32 b[ 12 ], Float32 out[ 12 ] )
{GUCEF_TRACE;

    Float32 result[ 12 ];
    for ( UInt32 r=0; r<3; ++r )
    {
        for ( UInt32 c=0; c<3; ++c )
            result[ r * 4 + c ] = a[ r * 4 ] * b[ c ] + a[ r * 4 + 1 ] * b[ 4 + c ] + a[ r * 4 + 2 ] * b[ 8 + c ];
        result[ r * 4 + 3 ] = a[ r * 4 ] * b[ 3 ] + a[ r * 4 + 1 ] * b[ 7 ] + a[ r * 4 + 2 ] * b[ 11 ] + a[ r * 4 + 3 ];
    }
    for ( UInt32 i=0; i<12; ++i )
        out[ i ] = result[ i ];
}

/*-------------------------------------------------------------------------*/

namespace {

Float32
LargestAxisLength( const Float32 rows[ 12 ] )
{GUCEF_TRACE;

    Float32 largest = 0.0f;
    for ( UInt32 c=0; c<3; ++c )
    {
        const Float32 length = sqrtf( rows[ c ] * rows[ c ] + rows[ 4 + c ] * rows[ 4 + c ] + rows[ 8 + c ] * rows[ 8 + c ] );
        if ( length > largest )
            largest = length;
    }
    return largest;
}

}

/*-------------------------------------------------------------------------*/

void
CInstanceCellPartition::ComputeCellBounds( const CInstanceBatchFile::SBatch& batch, const TIndexVector& instances, const Float32 centre[ 3 ],
                                           Float32 meshRadius, const Float32 rowsOfMesh[ 12 ], Float32 boundsMin[ 3 ], Float32 boundsMax[ 3 ] )
{GUCEF_TRACE;

    for ( UInt32 k=0; k<3; ++k )
    {
        boundsMin[ k ] = 1.0e30f;
        boundsMax[ k ] = -1.0e30f;
    }
    const Float32 meshOffset = sqrtf( rowsOfMesh[ 3 ] * rowsOfMesh[ 3 ] + rowsOfMesh[ 7 ] * rowsOfMesh[ 7 ] + rowsOfMesh[ 11 ] * rowsOfMesh[ 11 ] );
    const Float32 meshExtent = meshOffset + meshRadius * LargestAxisLength( rowsOfMesh );
    const UInt32 total = batch.GetInstanceCount();
    for ( size_t n=0; n<instances.size(); ++n )
    {
        if ( instances[ n ] >= total )
            continue;
        const Float32* t = &batch.transforms[ (size_t) instances[ n ] * CInstanceBatchFile::FloatsPerInstance ];
        Float32 largestScale = fabsf( t[ 7 ] );
        if ( fabsf( t[ 8 ] ) > largestScale )
            largestScale = fabsf( t[ 8 ] );
        if ( fabsf( t[ 9 ] ) > largestScale )
            largestScale = fabsf( t[ 9 ] );
        const Float32 extent = meshExtent * largestScale;
        for ( UInt32 k=0; k<3; ++k )
        {
            const Float32 p = t[ k ] - centre[ k ];
            if ( p - extent < boundsMin[ k ] )
                boundsMin[ k ] = p - extent;
            if ( p + extent > boundsMax[ k ] )
                boundsMax[ k ] = p + extent;
        }
    }
}

/*-------------------------------------------------------------------------*/

bool
CInstanceCellPartition::IsInVisibleRange( Float32 distance, Float32 radius, Float32 visibleFrom, Float32 visibleTo )
{GUCEF_TRACE;

    if ( visibleFrom > 0.0f && distance + radius < visibleFrom )
        return false;
    if ( visibleTo > 0.0f && distance - radius > visibleTo )
        return false;
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CInstanceCellPartition::ClampLodIndex( UInt32 wanted, UInt32 available )
{GUCEF_TRACE;

    if ( 0 == available )
        return 0;
    return wanted < available ? wanted : available - 1;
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
