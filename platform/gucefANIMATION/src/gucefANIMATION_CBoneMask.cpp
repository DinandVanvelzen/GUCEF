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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_ANIMATION_CSKELETONDEFINITION_H
#include "gucefANIMATION_CSkeletonDefinition.h"
#define GUCEF_ANIMATION_CSKELETONDEFINITION_H
#endif /* GUCEF_ANIMATION_CSKELETONDEFINITION_H ? */

#include "gucefANIMATION_CBoneMask.h"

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

static Float32
ClampUnit( Float32 value )
{
    // NaN becomes 0
    if ( !( value > 0.0f ) )
        return 0.0f;
    return value < 1.0f ? value : 1.0f;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CBoneMask::CBoneMask( void )
    : m_weights()
    , m_depth()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CBoneMask::CBoneMask( UInt32 boneCount, Float32 weight )
    : m_weights()
    , m_depth()
{GUCEF_TRACE;

    Reset( boneCount, weight );
}

/*-------------------------------------------------------------------------*/

void
CBoneMask::Reset( UInt32 boneCount, Float32 weight )
{GUCEF_TRACE;

    m_weights.assign( boneCount, ClampUnit( weight ) );
    m_depth.assign( boneCount, 0 );
}

/*-------------------------------------------------------------------------*/

UInt32
CBoneMask::GetBoneCount( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return static_cast< UInt32 >( m_weights.size() );
}

/*-------------------------------------------------------------------------*/

Float32
CBoneMask::GetWeight( UInt32 bone ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return bone < m_weights.size() ? m_weights[ bone ] : 0.0f;
}

/*-------------------------------------------------------------------------*/

bool
CBoneMask::SetWeight( UInt32 bone, Float32 weight )
{GUCEF_TRACE;

    if ( bone >= m_weights.size() )
        return false;
    m_weights[ bone ] = ClampUnit( weight );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CBoneMask::SetSubtreeWeight( const CSkeletonDefinition& skeleton, UInt32 bone, Float32 weight, UInt32 falloffBones )
{GUCEF_TRACE;

    const UInt32 count = skeleton.GetBoneCount();
    if ( count != m_weights.size() || bone >= count )
        return false;

    // parent-first order: the descendants of 'bone' follow it, a bone belongs to the subtree when its parent does.
    // m_depth holds the level below 'bone' + 1, 0 for bones outside the subtree
    const Int32* parents = skeleton.GetParentArray();
    const Float32 clamped = ClampUnit( weight );
    for ( UInt32 i=bone; i<count; ++i )
        m_depth[ i ] = 0;
    for ( UInt32 i=bone; i<count; ++i )
    {
        UInt32 level = 0;
        if ( i == bone )
            level = 1;
        else if ( parents[ i ] >= static_cast< Int32 >( bone ) && 0 != m_depth[ parents[ i ] ] )
            level = m_depth[ parents[ i ] ] + 1;
        else
            continue;
        m_depth[ i ] = level;
        if ( level > falloffBones )
            m_weights[ i ] = clamped;
        else
            m_weights[ i ] = clamped * static_cast< Float32 >( level ) / static_cast< Float32 >( falloffBones + 1 );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CBoneMask::Invert( void )
{GUCEF_TRACE;

    TFloat32Vector::iterator i = m_weights.begin();
    while ( i != m_weights.end() )
    {
        (*i) = 1.0f - (*i);
        ++i;
    }
}

/*-------------------------------------------------------------------------*/

const Float32*
CBoneMask::GetWeights( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_weights.empty() ? GUCEF_NULL : &m_weights[ 0 ];
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
