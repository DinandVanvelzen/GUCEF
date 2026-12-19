/*
 *  pluginglueOGRE: Deterministic placement of the grass instances of one cell of a terrain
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

#ifndef GUCEF_MATH_CTRANDOMSTREAM_H
#include "gucefMATH_CTRandomStream.h"
#define GUCEF_MATH_CTRANDOMSTREAM_H
#endif /* GUCEF_MATH_CTRANDOMSTREAM_H ? */

#ifndef GUCEF_MATH_LOWDISCREPANCYSEQUENCES_H
#include "gucefMATH_LowDiscrepancySequences.h"
#define GUCEF_MATH_LOWDISCREPANCYSEQUENCES_H
#endif /* GUCEF_MATH_LOWDISCREPANCYSEQUENCES_H ? */

#include "pluginglueOGRE_CGrassScatter.h"

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRE {

namespace {

const Float32 Pi = 3.14159265358979f;

void
Fnv( UInt32& hash, UInt8 byte )
{
    hash ^= byte;
    hash *= 16777619U;
}

void
FnvBytes( UInt32& hash, const CORE::CString& text )
{
    const char* bytes = text.C_String();
    const UInt32 count = text.ByteSize() > 0 ? text.ByteSize() - 1 : 0;
    for ( UInt32 i=0; i<count; ++i )
        Fnv( hash, (UInt8) bytes[ i ] );
}

void
FnvUInt32( UInt32& hash, UInt32 value )
{
    for ( UInt32 b=0; b<4; ++b )
        Fnv( hash, (UInt8) ( ( value >> ( b * 8 ) ) & 0xFF ) );
}

struct SQuat { Float32 x, y, z, w; };

SQuat
Multiply( const SQuat& a, const SQuat& b )
{
    SQuat q;
    q.w = a.w * b.w - a.x * b.x - a.y * b.y - a.z * b.z;
    q.x = a.w * b.x + a.x * b.w + a.y * b.z - a.z * b.y;
    q.y = a.w * b.y - a.x * b.z + a.y * b.w + a.z * b.x;
    q.z = a.w * b.z + a.x * b.y - a.y * b.x + a.z * b.w;
    return q;
}

SQuat
AxisAngle( Float32 ax, Float32 ay, Float32 az, Float32 angle )
{
    const Float32 s = sinf( angle * 0.5f );
    SQuat q = { ax * s, ay * s, az * s, cosf( angle * 0.5f ) };
    return q;
}

/** The rotation that takes +Y onto the unit vector n, at most 'maxAngle' radians (0: unlimited) */
SQuat
AlignUp( const Float32 n[ 3 ], Float32 maxAngle )
{
    // axis = up x n = ( n.z, 0, -n.x )
    const Float32 dot = n[ 1 ] > 1.0f ? 1.0f : ( n[ 1 ] < -1.0f ? -1.0f : n[ 1 ] );
    Float32 angle = acosf( dot );
    const Float32 axisLength = sqrtf( n[ 2 ] * n[ 2 ] + n[ 0 ] * n[ 0 ] );
    if ( axisLength < 1.0e-6f )
    {
        SQuat identity = { 0.0f, 0.0f, 0.0f, 1.0f };
        return dot >= 0.0f ? identity : AxisAngle( 1.0f, 0.0f, 0.0f, Pi );
    }
    if ( maxAngle > 0.0f && angle > maxAngle )
        angle = maxAngle;
    return AxisAngle( n[ 2 ] / axisLength, 0.0f, -n[ 0 ] / axisLength, angle );
}

}

UInt32
CGrassScatter::CellSeed( const CORE::CString& terrain, const CORE::CString& grassType, UInt32 variety, Int32 cellX, Int32 cellZ )
{GUCEF_TRACE;

    UInt32 hash = 2166136261U;
    FnvBytes( hash, terrain );
    Fnv( hash, 0 );
    FnvBytes( hash, grassType );
    Fnv( hash, 0 );
    FnvUInt32( hash, variety );
    FnvUInt32( hash, (UInt32) cellX );
    FnvUInt32( hash, (UInt32) cellZ );
    return hash;
}

/*-------------------------------------------------------------------------*/

UInt32
CGrassScatter::ScatterCell( const CFoliageDefinition::SType& variety  ,
                            UInt32 seed                               ,
                            Float32 cellMinX                          ,
                            Float32 cellMinZ                          ,
                            Float32 cellSize                          ,
                            TWeightSampler weight                     ,
                            void* weightUser                          ,
                            THeightSampler height                     ,
                            void* heightUser                          ,
                            CInstanceBatchFile::SBatch& out           )
{GUCEF_TRACE;

    if ( !( cellSize > 0.0f ) || !( variety.densityPerSquareMetre > 0.0f ) || GUCEF_NULL == height )
        return 0;

    MATH::CRandomStream random( MATH::CPcg32( (UInt64) seed, 54 ) );
    const Float32 expected = variety.densityPerSquareMetre * cellSize * cellSize;
    UInt32 sideCount = 0;
    UInt32 candidates = 0;
    if ( variety.useGrid )
    {
        sideCount = (UInt32) ceilf( sqrtf( expected ) );
        candidates = sideCount * sideCount;
    }
    else
    {
        candidates = (UInt32) floorf( expected );
        if ( random.NextFloat32() < expected - (Float32) candidates )
            ++candidates;
    }
    const Float32 gridCell = sideCount > 0 ? cellSize / (Float32) sideCount : 0.0f;
    const UInt32 haltonOffset = random.NextUInt32() & 0xFFFFU;
    const Float32 toRadians = Pi / 180.0f;

    UInt32 added = 0;
    for ( UInt32 c=0; c<candidates; ++c )
    {
        Float32 x, z;
        if ( variety.useGrid )
        {
            const UInt32 i = c % sideCount;
            const UInt32 j = c / sideCount;
            x = cellMinX + ( (Float32) i + 0.5f ) * gridCell + ( random.NextFloat32() - 0.5f ) * variety.placementJitter * gridCell;
            z = cellMinZ + ( (Float32) j + 0.5f ) * gridCell + ( random.NextFloat32() - 0.5f ) * variety.placementJitter * gridCell;
        }
        else
        {
            x = cellMinX + MATH::Halton< Float32 >( haltonOffset + c + 1, 2 ) * cellSize;
            z = cellMinZ + MATH::Halton< Float32 >( haltonOffset + c + 1, 3 ) * cellSize;
        }

        // the draws of a candidate are made whether or not it is kept: the stream of a candidate does not depend on the others
        const Float32 keepDraw = random.NextFloat32();
        const Float32 yawDraw = random.NextFloat32();
        const Float32 pitchDraw = random.NextFloat32();
        const Float32 pitchAxisDraw = random.NextFloat32();
        const Float32 offsetDraw = random.NextFloat32();
        const Float32 scaleDraw[ 3 ] = { random.NextFloat32(), random.NextFloat32(), random.NextFloat32() };

        const Float32 w = GUCEF_NULL != weight ? weight( weightUser, x, z ) : 1.0f;
        if ( !( w > 0.0f ) || w < keepDraw )
            continue;

        Float32 surface = 0.0f;
        Float32 normal[ 3 ] = { 0.0f, 1.0f, 0.0f };
        if ( !height( heightUser, x, z, surface, normal ) )
            continue;
        const Float32 slope = acosf( normal[ 1 ] > 1.0f ? 1.0f : ( normal[ 1 ] < -1.0f ? -1.0f : normal[ 1 ] ) ) / toRadians;
        if ( slope < variety.groundSlopeMin || slope > variety.groundSlopeMax )
            continue;
        if ( variety.heightMax > variety.heightMin && ( surface < variety.heightMin || surface > variety.heightMax ) )
            continue;

        Float32 scale[ 3 ];
        for ( UInt32 a=0; a<3; ++a )
            scale[ a ] = variety.scaleMin[ a ] + ( variety.scaleMax[ a ] - variety.scaleMin[ a ] ) * scaleDraw[ a ];
        switch ( variety.scaling )
        {
            case FOLIAGESCALING_UNIFORM:
                scale[ 0 ] = variety.scaleMin[ 0 ] + ( variety.scaleMax[ 0 ] - variety.scaleMin[ 0 ] ) * scaleDraw[ 0 ];
                scale[ 1 ] = scale[ 2 ] = scale[ 0 ];
                break;
            case FOLIAGESCALING_LOCKXY: scale[ 1 ] = scale[ 0 ]; break;
            case FOLIAGESCALING_LOCKXZ: scale[ 2 ] = scale[ 0 ]; break;
            case FOLIAGESCALING_LOCKYZ: scale[ 2 ] = scale[ 1 ]; break;
            default: break;
        }

        SQuat rotation = { 0.0f, 0.0f, 0.0f, 1.0f };
        if ( variety.randomYaw )
            rotation = AxisAngle( 0.0f, 1.0f, 0.0f, yawDraw * 2.0f * Pi );
        if ( variety.randomPitchAngle > 0.0f )
        {
            const Float32 axisAngle = pitchAxisDraw * 2.0f * Pi;
            rotation = Multiply( AxisAngle( cosf( axisAngle ), 0.0f, sinf( axisAngle ), pitchDraw * variety.randomPitchAngle * toRadians ), rotation );
        }
        if ( variety.alignToNormal )
            rotation = Multiply( AlignUp( normal, variety.alignMaxAngle * toRadians ), rotation );

        const Float32 offset = variety.zOffsetMin + ( variety.zOffsetMax - variety.zOffsetMin ) * offsetDraw;
        out.transforms.push_back( x );
        out.transforms.push_back( surface + offset );
        out.transforms.push_back( z );
        out.transforms.push_back( rotation.x );
        out.transforms.push_back( rotation.y );
        out.transforms.push_back( rotation.z );
        out.transforms.push_back( rotation.w );
        out.transforms.push_back( scale[ 0 ] );
        out.transforms.push_back( scale[ 1 ] );
        out.transforms.push_back( scale[ 2 ] );
        ++added;
    }
    return added;
}

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */
