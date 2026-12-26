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

#ifndef GUCEF_PHYSICS_CPHYSICSSTEPSTATISTICS_H
#define GUCEF_PHYSICS_CPHYSICSSTEPSTATISTICS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PHYSICS_MACROS_H
#include "gucefPHYSICS_macros.h"
#define GUCEF_PHYSICS_MACROS_H
#endif /* GUCEF_PHYSICS_MACROS_H ? */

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
 *  Counters and timing captured during a single physics world step (design §4.4, §7.3).
 */
class GUCEF_PHYSICS_PUBLIC_CPP CPhysicsStepStatistics
{
    public:

    CPhysicsStepStatistics( void );
    CPhysicsStepStatistics( const CPhysicsStepStatistics& src );
    ~CPhysicsStepStatistics();

    CPhysicsStepStatistics& operator=( const CPhysicsStepStatistics& src );

    void Reset( void );

    UInt64 m_stepCount;
    UInt32 m_bodyCount;
    UInt32 m_awakeBodyCount;
    UInt32 m_sleepingBodyCount;
    UInt32 m_staticBodyCount;
    UInt32 m_kinematicBodyCount;
    UInt32 m_colliderCount;
    UInt32 m_broadphasePairCount;
    UInt32 m_contactCount;
    UInt32 m_touchingContactCount;
    UInt32 m_sensorOverlapCount;
    UInt32 m_subStepCount;
    UInt32 m_movedBodyCount;
    UInt32 m_islandCount;
    UInt32 m_jointCount;
    UInt32 m_activeColorCount;
    UInt32 m_overflowConstraintCount;
    UInt32 m_continuousImpactCount;
    UInt32 m_fixedOverflowCount;
    UInt32 m_capacityDroppedCount;
    UInt64 m_stepDurationUs;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PHYSICS_CPHYSICSSTEPSTATISTICS_H ? */
