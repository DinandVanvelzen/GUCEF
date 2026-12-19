/*
 *  pluginglueOGRE: Generating the grass instances of one cell of a terrain, on a worker thread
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

#include "pluginglueOGRE_CGrassScatter.h"

#include "pluginglueOGRE_CGrassCellJob.h"

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRE {

const Float32 CGrassCellJob::OriginMargin = 1.0f;

/*-------------------------------------------------------------------------*/

CGrassCellJob::SPage::SPage( void )
    : x( 0 )
    , z( 0 )
    , weights( GUCEF_NULL )
    , holes( GUCEF_NULL )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CGrassCellJob::CGrassCellJob( void )
    : seedTerrain()
    , seedGrassType()
    , varietyIndex( 0 )
    , variety()
    , cellX( 0 )
    , cellZ( 0 )
    , cellSize( 0.0f )
    , sampler()
    , spacing( 1.0f )
    , pageQuads( 0 )
    , pagesX( 0 )
    , pagesZ( 0 )
    , holesPerQuad( false )
    , pages()
    , maxInstances( 0 )
    , batch()
    , instanceCount( 0 )
    , isDone( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CGrassCellJob::Reset( void )
{GUCEF_TRACE;

    pages.clear();
    batch.transforms.clear();
    instanceCount = 0;
    isDone = false;
}

/*-------------------------------------------------------------------------*/

const CGrassCellJob::SPage*
CGrassCellJob::FindPage( UInt32 x, UInt32 z ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<pages.size(); ++i )
    {
        if ( pages[ i ].x == x && pages[ i ].z == z )
            return &pages[ i ];
    }
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

Float32
CGrassCellJob::GetWeight( Float32 x, Float32 z ) const
{GUCEF_TRACE;

    if ( pageQuads < 1 || pagesX < 1 || pagesZ < 1 || !( spacing > 0.0f ) || x < 0.0f || z < 0.0f )
        return 0.0f;
    const Float32 pageLength = (Float32) pageQuads * spacing;
    UInt32 px = (UInt32) floorf( x / pageLength );
    UInt32 pz = (UInt32) floorf( z / pageLength );
    if ( px >= pagesX )
        px = pagesX - 1;
    if ( pz >= pagesZ )
        pz = pagesZ - 1;
    const SPage* page = FindPage( px, pz );
    if ( GUCEF_NULL == page )
        return 0.0f;

    // the position in vertices of the page, 0 .. pageQuads
    Float32 u = ( x - (Float32) px * pageLength ) / spacing;
    Float32 v = ( z - (Float32) pz * pageLength ) / spacing;
    const Float32 limit = (Float32) pageQuads;
    u = u < 0.0f ? 0.0f : ( u > limit ? limit : u );
    v = v < 0.0f ? 0.0f : ( v > limit ? limit : v );
    const UInt32 side = pageQuads + 1;

    if ( GUCEF_NULL != page->holes )
    {
        const GUCEF::vector< UInt8 >& holes = *page->holes;
        if ( holesPerQuad )
        {
            UInt32 i = (UInt32) u;
            UInt32 j = (UInt32) v;
            if ( i >= pageQuads ) i = pageQuads - 1;
            if ( j >= pageQuads ) j = pageQuads - 1;
            if ( (size_t) j * pageQuads + i < holes.size() && holes[ (size_t) j * pageQuads + i ] >= 128 )
                return 0.0f;
        }
        else if ( holes.size() >= (size_t) side * side )
        {
            const UInt32 i = (UInt32) ( u + 0.5f );
            const UInt32 j = (UInt32) ( v + 0.5f );
            if ( holes[ (size_t) j * side + i ] >= 128 )
                return 0.0f;
        }
    }

    if ( GUCEF_NULL == page->weights || page->weights->size() < (size_t) side * side )
        return 0.0f;
    const GUCEF::vector< UInt8 >& weights = *page->weights;
    UInt32 i0 = (UInt32) u;
    UInt32 j0 = (UInt32) v;
    if ( i0 >= pageQuads ) i0 = pageQuads - 1;
    if ( j0 >= pageQuads ) j0 = pageQuads - 1;
    const Float32 tx = u - (Float32) i0;
    const Float32 tz = v - (Float32) j0;
    const Float32 w00 = (Float32) weights[ (size_t) j0 * side + i0 ];
    const Float32 w10 = (Float32) weights[ (size_t) j0 * side + i0 + 1 ];
    const Float32 w01 = (Float32) weights[ (size_t) ( j0 + 1 ) * side + i0 ];
    const Float32 w11 = (Float32) weights[ (size_t) ( j0 + 1 ) * side + i0 + 1 ];
    return ( ( w00 * ( 1.0f - tx ) + w10 * tx ) * ( 1.0f - tz ) + ( w01 * ( 1.0f - tx ) + w11 * tx ) * tz ) / 255.0f;
}

/*-------------------------------------------------------------------------*/

Float32
CGrassCellJob::WeightOf( void* user, Float32 x, Float32 z )
{GUCEF_TRACE;

    return static_cast< const CGrassCellJob* >( user )->GetWeight( x, z );
}

/*-------------------------------------------------------------------------*/

void
CGrassCellJob::Run( void )
{GUCEF_TRACE;

    batch.transforms.clear();
    instanceCount = 0;
    isDone = false;

    const UInt32 seed = CGrassScatter::CellSeed( seedTerrain, seedGrassType, varietyIndex, cellX, cellZ );
    const Float32 minX = (Float32) cellX * cellSize;
    const Float32 minZ = (Float32) cellZ * cellSize;
    UInt32 count = CGrassScatter::ScatterCell( variety, seed, minX, minZ, cellSize, &CGrassCellJob::WeightOf, this,
                                               &CTerrainHeightSampler::GetSurfaceOf, &sampler, batch );
    if ( maxInstances > 0 && count > maxInstances )
    {
        count = maxInstances;
        batch.transforms.resize( (size_t) count * CInstanceBatchFile::FloatsPerInstance );
    }

    // the positions relative to the origin of the batch, and their bounds
    Float32 lowest = 0.0f;
    Float32 highest = 0.0f;
    for ( UInt32 i=0; i<count; ++i )
    {
        const Float32 y = batch.transforms[ (size_t) i * CInstanceBatchFile::FloatsPerInstance + 1 ];
        if ( 0 == i || y < lowest )
            lowest = y;
        if ( 0 == i || y > highest )
            highest = y;
    }
    const Float32 originX = minX - OriginMargin;
    const Float32 originY = lowest - OriginMargin;
    const Float32 originZ = minZ - OriginMargin;
    batch.origin[ 0 ] = originX;
    batch.origin[ 1 ] = originY;
    batch.origin[ 2 ] = originZ;
    for ( UInt32 a=0; a<3; ++a )
    {
        batch.boundsMin[ a ] = 0.0f;
        batch.boundsMax[ a ] = 0.0f;
    }
    for ( UInt32 i=0; i<count; ++i )
    {
        Float32* t = &batch.transforms[ (size_t) i * CInstanceBatchFile::FloatsPerInstance ];
        t[ 0 ] -= originX;
        t[ 1 ] -= originY;
        t[ 2 ] -= originZ;
        for ( UInt32 a=0; a<3; ++a )
        {
            if ( 0 == i || t[ a ] < batch.boundsMin[ a ] )
                batch.boundsMin[ a ] = t[ a ];
            if ( 0 == i || t[ a ] > batch.boundsMax[ a ] )
                batch.boundsMax[ a ] = t[ a ];
        }
    }
    instanceCount = count;
    isDone = true;
}

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */
