/*
 *  GUCEF module providing artificial intelligence: blackboards, behavior trees and environment queries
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

#include "gucefBEHAVETREE_CBehaveMoveRequest.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace BEHAVETREE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CBehaveMoveRequest::CBehaveMoveRequest( void )
    : m_goalLocation(  )
    , m_goalObjectId( 0 )
    , m_acceptableRadius( 5.0f )
    , m_strafeAllowed( false )
    , m_agentRadiusInReachTest( true )
    , m_goalRadiusInReachTest( true )
    , m_movingGoalTracked( true )
    , m_goalLocationProjected( true )
    , m_pathfindingUsed( true )
    , m_partialPathAllowed( true )
    , m_filterClass(  )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const MATH::TFloat32Vector3D&
CBehaveMoveRequest::GetGoalLocation( void ) const
{GUCEF_TRACE;

    return m_goalLocation;
}

/*-------------------------------------------------------------------------*/

void
CBehaveMoveRequest::SetGoalLocation( const MATH::TFloat32Vector3D& value )
{GUCEF_TRACE;

    m_goalLocation = value;
}

/*-------------------------------------------------------------------------*/

UInt64
CBehaveMoveRequest::GetGoalObjectId( void ) const
{GUCEF_TRACE;

    return m_goalObjectId;
}

/*-------------------------------------------------------------------------*/

void
CBehaveMoveRequest::SetGoalObjectId( const UInt64 value )
{GUCEF_TRACE;

    m_goalObjectId = value;
}

/*-------------------------------------------------------------------------*/

Float32
CBehaveMoveRequest::GetAcceptableRadius( void ) const
{GUCEF_TRACE;

    return m_acceptableRadius;
}

/*-------------------------------------------------------------------------*/

void
CBehaveMoveRequest::SetAcceptableRadius( const Float32 value )
{GUCEF_TRACE;

    m_acceptableRadius = value;
}

/*-------------------------------------------------------------------------*/

bool
CBehaveMoveRequest::IsStrafeAllowed( void ) const
{GUCEF_TRACE;

    return m_strafeAllowed;
}

/*-------------------------------------------------------------------------*/

void
CBehaveMoveRequest::SetStrafeAllowed( const bool value )
{GUCEF_TRACE;

    m_strafeAllowed = value;
}

/*-------------------------------------------------------------------------*/

bool
CBehaveMoveRequest::IsAgentRadiusInReachTest( void ) const
{GUCEF_TRACE;

    return m_agentRadiusInReachTest;
}

/*-------------------------------------------------------------------------*/

void
CBehaveMoveRequest::SetAgentRadiusInReachTest( const bool value )
{GUCEF_TRACE;

    m_agentRadiusInReachTest = value;
}

/*-------------------------------------------------------------------------*/

bool
CBehaveMoveRequest::IsGoalRadiusInReachTest( void ) const
{GUCEF_TRACE;

    return m_goalRadiusInReachTest;
}

/*-------------------------------------------------------------------------*/

void
CBehaveMoveRequest::SetGoalRadiusInReachTest( const bool value )
{GUCEF_TRACE;

    m_goalRadiusInReachTest = value;
}

/*-------------------------------------------------------------------------*/

bool
CBehaveMoveRequest::IsMovingGoalTracked( void ) const
{GUCEF_TRACE;

    return m_movingGoalTracked;
}

/*-------------------------------------------------------------------------*/

void
CBehaveMoveRequest::SetMovingGoalTracked( const bool value )
{GUCEF_TRACE;

    m_movingGoalTracked = value;
}

/*-------------------------------------------------------------------------*/

bool
CBehaveMoveRequest::IsGoalLocationProjected( void ) const
{GUCEF_TRACE;

    return m_goalLocationProjected;
}

/*-------------------------------------------------------------------------*/

void
CBehaveMoveRequest::SetGoalLocationProjected( const bool value )
{GUCEF_TRACE;

    m_goalLocationProjected = value;
}

/*-------------------------------------------------------------------------*/

bool
CBehaveMoveRequest::IsPathfindingUsed( void ) const
{GUCEF_TRACE;

    return m_pathfindingUsed;
}

/*-------------------------------------------------------------------------*/

void
CBehaveMoveRequest::SetPathfindingUsed( const bool value )
{GUCEF_TRACE;

    m_pathfindingUsed = value;
}

/*-------------------------------------------------------------------------*/

bool
CBehaveMoveRequest::IsPartialPathAllowed( void ) const
{GUCEF_TRACE;

    return m_partialPathAllowed;
}

/*-------------------------------------------------------------------------*/

void
CBehaveMoveRequest::SetPartialPathAllowed( const bool value )
{GUCEF_TRACE;

    m_partialPathAllowed = value;
}

/*-------------------------------------------------------------------------*/

const CString&
CBehaveMoveRequest::GetFilterClass( void ) const
{GUCEF_TRACE;

    return m_filterClass;
}

/*-------------------------------------------------------------------------*/

void
CBehaveMoveRequest::SetFilterClass( const CString& value )
{GUCEF_TRACE;

    m_filterClass = value;
}

/*-------------------------------------------------------------------------*/


bool
CBehaveMoveRequest::HasGoalObject( void ) const
{GUCEF_TRACE;

    return 0 != m_goalObjectId;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace BEHAVETREE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
