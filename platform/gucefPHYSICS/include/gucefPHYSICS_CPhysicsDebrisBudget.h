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

#ifndef GUCEF_PHYSICS_CPHYSICSDEBRISBUDGET_H
#define GUCEF_PHYSICS_CPHYSICSDEBRISBUDGET_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

#ifndef GUCEF_MATH_CTVECTOR3D_H
#include "gucefMATH_CTVector3D.h"
#define GUCEF_MATH_CTVECTOR3D_H
#endif /* GUCEF_MATH_CTVECTOR3D_H ? */

#ifndef GUCEF_PHYSICS_MACROS_H
#include "gucefPHYSICS_macros.h"
#define GUCEF_PHYSICS_MACROS_H
#endif /* GUCEF_PHYSICS_MACROS_H ? */

#ifndef GUCEF_PHYSICS_SPHYSICSOBJECTID_H
#include "gucefPHYSICS_SPhysicsObjectId.h"
#define GUCEF_PHYSICS_SPHYSICSOBJECTID_H
#endif /* GUCEF_PHYSICS_SPHYSICSOBJECTID_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PHYSICS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

// GUCEF_STRUCT_JUSTIFIED: pre-allocated debris chunk pool slot
struct SPhysicsDebrisSlot
{
    UInt32 m_slotIndex;
    SPhysicsObjectId m_bodyId;
    UInt32 m_chunkIndex;
    bool m_active;
    Float32 m_ageSeconds;
    Float32 m_sleepTimer;
    bool m_culledByAge;
    bool m_culledByDistance;

    SPhysicsDebrisSlot( void )
        : m_slotIndex( 0U )
        , m_bodyId( SPhysicsObjectId::Invalid() )
        , m_chunkIndex( 0U )
        , m_active( false )
        , m_ageSeconds( 0.0f )
        , m_sleepTimer( 0.0f )
        , m_culledByAge( false )
        , m_culledByDistance( false )
    {
    }
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Zero-allocation steady-state ring pool and age/distance/sleep budget manager
 *  for spawned fracture debris chunks (design §24.4).
 */
class GUCEF_PHYSICS_PUBLIC_CPP CPhysicsDebrisBudget
{
    public:

    CPhysicsDebrisBudget( void );
    ~CPhysicsDebrisBudget();

    void Clear( void );

    void Initialize( UInt32 maxActiveChunks,
                     Float32 maxAgeSeconds = 30.0f,
                     Float32 maxDistance = 100.0f,
                     Float32 acceleratedSleepTime = 0.5f );

    UInt32 AcquireSlot( const SPhysicsObjectId& bodyId,
                        UInt32 chunkIndex,
                        SPhysicsObjectId* outEvictedBodyId = GUCEF_NULL );

    bool ReleaseSlot( UInt32 slotIndex );

    void Update( Float32 dt,
                 const MATH::CTVector3D< Float32 >& viewerPos,
                 const GUCEF::vector< MATH::CTVector3D< Float32 > >& slotPositions,
                 GUCEF::vector< UInt32 >& outCulledSlots );

    UInt32 GetMaxActiveChunks( void ) const { return m_maxActiveChunks; }
    UInt32 GetActiveCount( void ) const { return m_activeCount; }
    UInt32 GetEvictionCount( void ) const { return m_evictionCount; }
    Float32 GetAcceleratedSleepTime( void ) const { return m_acceleratedSleepTime; }
    const SPhysicsDebrisSlot& GetSlot( UInt32 idx ) const;

    UInt64 ComputeStateHash( void ) const;

    private:

    UInt32 m_maxActiveChunks;
    UInt32 m_activeCount;
    UInt32 m_ringCursor;
    UInt32 m_evictionCount;
    Float32 m_maxAgeSeconds;
    Float32 m_maxDistance;
    Float32 m_acceleratedSleepTime;
    GUCEF::vector< SPhysicsDebrisSlot > m_slots;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PHYSICS_CPHYSICSDEBRISBUDGET_H ? */
