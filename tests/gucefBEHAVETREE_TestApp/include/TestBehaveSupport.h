/*
 *  gucefBEHAVETREE_TestApp: tests of the gucefBEHAVETREE module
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

#ifndef GUCEF_BEHAVETREE_TESTAPP_TESTBEHAVESUPPORT_H
#define GUCEF_BEHAVETREE_TESTAPP_TESTBEHAVESUPPORT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_MATH_H
#include "gucefMATH.h"
#define GUCEF_MATH_H
#endif /* GUCEF_MATH_H ? */

#ifndef GUCEFBEHAVETREE_H
#include "gucefBEHAVETREE.h"
#define GUCEFBEHAVETREE_H
#endif /* GUCEFBEHAVETREE_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF
{

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** True when the two numbers differ by no more than the tolerance */
inline bool
IsNear( const Float32 a, const Float32 b, const Float32 tolerance = 0.001f )
{
    return ( a > b ? a - b : b - a ) <= tolerance;
}

/*-------------------------------------------------------------------------*/

/** A game object without a world: it records the movements that behavior trees ask for */
class CTestBehaveAgent : public BEHAVETREE::CIBehaveAgent
{
    public:

    typedef GUCEF::map< UInt32, BEHAVETREE::TBehaveMoveStatus >             TMoveMap;
    typedef GUCEF::map< UInt64, MATH::TFloat32Vector3D >        TObjectLocationMap;

    MATH::TFloat32Vector3D location;
    TObjectLocationMap objectLocations;
    TMoveMap moves;
    BEHAVETREE::CBehaveMoveRequest lastRequest;
    UInt32 moveRequestCount;
    UInt32 abortedMoveCount;
    UInt32 nextHandleId;
    bool isMoveAccepted;

    CTestBehaveAgent( void )
        : BEHAVETREE::CIBehaveAgent()
        , location()
        , objectLocations()
        , moves()
        , lastRequest()
        , moveRequestCount( 0 )
        , abortedMoveCount( 0 )
        , nextHandleId( 0 )
        , isMoveAccepted( true )
    {
    }

    virtual bool MoveTo( const BEHAVETREE::CBehaveMoveRequest& request, BEHAVETREE::CBehaveMoveHandle& handle ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( !isMoveAccepted )
            return false;
        ++nextHandleId;
        handle.SetId( nextHandleId );
        moves[ nextHandleId ] = BEHAVETREE::BEHAVEMOVESTATUS_IN_PROGRESS;
        lastRequest = request;
        ++moveRequestCount;
        return true;
    }

    virtual BEHAVETREE::TBehaveMoveStatus GetMoveStatus( const BEHAVETREE::CBehaveMoveHandle& handle ) const GUCEF_VIRTUAL_OVERRIDE
    {
        TMoveMap::const_iterator i = moves.find( handle.GetId() );
        return i == moves.end() ? BEHAVETREE::BEHAVEMOVESTATUS_IDLE : (*i).second;
    }

    virtual void AbortMove( const BEHAVETREE::CBehaveMoveHandle& handle ) GUCEF_VIRTUAL_OVERRIDE
    {
        moves.erase( handle.GetId() );
        ++abortedMoveCount;
    }

    virtual bool GetLocation( MATH::TFloat32Vector3D& result ) const GUCEF_VIRTUAL_OVERRIDE
    {
        result = location;
        return true;
    }

    virtual bool GetLocationOf( const UInt64 objectId, MATH::TFloat32Vector3D& result ) const GUCEF_VIRTUAL_OVERRIDE
    {
        TObjectLocationMap::const_iterator i = objectLocations.find( objectId );
        if ( i == objectLocations.end() )
            return false;
        result = (*i).second;
        return true;
    }

    /** Gives every movement that is in progress the status */
    void FinishMoves( const BEHAVETREE::TBehaveMoveStatus status )
    {
        for ( TMoveMap::iterator i = moves.begin(); i != moves.end(); ++i )
            if ( BEHAVETREE::BEHAVEMOVESTATUS_IN_PROGRESS == (*i).second )
                (*i).second = status;
    }
};

/*-------------------------------------------------------------------------*/

/** An external task: starts with a result, runs a number of ticks and then gives its result */
class CTestTaskHandler : public BEHAVETREE::CIExternalTaskHandler
{
    public:

    BEHAVETREE::TBehaveNodeStatus startResult;
    UInt32 ticksUntilDone;
    BEHAVETREE::TBehaveNodeStatus doneResult;
    UInt32 startCount;
    UInt32 tickCount;
    UInt32 abortCount;

    CTestTaskHandler( void )
        : BEHAVETREE::CIExternalTaskHandler()
        , startResult( BEHAVETREE::BEHAVENODESTATUS_RUNNING )
        , ticksUntilDone( 0xFFFFFFFF )
        , doneResult( BEHAVETREE::BEHAVENODESTATUS_SUCCEEDED )
        , startCount( 0 )
        , tickCount( 0 )
        , abortCount( 0 )
    {
    }

    virtual BEHAVETREE::TBehaveNodeStatus Start( const CORE::CString& className, const CORE::CDataNode& parameters, BEHAVETREE::CBlackboard& blackboard, BEHAVETREE::CIBehaveAgent& agent, const UInt32 nodeId ) GUCEF_VIRTUAL_OVERRIDE
    {
        ++startCount;
        tickCount = 0;
        return startResult;
    }

    virtual BEHAVETREE::TBehaveNodeStatus Tick( const CORE::CString& className, const CORE::CDataNode& parameters, BEHAVETREE::CBlackboard& blackboard, BEHAVETREE::CIBehaveAgent& agent, const UInt32 nodeId, const Float32 deltaSeconds ) GUCEF_VIRTUAL_OVERRIDE
    {
        ++tickCount;
        return tickCount >= ticksUntilDone ? doneResult : BEHAVETREE::BEHAVENODESTATUS_RUNNING;
    }

    virtual void Abort( const CORE::CString& className, const CORE::CDataNode& parameters, BEHAVETREE::CBlackboard& blackboard, BEHAVETREE::CIBehaveAgent& agent, const UInt32 nodeId ) GUCEF_VIRTUAL_OVERRIDE
    {
        ++abortCount;
    }
};

/*-------------------------------------------------------------------------*/

/** An external task that keeps the ticks of every node by the id of the node */
class CTestNodeStateTaskHandler : public BEHAVETREE::CIExternalTaskHandler
{
    public:

    typedef GUCEF::map< UInt32, UInt32 >    TTicksByNodeMap;
    typedef GUCEF::vector< UInt32 >         TNodeIdVector;

    TTicksByNodeMap ticksByNode;    /**< the ticks of each node since its start */
    TNodeIdVector startedNodeIds;   /**< the id of every start, in order */
    TNodeIdVector abortedNodeIds;   /**< the id of every abort, in order */
    UInt32 unknownNodeCount;        /**< ticks and aborts with an id that did not start */
    UInt32 ticksUntilDone;          /**< zero: the task succeeds when it starts */
    UInt32 startLimit;              /**< the task fails from this number of starts, which ends a recursion of trees */

    CTestNodeStateTaskHandler( void )
        : BEHAVETREE::CIExternalTaskHandler()
        , ticksByNode()
        , startedNodeIds()
        , abortedNodeIds()
        , unknownNodeCount( 0 )
        , ticksUntilDone( 0 )
        , startLimit( 0xFFFFFFFF )
    {
    }

    virtual BEHAVETREE::TBehaveNodeStatus Start( const CORE::CString& className, const CORE::CDataNode& parameters, BEHAVETREE::CBlackboard& blackboard, BEHAVETREE::CIBehaveAgent& agent, const UInt32 nodeId ) GUCEF_VIRTUAL_OVERRIDE
    {
        startedNodeIds.push_back( nodeId );
        if ( startedNodeIds.size() >= startLimit )
            return BEHAVETREE::BEHAVENODESTATUS_FAILED;
        if ( 0 == ticksUntilDone )
            return BEHAVETREE::BEHAVENODESTATUS_SUCCEEDED;
        ticksByNode[ nodeId ] = 0;
        return BEHAVETREE::BEHAVENODESTATUS_RUNNING;
    }

    virtual BEHAVETREE::TBehaveNodeStatus Tick( const CORE::CString& className, const CORE::CDataNode& parameters, BEHAVETREE::CBlackboard& blackboard, BEHAVETREE::CIBehaveAgent& agent, const UInt32 nodeId, const Float32 deltaSeconds ) GUCEF_VIRTUAL_OVERRIDE
    {
        TTicksByNodeMap::iterator i = ticksByNode.find( nodeId );
        if ( i == ticksByNode.end() )
        {
            ++unknownNodeCount;
            return BEHAVETREE::BEHAVENODESTATUS_FAILED;
        }
        ++(*i).second;
        if ( (*i).second < ticksUntilDone )
            return BEHAVETREE::BEHAVENODESTATUS_RUNNING;
        ticksByNode.erase( i );
        return BEHAVETREE::BEHAVENODESTATUS_SUCCEEDED;
    }

    virtual void Abort( const CORE::CString& className, const CORE::CDataNode& parameters, BEHAVETREE::CBlackboard& blackboard, BEHAVETREE::CIBehaveAgent& agent, const UInt32 nodeId ) GUCEF_VIRTUAL_OVERRIDE
    {
        abortedNodeIds.push_back( nodeId );
        if ( 0 == ticksByNode.erase( nodeId ) )
            ++unknownNodeCount;
    }
};

/*-------------------------------------------------------------------------*/

/** An external composite that runs its children from the last to the first and succeeds */
class CTestCompositeHandler : public BEHAVETREE::CIExternalCompositeHandler
{
    public:

    bool isEndless;     /**< the first child is selected again and again */
    UInt32 selectCount;
    UInt32 abortCount;
    BEHAVETREE::TBehaveNodeStatus lastResult;

    CTestCompositeHandler( void ) : BEHAVETREE::CIExternalCompositeHandler(), isEndless( false ), selectCount( 0 ), abortCount( 0 ), lastResult( BEHAVETREE::BEHAVENODESTATUS_INACTIVE ) {}

    virtual UInt32 SelectNextChild( const CORE::CString& className, const CORE::CDataNode& parameters, BEHAVETREE::CBlackboard& blackboard, BEHAVETREE::CIBehaveAgent& agent, const UInt32 nodeId, const UInt32 childCount, const UInt32 previousChild, const BEHAVETREE::TBehaveNodeStatus previousResult, BEHAVETREE::TBehaveNodeStatus& result ) GUCEF_VIRTUAL_OVERRIDE
    {
        ++selectCount;
        lastResult = previousResult;
        if ( isEndless )
            return 0;
        if ( NoChild == previousChild )
            return childCount - 1;
        if ( 0 != previousChild )
            return previousChild - 1;
        result = BEHAVETREE::BEHAVENODESTATUS_SUCCEEDED;
        return NoChild;
    }

    virtual void Abort( const CORE::CString& className, const CORE::CDataNode& parameters, BEHAVETREE::CBlackboard& blackboard, BEHAVETREE::CIBehaveAgent& agent, const UInt32 nodeId ) GUCEF_VIRTUAL_OVERRIDE
    {
        ++abortCount;
    }
};

/*-------------------------------------------------------------------------*/

/** An external decorator with a result that the test sets */
class CTestDecoratorHandler : public BEHAVETREE::CIExternalDecoratorHandler
{
    public:

    bool result;
    UInt32 callCount;
    UInt32 lastNodeId;

    CTestDecoratorHandler( void ) : BEHAVETREE::CIExternalDecoratorHandler(), result( true ), callCount( 0 ), lastNodeId( 0xFFFFFFFF ) {}

    virtual bool Evaluate( const CORE::CString& className, const CORE::CDataNode& parameters, const BEHAVETREE::CBlackboard& blackboard, const BEHAVETREE::CIBehaveAgent& agent, const UInt32 nodeId ) GUCEF_VIRTUAL_OVERRIDE
    {
        ++callCount;
        lastNodeId = nodeId;
        return result;
    }
};

/*-------------------------------------------------------------------------*/

/** An external service that counts what it is asked to do */
class CTestServiceHandler : public BEHAVETREE::CIExternalServiceHandler
{
    public:

    UInt32 activateCount;
    UInt32 tickCount;
    UInt32 deactivateCount;
    Float32 elapsedSeconds;
    UInt32 activatedNodeId;
    UInt32 tickedNodeId;
    UInt32 deactivatedNodeId;

    CTestServiceHandler( void ) : BEHAVETREE::CIExternalServiceHandler(), activateCount( 0 ), tickCount( 0 ), deactivateCount( 0 ), elapsedSeconds( 0.0f ), activatedNodeId( 0xFFFFFFFF ), tickedNodeId( 0xFFFFFFFF ), deactivatedNodeId( 0xFFFFFFFF ) {}

    virtual void Activate( const CORE::CString& className, const CORE::CDataNode& parameters, BEHAVETREE::CBlackboard& blackboard, BEHAVETREE::CIBehaveAgent& agent, const UInt32 nodeId ) GUCEF_VIRTUAL_OVERRIDE
    {
        ++activateCount;
        activatedNodeId = nodeId;
    }

    virtual void Tick( const CORE::CString& className, const CORE::CDataNode& parameters, BEHAVETREE::CBlackboard& blackboard, BEHAVETREE::CIBehaveAgent& agent, const UInt32 nodeId, const Float32 deltaSeconds ) GUCEF_VIRTUAL_OVERRIDE
    {
        ++tickCount;
        elapsedSeconds += deltaSeconds;
        tickedNodeId = nodeId;
    }

    virtual void Deactivate( const CORE::CString& className, const CORE::CDataNode& parameters, BEHAVETREE::CBlackboard& blackboard, BEHAVETREE::CIBehaveAgent& agent, const UInt32 nodeId ) GUCEF_VIRTUAL_OVERRIDE
    {
        ++deactivateCount;
        deactivatedNodeId = nodeId;
    }
};

/*-------------------------------------------------------------------------*/

/** A blackboard, an agent and the registries that a behavior tree runs on */
class CTestTreeRig
{
    public:

    BEHAVETREE::CBlackboard blackboard;
    CTestBehaveAgent agent;
    BEHAVETREE::CBehaveTaskRegistry tasks;
    BEHAVETREE::CBehaviorTreeRegistry trees;

    explicit CTestTreeRig( const BEHAVETREE::CBlackboardDefinition& definition )
        : blackboard( definition )
        , agent()
        , tasks()
        , trees()
        , m_handlers()
    {
    }

    ~CTestTreeRig()
    {
        for ( size_t i=0; i<m_handlers.size(); ++i )
            GUCEF_DELETE m_handlers[ i ];
    }

    /** Makes a task handler and registers it for the class name, the rig owns it */
    CTestTaskHandler* AddTask( const CORE::CString& className                                         ,
                               const BEHAVETREE::TBehaveNodeStatus startResult = BEHAVETREE::BEHAVENODESTATUS_RUNNING   ,
                               const UInt32 ticksUntilDone = 0xFFFFFFFF                         ,
                               const BEHAVETREE::TBehaveNodeStatus doneResult = BEHAVETREE::BEHAVENODESTATUS_SUCCEEDED  )
    {
        CTestTaskHandler* handler = GUCEF_NEW CTestTaskHandler();
        handler->startResult = startResult;
        handler->ticksUntilDone = ticksUntilDone;
        handler->doneResult = doneResult;
        m_handlers.push_back( handler );
        tasks.RegisterTask( className, handler );
        return handler;
    }

    private:

    CTestTreeRig( const CTestTreeRig& src );
    CTestTreeRig& operator=( const CTestTreeRig& src );

    GUCEF::vector< CTestTaskHandler* > m_handlers;
};

/*-------------------------------------------------------------------------*/

/** A world with a plane of points: tests set where traces are blocked and where no path goes */
class CTestEnvQueryWorld : public BEHAVETREE::CIEnvQueryWorld
{
    public:

    Float32 traceBlockedFromX;      /**< a trace to a location with an x of at least this is blocked */
    Float32 noPathFromY;            /**< there is no path to a location with a y of at least this */
    BEHAVETREE::TEnvQueryItemVector objects;
    CORE::CString objectClassName;

    CTestEnvQueryWorld( void )
        : BEHAVETREE::CIEnvQueryWorld()
        , traceBlockedFromX( 1.0e30f )
        , noPathFromY( 1.0e30f )
        , objects()
        , objectClassName()
    {
    }

    virtual bool Trace( const MATH::TFloat32Vector3D& from, const MATH::TFloat32Vector3D& to, const CORE::CDataNode& parameters ) const GUCEF_VIRTUAL_OVERRIDE
    {
        return to.x < traceBlockedFromX;
    }

    virtual bool PathExists( const MATH::TFloat32Vector3D& from, const MATH::TFloat32Vector3D& to ) const GUCEF_VIRTUAL_OVERRIDE
    {
        return to.y < noPathFromY;
    }

    virtual bool PathLength( const MATH::TFloat32Vector3D& from, const MATH::TFloat32Vector3D& to, Float32& length ) const GUCEF_VIRTUAL_OVERRIDE
    {
        if ( !PathExists( from, to ) )
            return false;
        length = ( to - from ).GetLength() * 2.0f;
        return true;
    }

    virtual bool GetObjectsOfClass( const CORE::CString& className, BEHAVETREE::TEnvQueryItemVector& items ) const GUCEF_VIRTUAL_OVERRIDE
    {
        if ( className != objectClassName )
            return false;
        for ( size_t i=0; i<objects.size(); ++i )
            items.push_back( objects[ i ] );
        return true;
    }
};

/*-------------------------------------------------------------------------*/

/** Makes the codec of json available, the plugin is a runtime dependency of the test application */
bool
EnsureJsonCodec( void );

/** A file name in the temp directory */
CORE::CString
TempFileName( const CORE::CString& name );

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

} /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_BEHAVETREE_TESTAPP_TESTBEHAVESUPPORT_H ? */
