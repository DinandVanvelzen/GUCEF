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

#include "gucefPHYSICS_CTPhysicsStepEvents.h"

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

template < typename T, typename TPosition >
CTPhysicsStepEvents< T, TPosition >::CTPhysicsStepEvents( void )
    : CORE::CICloneable()
    , m_contactBegins()
    , m_contactEnds()
    , m_hits()
    , m_forceReports()
    , m_sensorEvents()
    , m_bodySleepEvents()
    , m_bodyMoveEvents()
    , m_jointBreakEvents()
{
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
CTPhysicsStepEvents< T, TPosition >::CTPhysicsStepEvents( const CTPhysicsStepEvents& src )
    : CORE::CICloneable( src )
    , m_contactBegins( src.m_contactBegins )
    , m_contactEnds( src.m_contactEnds )
    , m_hits( src.m_hits )
    , m_forceReports( src.m_forceReports )
    , m_sensorEvents( src.m_sensorEvents )
    , m_bodySleepEvents( src.m_bodySleepEvents )
    , m_bodyMoveEvents( src.m_bodyMoveEvents )
    , m_jointBreakEvents( src.m_jointBreakEvents )
{
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
CTPhysicsStepEvents< T, TPosition >::~CTPhysicsStepEvents()
{
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
CTPhysicsStepEvents< T, TPosition >&
CTPhysicsStepEvents< T, TPosition >::operator=( const CTPhysicsStepEvents& src )
{
    if ( this != &src )
    {
        m_contactBegins = src.m_contactBegins;
        m_contactEnds = src.m_contactEnds;
        m_hits = src.m_hits;
        m_forceReports = src.m_forceReports;
        m_sensorEvents = src.m_sensorEvents;
        m_bodySleepEvents = src.m_bodySleepEvents;
        m_bodyMoveEvents = src.m_bodyMoveEvents;
        m_jointBreakEvents = src.m_jointBreakEvents;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
void
CTPhysicsStepEvents< T, TPosition >::Clear( void )
{
    m_contactBegins.clear();
    m_contactEnds.clear();
    m_hits.clear();
    m_forceReports.clear();
    m_sensorEvents.clear();
    m_bodySleepEvents.clear();
    m_bodyMoveEvents.clear();
    m_jointBreakEvents.clear();
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
void
CTPhysicsStepEvents< T, TPosition >::Reserve( UInt32 capacity )
{
    m_contactBegins.reserve( capacity );
    m_contactEnds.reserve( capacity );
    m_hits.reserve( capacity );
    m_forceReports.reserve( capacity );
    m_sensorEvents.reserve( capacity );
    m_bodySleepEvents.reserve( capacity );
    m_bodyMoveEvents.reserve( capacity );
    m_jointBreakEvents.reserve( capacity );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
bool
CTPhysicsStepEvents< T, TPosition >::HasContactEvents( void ) const
{
    return !m_contactBegins.empty() || !m_contactEnds.empty() || !m_hits.empty() || !m_forceReports.empty();
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
bool
CTPhysicsStepEvents< T, TPosition >::HasSensorEvents( void ) const
{
    return !m_sensorEvents.empty();
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
bool
CTPhysicsStepEvents< T, TPosition >::HasBodyEvents( void ) const
{
    return !m_bodySleepEvents.empty() || !m_bodyMoveEvents.empty();
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
bool
CTPhysicsStepEvents< T, TPosition >::HasJointBreakEvents( void ) const
{
    return !m_jointBreakEvents.empty();
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
CORE::CICloneable*
CTPhysicsStepEvents< T, TPosition >::Clone( void ) const
{
    // GUCEF_ALLOC_JUSTIFIED: CICloneable contract requires returning a heap clone for cross-thread observer delivery
    return GUCEF_NEW CTPhysicsStepEvents< T, TPosition >( *this );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPLICIT INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTPhysicsStepEvents< Float32, Float32 >;
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTPhysicsStepEvents< Float32, Float64 >;
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTPhysicsStepEvents< Float64, Float64 >;
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTPhysicsStepEvents< MATH::TFixed32_32, MATH::TFixed32_32 >;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
