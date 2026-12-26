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

#ifndef GUCEF_PHYSICS_CTPHYSICSREWINDBUFFER_H
#define GUCEF_PHYSICS_CTPHYSICSREWINDBUFFER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_MATH_CTTRANSFORM3D_H
#include "gucefMATH_CTTransform3D.h"
#define GUCEF_MATH_CTTRANSFORM3D_H
#endif /* GUCEF_MATH_CTTRANSFORM3D_H ? */

#ifndef GUCEF_MATH_CTVECTOR2D_H
#include "gucefMATH_CTVector2D.h"
#define GUCEF_MATH_CTVECTOR2D_H
#endif /* GUCEF_MATH_CTVECTOR2D_H ? */

#ifndef GUCEF_PHYSICS_MACROS_H
#include "gucefPHYSICS_macros.h"
#define GUCEF_PHYSICS_MACROS_H
#endif /* GUCEF_PHYSICS_MACROS_H ? */

#ifndef GUCEF_PHYSICS_SPHYSICSOBJECTID_H
#include "gucefPHYSICS_SPhysicsObjectId.h"
#define GUCEF_PHYSICS_SPHYSICSOBJECTID_H
#endif /* GUCEF_PHYSICS_SPHYSICSOBJECTID_H ? */

#ifndef GUCEF_PHYSICS_CTPHYSICSKINDTRAITS_H
#include "gucefPHYSICS_CTPhysicsKindTraits.h"
#define GUCEF_PHYSICS_CTPHYSICSKINDTRAITS_H
#endif /* GUCEF_PHYSICS_CTPHYSICSKINDTRAITS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PHYSICS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      FORWARD DECLARATIONS                                               //
//                                                                         //
//-------------------------------------------------------------------------*/

template < typename T, typename TPosition > class CTPhysicsWorld;
template < typename T, typename TPosition > class CTPhysicsWorld2D;

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

// GUCEF_STRUCT_JUSTIFIED: fixed-size inline network input frame for zero-alloc rewind ring
struct SPhysicsInputFrame
{
    static const UInt32 MaxInlineInputBytes = 256U;

    UInt64 m_tick;
    UInt32 m_byteCount;
    UInt8 m_bytes[ MaxInlineInputBytes ];

    SPhysicsInputFrame( void )
        : m_tick( 0ULL )
        , m_byteCount( 0U )
    {
        for ( UInt32 i = 0U; i < MaxInlineInputBytes; ++i )
            m_bytes[ i ] = 0U;
    }
};

// GUCEF_STRUCT_JUSTIFIED: cached body pose and bounding radius for non-mutating lag-comp queries
template < typename T, typename TPosition = T >
struct SPhysicsRewindPoseEntry
{
    SPhysicsObjectId m_bodyId;
    MATH::CTTransform3D< T, TPosition > m_transform;
    T m_boundingRadius;

    SPhysicsRewindPoseEntry( void )
        : m_bodyId( SPhysicsObjectId::Invalid() )
        , m_transform()
        , m_boundingRadius( MATH::CTNumericTraits< T >::One() )
    {
    }
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Fixed-capacity ring buffer providing deterministic rollback/resimulation
 *  and non-mutating lag-compensation pose/ray queries for both 3D and 2D
 *  worlds with zero dependency on gucefDRN (design §27.1).
 */
template < typename T, typename TPosition = T >
class GUCEF_PHYSICS_TEMPLATE_PUBLIC CTPhysicsRewindBuffer
{
    public:

    typedef CTPhysicsKindTraits< T > TKind;
    typedef MATH::CTNumericTraits< T > TMathTraits;
    typedef MATH::CTVector3D< T > TVector3;
    typedef MATH::CTTransform3D< T, TPosition > TTransform3;
    typedef CTPhysicsWorld< T, TPosition > TWorld3D;
    typedef CTPhysicsWorld2D< T, TPosition > TWorld2D;
    typedef SPhysicsRewindPoseEntry< T, TPosition > TPoseEntry;

    typedef void ( *TApplyInput3DCallback )( UInt64 tick, const UInt8* inputBytes, UInt32 inputSize, TWorld3D& world, void* userData );
    typedef void ( *TApplyInput2DCallback )( UInt64 tick, const UInt8* inputBytes, UInt32 inputSize, TWorld2D& world, void* userData );

    CTPhysicsRewindBuffer( void );
    ~CTPhysicsRewindBuffer();

    void Initialize( UInt32 capacityTicks, UInt32 preAllocSnapshotBytes = 4096U );
    void Clear( void );

    bool RecordTick3D( UInt64 tick,
                       const TWorld3D& world,
                       const GUCEF::vector< SPhysicsObjectId >& trackedBodies,
                       const GUCEF::vector< T >* boundingRadii,
                       const void* inputBytes,
                       UInt32 inputSize );

    bool RollbackAndResimulate3D( UInt64 targetTick,
                                  UInt64 currentTick,
                                  TWorld3D& world,
                                  TApplyInput3DCallback applyInputCb,
                                  void* userData,
                                  const T& stepDt );

    bool RecordTick2D( UInt64 tick,
                       const TWorld2D& world,
                       const void* inputBytes,
                       UInt32 inputSize );

    bool RollbackAndResimulate2D( UInt64 targetTick,
                                  UInt64 currentTick,
                                  TWorld2D& world,
                                  TApplyInput2DCallback applyInputCb,
                                  void* userData,
                                  const T& stepDt );

    bool QueryPoseAtTick( UInt64 targetTick,
                          const SPhysicsObjectId& bodyId,
                          TTransform3& outTransform ) const;

    bool RayCastAtTick( UInt64 targetTick,
                        const TVector3& rayOrigin,
                        const TVector3& rayDir,
                        const T& maxDist,
                        SPhysicsObjectId& outHitBodyId,
                        T& outHitDist ) const;

    UInt32 GetCapacity( void ) const { return static_cast< UInt32 >( m_slots.size() ); }
    bool HasTick( UInt64 tick ) const;
    UInt64 GetOldestTick( void ) const { return m_oldestTick; }
    UInt64 GetNewestTick( void ) const { return m_newestTick; }

    private:

    // GUCEF_STRUCT_JUSTIFIED: pre-allocated rewind buffer ring slot
    struct SRewindSlot
    {
        UInt64 m_tick;
        bool m_valid;
        SPhysicsInputFrame m_input;
        CORE::CDynamicBuffer m_snapshot;
        GUCEF::vector< TPoseEntry > m_poses;

        SRewindSlot( void )
            : m_tick( 0ULL )
            , m_valid( false )
            , m_input()
            , m_snapshot()
            , m_poses()
        {
        }
    };

    void UpdateTickBounds( UInt64 tick );

    GUCEF::vector< SRewindSlot > m_slots;
    bool m_hasAnyTick;
    UInt64 m_oldestTick;
    UInt64 m_newestTick;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPORTED INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifdef GUCEF_PHYSICS_EXTERN_TEMPLATES_ENABLED
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTPhysicsRewindBuffer< Float32, Float32 >;
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTPhysicsRewindBuffer< Float32, Float64 >;
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTPhysicsRewindBuffer< Float64, Float64 >;
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTPhysicsRewindBuffer< MATH::TFixed32_32, MATH::TFixed32_32 >;
#endif /* GUCEF_PHYSICS_EXTERN_TEMPLATES_ENABLED ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PHYSICS_CTPHYSICSREWINDBUFFER_H ? */
