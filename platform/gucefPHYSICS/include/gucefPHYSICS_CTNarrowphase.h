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

#ifndef GUCEF_PHYSICS_CTNARROWPHASE_H
#define GUCEF_PHYSICS_CTNARROWPHASE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PHYSICS_CIPHYSICSPARALLELEXECUTOR_H
#include "gucefPHYSICS_CIPhysicsParallelExecutor.h"
#define GUCEF_PHYSICS_CIPHYSICSPARALLELEXECUTOR_H
#endif /* GUCEF_PHYSICS_CIPHYSICSPARALLELEXECUTOR_H ? */

#ifndef GUCEF_PHYSICS_CTCONTACTCACHE_H
#include "gucefPHYSICS_CTContactCache.h"
#define GUCEF_PHYSICS_CTCONTACTCACHE_H
#endif /* GUCEF_PHYSICS_CTCONTACTCACHE_H ? */

#ifndef GUCEF_PHYSICS_COLLISIONDISPATCHTABLE_H
#include "gucefPHYSICS_CollisionDispatchTable.h"
#define GUCEF_PHYSICS_COLLISIONDISPATCHTABLE_H
#endif /* GUCEF_PHYSICS_COLLISIONDISPATCHTABLE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PHYSICS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Collider world-transform query interface used by CTNarrowphase so each pair
 *  is computed in collider A's frame (forming the translation difference in TPosition
 *  before converting once to T for large-world precision; design §6.6).
 */
template < typename T, typename TPosition = T >
class INarrowphaseColliderAccessor
{
    public:

    typedef MATH::CTTransform3D< T, TPosition > TWorldTransform;

    virtual ~INarrowphaseColliderAccessor() {}
    virtual bool GetColliderShapeAndTransform( const SPhysicsObjectId& bodyId,
                                               const SPhysicsObjectId& colliderId,
                                               const CTPhysicsShape< T >*& outShape,
                                               TWorldTransform& outWorldTransform ) const = 0;
    virtual T GetColliderApproachBound( const SPhysicsObjectId& bodyId, const T& timeStep ) const = 0;
};

/*-------------------------------------------------------------------------*/

/**
 *  Parallel narrowphase runner owning one heap-allocated GEOMETRY::CTEpa< T > workspace
 *  per executor participant (zero stack pressure, zero steady-state allocations).
 */
template < typename T, typename TPosition = T >
class GUCEF_PHYSICS_TEMPLATE_PUBLIC CTNarrowphase
{
    public:

    typedef T TValue;
    typedef TPosition TPositionValue;
    typedef CTContactCache< T > TContactCache;
    typedef INarrowphaseColliderAccessor< T, TPosition > TAccessor;
    typedef GEOMETRY::CTEpa< T > TEpa;

    CTNarrowphase( void );
    ~CTNarrowphase();

    void EnsureParticipants( UInt32 participantCount );
    UInt32 GetParticipantCount( void ) const { return static_cast< UInt32 >( m_epaWorkspaces.size() ); }

    TPhysicsResult UpdateContacts( TContactCache& contactCache,
                                   const TAccessor& accessor,
                                   const T& linearSlop,
                                   const T& speculativeDistance,
                                   const T& timeStep,
                                   CIPhysicsParallelExecutor* executor,
                                   UInt32 minParallelBatch );

    private:

    class CUpdateChunkBody : public CIPhysicsParallelExecutor::CBody
    {
        public:

        CUpdateChunkBody( CTNarrowphase& narrowphase,
                          TContactCache& contactCache,
                          const TAccessor& accessor,
                          const T& linearSlop,
                          const T& speculativeDistance,
                          const T& timeStep,
                          UInt32 blockSize );
        virtual ~CUpdateChunkBody() GUCEF_VIRTUAL_OVERRIDE;
        virtual void ExecuteChunk( UInt32 chunkIndex, UInt32 participantIndex ) GUCEF_VIRTUAL_OVERRIDE;

        CTNarrowphase& m_narrowphase;
        TContactCache& m_contactCache;
        const TAccessor& m_accessor;
        T m_linearSlop;
        T m_speculativeDistance;
        T m_timeStep;
        UInt32 m_blockSize;
    };

    void UpdateRange( TContactCache& contactCache,
                      const TAccessor& accessor,
                      const T& linearSlop,
                      const T& speculativeDistance,
                      const T& timeStep,
                      UInt32 begin,
                      UInt32 end,
                      UInt32 participantIndex );

    CTNarrowphase( const CTNarrowphase& src );
    CTNarrowphase& operator=( const CTNarrowphase& src );

    GUCEF::vector< TEpa* > m_epaWorkspaces;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPORTED INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifdef GUCEF_PHYSICS_EXTERN_TEMPLATES_ENABLED
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTNarrowphase< Float32, Float32 >;
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTNarrowphase< Float32, Float64 >;
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTNarrowphase< Float64, Float64 >;
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTNarrowphase< MATH::TFixed32_32, MATH::TFixed32_32 >;
#endif /* GUCEF_PHYSICS_EXTERN_TEMPLATES_ENABLED ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PHYSICS_CTNARROWPHASE_H ? */
