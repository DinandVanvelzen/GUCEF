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

#include "gucefANIMATION_CPoseStack.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPoseStack::CScopedPose::CScopedPose( CPoseStack& stack ) GUCEF_ANIMATION_REALTIME_CONTEXT
    : m_stack( stack )
    , m_pose( stack.Push() )
{

}

/*-------------------------------------------------------------------------*/

CPoseStack::CScopedPose::~CScopedPose() GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( GUCEF_NULL != m_pose )
        m_stack.Pop();
}

/*-------------------------------------------------------------------------*/

CPose*
CPoseStack::CScopedPose::GetPose( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_pose;
}

/*-------------------------------------------------------------------------*/

CPoseStack::CPoseStack( void )
    : m_poses()
    , m_boneCount( 0 )
    , m_depth( 0 )
    , m_maximumDepth( 0 )
    , m_overflowCount( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPoseStack::CPoseStack( UInt32 boneCount, UInt32 capacity )
    : m_poses()
    , m_boneCount( 0 )
    , m_depth( 0 )
    , m_maximumDepth( 0 )
    , m_overflowCount( 0 )
{GUCEF_TRACE;

    Reset( boneCount, capacity );
}

/*-------------------------------------------------------------------------*/

CPoseStack::~CPoseStack()
{GUCEF_TRACE;

    Release();
}

/*-------------------------------------------------------------------------*/

void
CPoseStack::Release( void )
{GUCEF_TRACE;

    TPoseVector::iterator i = m_poses.begin();
    while ( i != m_poses.end() )
    {
        GUCEF_DELETE (*i);
        ++i;
    }
    m_poses.clear();
}

/*-------------------------------------------------------------------------*/

void
CPoseStack::Reset( UInt32 boneCount, UInt32 capacity )
{GUCEF_TRACE;

    GUCEF_ANIMATION_ASSERT( 0 == m_depth );
    Release();
    m_poses.reserve( capacity );
    for ( UInt32 i=0; i<capacity; ++i )
        m_poses.push_back( GUCEF_NEW CPose( boneCount ) );
    m_boneCount = boneCount;
    m_depth = 0;
    m_maximumDepth = 0;
    m_overflowCount = 0;
}

/*-------------------------------------------------------------------------*/

CPose*
CPoseStack::Push( void ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( m_depth >= m_poses.size() )
    {
        ++m_overflowCount;
        return GUCEF_NULL;
    }
    CPose* pose = m_poses[ m_depth ];
    ++m_depth;
    if ( m_depth > m_maximumDepth )
        m_maximumDepth = m_depth;
    pose->ClearFlags();
    return pose;
}

/*-------------------------------------------------------------------------*/

void
CPoseStack::Pop( void ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    GUCEF_ANIMATION_ASSERT( m_depth > 0 );
    if ( m_depth > 0 )
        --m_depth;
}

/*-------------------------------------------------------------------------*/

UInt32
CPoseStack::GetDepth( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_depth;
}

/*-------------------------------------------------------------------------*/

UInt32
CPoseStack::GetMaximumDepth( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_maximumDepth;
}

/*-------------------------------------------------------------------------*/

UInt32
CPoseStack::GetOverflowCount( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_overflowCount;
}

/*-------------------------------------------------------------------------*/

void
CPoseStack::ResetStatistics( void ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    m_maximumDepth = m_depth;
    m_overflowCount = 0;
}

/*-------------------------------------------------------------------------*/

UInt32
CPoseStack::GetCapacity( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return static_cast< UInt32 >( m_poses.size() );
}

/*-------------------------------------------------------------------------*/

UInt32
CPoseStack::GetBoneCount( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_boneCount;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
