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

#ifndef GUCEF_PHYSICS_CPHYSICSEVENTS_H
#define GUCEF_PHYSICS_CPHYSICSEVENTS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CEVENT_H
#include "CEvent.h"
#define GUCEF_CORE_CEVENT_H
#endif /* GUCEF_CORE_CEVENT_H ? */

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
 *  Shared GUCEF event identifiers raised by physics worlds, portable scenes and character controllers.
 *  Registered once by CPhysicsGlobal::Initialize().
 */
class GUCEF_PHYSICS_PUBLIC_CPP CPhysicsEvents
{
    public:

    static const CORE::CEvent ContactEventsEvent;
    static const CORE::CEvent SensorEventsEvent;
    static const CORE::CEvent BodyEventsEvent;
    static const CORE::CEvent JointBreakEventsEvent;
    static const CORE::CEvent StepCompletedEvent;
    static const CORE::CEvent CharacterContactsEvent;

    /** Registers all physics event IDs with CORE::CNotificationIDRegistry */
    static void RegisterEvents( void );

    private:

    CPhysicsEvents( void );
    ~CPhysicsEvents();
    CPhysicsEvents( const CPhysicsEvents& src );
    CPhysicsEvents& operator=( const CPhysicsEvents& src );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PHYSICS_CPHYSICSEVENTS_H ? */
