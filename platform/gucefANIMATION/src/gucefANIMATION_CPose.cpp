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

#include <string.h>

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "gucefANIMATION_CPose.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The alignment of the start of every channel array */
static const UInt32 PoseArrayAlignment = 16;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

GUCEF_ANIMATION_STATIC_ASSERT( sizeof( MATH::TFloat32Quaternion ) == 16, PoseQuaternionsAreFourFloats );
GUCEF_ANIMATION_STATIC_ASSERT( sizeof( MATH::TFloat32Vector4D ) == 16, PoseVectorsAreFourFloats );

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPose::CPose( void )
    : m_buffer( GUCEF_NULL )
    , m_rotations( GUCEF_NULL )
    , m_translations( GUCEF_NULL )
    , m_scales( GUCEF_NULL )
    , m_flags( GUCEF_NULL )
    , m_boneCount( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPose::CPose( UInt32 boneCount )
    : m_buffer( GUCEF_NULL )
    , m_rotations( GUCEF_NULL )
    , m_translations( GUCEF_NULL )
    , m_scales( GUCEF_NULL )
    , m_flags( GUCEF_NULL )
    , m_boneCount( 0 )
{GUCEF_TRACE;

    Reserve( boneCount );
}

/*-------------------------------------------------------------------------*/

CPose::CPose( const CPose& src )
    : m_buffer( GUCEF_NULL )
    , m_rotations( GUCEF_NULL )
    , m_translations( GUCEF_NULL )
    , m_scales( GUCEF_NULL )
    , m_flags( GUCEF_NULL )
    , m_boneCount( 0 )
{GUCEF_TRACE;

    Reserve( src.m_boneCount );
    CopyFrom( src );
}

/*-------------------------------------------------------------------------*/

CPose::~CPose()
{GUCEF_TRACE;

    Release();
}

/*-------------------------------------------------------------------------*/

CPose&
CPose::operator=( const CPose& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        if ( src.m_boneCount != m_boneCount )
            Reserve( src.m_boneCount );
        CopyFrom( src );
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

void
CPose::Release( void )
{GUCEF_TRACE;

    GUCEF_DELETE[] m_buffer;
    m_buffer = GUCEF_NULL;
    m_rotations = GUCEF_NULL;
    m_translations = GUCEF_NULL;
    m_scales = GUCEF_NULL;
    m_flags = GUCEF_NULL;
    m_boneCount = 0;
}

/*-------------------------------------------------------------------------*/

void
CPose::Reserve( UInt32 boneCount )
{GUCEF_TRACE;

    if ( boneCount != m_boneCount )
    {
        Release();
        if ( boneCount > 0 )
        {
            // three arrays of 16 byte elements, the flags, and the slack to align the start
            const size_t vectorBytes = static_cast< size_t >( boneCount ) * 16;
            const size_t totalBytes = 3 * vectorBytes + boneCount + PoseArrayAlignment;
            m_buffer = GUCEF_NEW UInt8[ totalBytes ];
            const size_t address = reinterpret_cast< size_t >( m_buffer );
            const size_t offset = ( PoseArrayAlignment - ( address % PoseArrayAlignment ) ) % PoseArrayAlignment;
            UInt8* start = m_buffer + offset;
            m_rotations = reinterpret_cast< MATH::TFloat32Quaternion* >( start );
            m_translations = reinterpret_cast< MATH::TFloat32Vector4D* >( start + vectorBytes );
            m_scales = reinterpret_cast< MATH::TFloat32Vector4D* >( start + 2 * vectorBytes );
            m_flags = start + 3 * vectorBytes;
            m_boneCount = boneCount;
        }
    }
    SetIdentity();
}

/*-------------------------------------------------------------------------*/

UInt32
CPose::GetBoneCount( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_boneCount;
}

/*-------------------------------------------------------------------------*/

bool
CPose::CopyFrom( const CPose& src ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    GUCEF_ANIMATION_ASSERT( src.m_boneCount == m_boneCount );
    if ( src.m_boneCount != m_boneCount )
        return false;
    if ( &src != this && m_boneCount > 0 )
    {
        // the channel arrays and the flags are contiguous in both poses
        const size_t bytes = static_cast< size_t >( m_boneCount ) * ( 3 * 16 + 1 );
        memcpy( m_rotations, src.m_rotations, bytes );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CPose::SetIdentity( void ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    const MATH::TFloat32Quaternion identity = MATH::TFloat32Quaternion::Identity();
    const MATH::TFloat32Vector4D zero( 0.0f, 0.0f, 0.0f, 0.0f );
    const MATH::TFloat32Vector4D one( 1.0f, 1.0f, 1.0f, 0.0f );
    for ( UInt32 i=0; i<m_boneCount; ++i )
    {
        m_rotations[ i ] = identity;
        m_translations[ i ] = zero;
        m_scales[ i ] = one;
    }
    ClearFlags();
}

/*-------------------------------------------------------------------------*/

void
CPose::ClearFlags( void ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( m_boneCount > 0 )
        memset( m_flags, 0, m_boneCount );
}

/*-------------------------------------------------------------------------*/

const MATH::TFloat32Quaternion&
CPose::GetRotation( UInt32 bone ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    GUCEF_ANIMATION_ASSERT( bone < m_boneCount );
    return m_rotations[ bone ];
}

/*-------------------------------------------------------------------------*/

void
CPose::SetRotation( UInt32 bone, const MATH::TFloat32Quaternion& rotation ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    GUCEF_ANIMATION_ASSERT( bone < m_boneCount );
    m_rotations[ bone ] = rotation;
}

/*-------------------------------------------------------------------------*/

MATH::TFloat32Vector3D
CPose::GetTranslation( UInt32 bone ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    GUCEF_ANIMATION_ASSERT( bone < m_boneCount );
    const MATH::TFloat32Vector4D& t = m_translations[ bone ];
    return MATH::TFloat32Vector3D( t.x, t.y, t.z );
}

/*-------------------------------------------------------------------------*/

void
CPose::SetTranslation( UInt32 bone, const MATH::TFloat32Vector3D& translation ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    GUCEF_ANIMATION_ASSERT( bone < m_boneCount );
    m_translations[ bone ] = MATH::TFloat32Vector4D( translation.x, translation.y, translation.z, 0.0f );
}

/*-------------------------------------------------------------------------*/

MATH::TFloat32Vector3D
CPose::GetScale( UInt32 bone ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    GUCEF_ANIMATION_ASSERT( bone < m_boneCount );
    const MATH::TFloat32Vector4D& s = m_scales[ bone ];
    return MATH::TFloat32Vector3D( s.x, s.y, s.z );
}

/*-------------------------------------------------------------------------*/

void
CPose::SetScale( UInt32 bone, const MATH::TFloat32Vector3D& scale ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    GUCEF_ANIMATION_ASSERT( bone < m_boneCount );
    m_scales[ bone ] = MATH::TFloat32Vector4D( scale.x, scale.y, scale.z, 0.0f );
}

/*-------------------------------------------------------------------------*/

MATH::TFloat32Transform3D
CPose::GetTransform( UInt32 bone ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return MATH::TFloat32Transform3D( GetTranslation( bone ), GetRotation( bone ), GetScale( bone ) );
}

/*-------------------------------------------------------------------------*/

void
CPose::SetTransform( UInt32 bone, const MATH::TFloat32Transform3D& transform ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    SetTranslation( bone, MATH::TFloat32Vector3D( transform.position.x, transform.position.y, transform.position.z ) );
    SetRotation( bone, transform.rotation );
    SetScale( bone, transform.scale );
}

/*-------------------------------------------------------------------------*/

UInt8
CPose::GetFlags( UInt32 bone ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    GUCEF_ANIMATION_ASSERT( bone < m_boneCount );
    return m_flags[ bone ];
}

/*-------------------------------------------------------------------------*/

void
CPose::SetFlags( UInt32 bone, UInt8 flags ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    GUCEF_ANIMATION_ASSERT( bone < m_boneCount );
    m_flags[ bone ] = flags;
}

/*-------------------------------------------------------------------------*/

MATH::TFloat32Quaternion*
CPose::GetRotations( void ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_rotations;
}

/*-------------------------------------------------------------------------*/

const MATH::TFloat32Quaternion*
CPose::GetRotations( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_rotations;
}

/*-------------------------------------------------------------------------*/

MATH::TFloat32Vector4D*
CPose::GetTranslations( void ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_translations;
}

/*-------------------------------------------------------------------------*/

const MATH::TFloat32Vector4D*
CPose::GetTranslations( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_translations;
}

/*-------------------------------------------------------------------------*/

MATH::TFloat32Vector4D*
CPose::GetScales( void ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_scales;
}

/*-------------------------------------------------------------------------*/

const MATH::TFloat32Vector4D*
CPose::GetScales( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_scales;
}

/*-------------------------------------------------------------------------*/

UInt8*
CPose::GetFlagArray( void ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_flags;
}

/*-------------------------------------------------------------------------*/

const UInt8*
CPose::GetFlagArray( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_flags;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
