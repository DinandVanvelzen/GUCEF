/*
 *  gucefSCENE: GUCEF unified entity, component, hierarchy, and prefab scene model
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

#include "gucefSCENE_CTTransformComponent.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace SCENE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      SCALAR CONVERSION HELPERS                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

template < typename T >
class CSceneScalarConvert
{
    public:

    static Float64 ToF64( const T& v ) { return static_cast< Float64 >( v ); }
    static T FromF64( Float64 v ) { return static_cast< T >( v ); }
};

template <>
class CSceneScalarConvert< MATH::TFixed32_32 >
{
    public:

    static Float64 ToF64( const MATH::TFixed32_32& v ) { return v.ToFloat64(); }
    static MATH::TFixed32_32 FromF64( Float64 v )
    {
        MATH::TFixed32_32 r;
        MATH::TFixed32_32::FromFloat64( v, CORE::ROUNDINGMODE_HALF_EVEN, r );
        return r;
    }
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      CTTransformHierarchy                                               //
//                                                                         //
//-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
CTTransformHierarchy< T, TPosition >::CTTransformHierarchy( void )
    : m_transforms()
    , m_nodes()
    , m_active()
    , m_scratchQueue()
    , m_lastPropagatedCount( 0U )
{
}

template < typename T, typename TPosition >
CTTransformHierarchy< T, TPosition >::~CTTransformHierarchy()
{
}

template < typename T, typename TPosition >
void
CTTransformHierarchy< T, TPosition >::EnsureSlot( UInt32 entityIndex )
{
    if ( entityIndex >= m_transforms.size() )
    {
        const size_t newSize = static_cast< size_t >( entityIndex ) + 1U;
        m_transforms.resize( newSize );
        m_nodes.resize( newSize );
        m_active.resize( newSize, 0U );
    }
    m_active[ entityIndex ] = 1U;
}

template < typename T, typename TPosition >
void
CTTransformHierarchy< T, TPosition >::ResetSlot( UInt32 entityIndex )
{
    if ( entityIndex >= m_transforms.size() )
        return;

    /* Detach any children so they become roots */
    UInt32 child = m_nodes[ entityIndex ].firstChildIndex;
    while ( GUCEF_UINT32MAX != child )
    {
        const UInt32 next = m_nodes[ child ].nextSiblingIndex;
        m_nodes[ child ].parentIndex = GUCEF_UINT32MAX;
        m_nodes[ child ].prevSiblingIndex = GUCEF_UINT32MAX;
        m_nodes[ child ].nextSiblingIndex = GUCEF_UINT32MAX;
        UpdateDepthRecursive( child, 0U );
        child = next;
    }

    DetachFromParent( entityIndex );
    m_transforms[ entityIndex ] = TData();
    m_nodes[ entityIndex ] = SHierarchyNode();
    m_active[ entityIndex ] = 0U;
}

template < typename T, typename TPosition >
void
CTTransformHierarchy< T, TPosition >::Clear( void )
{
    m_transforms.clear();
    m_nodes.clear();
    m_active.clear();
    m_scratchQueue.clear();
    m_lastPropagatedCount = 0U;
}

template < typename T, typename TPosition >
void
CTTransformHierarchy< T, TPosition >::SetLocalTransform( UInt32 entityIndex, const TPos3& pos, const TQuat& rot, const TVec3& scale )
{
    EnsureSlot( entityIndex );
    TData& d = m_transforms[ entityIndex ];
    d.localPos = pos;
    d.localRot = rot;
    d.localScale = scale;
    MarkDirtyRecursive( entityIndex );
}

template < typename T, typename TPosition >
void
CTTransformHierarchy< T, TPosition >::SetLocalPosition( UInt32 entityIndex, const TPos3& pos )
{
    EnsureSlot( entityIndex );
    m_transforms[ entityIndex ].localPos = pos;
    MarkDirtyRecursive( entityIndex );
}

template < typename T, typename TPosition >
void
CTTransformHierarchy< T, TPosition >::SetLocalRotation( UInt32 entityIndex, const TQuat& rot )
{
    EnsureSlot( entityIndex );
    m_transforms[ entityIndex ].localRot = rot;
    MarkDirtyRecursive( entityIndex );
}

