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

#ifndef GUCEF_ANIMATION_CSKELETONDEFINITION_H
#include "gucefANIMATION_CSkeletonDefinition.h"
#define GUCEF_ANIMATION_CSKELETONDEFINITION_H
#endif /* GUCEF_ANIMATION_CSKELETONDEFINITION_H ? */

#include "gucefANIMATION_CRigHierarchy.h"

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

CRigHierarchy::CRigHierarchy( void )
    : m_parents()
    , m_boneCount( 0 )
    , m_itemCount( 0 )
    , m_isParentFirst( true )
    , m_offset()
    , m_hasOffset()
    , m_local()
    , m_global()
    , m_saved()
    , m_stale()
    , m_chain()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CRigHierarchy::~CRigHierarchy()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CRigHierarchy::Bind( const CSkeletonDefinition& skeleton )
{GUCEF_TRACE;

    m_parents.clear();
    m_boneCount = skeleton.GetBoneCount();
    m_itemCount = 0;
    m_isParentFirst = true;
    if ( 0 == m_boneCount )
        return false;
    m_itemCount = m_boneCount;
    const Int32* parents = skeleton.GetParentArray();
    m_parents.assign( parents, parents + m_boneCount );
    m_offset.assign( m_boneCount, TTransform() );
    m_hasOffset.assign( m_boneCount, 0 );
    m_local.assign( m_boneCount, TTransform() );
    m_global.assign( m_boneCount, TTransform() );
    m_saved.assign( m_boneCount, TTransform() );
    m_stale.assign( m_boneCount, 1 );
    m_chain.assign( m_boneCount, 0 );
    CPose bind;
    skeleton.GetBindPose( bind );
    return SetFromLocalPose( bind );
}

/*-------------------------------------------------------------------------*/

bool
CRigHierarchy::IsBound( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_itemCount > 0;
}

/*-------------------------------------------------------------------------*/

UInt32
CRigHierarchy::GetBoneCount( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_boneCount;
}

/*-------------------------------------------------------------------------*/

UInt32
CRigHierarchy::GetItemCount( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_itemCount;
}

/*-------------------------------------------------------------------------*/

Int32
CRigHierarchy::AddItem( Int32 parent, const TTransform& offset, const TTransform& local )
{GUCEF_TRACE;

    if ( 0 == m_itemCount || parent >= static_cast< Int32 >( m_itemCount ) )
        return -1;
    const Int32 item = static_cast< Int32 >( m_itemCount );
    ++m_itemCount;
    m_parents.push_back( parent < 0 ? -1 : parent );
    m_offset.push_back( offset );
    const TTransform identity;
    m_hasOffset.push_back( offset == identity ? 0 : 1 );
    m_local.push_back( local );
    m_global.push_back( TTransform() );
    m_saved.push_back( TTransform() );
    m_stale.push_back( 1 );
    m_chain.push_back( 0 );
    return item;
}

/*-------------------------------------------------------------------------*/

Int32
CRigHierarchy::GetParent( UInt32 bone ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return bone < m_itemCount ? m_parents[ bone ] : -1;
}

/*-------------------------------------------------------------------------*/

bool
CRigHierarchy::SetParent( UInt32 item, Int32 parent, bool keepGlobal ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( item >= m_itemCount || parent >= static_cast< Int32 >( m_itemCount ) )
        return false;
    // a parent below the item would make a cycle
    for ( Int32 above = parent; above >= 0; above = m_parents[ above ] )
        if ( above == static_cast< Int32 >( item ) )
            return false;
    const TTransform global = GetGlobal( item );
    m_parents[ item ] = parent < 0 ? -1 : parent;
    if ( parent > static_cast< Int32 >( item ) )
        m_isParentFirst = false;
    if ( keepGlobal )
    {
        const TTransform space = GetParentSpace( item );
        m_local[ item ] = TTransform::Combine( space.Inverse(), global );
    }
    MarkStale( item );
    return true;
}

/*-------------------------------------------------------------------------*/

const CRigHierarchy::TTransform&
CRigHierarchy::GetOffset( UInt32 item ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_offset[ item ];
}

/*-------------------------------------------------------------------------*/

void
CRigHierarchy::SetOffset( UInt32 item, const TTransform& offset ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( item >= m_itemCount )
        return;
    m_offset[ item ] = offset;
    m_hasOffset[ item ] = 1;
    MarkStale( item );
}

/*-------------------------------------------------------------------------*/

CRigHierarchy::TTransform
CRigHierarchy::GetParentSpace( UInt32 item ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( item >= m_itemCount )
        return TTransform();
    const Int32 parent = m_parents[ item ];
    if ( parent < 0 )
        return m_offset[ item ];
    const TTransform& parentGlobal = GetGlobal( static_cast< UInt32 >( parent ) );
    return 0 != m_hasOffset[ item ] ? TTransform::Combine( parentGlobal, m_offset[ item ] ) : parentGlobal;
}

/*-------------------------------------------------------------------------*/

