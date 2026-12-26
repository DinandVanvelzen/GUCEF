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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_PHYSICS_CTPHYSICSSHAPECOOKER_H
#include "gucefPHYSICS_CTPhysicsShapeCooker.h"
#define GUCEF_PHYSICS_CTPHYSICSSHAPECOOKER_H
#endif /* GUCEF_PHYSICS_CTPHYSICSSHAPECOOKER_H ? */

#include "gucefPHYSICS_CTPhysicsShapeCookTaskConsumer.h"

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

template < typename T >
const CORE::CString CTPhysicsShapeCookTaskConsumer< T >::TaskType = "GUCEF::PHYSICS::CTPhysicsShapeCookTaskConsumer";

/*-------------------------------------------------------------------------*/

template < typename T >
CTPhysicsShapeCookTaskConsumer< T >::CTPhysicsShapeCookTaskConsumer( const TShapeDesc& desc,
                                                                     const CORE::CFutureResultSource& futureSource )
    : CORE::CTaskConsumer()
    , m_desc( desc )
    , m_futureSource( futureSource )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

template < typename T >
CTPhysicsShapeCookTaskConsumer< T >::~CTPhysicsShapeCookTaskConsumer()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

template < typename T >
CORE::CString
CTPhysicsShapeCookTaskConsumer< T >::GetType( void ) const
{GUCEF_TRACE;

    return TaskType;
}

/*-------------------------------------------------------------------------*/

template < typename T >
const CORE::CString&
CTPhysicsShapeCookTaskConsumer< T >::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName( CORE::CString( "GUCEF::PHYSICS::CTPhysicsShapeCookTaskConsumer<" ) + CTPhysicsKindTraits< T >::GetKindName() + ">" );
    return classTypeName;
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
CTPhysicsShapeCookTaskConsumer< T >::OnTaskCycle( CORE::CTaskPtr /*task*/ )
{GUCEF_TRACE;

    if ( m_futureSource.IsCancellationRequested() || IsDeactivationRequested() )
    {
        m_futureSource.Cancel();
        return true;
    }

    try
    {
        TPhysicsShapePtr cookedShape;
        const TPhysicsResult result = CTPhysicsShapeCooker< T >::Cook( m_desc, cookedShape );
        if ( PHYSICSRESULT_SUCCESS == result && !cookedShape.IsNULL() )
        {
            m_futureSource.Complete( cookedShape );
        }
        else
        {
            m_futureSource.Fail( CORE::TASKSTATUS_TASKDATA_INVALID,
                                 CORE::CString( "CTPhysicsShapeCookTaskConsumer: Cook failed: " ) + CTPhysicsShapeCooker< T >::ResultToString( result ) );
        }
    }
    catch ( ... )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CTPhysicsShapeCookTaskConsumer: Exception during async shape cook" );
        m_futureSource.Fail( CORE::TASKSTATUS_EXCEPTION_DURING_RUN, "Exception during async shape cook" );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

template < typename T >
void
CTPhysicsShapeCookTaskConsumer< T >::OnTaskEnded( CORE::CTaskPtr /*task*/, bool wasForced )
{GUCEF_TRACE;

    if ( !m_futureSource.IsCompleted() )
    {
        if ( wasForced )
            m_futureSource.Fail( CORE::TASKSTATUS_KILLED, "Async shape cook task terminated before completion" );
        else
            m_futureSource.Cancel();
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPLICIT INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS( CTPhysicsShapeCookTaskConsumer< Float32 > )
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS( CTPhysicsShapeCookTaskConsumer< Float64 > )
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS( CTPhysicsShapeCookTaskConsumer< MATH::TFixed32_32 > )

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
