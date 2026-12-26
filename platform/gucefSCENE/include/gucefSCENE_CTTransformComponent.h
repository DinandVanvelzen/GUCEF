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

#ifndef GUCEF_SCENE_CTTRANSFORMCOMPONENT_H
#define GUCEF_SCENE_CTTRANSFORMCOMPONENT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

#ifndef GUCEF_MATH_FIXEDPOINT_H
#include "gucefMATH_fixedpoint.h"
#define GUCEF_MATH_FIXEDPOINT_H
#endif /* GUCEF_MATH_FIXEDPOINT_H ? */

#ifndef GUCEF_MATH_CTVECTOR3D_H
#include "gucefMATH_CTVector3D.h"
#define GUCEF_MATH_CTVECTOR3D_H
#endif /* GUCEF_MATH_CTVECTOR3D_H ? */

#ifndef GUCEF_MATH_CTQUATERNION_H
#include "gucefMATH_CTQuaternion.h"
#define GUCEF_MATH_CTQUATERNION_H
#endif /* GUCEF_MATH_CTQUATERNION_H ? */

#ifndef GUCEF_SCENE_SENTITYID_H
#include "gucefSCENE_SEntityId.h"
#define GUCEF_SCENE_SENTITYID_H
#endif /* GUCEF_SCENE_SENTITYID_H ? */

#ifndef GUCEF_SCENE_ISCENEBRIDGES_H
#include "gucefSCENE_ISceneBridges.h"
#define GUCEF_SCENE_ISCENEBRIDGES_H
#endif /* GUCEF_SCENE_ISCENEBRIDGES_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace SCENE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

// GUCEF_STRUCT_JUSTIFIED: local + world transform state for one entity slot
template < typename T, typename TPosition = T >
struct STransformData
{
    typedef MATH::CTVector3D< T > TVec3;
    typedef MATH::CTVector3D< TPosition > TPos3;
    typedef MATH::CTQuaternion< T > TQuat;

    TPos3 localPos;
    TQuat localRot;
    TVec3 localScale;

    TPos3 worldPos;
    TQuat worldRot;
    TVec3 worldScale;

    TTransformDirtyFlags dirtyFlags;

    STransformData( void )
        : localPos( MATH::CTNumericTraits< TPosition >::Zero(), MATH::CTNumericTraits< TPosition >::Zero(), MATH::CTNumericTraits< TPosition >::Zero() )
        , localRot( TQuat::Identity() )
        , localScale( MATH::CTNumericTraits< T >::One(), MATH::CTNumericTraits< T >::One(), MATH::CTNumericTraits< T >::One() )
        , worldPos( MATH::CTNumericTraits< TPosition >::Zero(), MATH::CTNumericTraits< TPosition >::Zero(), MATH::CTNumericTraits< TPosition >::Zero() )
        , worldRot( TQuat::Identity() )
        , worldScale( MATH::CTNumericTraits< T >::One(), MATH::CTNumericTraits< T >::One(), MATH::CTNumericTraits< T >::One() )
        , dirtyFlags( TRANSFORMDIRTY_LOCAL | TRANSFORMDIRTY_WORLD | TRANSFORMDIRTY_BOUNDS | TRANSFORMDIRTY_NET | TRANSFORMDIRTY_RENDER )
    {
    }
};

// GUCEF_STRUCT_JUSTIFIED: intrusive hierarchy link node indexed by entity slot
struct SHierarchyNode
{
    UInt32 parentIndex;
    UInt32 firstChildIndex;
    UInt32 nextSiblingIndex;
    UInt32 prevSiblingIndex;
    UInt32 depth;
    CORE::CString socketName;

    SHierarchyNode( void )
        : parentIndex( GUCEF_UINT32MAX )
        , firstChildIndex( GUCEF_UINT32MAX )
        , nextSiblingIndex( GUCEF_UINT32MAX )
        , prevSiblingIndex( GUCEF_UINT32MAX )
        , depth( 0U )
        , socketName()
    {
    }
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Precision-parameterized transform & intrusive hierarchy manager.
 *  Supports non-recursive depth-bucketed dirty propagation, cycle detection,
 *  bone socket attachment via ISocketTransformProvider, and floating-origin LWC rebasing.
 */
template < typename T, typename TPosition = T >
class CTTransformHierarchy
{
    public:

    typedef MATH::CTVector3D< T > TVec3;
    typedef MATH::CTVector3D< TPosition > TPos3;
    typedef MATH::CTQuaternion< T > TQuat;
    typedef STransformData< T, TPosition > TData;

    CTTransformHierarchy( void );
    ~CTTransformHierarchy();

    void EnsureSlot( UInt32 entityIndex );
    void ResetSlot( UInt32 entityIndex );
    void Clear( void );

    UInt32 GetSlotCount( void ) const { return static_cast< UInt32 >( m_transforms.size() ); }
    TData& GetTransform( UInt32 entityIndex ) { return m_transforms[ entityIndex ]; }
    const TData& GetTransform( UInt32 entityIndex ) const { return m_transforms[ entityIndex ]; }
    SHierarchyNode& GetNode( UInt32 entityIndex ) { return m_nodes[ entityIndex ]; }
    const SHierarchyNode& GetNode( UInt32 entityIndex ) const { return m_nodes[ entityIndex ]; }

    void SetLocalTransform( UInt32 entityIndex, const TPos3& pos, const TQuat& rot, const TVec3& scale );
    void SetLocalPosition( UInt32 entityIndex, const TPos3& pos );
    void SetLocalRotation( UInt32 entityIndex, const TQuat& rot );
    void SetLocalScale( UInt32 entityIndex, const TVec3& scale );

    TSceneResult SetParent( UInt32 childIndex, UInt32 newParentIndex, const CORE::CString& socketName = CORE::CString::Empty );
    void MarkDirtyRecursive( UInt32 entityIndex );
    void PropagateDirty( const ISocketTransformProvider* socketProvider = GUCEF_NULL, const UInt32* slotGenerations = GUCEF_NULL );
    void RebaseOrigin( const TPos3& originShift );

    UInt32 GetLastPropagatedCount( void ) const { return m_lastPropagatedCount; }

    private:

    void DetachFromParent( UInt32 childIndex );
    void UpdateDepthRecursive( UInt32 rootIndex, UInt32 newDepth );
    bool IsAncestor( UInt32 candidateAncestor, UInt32 entityIndex ) const;
    void ComputeWorldFromParent( UInt32 childIndex, UInt32 parentIndex, const ISocketTransformProvider* socketProvider, const UInt32* slotGenerations );

    GUCEF::vector< TData >          m_transforms;
    GUCEF::vector< SHierarchyNode > m_nodes;
    GUCEF::vector< UInt8 >          m_active;
    GUCEF::vector< UInt32 >         m_scratchQueue;
    UInt32 m_lastPropagatedCount;
};

#ifndef GUCEF_SCENE_BUILD_MODULE
extern template class GUCEF_SCENE_PUBLIC_CPP CTTransformHierarchy< Float32, Float32 >;
extern template class GUCEF_SCENE_PUBLIC_CPP CTTransformHierarchy< Float32, Float64 >;
extern template class GUCEF_SCENE_PUBLIC_CPP CTTransformHierarchy< Float64, Float64 >;
extern template class GUCEF_SCENE_PUBLIC_CPP CTTransformHierarchy< MATH::TFixed32_32, MATH::TFixed32_32 >;
#endif /* GUCEF_SCENE_BUILD_MODULE ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

} /* namespace SCENE */
} /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_SCENE_CTTRANSFORMCOMPONENT_H ? */