bool
CRigHierarchy::SetFromLocalPose( const CPose& local ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( local.GetBoneCount() != m_boneCount || 0 == m_boneCount )
        return false;
    for ( UInt32 b=0; b<m_boneCount; ++b )
    {
        m_local[ b ] = local.GetTransform( b );
        m_stale[ b ] = 1;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRigHierarchy::CopyFrom( const CRigHierarchy& other ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( other.m_itemCount != m_itemCount || 0 == m_itemCount )
        return false;
    m_isParentFirst = other.m_isParentFirst;
    for ( UInt32 b=0; b<m_itemCount; ++b )
    {
        m_parents[ b ] = other.m_parents[ b ];
        m_offset[ b ] = other.m_offset[ b ];
        m_hasOffset[ b ] = other.m_hasOffset[ b ];
        m_local[ b ] = other.m_local[ b ];
        m_global[ b ] = other.m_global[ b ];
        m_stale[ b ] = other.m_stale[ b ];
    }
    return true;
}

/*-------------------------------------------------------------------------*/

const CRigHierarchy::TTransform&
CRigHierarchy::GetLocal( UInt32 bone ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_local[ bone ];
}

/*-------------------------------------------------------------------------*/

const CRigHierarchy::TTransform&
CRigHierarchy::GetGlobal( UInt32 bone ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( 0 == m_stale[ bone ] )
        return m_global[ bone ];

    // the stale bones from this one up to the first fresh ancestor, then from there down
    UInt32 count = 0;
    Int32 current = static_cast< Int32 >( bone );
    while ( current >= 0 && 0 != m_stale[ current ] )
    {
        m_chain[ count ] = static_cast< UInt32 >( current );
        ++count;
        current = m_parents[ current ];
    }
    while ( count > 0 )
    {
        --count;
        const UInt32 b = m_chain[ count ];
        const Int32 parent = m_parents[ b ];
        if ( 0 != m_hasOffset[ b ] )
        {
            const TTransform space = parent >= 0 ? TTransform::Combine( m_global[ parent ], m_offset[ b ] ) : m_offset[ b ];
            m_global[ b ] = TTransform::Combine( space, m_local[ b ] );
        }
        else
            m_global[ b ] = parent >= 0 ? TTransform::Combine( m_global[ parent ], m_local[ b ] ) : m_local[ b ];
        m_stale[ b ] = 0;
    }
    return m_global[ bone ];
}

/*-------------------------------------------------------------------------*/

void
CRigHierarchy::MarkStale( UInt32 bone ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    m_stale[ bone ] = 1;
    if ( m_isParentFirst )
    {
        for ( UInt32 b=bone+1; b<m_itemCount; ++b )
        {
            const Int32 parent = m_parents[ b ];
            if ( parent >= static_cast< Int32 >( bone ) && 0 != m_stale[ parent ] )
                m_stale[ b ] = 1;
        }
        return;
    }
    // a parent may come after its child: an item is stale when an item above it is
    for ( UInt32 b=0; b<m_itemCount; ++b )
    {
        if ( 0 != m_stale[ b ] )
            continue;
        for ( Int32 above = m_parents[ b ]; above >= 0; above = m_parents[ above ] )
        {
            if ( above == static_cast< Int32 >( bone ) )
            {
                m_stale[ b ] = 1;
                break;
            }
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CRigHierarchy::SetLocalInternal( UInt32 bone, const TTransform& local, bool propagateToChildren ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( !propagateToChildren )
    {
        // the children keep their model space transforms
        for ( UInt32 b=0; b<m_itemCount; ++b )
        {
            if ( m_parents[ b ] == static_cast< Int32 >( bone ) )
                m_saved[ b ] = GetGlobal( b );
        }
    }
    m_local[ bone ] = local;
    MarkStale( bone );
    if ( !propagateToChildren )
    {
        for ( UInt32 b=0; b<m_itemCount; ++b )
        {
            if ( m_parents[ b ] == static_cast< Int32 >( bone ) )
            {
                m_local[ b ] = TTransform::Combine( GetParentSpace( b ).Inverse(), m_saved[ b ] );
                m_global[ b ] = m_saved[ b ];
                m_stale[ b ] = 0;
            }
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CRigHierarchy::SetLocal( UInt32 bone, const TTransform& local, bool propagateToChildren ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( bone < m_itemCount )
        SetLocalInternal( bone, local, propagateToChildren );
}

/*-------------------------------------------------------------------------*/

void
CRigHierarchy::SetGlobal( UInt32 bone, const TTransform& global, bool propagateToChildren ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( bone >= m_itemCount )
        return;
    const Int32 parent = m_parents[ bone ];
    if ( parent < 0 && 0 == m_hasOffset[ bone ] )
    {
        SetLocalInternal( bone, global, propagateToChildren );
        return;
    }
    const TTransform local = TTransform::Combine( GetParentSpace( bone ).Inverse(), global );
    SetLocalInternal( bone, local, propagateToChildren );
}

/*-------------------------------------------------------------------------*/

bool
CRigHierarchy::ExportLocalPose( CPose& local ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( local.GetBoneCount() != m_boneCount )
        return false;
    for ( UInt32 b=0; b<m_boneCount; ++b )
        local.SetTransform( b, m_local[ b ] );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRigHierarchy::ExportPoses( CPose& local, CModelSpacePose& model ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( local.GetBoneCount() != m_boneCount || model.GetBoneCount() != m_boneCount )
        return false;
    for ( UInt32 b=0; b<m_boneCount; ++b )
    {
        local.SetTransform( b, m_local[ b ] );
        model.SetTransform( b, GetGlobal( b ) );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CRigHierarchy::ImportLocalTransforms( const CPose& local, const UInt32* bones, UInt32 count ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( local.GetBoneCount() != m_boneCount )
        return;
    for ( UInt32 i=0; i<count; ++i )
    {
        const UInt32 bone = bones[ i ];
        if ( bone < m_boneCount )
        {
            m_local[ bone ] = local.GetTransform( bone );
            MarkStale( bone );
        }
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