template < typename T, typename TPosition >
void
CTTransformHierarchy< T, TPosition >::SetLocalScale( UInt32 entityIndex, const TVec3& scale )
{
    EnsureSlot( entityIndex );
    m_transforms[ entityIndex ].localScale = scale;
    MarkDirtyRecursive( entityIndex );
}

template < typename T, typename TPosition >
void
CTTransformHierarchy< T, TPosition >::DetachFromParent( UInt32 childIndex )
{
    SHierarchyNode& c = m_nodes[ childIndex ];
    const UInt32 pIdx = c.parentIndex;
    if ( GUCEF_UINT32MAX == pIdx )
        return;

    if ( GUCEF_UINT32MAX != c.prevSiblingIndex )
        m_nodes[ c.prevSiblingIndex ].nextSiblingIndex = c.nextSiblingIndex;
    else if ( m_nodes[ pIdx ].firstChildIndex == childIndex )
        m_nodes[ pIdx ].firstChildIndex = c.nextSiblingIndex;

    if ( GUCEF_UINT32MAX != c.nextSiblingIndex )
        m_nodes[ c.nextSiblingIndex ].prevSiblingIndex = c.prevSiblingIndex;

    c.parentIndex = GUCEF_UINT32MAX;
    c.prevSiblingIndex = GUCEF_UINT32MAX;
    c.nextSiblingIndex = GUCEF_UINT32MAX;
}

template < typename T, typename TPosition >
bool
CTTransformHierarchy< T, TPosition >::IsAncestor( UInt32 candidateAncestor, UInt32 entityIndex ) const
{
    UInt32 cur = entityIndex;
    while ( GUCEF_UINT32MAX != cur )
    {
        if ( cur == candidateAncestor )
            return true;
        cur = m_nodes[ cur ].parentIndex;
    }
    return false;
}

template < typename T, typename TPosition >
void
CTTransformHierarchy< T, TPosition >::UpdateDepthRecursive( UInt32 rootIndex, UInt32 newDepth )
{
    m_scratchQueue.clear();
    m_scratchQueue.push_back( rootIndex );
    m_nodes[ rootIndex ].depth = newDepth;

    size_t head = 0U;
    while ( head < m_scratchQueue.size() )
    {
        const UInt32 idx = m_scratchQueue[ head++ ];
        const UInt32 childDepth = m_nodes[ idx ].depth + 1U;
        UInt32 child = m_nodes[ idx ].firstChildIndex;
        while ( GUCEF_UINT32MAX != child )
        {
            m_nodes[ child ].depth = childDepth;
            m_scratchQueue.push_back( child );
            child = m_nodes[ child ].nextSiblingIndex;
        }
    }
}

template < typename T, typename TPosition >
TSceneResult
CTTransformHierarchy< T, TPosition >::SetParent( UInt32 childIndex, UInt32 newParentIndex, const CORE::CString& socketName )
{
    if ( childIndex >= m_nodes.size() || !m_active[ childIndex ] )
        return SCENERESULT_INVALID_ARGUMENT;
    if ( GUCEF_UINT32MAX != newParentIndex )
    {
        if ( newParentIndex >= m_nodes.size() || !m_active[ newParentIndex ] )
            return SCENERESULT_INVALID_ARGUMENT;
        if ( IsAncestor( childIndex, newParentIndex ) )
            return SCENERESULT_CYCLE_DETECTED;
    }

    DetachFromParent( childIndex );
    m_nodes[ childIndex ].socketName = socketName;

    if ( GUCEF_UINT32MAX != newParentIndex )
    {
        SHierarchyNode& p = m_nodes[ newParentIndex ];
        SHierarchyNode& c = m_nodes[ childIndex ];
        c.parentIndex = newParentIndex;
        c.prevSiblingIndex = GUCEF_UINT32MAX;
        c.nextSiblingIndex = p.firstChildIndex;
        if ( GUCEF_UINT32MAX != p.firstChildIndex )
            m_nodes[ p.firstChildIndex ].prevSiblingIndex = childIndex;
        p.firstChildIndex = childIndex;
        UpdateDepthRecursive( childIndex, p.depth + 1U );
    }
    else
    {
        UpdateDepthRecursive( childIndex, 0U );
    }

    MarkDirtyRecursive( childIndex );
    return SCENERESULT_SUCCESS;
}

