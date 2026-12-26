/*
 *  gucefPHYSICS: GUCEF module providing rigid-body physics simulation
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

#include "gucefPHYSICS_CTConstraintGraph.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PHYSICS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CConstraintGraph::CConstraintGraph( void )
{
}

/*-------------------------------------------------------------------------*/

CConstraintGraph::~CConstraintGraph()
{
}

/*-------------------------------------------------------------------------*/

void
CConstraintGraph::Clear( void )
{
    for ( UInt32 c = 0; c < MaxColors; ++c )
        m_colorBodyBits[ c ].clear();
    for ( UInt32 c = 0; c < ColorBucketCount; ++c )
        m_colorConstraints[ c ].clear();
}

/*-------------------------------------------------------------------------*/

void
CConstraintGraph::ResetBuckets( UInt32 bodyCapacity )
{
    const size_t wordCount = ( static_cast< size_t >( bodyCapacity ) + 63U ) / 64U;
    for ( UInt32 c = 0; c < MaxColors; ++c )
    {
        if ( m_colorBodyBits[ c ].size() < wordCount )
            m_colorBodyBits[ c ].resize( wordCount, 0ULL );
        for ( size_t w = 0; w < wordCount; ++w )
            m_colorBodyBits[ c ][ w ] = 0ULL;
    }
    for ( UInt32 c = 0; c < ColorBucketCount; ++c )
        m_colorConstraints[ c ].clear();
}

/*-------------------------------------------------------------------------*/

bool
CConstraintGraph::IsBodyInColor( UInt32 color, UInt32 bodyIndex ) const
{
    const size_t word = static_cast< size_t >( bodyIndex >> 6 );
    if ( word >= m_colorBodyBits[ color ].size() )
        return false;
    return 0ULL != ( m_colorBodyBits[ color ][ word ] & ( 1ULL << ( bodyIndex & 63U ) ) );
}

/*-------------------------------------------------------------------------*/

void
CConstraintGraph::SetBodyInColor( UInt32 color, UInt32 bodyIndex )
{
    const size_t word = static_cast< size_t >( bodyIndex >> 6 );
    if ( word >= m_colorBodyBits[ color ].size() )
        m_colorBodyBits[ color ].resize( word + 1U, 0ULL );
    m_colorBodyBits[ color ][ word ] |= ( 1ULL << ( bodyIndex & 63U ) );
}

/*-------------------------------------------------------------------------*/

UInt8
CConstraintGraph::AssignConstraint( UInt32 constraintIndex,
                                    UInt32 bodyIndexA,
                                    TPhysicsBodyType typeA,
                                    UInt32 bodyIndexB,
                                    TPhysicsBodyType typeB,
                                    UInt8 preferredColor )
{
    const bool dynA = ( PHYSICSBODYTYPE_DYNAMIC == typeA );
    const bool dynB = ( PHYSICSBODYTYPE_DYNAMIC == typeB );

    /* Try persistent preferred colour first if valid and conflict-free */
    if ( preferredColor < MaxColors )
    {
        const bool conflictA = dynA && IsBodyInColor( preferredColor, bodyIndexA );
        const bool conflictB = dynB && IsBodyInColor( preferredColor, bodyIndexB );
        if ( !conflictA && !conflictB )
        {
            if ( dynA ) SetBodyInColor( preferredColor, bodyIndexA );
            if ( dynB ) SetBodyInColor( preferredColor, bodyIndexB );
            m_colorConstraints[ preferredColor ].push_back( constraintIndex );
            return preferredColor;
        }
    }

    for ( UInt32 c = 0; c < MaxColors; ++c )
    {
        const bool conflictA = dynA && IsBodyInColor( c, bodyIndexA );
        const bool conflictB = dynB && IsBodyInColor( c, bodyIndexB );
        if ( !conflictA && !conflictB )
        {
            if ( dynA ) SetBodyInColor( c, bodyIndexA );
            if ( dynB ) SetBodyInColor( c, bodyIndexB );
            m_colorConstraints[ c ].push_back( constraintIndex );
            return static_cast< UInt8 >( c );
        }
    }

    m_colorConstraints[ OverflowColor ].push_back( constraintIndex );
    return static_cast< UInt8 >( OverflowColor );
}

/*-------------------------------------------------------------------------*/

UInt32
CConstraintGraph::GetColorConstraintCount( UInt32 color ) const
{
    if ( color >= ColorBucketCount )
        return 0;
    return static_cast< UInt32 >( m_colorConstraints[ color ].size() );
}

/*-------------------------------------------------------------------------*/

const GUCEF::vector< UInt32 >&
CConstraintGraph::GetColorConstraints( UInt32 color ) const
{
    if ( color >= ColorBucketCount )
        return m_colorConstraints[ OverflowColor ];
    return m_colorConstraints[ color ];
}

/*-------------------------------------------------------------------------*/

UInt32
CConstraintGraph::GetActiveColorCount( void ) const
{
    UInt32 active = 0;
    for ( UInt32 c = 0; c < MaxColors; ++c )
    {
        if ( !m_colorConstraints[ c ].empty() )
            ++active;
    }
    return active;
}

/*-------------------------------------------------------------------------*/

UInt32
CConstraintGraph::GetOverflowCount( void ) const
{
    return static_cast< UInt32 >( m_colorConstraints[ OverflowColor ].size() );
}

/*-------------------------------------------------------------------------*/

UInt32
CConstraintGraph::GetTotalConstraintCount( void ) const
{
    UInt32 total = 0;
    for ( UInt32 c = 0; c < ColorBucketCount; ++c )
        total += static_cast< UInt32 >( m_colorConstraints[ c ].size() );
    return total;
}

/*-------------------------------------------------------------------------*/

bool
CConstraintGraph::Validate( const GUCEF::vector< UInt32 >& bodyA,
                            const GUCEF::vector< TPhysicsBodyType >& typeA,
                            const GUCEF::vector< UInt32 >& bodyB,
                            const GUCEF::vector< TPhysicsBodyType >& typeB ) const
{
    GUCEF::vector< UInt32 > seenStamp;
    UInt32 maxIdx = 0;
    for ( size_t i = 0; i < bodyA.size(); ++i )
    {
        if ( bodyA[ i ] > maxIdx ) maxIdx = bodyA[ i ];
        if ( bodyB[ i ] > maxIdx ) maxIdx = bodyB[ i ];
    }
    seenStamp.resize( static_cast< size_t >( maxIdx ) + 1U, 0U );

    for ( UInt32 c = 0; c < MaxColors; ++c )
    {
        const UInt32 stamp = c + 1U;
        const GUCEF::vector< UInt32 >& bucket = m_colorConstraints[ c ];
        for ( size_t i = 0; i < bucket.size(); ++i )
        {
            const UInt32 idx = bucket[ i ];
            if ( idx >= static_cast< UInt32 >( bodyA.size() ) )
                return false;
            if ( PHYSICSBODYTYPE_DYNAMIC == typeA[ idx ] )
            {
                if ( seenStamp[ bodyA[ idx ] ] == stamp )
                    return false;
                seenStamp[ bodyA[ idx ] ] = stamp;
            }
            if ( PHYSICSBODYTYPE_DYNAMIC == typeB[ idx ] )
            {
                if ( seenStamp[ bodyB[ idx ] ] == stamp )
                    return false;
                seenStamp[ bodyB[ idx ] ] = stamp;
            }
        }
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
