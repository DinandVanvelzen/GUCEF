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

#include "gucefBEHAVETREE_CBehaviorTreeNodeState.h"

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

CBehaviorTreeNodeState::CBehaviorTreeNodeState( void )
    : m_definition( GUCEF_NULL )
    , m_parentIndex( 0xFFFFFFFF )
    , m_childIndices()
    , m_status( BEHAVENODESTATUS_INACTIVE )
    , m_pendingResult( BEHAVENODESTATUS_INACTIVE )
    , m_activeChild( 0xFFFFFFFF )
    , m_remainingSeconds( 0.0f )
    , m_moveHandle()
    , m_moveRequest()
    , m_goalChangeCounter( 0 )
    , m_subInstance( GUCEF_NULL )
    , m_isMainFinished( false )
    , m_mainResult( BEHAVENODESTATUS_INACTIVE )
    , m_decoratorResults()
    , m_decoratorCounters()
    , m_decoratorSeconds()
    , m_decoratorLimits()
    , m_decoratorRuns()
    , m_hasFlowDecorators( false )
    , m_isRestartPending( false )
    , m_restartDecorator( 0 )
    , m_isReactive( false )
    , m_childOrder()
    , m_childResults()
    , m_resumeChild( 0 )
    , m_backgroundRuns( 0 )
    , m_childResult( BEHAVENODESTATUS_INACTIVE )
    , m_serviceRemaining()
    , m_serviceElapsed()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CBehaviorTreeNodeState::~CBehaviorTreeNodeState()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace BEHAVETREE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