template < typename T, typename TPosition >
void
CTTransformHierarchy< T, TPosition >::MarkDirtyRecursive( UInt32 entityIndex )
{
    if ( entityIndex >= m_transforms.size() || !m_active[ entityIndex ] )
        return;

    m_scratchQueue.clear();
    m_scratchQueue.push_back( entityIndex );
    size_t head = 0U;
    while ( head < m_scratchQueue.size() )
    {
        const UInt32 idx = m_scratchQueue[ head++ ];
        m_transforms[ idx ].dirtyFlags |= ( TRANSFORMDIRTY_LOCAL | TRANSFORMDIRTY_WORLD | TRANSFORMDIRTY_BOUNDS | TRANSFORMDIRTY_NET | TRANSFORMDIRTY_RENDER );
        UInt32 child = m_nodes[ idx ].firstChildIndex;
        while ( GUCEF_UINT32MAX != child )
        {
            m_scratchQueue.push_back( child );
            child = m_nodes[ child ].nextSiblingIndex;
        }
    }
}

template < typename T, typename TPosition >
void
CTTransformHierarchy< T, TPosition >::ComputeWorldFromParent(
    UInt32 childIndex,
    UInt32 parentIndex,
    const ISocketTransformProvider* socketProvider,
    const UInt32* slotGenerations )
{
    TData& c = m_transforms[ childIndex ];
    const TData& p = m_transforms[ parentIndex ];

    TPos3 parentPos = p.worldPos;
    TQuat parentRot = p.worldRot;
    const TVec3 parentScale = p.worldScale;

    /* Optional bone socket offset in parent local space */
    if ( GUCEF_NULL != socketProvider && !m_nodes[ childIndex ].socketName.IsNULLOrEmpty() )
    {
        Float64 sockPos[ 3 ] = { 0.0, 0.0, 0.0 };
        Float64 sockQuat[ 4 ] = { 0.0, 0.0, 0.0, 1.0 };
        const UInt32 pGen = ( GUCEF_NULL != slotGenerations ) ? slotGenerations[ parentIndex ] : 0U;
        if ( socketProvider->TryGetSocketLocalTransform( SEntityId::Make( parentIndex, pGen ), m_nodes[ childIndex ].socketName, sockPos, sockQuat ) )
        {
            const TVec3 scaledOff(
                parentScale.x * CSceneScalarConvert< T >::FromF64( sockPos[ 0 ] ),
                parentScale.y * CSceneScalarConvert< T >::FromF64( sockPos[ 1 ] ),
                parentScale.z * CSceneScalarConvert< T >::FromF64( sockPos[ 2 ] ) );
            const TVec3 rotOff = parentRot.Rotate( scaledOff );
            parentPos.x = parentPos.x + CSceneScalarConvert< TPosition >::FromF64( CSceneScalarConvert< T >::ToF64( rotOff.x ) );
            parentPos.y = parentPos.y + CSceneScalarConvert< TPosition >::FromF64( CSceneScalarConvert< T >::ToF64( rotOff.y ) );
            parentPos.z = parentPos.z + CSceneScalarConvert< TPosition >::FromF64( CSceneScalarConvert< T >::ToF64( rotOff.z ) );

            const TQuat sQ = TQuat::FromXYZW(
                CSceneScalarConvert< T >::FromF64( sockQuat[ 0 ] ),
                CSceneScalarConvert< T >::FromF64( sockQuat[ 1 ] ),
                CSceneScalarConvert< T >::FromF64( sockQuat[ 2 ] ),
                CSceneScalarConvert< T >::FromF64( sockQuat[ 3 ] ) );
            parentRot = ( parentRot * sQ ).Normalized();
        }
    }

    const TVec3 localPosT(
        CSceneScalarConvert< T >::FromF64( CSceneScalarConvert< TPosition >::ToF64( c.localPos.x ) ) * parentScale.x,
        CSceneScalarConvert< T >::FromF64( CSceneScalarConvert< TPosition >::ToF64( c.localPos.y ) ) * parentScale.y,
        CSceneScalarConvert< T >::FromF64( CSceneScalarConvert< TPosition >::ToF64( c.localPos.z ) ) * parentScale.z );
    const TVec3 rotated = parentRot.Rotate( localPosT );

    c.worldPos.x = parentPos.x + CSceneScalarConvert< TPosition >::FromF64( CSceneScalarConvert< T >::ToF64( rotated.x ) );
    c.worldPos.y = parentPos.y + CSceneScalarConvert< TPosition >::FromF64( CSceneScalarConvert< T >::ToF64( rotated.y ) );
    c.worldPos.z = parentPos.z + CSceneScalarConvert< TPosition >::FromF64( CSceneScalarConvert< T >::ToF64( rotated.z ) );
    c.worldRot = ( parentRot * c.localRot ).Normalized();
    c.worldScale = TVec3( parentScale.x * c.localScale.x, parentScale.y * c.localScale.y, parentScale.z * c.localScale.z );
}

