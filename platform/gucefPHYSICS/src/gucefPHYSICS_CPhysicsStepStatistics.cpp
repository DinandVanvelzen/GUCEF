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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "gucefPHYSICS_CPhysicsStepStatistics.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PHYSICS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPhysicsStepStatistics::CPhysicsStepStatistics( void )
    : m_stepCount( 0 )
    , m_bodyCount( 0 )
    , m_awakeBodyCount( 0 )
    , m_sleepingBodyCount( 0 )
    , m_staticBodyCount( 0 )
    , m_kinematicBodyCount( 0 )
    , m_colliderCount( 0 )
    , m_broadphasePairCount( 0 )
    , m_contactCount( 0 )
    , m_touchingContactCount( 0 )
    , m_sensorOverlapCount( 0 )
    , m_subStepCount( 0 )
    , m_movedBodyCount( 0 )
    , m_islandCount( 0 )
    , m_jointCount( 0 )
    , m_activeColorCount( 0 )
    , m_overflowConstraintCount( 0 )
    , m_continuousImpactCount( 0 )
    , m_fixedOverflowCount( 0 )
    , m_capacityDroppedCount( 0 )
    , m_stepDurationUs( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPhysicsStepStatistics::CPhysicsStepStatistics( const CPhysicsStepStatistics& src )
    : m_stepCount( src.m_stepCount )
    , m_bodyCount( src.m_bodyCount )
    , m_awakeBodyCount( src.m_awakeBodyCount )
    , m_sleepingBodyCount( src.m_sleepingBodyCount )
    , m_staticBodyCount( src.m_staticBodyCount )
    , m_kinematicBodyCount( src.m_kinematicBodyCount )
    , m_colliderCount( src.m_colliderCount )
    , m_broadphasePairCount( src.m_broadphasePairCount )
    , m_contactCount( src.m_contactCount )
    , m_touchingContactCount( src.m_touchingContactCount )
    , m_sensorOverlapCount( src.m_sensorOverlapCount )
    , m_subStepCount( src.m_subStepCount )
    , m_movedBodyCount( src.m_movedBodyCount )
    , m_islandCount( src.m_islandCount )
    , m_jointCount( src.m_jointCount )
    , m_activeColorCount( src.m_activeColorCount )
    , m_overflowConstraintCount( src.m_overflowConstraintCount )
    , m_continuousImpactCount( src.m_continuousImpactCount )
    , m_fixedOverflowCount( src.m_fixedOverflowCount )
    , m_capacityDroppedCount( src.m_capacityDroppedCount )
    , m_stepDurationUs( src.m_stepDurationUs )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPhysicsStepStatistics::~CPhysicsStepStatistics()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPhysicsStepStatistics&
CPhysicsStepStatistics::operator=( const CPhysicsStepStatistics& src )
{GUCEF_TRACE;

    if ( this != &src )
    {
        m_stepCount = src.m_stepCount;
        m_bodyCount = src.m_bodyCount;
        m_awakeBodyCount = src.m_awakeBodyCount;
        m_sleepingBodyCount = src.m_sleepingBodyCount;
        m_staticBodyCount = src.m_staticBodyCount;
        m_kinematicBodyCount = src.m_kinematicBodyCount;
        m_colliderCount = src.m_colliderCount;
        m_broadphasePairCount = src.m_broadphasePairCount;
        m_contactCount = src.m_contactCount;
        m_touchingContactCount = src.m_touchingContactCount;
        m_sensorOverlapCount = src.m_sensorOverlapCount;
        m_subStepCount = src.m_subStepCount;
        m_movedBodyCount = src.m_movedBodyCount;
        m_islandCount = src.m_islandCount;
        m_jointCount = src.m_jointCount;
        m_activeColorCount = src.m_activeColorCount;
        m_overflowConstraintCount = src.m_overflowConstraintCount;
        m_continuousImpactCount = src.m_continuousImpactCount;
        m_fixedOverflowCount = src.m_fixedOverflowCount;
        m_capacityDroppedCount = src.m_capacityDroppedCount;
        m_stepDurationUs = src.m_stepDurationUs;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

void
CPhysicsStepStatistics::Reset( void )
{GUCEF_TRACE;

    m_stepCount = 0;
    m_bodyCount = 0;
    m_awakeBodyCount = 0;
    m_sleepingBodyCount = 0;
    m_staticBodyCount = 0;
    m_kinematicBodyCount = 0;
    m_colliderCount = 0;
    m_broadphasePairCount = 0;
    m_contactCount = 0;
    m_touchingContactCount = 0;
    m_sensorOverlapCount = 0;
    m_subStepCount = 0;
    m_movedBodyCount = 0;
    m_islandCount = 0;
    m_jointCount = 0;
    m_activeColorCount = 0;
    m_overflowConstraintCount = 0;
    m_continuousImpactCount = 0;
    m_fixedOverflowCount = 0;
    m_capacityDroppedCount = 0;
    m_stepDurationUs = 0;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
