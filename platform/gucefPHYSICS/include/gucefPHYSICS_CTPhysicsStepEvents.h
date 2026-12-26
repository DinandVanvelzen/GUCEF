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

#ifndef GUCEF_PHYSICS_CTPHYSICSSTEPEVENTS_H
#define GUCEF_PHYSICS_CTPHYSICSSTEPEVENTS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CICLONEABLE_H
#include "CICloneable.h"
#define GUCEF_CORE_CICLONEABLE_H
#endif /* GUCEF_CORE_CICLONEABLE_H ? */

#ifndef GUCEF_PHYSICS_PHYSICSEVENTRECORDS_H
#include "gucefPHYSICS_PhysicsEventRecords.h"
#define GUCEF_PHYSICS_PHYSICSEVENTRECORDS_H
#endif /* GUCEF_PHYSICS_PHYSICSEVENTRECORDS_H ? */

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
 *  Batched event view produced by a single physics step (design §11.1, §11.2).
 *  Valid until the next call to Step(). Passed as CICloneable event data to
 *  CPhysicsEvents observers with zero allocation on the owner thread.
 */
template < typename T, typename TPosition = T >
class GUCEF_PHYSICS_TEMPLATE_PUBLIC CTPhysicsStepEvents : public CORE::CICloneable
{
    public:

    typedef SPhysicsContactBeginRecord< T, TPosition > TContactBegin;
    typedef SPhysicsContactEndRecord TContactEnd;
    typedef SPhysicsHitRecord< T, TPosition > THit;
    typedef SPhysicsContactForceReport< T, TPosition > TForceReport;
    typedef SPhysicsSensorEventRecord TSensorEvent;
    typedef SPhysicsBodySleepRecord TBodySleep;
    typedef SPhysicsBodyMoveRecord< T, TPosition > TBodyMove;
    typedef SPhysicsJointBreakRecord< T > TJointBreak;

    GUCEF::vector< TContactBegin > m_contactBegins;
    GUCEF::vector< TContactEnd > m_contactEnds;
    GUCEF::vector< THit > m_hits;
    GUCEF::vector< TForceReport > m_forceReports;
    GUCEF::vector< TSensorEvent > m_sensorEvents;
    GUCEF::vector< TBodySleep > m_bodySleepEvents;
    GUCEF::vector< TBodyMove > m_bodyMoveEvents;
    GUCEF::vector< TJointBreak > m_jointBreakEvents;

    CTPhysicsStepEvents( void );
    CTPhysicsStepEvents( const CTPhysicsStepEvents& src );
    virtual ~CTPhysicsStepEvents() GUCEF_VIRTUAL_OVERRIDE;

    CTPhysicsStepEvents& operator=( const CTPhysicsStepEvents& src );

    void Clear( void );
    void Reserve( UInt32 capacity );

    bool HasContactEvents( void ) const;
    bool HasSensorEvents( void ) const;
    bool HasBodyEvents( void ) const;
    bool HasJointBreakEvents( void ) const;

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPORTED INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifdef GUCEF_PHYSICS_EXTERN_TEMPLATES_ENABLED
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTPhysicsStepEvents< Float32, Float32 >;
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTPhysicsStepEvents< Float32, Float64 >;
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTPhysicsStepEvents< Float64, Float64 >;
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTPhysicsStepEvents< MATH::TFixed32_32, MATH::TFixed32_32 >;
#endif /* GUCEF_PHYSICS_EXTERN_TEMPLATES_ENABLED ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PHYSICS_CTPHYSICSSTEPEVENTS_H ? */
