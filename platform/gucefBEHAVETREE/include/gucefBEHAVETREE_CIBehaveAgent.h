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

#ifndef GUCEF_BEHAVETREE_CIBEHAVEAGENT_H
#define GUCEF_BEHAVETREE_CIBEHAVEAGENT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MATH_VECTORS_H
#include "gucefMATH_vectors.h"
#define GUCEF_MATH_VECTORS_H
#endif /* GUCEF_MATH_VECTORS_H ? */

#ifndef GUCEF_BEHAVETREE_CBEHAVEMOVEREQUEST_H
#include "gucefBEHAVETREE_CBehaveMoveRequest.h"
#define GUCEF_BEHAVETREE_CBEHAVEMOVEREQUEST_H
#endif /* GUCEF_BEHAVETREE_CBEHAVEMOVEREQUEST_H ? */

#ifndef GUCEF_BEHAVETREE_CBEHAVEMOVEHANDLE_H
#include "gucefBEHAVETREE_CBehaveMoveHandle.h"
#define GUCEF_BEHAVETREE_CBEHAVEMOVEHANDLE_H
#endif /* GUCEF_BEHAVETREE_CBEHAVEMOVEHANDLE_H ? */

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
 *  What a behavior tree needs of the game object that it controls. The game implements it.
 */
class GUCEF_BEHAVETREE_PUBLIC_CPP CIBehaveAgent
{
    public:

    CIBehaveAgent( void ) {}

    virtual ~CIBehaveAgent() {}

    /**
     *  Starts a movement. The handle identifies the movement in the calls below.
     *  @return false when the movement cannot be started
     */
    virtual bool MoveTo( const CBehaveMoveRequest& request, CBehaveMoveHandle& handle ) = 0;

    virtual TBehaveMoveStatus GetMoveStatus( const CBehaveMoveHandle& handle ) const = 0;

    /** Stops the movement, the handle is not valid after it */
    virtual void AbortMove( const CBehaveMoveHandle& handle ) = 0;

    /** The location of the agent */
    virtual bool GetLocation( MATH::TFloat32Vector3D& location ) const = 0;

    /** The location of an object of the game, as a blackboard object key holds it */
    virtual bool GetLocationOf( const UInt64 objectId, MATH::TFloat32Vector3D& location ) const = 0;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace BEHAVETREE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_BEHAVETREE_CIBEHAVEAGENT_H ? */