template < typename T, typename TPosition >
void
CTTransformHierarchy< T, TPosition >::PropagateDirty( const ISocketTransformProvider* socketProvider, const UInt32* slotGenerations )
{
    m_lastPropagatedCount = 0U;
    UInt32 maxDepth = 0U;
    const UInt32 count = static_cast< UInt32 >( m_transforms.size() );
    for ( UInt32 i = 0U; i < count; ++i )
    {
        if ( m_active[ i ] && m_nodes[ i ].depth > maxDepth )
            maxDepth = m_nodes[ i ].depth;
    }

    /* Non-recursive level-order depth pass */
    for ( UInt32 d = 0U; d <= maxDepth; ++d )
    {
        for ( UInt32 i = 0U; i < count; ++i )
        {
            if ( !m_active[ i ] || m_nodes[ i ].depth != d )
                continue;

            TData& tr = m_transforms[ i ];
            const bool hasSocket = ( GUCEF_NULL != socketProvider && !m_nodes[ i ].socketName.IsNULLOrEmpty() );
            if ( !hasSocket && 0U == ( tr.dirtyFlags & ( TRANSFORMDIRTY_LOCAL | TRANSFORMDIRTY_WORLD ) ) )
                continue;

            const UInt32 pIdx = m_nodes[ i ].parentIndex;
            if ( GUCEF_UINT32MAX == pIdx )
            {
                tr.worldPos = tr.localPos;
                tr.worldRot = tr.localRot;
                tr.worldScale = tr.localScale;
            }
            else
            {
                ComputeWorldFromParent( i, pIdx, socketProvider, slotGenerations );
            }
            tr.dirtyFlags &= ~( TRANSFORMDIRTY_LOCAL | TRANSFORMDIRTY_WORLD );
            tr.dirtyFlags |= ( TRANSFORMDIRTY_BOUNDS | TRANSFORMDIRTY_RENDER );
            ++m_lastPropagatedCount;
        }
    }
}

template < typename T, typename TPosition >
void
CTTransformHierarchy< T, TPosition >::RebaseOrigin( const TPos3& originShift )
{
    const UInt32 count = static_cast< UInt32 >( m_transforms.size() );
    for ( UInt32 i = 0U; i < count; ++i )
    {
        if ( !m_active[ i ] )
            continue;
        if ( GUCEF_UINT32MAX == m_nodes[ i ].parentIndex )
        {
            m_transforms[ i ].localPos.x = m_transforms[ i ].localPos.x - originShift.x;
            m_transforms[ i ].localPos.y = m_transforms[ i ].localPos.y - originShift.y;
            m_transforms[ i ].localPos.z = m_transforms[ i ].localPos.z - originShift.z;
        }
        m_transforms[ i ].worldPos.x = m_transforms[ i ].worldPos.x - originShift.x;
        m_transforms[ i ].worldPos.y = m_transforms[ i ].worldPos.y - originShift.y;
        m_transforms[ i ].worldPos.z = m_transforms[ i ].worldPos.z - originShift.z;
        m_transforms[ i ].dirtyFlags |= ( TRANSFORMDIRTY_BOUNDS | TRANSFORMDIRTY_RENDER );
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPLICIT INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

template class GUCEF_SCENE_PUBLIC_CPP CTTransformHierarchy< Float32, Float32 >;
template class GUCEF_SCENE_PUBLIC_CPP CTTransformHierarchy< Float32, Float64 >;
template class GUCEF_SCENE_PUBLIC_CPP CTTransformHierarchy< Float64, Float64 >;
template class GUCEF_SCENE_PUBLIC_CPP CTTransformHierarchy< MATH::TFixed32_32, MATH::TFixed32_32 >;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

} /* namespace SCENE */
} /* namespace GUCEF */
