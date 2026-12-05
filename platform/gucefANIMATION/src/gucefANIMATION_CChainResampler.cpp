/*
 *  gucefANIMATION: GUCEF module providing skeletal animation: skeletons, poses, clips and retargeting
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

#include "gucefANIMATION_CChainResampler.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

typedef MATH::TFloat32Vector3D TVector;
typedef MATH::TFloat32Quaternion TQuaternion;

/* intervals shorter than this count as points */
static const Float32 MinimumInterval = 1.0e-6f;

/* tolerance of the range and order checks of arc fractions */
static const Float32 FractionTolerance = 1.0e-4f;

/* weights below this are left out */
static const Float32 MinimumWeight = 1.0e-7f;

/*-------------------------------------------------------------------------*/

/** The boundaries of the intervals of a chain: count + 1 values from 0 to 1 */
static void
GetBoundaries( const Float32* fractions, UInt32 count, GUCEF::vector< Float32 >& boundaries )
{
    boundaries.resize( count + 1 );
    boundaries[ 0 ] = 0.0f;
    for ( UInt32 i=1; i<count; ++i )
        boundaries[ i ] = 0.5f * ( fractions[ i - 1 ] + fractions[ i ] );
    boundaries[ count ] = 1.0f;
}

/*-------------------------------------------------------------------------*/

