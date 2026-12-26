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

#include "gucefPHYSICS_CPhysicsEvents.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PHYSICS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CEvent CPhysicsEvents::ContactEventsEvent( "GUCEF::PHYSICS::CPhysicsEvents::ContactEventsEvent" );
const CORE::CEvent CPhysicsEvents::SensorEventsEvent( "GUCEF::PHYSICS::CPhysicsEvents::SensorEventsEvent" );
const CORE::CEvent CPhysicsEvents::BodyEventsEvent( "GUCEF::PHYSICS::CPhysicsEvents::BodyEventsEvent" );
const CORE::CEvent CPhysicsEvents::JointBreakEventsEvent( "GUCEF::PHYSICS::CPhysicsEvents::JointBreakEventsEvent" );
const CORE::CEvent CPhysicsEvents::StepCompletedEvent( "GUCEF::PHYSICS::CPhysicsEvents::StepCompletedEvent" );
const CORE::CEvent CPhysicsEvents::CharacterContactsEvent( "GUCEF::PHYSICS::CPhysicsEvents::CharacterContactsEvent" );

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
CPhysicsEvents::RegisterEvents( void )
{GUCEF_TRACE;

    ContactEventsEvent.Initialize();
    SensorEventsEvent.Initialize();
    BodyEventsEvent.Initialize();
    JointBreakEventsEvent.Initialize();
    StepCompletedEvent.Initialize();
    CharacterContactsEvent.Initialize();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
