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

#ifndef GUCEF_BEHAVETREE_CBEHAVEMOVEREQUEST_H
#define GUCEF_BEHAVETREE_CBEHAVEMOVEREQUEST_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MATH_VECTORS_H
#include "gucefMATH_vectors.h"
#define GUCEF_MATH_VECTORS_H
#endif /* GUCEF_MATH_VECTORS_H ? */

#ifndef GUCEF_BEHAVETREE_MACROS_H
#include "gucefBEHAVETREE_macros.h"
#define GUCEF_BEHAVETREE_MACROS_H
#endif /* GUCEF_BEHAVETREE_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace BEHAVETREE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The request that a behavior tree makes of an agent to move: to a location, or to an object of the game.
 *  The defaults are the defaults of the move to task of a behavior tree.
 */
class GUCEF_BEHAVETREE_PUBLIC_CPP CBehaveMoveRequest
{
    public:

    CBehaveMoveRequest( void );

    /** The goal when the goal is a location */
    const MATH::TFloat32Vector3D& GetGoalLocation( void ) const;

    void SetGoalLocation( const MATH::TFloat32Vector3D& value );

    /** The goal when the goal is an object, zero when there is none */
    UInt64 GetGoalObjectId( void ) const;

    void SetGoalObjectId( const UInt64 value );

    /** The distance to the goal at which the movement has succeeded */
    Float32 GetAcceptableRadius( void ) const;

    void SetAcceptableRadius( const Float32 value );

    /** True when the agent may move without turning to the direction of the movement */
    bool IsStrafeAllowed( void ) const;

    void SetStrafeAllowed( const bool value );

    /** True when the radius of the agent adds to the acceptable radius */
    bool IsAgentRadiusInReachTest( void ) const;

    void SetAgentRadiusInReachTest( const bool value );

    /** True when the radius of the goal object adds to the acceptable radius */
    bool IsGoalRadiusInReachTest( void ) const;

    void SetGoalRadiusInReachTest( const bool value );

    /** True when the movement follows a goal object that moves */
    bool IsMovingGoalTracked( void ) const;

    void SetMovingGoalTracked( const bool value );

    /** True when the goal location is projected on the navigation data */
    bool IsGoalLocationProjected( void ) const;

    void SetGoalLocationProjected( const bool value );

    /** True when the agent finds a path, false when it moves straight to the goal */
    bool IsPathfindingUsed( void ) const;

    void SetPathfindingUsed( const bool value );

    /** True when the agent may move along a path that does not reach the goal */
    bool IsPartialPathAllowed( void ) const;

    void SetPartialPathAllowed( const bool value );

    /** The class of the navigation filter, empty for the default one */
    const CString& GetFilterClass( void ) const;

    void SetFilterClass( const CString& value );


    /** True when the goal is an object of the game */
    bool HasGoalObject( void ) const;

    private:

    MATH::TFloat32Vector3D m_goalLocation;
    UInt64 m_goalObjectId;
    Float32 m_acceptableRadius;
    bool m_strafeAllowed;
    bool m_agentRadiusInReachTest;
    bool m_goalRadiusInReachTest;
    bool m_movingGoalTracked;
    bool m_goalLocationProjected;
    bool m_pathfindingUsed;
    bool m_partialPathAllowed;
    CString m_filterClass;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace BEHAVETREE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_BEHAVETREE_CBEHAVEMOVEREQUEST_H ? */