static bool
AreFractionsValid( const Float32* fractions, UInt32 count )
{
    if ( GUCEF_NULL == fractions || 0 == count )
        return false;
    for ( UInt32 i=0; i<count; ++i )
    {
        const Float32 f = fractions[ i ];
        if ( !( f >= -FractionTolerance && f <= 1.0f + FractionTolerance ) )
            return false;
        if ( i > 0 && f < fractions[ i - 1 ] - FractionTolerance )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CChainResampler::CChainResampler( void )
    : m_weights()
    , m_first()
    , m_sourceCount( 0 )
    , m_targetCount( 0 )
    , m_identity( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CChainResampler::CChainResampler( const CChainResampler& src )
    : m_weights( src.m_weights )
    , m_first( src.m_first )
    , m_sourceCount( src.m_sourceCount )
    , m_targetCount( src.m_targetCount )
    , m_identity( src.m_identity )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CChainResampler::~CChainResampler()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CChainResampler&
CChainResampler::operator=( const CChainResampler& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        m_weights = src.m_weights;
        m_first = src.m_first;
        m_sourceCount = src.m_sourceCount;
        m_targetCount = src.m_targetCount;
        m_identity = src.m_identity;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

void
CChainResampler::Clear( void )
{GUCEF_TRACE;

    m_weights.clear();
    m_first.clear();
    m_sourceCount = 0;
    m_targetCount = 0;
    m_identity = false;
}

/*-------------------------------------------------------------------------*/

bool
CChainResampler::Build( const Float32* sourceFractions ,
                        UInt32 sourceCount             ,
                        const Float32* targetFractions ,
                        UInt32 targetCount             )
{GUCEF_TRACE;

    Clear();
    if ( !AreFractionsValid( sourceFractions, sourceCount ) || !AreFractionsValid( targetFractions, targetCount ) )
        return false;

    GUCEF::vector< Float32 > source;
    GUCEF::vector< Float32 > target;
    GetBoundaries( sourceFractions, sourceCount, source );
    GetBoundaries( targetFractions, targetCount, target );

    TWeightVector weights;
    TUInt32Vector first( targetCount + 1, 0 );
    for ( UInt32 j=0; j<targetCount; ++j )
    {
        first[ j ] = static_cast< UInt32 >( weights.size() );
        const Float32 j0 = target[ j ];
        const Float32 j1 = target[ j + 1 ];
        for ( UInt32 i=0; i<sourceCount; ++i )
        {
            const Float32 i0 = source[ i ];
            const Float32 i1 = source[ i + 1 ];
            const Float32 length = i1 - i0;
            Float32 weight = 0.0f;
            if ( length < MinimumInterval )
            {
                // a point: whole to the first target interval that holds it
                const bool last = j + 1 == targetCount;
                if ( i0 >= j0 && ( i0 < j1 || ( last && i0 <= j1 ) ) )
                    weight = 1.0f;
            }
            else
            {
                const Float32 low = i0 > j0 ? i0 : j0;
                const Float32 high = i1 < j1 ? i1 : j1;
                if ( high > low )
                    weight = ( high - low ) / length;
            }
            if ( weight > MinimumWeight )
            {
                SWeight entry;
                entry.source = i;
                entry.weight = weight > 1.0f ? 1.0f : weight;
                weights.push_back( entry );
            }
        }
    }
    first[ targetCount ] = static_cast< UInt32 >( weights.size() );

    bool identity = sourceCount == targetCount;
    for ( UInt32 j=0; identity && j<targetCount; ++j )
    {
        identity = 1 == first[ j + 1 ] - first[ j ] && weights[ first[ j ] ].source == j &&
                   fabsf( weights[ first[ j ] ].weight - 1.0f ) < 1.0e-6f;
    }

    m_weights = weights;
    m_first = first;
    m_sourceCount = sourceCount;
    m_targetCount = targetCount;
    m_identity = identity;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CChainResampler::BuildUniform( UInt32 sourceCount, UInt32 targetCount )
{GUCEF_TRACE;

    if ( 0 == sourceCount || 0 == targetCount )
    {
        Clear();
        return false;
    }
    GUCEF::vector< Float32 > source( sourceCount, 0.0f );
    GUCEF::vector< Float32 > target( targetCount, 0.0f );
    for ( UInt32 i=1; i<sourceCount; ++i )
        source[ i ] = static_cast< Float32 >( i ) / static_cast< Float32 >( sourceCount - 1 );
    for ( UInt32 j=1; j<targetCount; ++j )
        target[ j ] = static_cast< Float32 >( j ) / static_cast< Float32 >( targetCount - 1 );
    return Build( &source[ 0 ], sourceCount, &target[ 0 ], targetCount );
}

/*-------------------------------------------------------------------------*/

bool
CChainResampler::IsValid( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_targetCount > 0;
}

/*-------------------------------------------------------------------------*/

UInt32
CChainResampler::GetSourceCount( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_sourceCount;
}

/*-------------------------------------------------------------------------*/

UInt32
CChainResampler::GetTargetCount( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_targetCount;
}

/*-------------------------------------------------------------------------*/

bool
CChainResampler::IsIdentity( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_identity;
}

/*-------------------------------------------------------------------------*/

Float32
CChainResampler::GetWeight( UInt32 target, UInt32 source ) const
{GUCEF_TRACE;

    if ( target >= m_targetCount )
        return 0.0f;
    for ( UInt32 w=m_first[ target ]; w<m_first[ target + 1 ]; ++w )
    {
        if ( m_weights[ w ].source == source )
            return m_weights[ w ].weight;
    }
    return 0.0f;
}

/*-------------------------------------------------------------------------*/

TVector
CChainResampler::Log( const TQuaternion& rotation ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    // the shorter arc
    const Float32 sign = rotation.w < 0.0f ? -1.0f : 1.0f;
    const TVector v( sign * rotation.x, sign * rotation.y, sign * rotation.z );
    const Float32 s = sqrtf( v.x * v.x + v.y * v.y + v.z * v.z );
    const Float32 w = sign * rotation.w;
    if ( s < 1.0e-12f )
        return TVector( 2.0f * v.x, 2.0f * v.y, 2.0f * v.z );
    const Float32 angle = 2.0f * atan2f( s, w );
    const Float32 scale = angle / s;
    return TVector( v.x * scale, v.y * scale, v.z * scale );
}

/*-------------------------------------------------------------------------*/

TQuaternion
CChainResampler::Exp( const TVector& rotationVector ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    const Float32 angle = sqrtf( rotationVector.x * rotationVector.x + rotationVector.y * rotationVector.y + rotationVector.z * rotationVector.z );
    const Float32 half = 0.5f * angle;
    // sin( half ) / angle, by its series near 0
    const Float32 scale = angle < 1.0e-4f ? 0.5f - angle * angle / 48.0f : sinf( half ) / angle;
    return TQuaternion::FromXYZW( rotationVector.x * scale, rotationVector.y * scale, rotationVector.z * scale, cosf( half ) );
}

/*-------------------------------------------------------------------------*/

void
CChainResampler::Resample( const TQuaternion* source, TQuaternion* target ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( GUCEF_NULL == source || GUCEF_NULL == target )
        return;
    if ( m_identity )
    {
        for ( UInt32 j=0; j<m_targetCount; ++j )
            target[ j ] = source[ j ];
        return;
    }
    for ( UInt32 j=0; j<m_targetCount; ++j )
    {
        TVector sum( 0.0f, 0.0f, 0.0f );
        for ( UInt32 w=m_first[ j ]; w<m_first[ j + 1 ]; ++w )
        {
            const SWeight& entry = m_weights[ w ];
            const TVector v = Log( source[ entry.source ] );
            sum.x += v.x * entry.weight;
            sum.y += v.y * entry.weight;
            sum.z += v.z * entry.weight;
        }
        target[ j ] = Exp( sum );
    }
}

/*-------------------------------------------------------------------------*/

void
CChainResampler::ResampleFlags( const UInt8* sourceFlags, UInt8* targetFlags, UInt8 flag ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( GUCEF_NULL == sourceFlags || GUCEF_NULL == targetFlags )
        return;
    for ( UInt32 j=0; j<m_targetCount; ++j )
    {
        bool any = false;
        for ( UInt32 w=m_first[ j ]; w<m_first[ j + 1 ] && !any; ++w )
            any = 0 != ( sourceFlags[ m_weights[ w ].source ] & flag );
        targetFlags[ j ] = any ? static_cast< UInt8 >( targetFlags[ j ] | flag ) : static_cast< UInt8 >( targetFlags[ j ] & ~flag );
    }
}

/*-------------------------------------------------------------------------*/

void
CChainResampler::ComputeArcFractions( const TVector* positions, UInt32 count, Float32* fractions ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( GUCEF_NULL == positions || GUCEF_NULL == fractions || 0 == count )
        return;
    Float32 total = 0.0f;
    fractions[ 0 ] = 0.0f;
    for ( UInt32 j=1; j<count; ++j )
    {
        total += ( positions[ j ] - positions[ j - 1 ] ).GetLength();
        fractions[ j ] = total;
    }
    for ( UInt32 j=1; j<count; ++j )
        fractions[ j ] = total > 0.0f ? fractions[ j ] / total : static_cast< Float32 >( j ) / static_cast< Float32 >( count - 1 );
    if ( count > 1 )
        fractions[ count - 1 ] = 1.0f;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
