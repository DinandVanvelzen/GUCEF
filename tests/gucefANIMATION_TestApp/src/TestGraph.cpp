/*
 *  gucefANIMATION_TestApp: GUCEF test application for the Animation module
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

#include <math.h>

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_COBSERVER_H
#include "CObserver.h"
#define GUCEF_CORE_COBSERVER_H
#endif /* GUCEF_CORE_COBSERVER_H ? */

#ifndef GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#include "gucefCORE_CTEventHandlerFunctor.h"
#define GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#endif /* GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_ANIMATION_H
#include "gucefANIMATION.h"
#define GUCEF_ANIMATION_H
#endif /* GUCEF_ANIMATION_H ? */

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#include "TestAllocationCounter.h"
#include "TestAnimationSupport.h"
#include "TestRigSupport.h"

#include "TestGraph.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

using namespace GUCEF;
using namespace GUCEF::ANIMATION;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

typedef MATH::TFloat32Vector3D TVector;
typedef MATH::TFloat32Quaternion TQuaternion;

static const TVector AxisX( 1.0f, 0.0f, 0.0f );
static const TVector AxisZ( 0.0f, 0.0f, 1.0f );

/*-------------------------------------------------------------------------*/

template < typename T >
static CORE::CTSharedPtr< const T, MT::CMutex >
Share( T* object )
{
    return CORE::CTSharedPtr< const T, MT::CMutex >( CORE::CTSharedPtr< T, MT::CMutex >( object ) );
}

/*-------------------------------------------------------------------------*/

static TQuaternion
AxisAngle( const TVector& axis, Float32 radians )
{
    const TVector a = axis.Normalized();
    const Float32 s = sinf( 0.5f * radians );
    return TQuaternion::FromXYZW( a.x * s, a.y * s, a.z * s, cosf( 0.5f * radians ) );
}

/*-------------------------------------------------------------------------*/

static bool
RotationsClose( const TQuaternion& a, const TQuaternion& b, Float32 tolerance = 1.0e-5f )
{
    const Float32 dot = fabsf( a.x * b.x + a.y * b.y + a.z * b.z + a.w * b.w );
    return dot > 1.0f - tolerance;
}

/*-------------------------------------------------------------------------*/

static TSkeletonDefinitionPtr
MakeSkeleton( void )
{
    CTestRig rig;
    rig.AddAt( "root", "", TVector( 0.0f, 1.0f, 0.0f ), TQuaternion() );
    rig.AddAt( "spine", "root", TVector( 0.0f, 1.5f, 0.0f ), TQuaternion() );
    rig.AddAt( "head", "spine", TVector( 0.0f, 2.0f, 0.0f ), TQuaternion() );
    rig.AddAt( "arm", "spine", TVector( 0.5f, 1.8f, 0.0f ), TQuaternion() );
    CSkeletonDefinition* skeleton = GUCEF_NEW CSkeletonDefinition();
    TSkeletonDefinitionPtr skeletonPtr = Share( skeleton );
    if ( !rig.Build( *skeleton ) )
        return TSkeletonDefinitionPtr();
    return skeletonPtr;
}

/*-------------------------------------------------------------------------*/

/** A clip that holds 'rotation' on each named bone */
static TAnimationClipPtr
ConstantClip( const char* name, const char* const* bones, UInt32 boneCount, const TQuaternion& rotation )
{
    CAnimationClip* clip = GUCEF_NEW CAnimationClip();
    const TAnimationClipPtr clipPtr( Share( clip ) );
    clip->GetInfo().name = name;
    clip->GetInfo().duration = 1.0f;
    clip->GetInfo().frameRate = 30.0f;
    clip->GetInfo().loop = true;
    clip->GetInfo().space = ANIMATIONCLIPSPACE_SKELETON;
    for ( UInt32 b=0; b<boneCount; ++b )
    {
        CRotationTrack track;
        if ( !track.SetConstant( rotation ) || !clip->AddRotationTrack( bones[ b ], track ) )
            return TAnimationClipPtr();
    }
    return clipPtr;
}

/*-------------------------------------------------------------------------*/

struct STestEvent
{
    Float32 time;
    const char* name;
    const char* text;
};

/**
 *  A clip of 'duration' seconds in which 'bone' turns about 'axis' at 'rate' radians per second, with events and sync
 *  markers ( name, time )
 */
static TAnimationClipPtr
RampClip( const char* name                  ,
          const char* bone                  ,
          const TVector& axis               ,
          Float32 rate                      ,
          Float32 duration                  ,
          bool loop                         ,
          const STestEvent* events = GUCEF_NULL ,
          UInt32 eventCount = 0             ,
          const STestEvent* markers = GUCEF_NULL ,
          UInt32 markerCount = 0            ,
          bool additive = false             )
{
    CAnimationClip* clip = GUCEF_NEW CAnimationClip();
    const TAnimationClipPtr clipPtr( Share( clip ) );
    clip->GetInfo().name = name;
    clip->GetInfo().duration = duration;
    clip->GetInfo().frameRate = 30.0f;
    clip->GetInfo().loop = loop;
    clip->GetInfo().space = ANIMATIONCLIPSPACE_SKELETON;
    if ( additive )
    {
        clip->GetInfo().additiveKind = ANIMATIONADDITIVEKIND_REFERENCE_FRAME;
        clip->GetInfo().additiveReferenceTime = 0.0f;
    }
    const UInt32 frames = static_cast< UInt32 >( floorf( duration * 30.0f + 0.5f ) ) + 1;
    GUCEF::vector< TQuaternion > rotations( frames );
    for ( UInt32 f=0; f<frames; ++f )
        rotations[ f ] = AxisAngle( axis, rate * static_cast< Float32 >( f ) / 30.0f );
    CRotationTrack track;
    if ( !track.SetUniform( 30.0f, &rotations[ 0 ], frames ) || !clip->AddRotationTrack( bone, track ) )
        return TAnimationClipPtr();
    for ( UInt32 e=0; e<eventCount; ++e )
    {
        if ( !clip->GetEvents().AddEvent( events[ e ].time, events[ e ].name, static_cast< Int32 >( e ), 0.5f,
                                          GUCEF_NULL != events[ e ].text ? CORE::CString( events[ e ].text ) : CORE::CString::Empty ) )
            return TAnimationClipPtr();
    }
    for ( UInt32 m=0; m<markerCount; ++m )
    {
        if ( !clip->GetSyncMarkers().AddMarker( markers[ m ].time, markers[ m ].name ) )
            return TAnimationClipPtr();
    }
    return clipPtr;
}

/*-------------------------------------------------------------------------*/

/** Reads a graph from JSON text through the JSON codec of the module */
static bool
ReadGraphText( const char* text, CAnimationGraphDefinition& graph, CORE::CString& problem )
{
    CORE::CString source( text );
    CORE::CDynamicBuffer buffer;
    buffer.CopyFrom( source.ByteSize() - 1, source.C_String() );
    CORE::CDynamicBufferAccess access( buffer );
    return CAnimationJsonCodec().ReadGraph( access, graph, &problem );
}

/*-------------------------------------------------------------------------*/

static bool
WriteGraphText( const CAnimationGraphDefinition& graph, CORE::CString& text )
{
    CORE::CDynamicBuffer buffer;
    {
        CORE::CDynamicBufferAccess access( &buffer, false );
        if ( !CAnimationJsonCodec().WriteGraph( graph, access ) )
            return false;
    }
    UInt32 size = buffer.GetDataSize();
    const char* data = static_cast< const char* >( buffer.GetConstBufferPtr() );
    while ( size > 0 && '\0' == data[ size - 1 ] )
        --size;
    text = CORE::CString( data, size );
    return true;
}

/*-------------------------------------------------------------------------*/

/** Reads the graph text, adds the clips and shares it */
static TAnimationGraphDefinitionPtr
MakeGraph( const char* text, const char* const* paths, const TAnimationClipPtr* clips, UInt32 clipCount, CORE::CString& problem )
{
    CAnimationGraphDefinition* graph = GUCEF_NEW CAnimationGraphDefinition();
    TAnimationGraphDefinitionPtr graphPtr = Share( graph );
    if ( !ReadGraphText( text, *graph, problem ) )
        return TAnimationGraphDefinitionPtr();
    for ( UInt32 c=0; c<clipCount; ++c )
        graph->SetClip( paths[ c ], clips[ c ] );
    return graphPtr;
}

/*-------------------------------------------------------------------------*/

/** Records the events of a graph instance */
class CGraphEventRecorder : public CORE::CObserver
{
    public:

    typedef CORE::CTEventHandlerFunctor< CGraphEventRecorder > TEventCallback;

    UInt32 notifies;
    UInt32 clipEnds;
    UInt32 stateEvents;
    UInt32 interruptions;
    bool record;
    CORE::CString::StringVector sequence;

    CGraphEventRecorder( void ) : CORE::CObserver(), notifies( 0 ), clipEnds( 0 ), stateEvents( 0 ), interruptions( 0 ), record( true ), sequence() {}

    virtual ~CGraphEventRecorder()
    {
        UnsubscribeAllFromObserver();
    }

    void Attach( CAnimationGraphInstance& instance )
    {
        TEventCallback notify( this, &CGraphEventRecorder::OnNotify );
        SubscribeTo( &instance, CAnimationGraphInstance::AnimationNotifyEvent, notify );
        TEventCallback ended( this, &CGraphEventRecorder::OnClipEnded );
        SubscribeTo( &instance, CAnimationGraphInstance::ClipEndedEvent, ended );
    }

    /** The state and transition events: "enter:sm/A", "exit:sm/A", "start:sm/A>B" and "end:sm/A>B", '!' for the flag */
    void AttachStates( CAnimationGraphInstance& instance )
    {
        TEventCallback states( this, &CGraphEventRecorder::OnState );
        SubscribeTo( &instance, CAnimationGraphInstance::StateEnteredEvent, states );
        SubscribeTo( &instance, CAnimationGraphInstance::StateExitedEvent, states );
        SubscribeTo( &instance, CAnimationGraphInstance::TransitionStartedEvent, states );
        SubscribeTo( &instance, CAnimationGraphInstance::TransitionEndedEvent, states );
    }

    /** Whether the sequence holds the entry */
    bool Has( const char* entry ) const
    {
        for ( size_t i=0; i<sequence.size(); ++i )
        {
            if ( sequence[ i ] == entry )
                return true;
        }
        return false;
    }

    /** The place of the entry in the sequence from 'from' on, -1 when it is not there */
    Int32 Find( const char* entry, Int32 from = 0 ) const
    {
        for ( size_t i=static_cast< size_t >( from ); i<sequence.size(); ++i )
        {
            if ( sequence[ i ] == entry )
                return static_cast< Int32 >( i );
        }
        return -1;
    }

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE
    {
        static const CORE::CString classTypeName = "CGraphEventRecorder";
        return classTypeName;
    }

    private:

    /** The callbacks get the standard events of the notifier as well: those are passed by */
    void OnNotify( CORE::CNotifier* /*notifier*/, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
    {
        if ( CAnimationGraphInstance::AnimationNotifyEvent != eventId )
            return;
        ++notifies;
        if ( record && GUCEF_NULL != eventData )
        {
            const CAnimationGraphEventData* data = static_cast< const CAnimationGraphEventData* >( eventData );
            sequence.push_back( data->GetEventName() + "@" + data->GetSourceNodeId() + "/" + data->GetStringValue() );
        }
    }

    void OnState( CORE::CNotifier* /*notifier*/, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
    {
        const char* kind = GUCEF_NULL;
        if ( CAnimationGraphInstance::StateEnteredEvent == eventId )
            kind = "enter:";
        else
        if ( CAnimationGraphInstance::StateExitedEvent == eventId )
            kind = "exit:";
        else
        if ( CAnimationGraphInstance::TransitionStartedEvent == eventId )
            kind = "start:";
        else
        if ( CAnimationGraphInstance::TransitionEndedEvent == eventId )
            kind = "end:";
        if ( GUCEF_NULL == kind || GUCEF_NULL == eventData )
            return;
        ++stateEvents;
        const CAnimationGraphEventData* data = static_cast< const CAnimationGraphEventData* >( eventData );
        if ( CAnimationGraphInstance::TransitionEndedEvent == eventId && data->GetInterrupted() )
            ++interruptions;
        if ( !record )
            return;
        CORE::CString entry = CORE::CString( kind ) + data->GetSourceNodeId() + "/" + data->GetFromState();
        if ( !data->GetToState().IsNULLOrEmpty() )
            entry += ">" + data->GetToState();
        if ( data->GetInterrupted() )
            entry += "!";
        sequence.push_back( entry );
    }

    void OnClipEnded( CORE::CNotifier* /*notifier*/, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
    {
        if ( CAnimationGraphInstance::ClipEndedEvent != eventId )
            return;
        ++clipEnds;
        if ( record && GUCEF_NULL != eventData )
            sequence.push_back( "ended@" + static_cast< const CAnimationGraphEventData* >( eventData )->GetSourceNodeId() );
    }
};

/*-------------------------------------------------------------------------*/

/** The graph of the round trip and the allocation tests: every built-in kind */
static const char* const FullGraph =
    "{\n"
    "  \"format\": \"animgraph\", \"version\": 1, \"profile\": \"humanoid\",\n"
    "  \"parameters\": [\n"
    "    { \"name\": \"speed\", \"type\": \"float\", \"default\": 0.0, \"min\": 0.0, \"max\": 8.0 },\n"
    "    { \"name\": \"direction\", \"type\": \"vector2\" },\n"
    "    { \"name\": \"grounded\", \"type\": \"bool\", \"default\": true },\n"
    "    { \"name\": \"mode\", \"type\": \"int\", \"default\": 0, \"min\": 0, \"max\": 1 },\n"
    "    { \"name\": \"mix\", \"type\": \"float\", \"default\": 0.25 },\n"
    "    { \"name\": \"aim\", \"type\": \"float\", \"default\": 1.0 },\n"
    "    { \"name\": \"fire\", \"type\": \"trigger\" },\n"
    "    { \"name\": \"target\", \"type\": \"vector3\", \"space\": \"world\" }\n"
    "  ],\n"
    "  \"root\": \"layers\",\n"
    "  \"nodes\": [\n"
    "    { \"id\": \"locomotion\", \"kind\": \"blendSpace2D\", \"parameterX\": \"direction.x\", \"parameterY\": \"speed\", \"sync\": \"feet\",\n"
    "      \"samples\": [ { \"clip\": \"clips/idle\", \"at\": [ 0, 0 ] }, { \"clip\": \"clips/walk\", \"at\": [ 0, 1.5 ] },\n"
    "                   { \"clip\": \"clips/run\", \"at\": [ 0, 4.5 ] }, { \"clip\": \"clips/strafe\", \"at\": [ -1, 1.5 ] } ] },\n"
    "    { \"id\": \"posture\", \"kind\": \"clip\", \"clip\": \"clips/tiltZ\" },\n"
    "    { \"id\": \"mixed\", \"kind\": \"blend\", \"inputs\": [ \"locomotion\", \"posture\" ], \"alphaParam\": \"mix\" },\n"
    "    { \"id\": \"still\", \"kind\": \"clip\", \"clip\": \"clips/tiltX\" },\n"
    "    { \"id\": \"modes\", \"kind\": \"select\", \"inputs\": [ \"mixed\", \"still\" ], \"parameter\": \"mode\", \"duration\": 0.2, \"curve\": \"EaseOutQuad\" },\n"
    "    { \"id\": \"shoot\", \"kind\": \"clip\", \"clip\": \"clips/shoot\", \"loop\": \"once\", \"restartOn\": \"fire\" },\n"
    "    { \"id\": \"nod\", \"kind\": \"clip\", \"clip\": \"clips/nod\" },\n"
    "    { \"id\": \"layers\", \"kind\": \"layer\", \"base\": \"modes\",\n"
    "      \"layers\": [ { \"input\": \"shoot\", \"mode\": \"override\", \"mask\": { \"include\": [ { \"bone\": \"spine\", \"subtree\": true } ] }, \"weight\": 1.0 },\n"
    "                  { \"input\": \"nod\", \"mode\": \"additive\", \"weightParam\": \"aim\" } ] }\n"
    "  ]\n"
    "}\n";

static const UInt32 FullClipCount = 8;
static const char* const FullClipPaths[ FullClipCount ] = { "clips/idle", "clips/walk", "clips/run", "clips/strafe", "clips/tiltZ", "clips/tiltX", "clips/shoot", "clips/nod" };

/*-------------------------------------------------------------------------*/

static void
MakeFullClips( TAnimationClipPtr* clips )
{
    static const char* const spine[] = { "spine" };
    static const STestEvent walkMarkers[] = { { 0.1f, "LeftFootDown", GUCEF_NULL }, { 0.6f, "RightFootDown", GUCEF_NULL } };
    static const STestEvent runMarkers[] = { { 0.1f, "LeftFootDown", GUCEF_NULL }, { 0.4f, "RightFootDown", GUCEF_NULL } };
    static const STestEvent walkEvents[] = { { 0.1f, "footstep", "left" }, { 0.6f, "footstep", "right" } };
    static const STestEvent shootEvents[] = { { 0.05f, "fire", "gun" } };
    clips[ 0 ] = ConstantClip( "idle", spine, 1, TQuaternion() );
    clips[ 1 ] = RampClip( "walk", "spine", AxisX, 1.0f, 1.0f, true, walkEvents, 2, walkMarkers, 2 );
    clips[ 2 ] = RampClip( "run", "spine", AxisX, 2.0f, 0.6f, true, GUCEF_NULL, 0, runMarkers, 2 );
    clips[ 3 ] = RampClip( "strafe", "spine", AxisZ, 1.0f, 1.0f, true );
    clips[ 4 ] = ConstantClip( "tiltZ", spine, 1, AxisAngle( AxisZ, 0.4f ) );
    clips[ 5 ] = ConstantClip( "tiltX", spine, 1, AxisAngle( AxisX, 0.6f ) );
    clips[ 6 ] = RampClip( "shoot", "spine", AxisZ, 0.5f, 0.3f, false, shootEvents, 1 );
    clips[ 7 ] = RampClip( "nod", "head", AxisX, 0.5f, 1.0f, true, GUCEF_NULL, 0, GUCEF_NULL, 0, true );
}

/*-------------------------------------------------------------------------*/

static bool
Contains( const CORE::CString& text, const char* part )
{
    return text.HasSubstr( CORE::CString( part ) ) >= 0;
}

/*-------------------------------------------------------------------------*/

/** The angle of a rotation about the X axis, for rotations about X */
static Float32
AngleAboutX( const TQuaternion& q )
{
    return 2.0f * atan2f( q.x, q.w );
}

/*-------------------------------------------------------------------------*/

/** A node kind of a plugin: every bone turned by "angle" radians about X */
class CTestTurnNode : public CIAnimationGraphNode
{
    public:

    CTestTurnNode( void ) : CIAnimationGraphNode(), m_angle( 0.0f ) {}

    virtual bool ValidateSettings( const CAnimationGraphNodeDefinition& definition ,
                                   const CAnimationParameterBlock& /*parameters*/  ,
                                   CORE::CString::StringVector& /*inputs*/         ,
                                   CORE::CString& problem                          ) const GUCEF_VIRTUAL_OVERRIDE
    {
        Float32 angle = 0.0f;
        if ( !definition.HasMember( "angle" ) || !definition.GetFloat( "angle", 0.0f, angle ) )
        {
            problem = "angle: a number is required";
            return false;
        }
        return true;
    }

    virtual bool Instantiate( const CAnimationGraphNodeDefinition& definition, UInt32 /*nodeIndex*/, SInstantiateContext& /*context*/ ) GUCEF_VIRTUAL_OVERRIDE
    {
        return definition.GetFloat( "angle", 0.0f, m_angle );
    }

    virtual void Reset( void ) GUCEF_VIRTUAL_OVERRIDE {}

    virtual void Update( SUpdateContext& /*context*/, Float32 /*weight*/ ) GUCEF_VIRTUAL_OVERRIDE {}

    virtual bool Evaluate( SEvaluateContext& /*context*/, CPose& out ) GUCEF_VIRTUAL_OVERRIDE
    {
        out.SetIdentity();
        for ( UInt32 b=0; b<out.GetBoneCount(); ++b )
            out.SetRotation( b, AxisAngle( AxisX, m_angle ) );
        return true;
    }

    virtual UInt32 GetPoseStackDepth( void ) const GUCEF_VIRTUAL_OVERRIDE { return 0; }

    private:

    Float32 m_angle;
};

/*-------------------------------------------------------------------------*/

/** Reads a graph from JSON in a buffer through the JSON codec of the module */
static bool
ReadGraphBuffer( const CORE::CDynamicBuffer& buffer, CAnimationGraphDefinition& graph, CORE::CString& problem )
{
    CORE::CDynamicBufferAccess access( buffer );
    return CAnimationJsonCodec().ReadGraph( access, graph, &problem );
}

/*-------------------------------------------------------------------------*/

/** A humanoid whose bones carry the role ids of the humanoid profile, with its rig mapping */
static TSkeletonDefinitionPtr
MakeHumanoid( TRigMappingPtr& mappingPtr )
{
    CTestRig rig;
    STestBodyOptions options;
    options.generic = false;
    options.fingers = false;
    TTestRoleMap bones;
    AddTestBody( rig, options, bones );
    CSkeletonDefinition* skeleton = GUCEF_NEW CSkeletonDefinition();
    TSkeletonDefinitionPtr skeletonPtr = Share( skeleton );
    if ( !rig.Build( *skeleton, "test/humanoid" ) )
        return TSkeletonDefinitionPtr();
    CRigMapping* mapping = GUCEF_NEW CRigMapping();
    mappingPtr = Share( mapping );
    mapping->SetSkeleton( *skeleton );
    CRigMapping::SBinding& binding = mapping->GetOrAddBinding( "humanoid" );
    TTestRoleMap::const_iterator i = bones.begin();
    while ( i != bones.end() )
    {
        if ( skeleton->FindBone( (*i).second ) >= 0 )
            binding.roles[ (*i).first ] = (*i).second;
        ++i;
    }
    return skeletonPtr;
}

/*-------------------------------------------------------------------------*/

/** The clip paths of the example graph data/animgraphs/humanoid.example.animgraph.json */
static const UInt32 HumanoidClipCount = 7;
static const char* const HumanoidClipPaths[ HumanoidClipCount ] = {
    "clips/humanoid/locomotion/idle.gucanim", "clips/humanoid/locomotion/walk.gucanim", "clips/humanoid/locomotion/run.gucanim",
    "clips/humanoid/locomotion/jump.gucanim", "clips/humanoid/combat/dodge-roll.gucanim", "clips/humanoid/gestures/wave.gucanim",
    "clips/humanoid/combat/shoot.gucanim" };

/** Synthetic clips for the example graph: legs swing in walk and run, the hips turn in jump and roll, the right arm waves and shoots */
static void
MakeHumanoidClips( TAnimationClipPtr* clips )
{
    static const char* const spine[] = { "Spine" };
    static const STestEvent walkSteps[] = { { 0.1f, "footstep", "left" }, { 0.6f, "footstep", "right" } };
    static const STestEvent runSteps[] = { { 0.05f, "footstep", "left" }, { 0.35f, "footstep", "right" } };
    static const STestEvent walkMarkers[] = { { 0.1f, "LeftFootDown", GUCEF_NULL }, { 0.6f, "RightFootDown", GUCEF_NULL } };
    static const STestEvent runMarkers[] = { { 0.05f, "LeftFootDown", GUCEF_NULL }, { 0.35f, "RightFootDown", GUCEF_NULL } };
    static const STestEvent jumpEvents[] = { { 0.1f, "takeoff", GUCEF_NULL }, { 0.6f, "land", GUCEF_NULL } };
    static const STestEvent rollEvents[] = { { 0.3f, "roll", GUCEF_NULL } };
    static const STestEvent shootEvents[] = { { 0.05f, "fire", "rifle" } };
    clips[ 0 ] = ConstantClip( "idle", spine, 1, AxisAngle( AxisX, 0.05f ) );
    clips[ 1 ] = RampClip( "walk", "LeftUpperLeg", AxisX, 1.0f, 1.0f, true, walkSteps, 2, walkMarkers, 2 );
    clips[ 2 ] = RampClip( "run", "LeftUpperLeg", AxisX, 2.5f, 0.6f, true, runSteps, 2, runMarkers, 2 );
    clips[ 3 ] = RampClip( "jump", "Hips", AxisZ, 0.5f, 0.8f, false, jumpEvents, 2 );
    clips[ 4 ] = RampClip( "dodge-roll", "Hips", AxisX, 6.0f, 0.7f, false, rollEvents, 1 );
    clips[ 5 ] = RampClip( "wave", "RightUpperArm", AxisZ, 2.0f, 1.2f, false );
    clips[ 6 ] = RampClip( "shoot", "RightUpperArm", AxisX, 3.0f, 0.3f, false, shootEvents, 1 );
}

/*-------------------------------------------------------------------------*/

/** A humanoid with fingers with its rig mapping */
static TSkeletonDefinitionPtr
MakeFullHumanoid( TRigMappingPtr& mappingPtr )
{
    CTestRig rig;
    STestBodyOptions options;
    options.generic = false;
    options.fingers = true;
    TTestRoleMap bones;
    AddTestBody( rig, options, bones );
    CSkeletonDefinition* skeleton = GUCEF_NEW CSkeletonDefinition();
    TSkeletonDefinitionPtr skeletonPtr = Share( skeleton );
    if ( !rig.Build( *skeleton, "test/full-humanoid" ) )
        return TSkeletonDefinitionPtr();
    CRigMapping* mapping = GUCEF_NEW CRigMapping();
    mappingPtr = Share( mapping );
    mapping->SetSkeleton( *skeleton );
    CRigMapping::SBinding& binding = mapping->GetOrAddBinding( "humanoid" );
    TTestRoleMap::const_iterator i = bones.begin();
    while ( i != bones.end() )
    {
        if ( skeleton->FindBone( (*i).second ) >= 0 )
            binding.roles[ (*i).first ] = (*i).second;
        ++i;
    }
    return skeletonPtr;
}

/*-------------------------------------------------------------------------*/

/** A clip that moves every bone of 'skeleton' (uniform rotation tracks at 30 frames per second), with sync markers */
static TAnimationClipPtr
FullBodyClip( const CSkeletonDefinition& skeleton, const char* name, Float32 amplitude, Float32 duration, const STestEvent* markers, UInt32 markerCount )
{
    CAnimationClip* clip = GUCEF_NEW CAnimationClip();
    const TAnimationClipPtr clipPtr( Share( clip ) );
    clip->GetInfo().name = name;
    clip->GetInfo().duration = duration;
    clip->GetInfo().frameRate = 30.0f;
    clip->GetInfo().loop = true;
    clip->GetInfo().space = ANIMATIONCLIPSPACE_SKELETON;
    const UInt32 frames = static_cast< UInt32 >( floorf( duration * 30.0f + 0.5f ) ) + 1;
    GUCEF::vector< TQuaternion > rotations( frames );
    for ( UInt32 b=0; b<skeleton.GetBoneCount(); ++b )
    {
        const TVector axis( sinf( 1.3f * static_cast< Float32 >( b ) ), 1.0f, cosf( 0.7f * static_cast< Float32 >( b ) ) );
        const TQuaternion bind = skeleton.GetBone( b ).bindLocal.rotation;
        for ( UInt32 f=0; f<frames; ++f )
            rotations[ f ] = bind * AxisAngle( axis, amplitude * sinf( 6.2831853f * static_cast< Float32 >( f ) / static_cast< Float32 >( frames - 1 ) + static_cast< Float32 >( b ) ) );
        CRotationTrack track;
        if ( !track.SetUniform( 30.0f, &rotations[ 0 ], frames ) || !clip->AddRotationTrack( skeleton.GetBone( b ).name, track ) )
            return TAnimationClipPtr();
    }
    for ( UInt32 m=0; m<markerCount; ++m )
    {
        if ( !clip->GetSyncMarkers().AddMarker( markers[ m ].time, markers[ m ].name ) )
            return TAnimationClipPtr();
    }
    return clipPtr;
}

/*-------------------------------------------------------------------------*/

/** The graphs that are timed: a 2D blend space with sync and a masked override layer, optionally post modifiers */
static const UInt32 TimingClipCount = 5;
static const char* const TimingClipPaths[ TimingClipCount ] = { "clips/idle", "clips/walk", "clips/run", "clips/strafe", "clips/shoot" };

static const char* const TimingGraphText =
    "{\n"
    "  \"format\": \"animgraph\", \"version\": 1, \"profile\": \"humanoid\",\n"
    "  \"parameters\": [\n"
    "    { \"name\": \"speed\", \"type\": \"float\", \"default\": 1.2, \"min\": 0.0, \"max\": 6.0 },\n"
    "    { \"name\": \"direction\", \"type\": \"vector2\" },\n"
    "    { \"name\": \"aim\", \"type\": \"float\", \"default\": 1.0, \"min\": 0.0, \"max\": 1.0 },\n"
    "    { \"name\": \"lookTarget\", \"type\": \"vector3\" },\n"
    "    { \"name\": \"leftFootTarget\", \"type\": \"vector3\" },\n"
    "    { \"name\": \"rightFootTarget\", \"type\": \"vector3\" }\n"
    "  ],\n"
    "  \"root\": \"layers\",\n"
    "  \"nodes\": [\n"
    "    { \"id\": \"locomotion\", \"kind\": \"blendSpace2D\", \"parameterX\": \"direction.x\", \"parameterY\": \"speed\", \"sync\": \"feet\",\n"
    "      \"samples\": [ { \"clip\": \"clips/idle\", \"at\": [ 0, 0 ] }, { \"clip\": \"clips/walk\", \"at\": [ 0, 1.5 ] },\n"
    "                   { \"clip\": \"clips/run\", \"at\": [ 0, 4.5 ] }, { \"clip\": \"clips/strafe\", \"at\": [ -1, 1.5 ] } ] },\n"
    "    { \"id\": \"shootClip\", \"kind\": \"clip\", \"clip\": \"clips/shoot\" },\n"
    "    { \"id\": \"lookAt\", \"kind\": \"modifier\", \"type\": \"lookAt\",\n"
    "      \"settings\": { \"target\": \"lookTarget\", \"chain\": [ \"Chest\", \"Neck\", \"Head\" ], \"weights\": [ 0.2, 0.3, 0.5 ], \"maxAngle\": 80, \"fadeAngle\": 20 } },\n"
    "    { \"id\": \"leftFoot\", \"kind\": \"modifier\", \"type\": \"twoBoneIk\",\n"
    "      \"settings\": { \"upper\": \"LeftUpperLeg\", \"lower\": \"LeftLowerLeg\", \"end\": \"LeftFoot\", \"target\": \"leftFootTarget\", \"poleOffset\": [ 0, 0, 1 ] } },\n"
    "    { \"id\": \"rightFoot\", \"kind\": \"modifier\", \"type\": \"twoBoneIk\",\n"
    "      \"settings\": { \"upper\": \"RightUpperLeg\", \"lower\": \"RightLowerLeg\", \"end\": \"RightFoot\", \"target\": \"rightFootTarget\", \"poleOffset\": [ 0, 0, 1 ] } },\n"
    "    { \"id\": \"layers\", \"kind\": \"layer\", \"base\": \"locomotion\",\n"
    "      \"layers\": [ { \"input\": \"shootClip\", \"mode\": \"override\", \"mask\": \"upper-body\", \"weightParam\": \"aim\" } ]POST }\n"
    "  ]\n"
    "}\n";

/*-------------------------------------------------------------------------*/

/** Microseconds per Update and Evaluate of one of 'count' instances, over 'updates' updates of each */
static Float64
TimeInstances( CAnimationGraphInstance* instances, UInt32 count, UInt32 updates, CPose& pose )
{
    const UInt64 start = MT::PrecisionTickCount();
    for ( UInt32 u=0; u<updates; ++u )
    {
        for ( UInt32 n=0; n<count; ++n )
        {
            instances[ n ].Update( 0.0167f );
            instances[ n ].Evaluate( pose );
        }
    }
    const UInt64 ticks = MT::PrecisionTickCount() - start;
    return 1.0e6 * static_cast< Float64 >( ticks ) / static_cast< Float64 >( MT::PrecisionTimerResolution() ) / static_cast< Float64 >( updates * count );
}

/*-------------------------------------------------------------------------*/

/** The example graph from the data files of the module, with the synthetic clips */
static TAnimationGraphDefinitionPtr
LoadHumanoidExample( const TAnimationClipPtr* clips, CORE::CString& problem )
{
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    CORE::CDynamicBuffer data;
    if ( !vfs.MountModuleData( "gucefANIMATION" ) || !vfs.LoadFile( data, "gucefANIMATION/animgraphs/humanoid.example.animgraph.json" ) )
    {
        problem = "the example graph is not in the data files of the module";
        return TAnimationGraphDefinitionPtr();
    }
    CAnimationGraphDefinition* graph = GUCEF_NEW CAnimationGraphDefinition();
    TAnimationGraphDefinitionPtr graphPtr = Share( graph );
    if ( !ReadGraphBuffer( data, *graph, problem ) )
        return TAnimationGraphDefinitionPtr();
    for ( UInt32 c=0; c<HumanoidClipCount; ++c )
        graph->SetClip( HumanoidClipPaths[ c ], clips[ c ] );
    return graphPtr;
}

/*-------------------------------------------------------------------------*/

/** The state machine node of an instance */
static CStateMachineNode*
StateMachineOf( CAnimationGraphInstance& instance, const char* id )
{
    return static_cast< CStateMachineNode* >( instance.FindNode( id ) );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformGraphTests( void )
{GUCEF_TRACE;

    const bool json = LoadJsonCodecForTests();
    const TSkeletonDefinitionPtr skeleton = MakeSkeleton();
    const Int32 spineBone = skeleton.IsNULL() ? -1 : skeleton->FindBone( "spine" );
    const Int32 headBone = skeleton.IsNULL() ? -1 : skeleton->FindBone( "head" );
    const bool ready = json && !skeleton.IsNULL() && spineBone >= 0 && headBone >= 0;
    const UInt32 spine = static_cast< UInt32 >( spineBone );
    const UInt32 head = static_cast< UInt32 >( headBone );

    GUCEF_TESTFW_TESTCASE( "Graph: The parameter block keeps typed values by index, with ranges, references and triggers" )
    try
    {
        CAnimationParameterBlock block;
        CAnimationParameterBlock::SParameterInfo info;
        info.name = "speed";
        info.type = ANIMATIONPARAMETERTYPE_FLOAT;
        info.hasRange = true;
        info.minimum = 0.0f;
        info.maximum = 8.0f;
        info.defaultValue[ 0 ] = 9.0f;
        const UInt32 speed = block.AddParameter( info );
        ASSERT_TRUE( 0 == speed );
        ASSERT_TRUE( 8.0f == block.GetFloat( speed ) );
        ASSERT_TRUE( CAnimationParameterBlock::InvalidIndex == block.AddParameter( info ) );
        info.name = "bad.name";
        ASSERT_TRUE( CAnimationParameterBlock::InvalidIndex == block.AddParameter( info ) );

        info = CAnimationParameterBlock::SParameterInfo();
        info.name = "direction";
        info.type = ANIMATIONPARAMETERTYPE_VECTOR2;
        const UInt32 direction = block.AddParameter( info );
        info.name = "count";
        info.type = ANIMATIONPARAMETERTYPE_INT;
        info.hasRange = true;
        info.minimum = -2.0f;
        info.maximum = 3.0f;
        const UInt32 count = block.AddParameter( info );
        info = CAnimationParameterBlock::SParameterInfo();
        info.name = "grounded";
        info.type = ANIMATIONPARAMETERTYPE_BOOL;
        info.defaultValue[ 0 ] = 1.0f;
        const UInt32 grounded = block.AddParameter( info );
        info.name = "jump";
        info.type = ANIMATIONPARAMETERTYPE_TRIGGER;
        const UInt32 jump = block.AddParameter( info );
        ASSERT_TRUE( 5 == block.GetParameterCount() );
        ASSERT_TRUE( grounded == block.GetParameterIndex( "grounded" ) );

        // typed setters refuse other types and clamp
        ASSERT_TRUE( block.SetFloat( speed, -1.0f ) && 0.0f == block.GetFloat( speed ) );
        ASSERT_FALSE( block.SetInt( speed, 2 ) );
        ASSERT_FALSE( block.SetFloat( speed, sqrtf( -1.0f ) ) );
        ASSERT_TRUE( block.SetInt( count, 7 ) && 3 == block.GetInt( count ) );
        ASSERT_TRUE( block.GetBool( grounded ) );
        ASSERT_TRUE( block.SetVector2( direction, 0.5f, -0.25f ) );
        ASSERT_FALSE( block.SetVector3( direction, 0.0f, 0.0f, 0.0f ) );

        // references: components of vectors, any type as a number
        CAnimationParameterBlock::SReference reference;
        ASSERT_TRUE( block.ResolveReference( "direction.y", reference ) && direction == reference.index && 1 == reference.component );
        ASSERT_TRUE( -0.25f == block.GetValue( reference ) );
        ASSERT_TRUE( "direction.y" == block.GetReferenceText( reference ) );
        ASSERT_FALSE( block.ResolveReference( "direction.z", reference ) );
        ASSERT_FALSE( block.ResolveReference( "speed.x", reference ) );
        ASSERT_FALSE( block.ResolveReference( "nothing", reference ) );
        ASSERT_TRUE( block.ResolveReference( "count", reference ) && 3.0f == block.GetValue( reference ) );

        // triggers, by name too, and the reset to the defaults
        ASSERT_TRUE( block.SetTrigger( "jump" ) && block.IsTriggerSet( jump ) );
        block.ClearTriggers();
        ASSERT_FALSE( block.IsTriggerSet( jump ) );
        ASSERT_TRUE( block.SetFloat( "speed", 4.0f ) && block.SetBool( "grounded", false ) );
        block.ResetToDefaults();
        ASSERT_TRUE( 8.0f == block.GetFloat( speed ) && block.GetBool( grounded ) );

        // the DataNode form round trip
        CORE::CDataNode array( "parameters", GUCEF_DATATYPE_ARRAY );
        ASSERT_TRUE( block.Serialize( array ) );
        CAnimationParameterBlock copy;
        CORE::CString problem;
        ASSERT_TRUE( copy.Deserialize( array, problem ) );
        ASSERT_TRUE( 5 == copy.GetParameterCount() && ANIMATIONPARAMETERTYPE_TRIGGER == copy.GetType( 4 ) );
        ASSERT_TRUE( copy.GetParameterInfo( count ).hasRange && 3.0f == copy.GetParameterInfo( count ).maximum );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Graph: Condition sets hold for the first group whose comparisons all hold and consume its triggers" )
    try
    {
        ASSERT_TRUE( json );
        CAnimationGraphDefinition graph;
        CORE::CString problem;
        static const char* const text =
            "{ \"format\": \"animgraph\", \"version\": 1, \"root\": \"a\",\n"
            "  \"parameters\": [ { \"name\": \"speed\", \"type\": \"float\" }, { \"name\": \"grounded\", \"type\": \"bool\", \"default\": true },\n"
            "                    { \"name\": \"dodge\", \"type\": \"trigger\" }, { \"name\": \"stance\", \"type\": \"int\" },\n"
            "                    { \"name\": \"direction\", \"type\": \"vector2\" } ],\n"
            "  \"nodes\": [ { \"id\": \"a\", \"kind\": \"clip\", \"clip\": \"x\" } ],\n"
            "  \"when\": [ [ { \"param\": \"dodge\" } ], [ { \"param\": \"speed\", \"op\": \">\", \"value\": 0.1 }, { \"param\": \"grounded\" },\n"
            "              { \"param\": \"stance\", \"op\": \"!=\", \"value\": 2 }, { \"param\": \"direction.x\", \"op\": \"<=\", \"value\": 0 } ] ],\n"
            "  \"bad\": [ [ { \"param\": \"speed\" } ] ], \"unknown\": [ [ { \"param\": \"jump\" } ] ] }\n";
        ASSERT_TRUE( ReadGraphText( text, graph, problem ) );
        CORE::CDataNode tree;
        ASSERT_TRUE( ParseJsonText( text, tree ) );
        const CORE::CDataNode* document = FindNodeWithMember( tree, "when" );
        ASSERT_TRUE( GUCEF_NULL != document );
        CAnimationParameterBlock parameters = graph.GetParameters();
        CAnimationConditionSet conditions;
        ASSERT_TRUE( conditions.Deserialize( *document->FindChild( "when" ), parameters, problem ) );
        ASSERT_TRUE( 2 == conditions.GetGroupCount() && 1 == conditions.GetComparisonCount( 0 ) && 4 == conditions.GetComparisonCount( 1 ) );

        ASSERT_TRUE( -1 == conditions.Evaluate( parameters ) );
        ASSERT_TRUE( parameters.SetFloat( "speed", 0.5f ) );
        ASSERT_TRUE( 1 == conditions.Evaluate( parameters ) );
        ASSERT_TRUE( parameters.SetInt( "stance", 2 ) );
        ASSERT_TRUE( -1 == conditions.Evaluate( parameters ) );
        ASSERT_TRUE( parameters.SetInt( "stance", 1 ) && parameters.SetBool( "grounded", false ) );
        ASSERT_TRUE( -1 == conditions.Evaluate( parameters ) );
        ASSERT_TRUE( parameters.SetBool( "grounded", true ) && parameters.SetVector2( "direction", 0.3f, 0.0f ) );
        ASSERT_TRUE( -1 == conditions.Evaluate( parameters ) );

        // the trigger group comes first in order and its trigger is consumed
        ASSERT_TRUE( parameters.SetTrigger( "dodge" ) );
        const Int32 group = conditions.Evaluate( parameters );
        ASSERT_TRUE( 0 == group );
        conditions.ConsumeTriggers( parameters, group );
        ASSERT_FALSE( parameters.IsTriggerSet( parameters.GetParameterIndex( "dodge" ) ) );

        // round trip of the DataNode form
        CORE::CDataNode written( "when", GUCEF_DATATYPE_ARRAY );
        ASSERT_TRUE( conditions.Serialize( written, parameters ) );
        CAnimationConditionSet reread;
        ASSERT_TRUE( reread.Deserialize( written, parameters, problem ) );
        ASSERT_TRUE( 2 == reread.GetGroupCount() && 4 == reread.GetComparisonCount( 1 ) );
        ASSERT_TRUE( ANIMATIONCOMPARISON_NOT_EQUAL == reread.GetComparison( 1, 2 ).comparison && 2.0f == reread.GetComparison( 1, 2 ).value );

        // a number without a comparison, an unknown parameter
        ASSERT_FALSE( reread.Deserialize( *document->FindChild( "bad" ), parameters, problem ) );
        ASSERT_TRUE( Contains( problem, "when[0][0]" ) );
        ASSERT_FALSE( reread.Deserialize( *document->FindChild( "unknown" ), parameters, problem ) );
        ASSERT_TRUE( Contains( problem, "jump" ) );
        ASSERT_TRUE( 2 == reread.GetGroupCount() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Graph: The JSON form is read, finalised and written back unchanged" )
    try
    {
        ASSERT_TRUE( json );
        CAnimationGraphDefinition graph;
        CORE::CString problem;
        ASSERT_TRUE( ReadGraphText( FullGraph, graph, problem ) );
        ASSERT_TRUE( graph.IsFinalized() );
        ASSERT_TRUE( "humanoid" == graph.GetProfileId() );
        ASSERT_TRUE( 8 == graph.GetNodeCount() && 8 == graph.GetParameters().GetParameterCount() );
        ASSERT_TRUE( graph.GetParameters().GetParameterInfo( 7 ).worldSpace );
        ASSERT_TRUE( graph.FindNode( "layers" ) == static_cast< Int32 >( graph.GetRootIndex() ) );

        // inputs first, the root last
        const CAnimationGraphDefinition::TUInt32Vector& order = graph.GetEvaluationOrder();
        ASSERT_TRUE( 8 == order.size() && graph.GetRootIndex() == order.back() );
        for ( size_t i=0; i<order.size(); ++i )
        {
            const CAnimationGraphNodeDefinition& node = graph.GetNode( order[ i ] );
            for ( size_t k=0; k<node.inputs.size(); ++k )
            {
                bool before = false;
                for ( size_t j=0; j<i; ++j )
                    before = before || order[ j ] == node.inputs[ k ];
                ASSERT_TRUE( before );
            }
        }
        const CAnimationGraphNodeDefinition& layers = graph.GetNode( graph.GetRootIndex() );
        ASSERT_TRUE( 3 == layers.inputs.size() && graph.FindNode( "modes" ) == static_cast< Int32 >( layers.inputs[ 0 ] ) );
        ASSERT_TRUE( 1 == graph.GetSyncGroupCount() && "feet" == graph.GetSyncGroupName( 0 ) && 0 == graph.FindSyncGroup( "feet" ) );

        CORE::CString::StringSet paths;
        graph.GetClipPaths( paths );
        ASSERT_TRUE( FullClipCount == paths.size() );
        CORE::CString::StringSet missing;
        ASSERT_FALSE( graph.HasAllClips( &missing ) );
        ASSERT_TRUE( FullClipCount == missing.size() );

        // written and read again: the same text
        CORE::CString first;
        ASSERT_TRUE( WriteGraphText( graph, first ) );
        CAnimationGraphDefinition reread;
        ASSERT_TRUE( ReadGraphText( first.C_String(), reread, problem ) );
        CORE::CString second;
        ASSERT_TRUE( WriteGraphText( reread, second ) );
        ASSERT_TRUE( first == second );
        ASSERT_TRUE( reread.GetEvaluationOrder() == graph.GetEvaluationOrder() );

        // the codec registry selects the graph codec by content and by extension
        CAnimationCodecRegistry& registry = CAnimationGlobal::Instance()->GetCodecRegistry();
        CORE::CString typeName;
        ASSERT_TRUE( registry.TryGetTypeByHeader( first.C_String(), first.ByteSize() - 1, ANIMATIONDEFINITIONKIND_GRAPH, typeName ) );
        ASSERT_TRUE( "animgraph-json" == typeName );
        ASSERT_TRUE( registry.TryGetTypeByPath( "graphs/hero.animgraph.json", ANIMATIONDEFINITIONKIND_GRAPH, typeName ) && "animgraph-json" == typeName );
        CAnimationCodecRegistry::TCodecPtr codec = registry.CreateCodec( "animgraph-json" );
        ASSERT_TRUE( !codec.IsNULL() && codec->CanHandle( ANIMATIONDEFINITIONKIND_GRAPH ) );
        CORE::CDynamicBuffer buffer;
        buffer.CopyFrom( first.ByteSize() - 1, first.C_String() );
        CORE::CDynamicBufferAccess access( buffer );
        CAnimationGraphDefinition viaCodec;
        ASSERT_TRUE( codec->ReadGraph( access, viaCodec ) && 8 == viaCodec.GetNodeCount() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Graph: Invalid graphs are refused with the path of the node" )
    try
    {
        ASSERT_TRUE( json );
        struct SCase
        {
            const char* find;
            const char* replace;
            const char* expected;
        };
        static const SCase cases[] =
        {
            { "\"kind\": \"blend\"", "\"kind\": \"wobble\"", "nodes[2] 'mixed': unknown node kind \"wobble\"" },
            { "[ \"locomotion\", \"posture\" ]", "[ \"locomotion\", \"nothing\" ]", "nodes[2] 'mixed': the input \"nothing\" is not a node" },
            { "[ \"locomotion\", \"posture\" ]", "[ \"locomotion\" ]", "nodes[2] 'mixed': inputs: 1 input nodes, expected 2" },
            { "\"id\": \"still\"", "\"id\": \"posture\"", "nodes[3] 'posture': the id is used by nodes[1] too" },
            { "\"base\": \"modes\"", "\"base\": \"mixed\"", "the input \"mixed\" is the input of \"modes\" already" },
            { "\"root\": \"layers\"", "\"root\": \"nowhere\"", "root: no node has the id \"nowhere\"" },
            { "\"parameter\": \"mode\"", "\"parameter\": \"speed\"", "nodes[4] 'modes': parameter: \"speed\" is not an int or bool parameter" },
            { "\"alphaParam\": \"mix\"", "\"alphaParam\": \"fire\"", "nodes[2] 'mixed': alphaParam: the trigger \"fire\" is not a number" },
            { "\"restartOn\": \"fire\"", "\"restartOn\": \"mix\"", "nodes[5] 'shoot': restartOn: \"mix\" is not a trigger parameter" },
            { "\"parameterX\": \"direction.x\"", "\"parameterX\": \"direction.w\"", "nodes[0] 'locomotion': parameterX: unknown parameter \"direction.w\"" },
            { "{ \"clip\": \"clips/run\", \"at\": [ 0, 4.5 ] }", "{ \"clip\": \"clips/run\", \"at\": 4.5 }", "nodes[0] 'locomotion': samples[2]: \"at\" must be an array of two numbers" },
            { "\"mode\": \"additive\"", "\"mode\": \"subtract\"", "nodes[7] 'layers': layers[1]: mode: unknown mode \"subtract\"" },
            { "\"loop\": \"once\"", "\"loop\": \"twice\"", "nodes[5] 'shoot': loop: unknown mode \"twice\"" },
            { "\"curve\": \"EaseOutQuad\"", "\"curve\": \"Wobbly\"", "nodes[4] 'modes': curve: unknown easing \"Wobbly\"" },
            { "\"weightParam\": \"aim\" } ]", "\"weightParam\": \"aim\" } ], \"post\": [ \"lookAt\" ]", "nodes[7] 'layers': the input \"lookAt\" is not a node" },
            { "{ \"name\": \"aim\", \"type\": \"float\", \"default\": 1.0 }", "{ \"name\": \"aim\", \"type\": \"quaternion\" }", "parameters[5] 'aim': unknown type \"quaternion\"" }
        };
        for ( UInt32 c=0; c<sizeof( cases ) / sizeof( cases[ 0 ] ); ++c )
        {
            const CORE::CString text = CORE::CString( FullGraph ).ReplaceSubstr( cases[ c ].find, cases[ c ].replace );
            ASSERT_TRUE( text != CORE::CString( FullGraph ) );
            CAnimationGraphDefinition graph;
            CORE::CString problem;
            const bool read = ReadGraphText( text.C_String(), graph, problem );
            if ( read || !Contains( problem, cases[ c ].expected ) )
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "TestGraph: case " << c << " gave \"" << problem << "\"" );
            ASSERT_FALSE( read );
            ASSERT_TRUE( Contains( problem, cases[ c ].expected ) );
            ASSERT_FALSE( graph.IsFinalized() );
        }

        // a cycle built in code
        CAnimationGraphDefinition graph;
        CORE::CDataNode settings( "node", GUCEF_DATATYPE_OBJECT );
        CORE::CDataNode* inputs = settings.AddChild( CORE::CString( "inputs" ), GUCEF_DATATYPE_ARRAY );
        inputs->AddValueAsChild( CORE::CString( "b" ) );
        inputs->AddValueAsChild( CORE::CString( "c" ) );
        graph.AddNode( CAnimationGraphNodeDefinition( "a", "blend", settings ) );
        CORE::CDataNode settingsB( "node", GUCEF_DATATYPE_OBJECT );
        inputs = settingsB.AddChild( CORE::CString( "inputs" ), GUCEF_DATATYPE_ARRAY );
        inputs->AddValueAsChild( CORE::CString( "c" ) );
        inputs->AddValueAsChild( CORE::CString( "d" ) );
        graph.AddNode( CAnimationGraphNodeDefinition( "b", "blend", settingsB ) );
        CORE::CDataNode settingsC( "node", GUCEF_DATATYPE_OBJECT );
        settingsC.SetAttribute( "clip", CORE::CString( "x" ) );
        graph.AddNode( CAnimationGraphNodeDefinition( "c", "clip", settingsC ) );
        CORE::CDataNode settingsD( "node", GUCEF_DATATYPE_OBJECT );
        inputs = settingsD.AddChild( CORE::CString( "inputs" ), GUCEF_DATATYPE_ARRAY );
        inputs->AddValueAsChild( CORE::CString( "b" ) );
        inputs->AddValueAsChild( CORE::CString( "e" ) );
        graph.AddNode( CAnimationGraphNodeDefinition( "d", "blend", settingsD ) );
        graph.AddNode( CAnimationGraphNodeDefinition( "e", "clip", settingsC ) );
        graph.SetRootId( "a" );
        CORE::CString problem;
        ASSERT_FALSE( graph.Finalize( &problem ) );
        // 'c' is the input of both 'a' and 'b'
        ASSERT_TRUE( Contains( problem, "is the input of" ) );
        CAnimationGraphDefinition cyclic;
        CORE::CDataNode settingsA2( "node", GUCEF_DATATYPE_OBJECT );
        inputs = settingsA2.AddChild( CORE::CString( "inputs" ), GUCEF_DATATYPE_ARRAY );
        inputs->AddValueAsChild( CORE::CString( "b" ) );
        inputs->AddValueAsChild( CORE::CString( "c" ) );
        cyclic.AddNode( CAnimationGraphNodeDefinition( "a", "blend", settingsA2 ) );
        CORE::CDataNode settingsB2( "node", GUCEF_DATATYPE_OBJECT );
        inputs = settingsB2.AddChild( CORE::CString( "inputs" ), GUCEF_DATATYPE_ARRAY );
        inputs->AddValueAsChild( CORE::CString( "d" ) );
        inputs->AddValueAsChild( CORE::CString( "e" ) );
        cyclic.AddNode( CAnimationGraphNodeDefinition( "b", "blend", settingsB2 ) );
        cyclic.AddNode( CAnimationGraphNodeDefinition( "c", "clip", settingsC ) );
        CORE::CDataNode settingsD2( "node", GUCEF_DATATYPE_OBJECT );
        inputs = settingsD2.AddChild( CORE::CString( "inputs" ), GUCEF_DATATYPE_ARRAY );
        inputs->AddValueAsChild( CORE::CString( "a" ) );
        inputs->AddValueAsChild( CORE::CString( "f" ) );
        cyclic.AddNode( CAnimationGraphNodeDefinition( "d", "blend", settingsD2 ) );
        cyclic.AddNode( CAnimationGraphNodeDefinition( "e", "clip", settingsC ) );
        cyclic.AddNode( CAnimationGraphNodeDefinition( "f", "clip", settingsC ) );
        cyclic.SetRootId( "a" );
        ASSERT_FALSE( cyclic.Finalize( &problem ) );
        ASSERT_TRUE( Contains( problem, "nodes[3] 'd': the input \"a\" makes a cycle" ) );
        cyclic.SetRootId( "b" );
        ASSERT_FALSE( cyclic.Finalize( &problem ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    TAnimationClipPtr fullClips[ FullClipCount ];
    MakeFullClips( fullClips );

    GUCEF_TESTFW_TESTCASE( "Graph: Instances need every clip; blend, select and additive nodes give the expected poses" )
    try
    {
        ASSERT_TRUE( ready );
        static const char* const spineOnly[] = { "spine" };
        const TQuaternion tiltX = AxisAngle( AxisX, 0.6f );
        const TQuaternion tiltZ = AxisAngle( AxisZ, 0.4f );
        CORE::CString problem;

        // an instance of a graph without its clips fails
        CAnimationGraphInstance instance;
        CAnimationGraphDefinition* incomplete = GUCEF_NEW CAnimationGraphDefinition();
        const TAnimationGraphDefinitionPtr incompletePtr = Share( incomplete );
        ASSERT_TRUE( ReadGraphText( FullGraph, *incomplete, problem ) );
        ASSERT_FALSE( instance.Instantiate( incompletePtr, skeleton, TRigMappingPtr(), GUCEF_NULL, &problem ) );
        ASSERT_TRUE( Contains( problem, "is not loaded" ) );
        ASSERT_FALSE( instance.IsInstantiated() );

        static const char* const blendText =
            "{ \"format\": \"animgraph\", \"version\": 1, \"root\": \"top\",\n"
            "  \"parameters\": [ { \"name\": \"mix\", \"type\": \"float\" }, { \"name\": \"choice\", \"type\": \"int\" },\n"
            "                    { \"name\": \"aim\", \"type\": \"float\", \"default\": 0.5 } ],\n"
            "  \"nodes\": [ { \"id\": \"x\", \"kind\": \"clip\", \"clip\": \"tiltX\" }, { \"id\": \"z\", \"kind\": \"clip\", \"clip\": \"tiltZ\" },\n"
            "    { \"id\": \"x2\", \"kind\": \"clip\", \"clip\": \"tiltX\" }, { \"id\": \"z2\", \"kind\": \"clip\", \"clip\": \"tiltZ\" },\n"
            "    { \"id\": \"mixed\", \"kind\": \"blend\", \"inputs\": [ \"x\", \"z\" ], \"alphaParam\": \"mix\" },\n"
            "    { \"id\": \"chosen\", \"kind\": \"select\", \"inputs\": [ \"x2\", \"z2\" ], \"parameter\": \"choice\", \"duration\": 0.2 },\n"
            "    { \"id\": \"both\", \"kind\": \"blend\", \"inputs\": [ \"mixed\", \"chosen\" ], \"alpha\": 0.0 },\n"
            "    { \"id\": \"nod\", \"kind\": \"clip\", \"clip\": \"nod\" },\n"
            "    { \"id\": \"top\", \"kind\": \"additive\", \"base\": \"both\", \"additive\": \"nod\", \"weightParam\": \"aim\" } ] }\n";
        static const char* const blendPaths[] = { "tiltX", "tiltZ", "nod" };
        const TAnimationClipPtr blendClips[] = { ConstantClip( "tiltX", spineOnly, 1, tiltX ), ConstantClip( "tiltZ", spineOnly, 1, tiltZ ), fullClips[ 7 ] };
        TAnimationGraphDefinitionPtr graph = MakeGraph( blendText, blendPaths, blendClips, 3, problem );
        ASSERT_TRUE( !graph.IsNULL() );
        ASSERT_TRUE( instance.Instantiate( graph, skeleton, TRigMappingPtr(), GUCEF_NULL, &problem ) );
        ASSERT_TRUE( instance.IsInstantiated() );
        ASSERT_TRUE( 9 == instance.GetNodeCount() && GUCEF_NULL != instance.FindNode( "mixed" ) );
        ASSERT_TRUE( 2 == instance.GetPoseStack().GetCapacity() );

        CPose pose( skeleton->GetBoneCount() );
        CPose a( skeleton->GetBoneCount() );
        CPose b( skeleton->GetBoneCount() );
        a.SetRotation( spine, tiltX );
        b.SetRotation( spine, tiltZ );
        CAnimationParameterBlock& parameters = instance.GetParameters();
        const UInt32 mix = parameters.GetParameterIndex( "mix" );
        const UInt32 choice = parameters.GetParameterIndex( "choice" );
        const UInt32 aim = parameters.GetParameterIndex( "aim" );

        // blend by a parameter
        ASSERT_TRUE( parameters.SetFloat( mix, 0.25f ) );
        instance.Update( 0.4f );
        ASSERT_TRUE( instance.Evaluate( pose ) );
        CPose expected( skeleton->GetBoneCount() );
        ASSERT_TRUE( CPoseBlender::Blend( a, b, 0.25f, expected ) );
        ASSERT_TRUE( RotationsClose( pose.GetRotation( spine ), expected.GetRotation( spine ) ) );
        // the additive nod at half weight: half of its 0.2 rad at 0.4 s
        ASSERT_TRUE( RotationsClose( pose.GetRotation( head ), AxisAngle( AxisX, 0.1f ) ) );
        ASSERT_TRUE( 0 == instance.GetPoseStack().GetDepth() && 0 == instance.GetPoseStack().GetOverflowCount() );

        // the ends of the blend are exact; the additive at weight 0 leaves the base
        ASSERT_TRUE( parameters.SetFloat( mix, 0.0f ) && parameters.SetFloat( aim, 0.0f ) );
        instance.Update( 0.1f );
        ASSERT_TRUE( instance.Evaluate( pose ) );
        ASSERT_TRUE( RotationsClose( pose.GetRotation( spine ), tiltX, 1.0e-7f ) );
        ASSERT_TRUE( RotationsClose( pose.GetRotation( head ), TQuaternion(), 1.0e-7f ) );
        ASSERT_TRUE( parameters.SetFloat( mix, 1.0f ) );
        instance.Update( 0.1f );
        ASSERT_TRUE( instance.Evaluate( pose ) );
        ASSERT_TRUE( RotationsClose( pose.GetRotation( spine ), tiltZ, 1.0e-7f ) );

        // the select node, in the second input of a blend: make it the whole pose
        static const char* const selectText =
            "{ \"format\": \"animgraph\", \"version\": 1, \"root\": \"chosen\",\n"
            "  \"parameters\": [ { \"name\": \"choice\", \"type\": \"bool\" } ],\n"
            "  \"nodes\": [ { \"id\": \"x\", \"kind\": \"clip\", \"clip\": \"tiltX\" }, { \"id\": \"z\", \"kind\": \"clip\", \"clip\": \"tiltZ\" },\n"
            "    { \"id\": \"chosen\", \"kind\": \"select\", \"inputs\": [ \"x\", \"z\" ], \"parameter\": \"choice\", \"duration\": 0.2 } ] }\n";
        TAnimationGraphDefinitionPtr selectGraph = MakeGraph( selectText, blendPaths, blendClips, 2, problem );
        CAnimationGraphInstance selecting;
        ASSERT_TRUE( selecting.Instantiate( selectGraph, skeleton, TRigMappingPtr(), GUCEF_NULL, &problem ) );
        CSelectNode* select = static_cast< CSelectNode* >( selecting.FindNode( "chosen" ) );
        selecting.Update( 0.05f );
        ASSERT_TRUE( selecting.Evaluate( pose ) && RotationsClose( pose.GetRotation( spine ), tiltX, 1.0e-7f ) );
        ASSERT_TRUE( selecting.GetParameters().SetBool( "choice", true ) );
        selecting.Update( 0.1f );
        ASSERT_TRUE( 1 == select->GetCurrentInput() && 0 == select->GetPreviousInput() && fabsf( select->GetBlend() - 0.5f ) < 1.0e-5f );
        ASSERT_TRUE( selecting.Evaluate( pose ) );
        ASSERT_TRUE( CPoseBlender::Blend( a, b, 0.5f, expected ) );
        ASSERT_TRUE( RotationsClose( pose.GetRotation( spine ), expected.GetRotation( spine ) ) );
        selecting.Update( 0.1f );
        ASSERT_TRUE( -1 == select->GetPreviousInput() && 1.0f == select->GetBlend() );
        ASSERT_TRUE( selecting.Evaluate( pose ) && RotationsClose( pose.GetRotation( spine ), tiltZ, 1.0e-7f ) );
        ASSERT_TRUE( 1 == selecting.GetPoseStack().GetCapacity() );

        // poses of another size are refused
        CPose wrong( skeleton->GetBoneCount() + 1 );
        ASSERT_FALSE( selecting.Evaluate( wrong ) );
        (void) choice;
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Graph: Layers override through masks and add deltas; shared sync groups keep clip nodes in step" )
    try
    {
        ASSERT_TRUE( ready );
        static const char* const both[] = { "spine", "head" };
        static const char* const spineOnly[] = { "spine" };
        const TQuaternion tiltX = AxisAngle( AxisX, 0.6f );
        const TQuaternion tiltZ = AxisAngle( AxisZ, 0.4f );
        static const char* const layerText =
            "{ \"format\": \"animgraph\", \"version\": 1, \"root\": \"layers\",\n"
            "  \"parameters\": [ { \"name\": \"upper\", \"type\": \"float\", \"default\": 1.0 } ],\n"
            "  \"nodes\": [ { \"id\": \"base\", \"kind\": \"clip\", \"clip\": \"tiltX\" }, { \"id\": \"top\", \"kind\": \"clip\", \"clip\": \"tiltZ\" },\n"
            "    { \"id\": \"nod\", \"kind\": \"clip\", \"clip\": \"nod\" },\n"
            "    { \"id\": \"layers\", \"kind\": \"layer\", \"base\": \"base\",\n"
            "      \"layers\": [ { \"input\": \"top\", \"mask\": { \"include\": [ { \"bone\": \"head\", \"subtree\": true } ] }, \"weightParam\": \"upper\" },\n"
            "                    { \"input\": \"nod\", \"mode\": \"additive\", \"weight\": 1.0 } ], \"post\": [] } ] }\n";
        static const char* const paths[] = { "tiltX", "tiltZ", "nod" };
        const TAnimationClipPtr clips[] = { ConstantClip( "tiltX", spineOnly, 1, tiltX ), ConstantClip( "tiltZ", both, 2, tiltZ ), fullClips[ 7 ] };
        CORE::CString problem;
        TAnimationGraphDefinitionPtr graph = MakeGraph( layerText, paths, clips, 3, problem );
        ASSERT_TRUE( !graph.IsNULL() );
        CAnimationGraphInstance instance;
        ASSERT_TRUE( instance.Instantiate( graph, skeleton, TRigMappingPtr(), GUCEF_NULL, &problem ) );
        CPose pose( skeleton->GetBoneCount() );
        instance.Update( 0.5f );
        ASSERT_TRUE( instance.Evaluate( pose ) );
        // the spine keeps the base, the head takes the layer and then the nod of 0.25 rad on top
        ASSERT_TRUE( RotationsClose( pose.GetRotation( spine ), tiltX ) );
        ASSERT_TRUE( RotationsClose( pose.GetRotation( head ), AxisAngle( AxisX, 0.25f ) * tiltZ ) );
        ASSERT_TRUE( instance.GetParameters().SetFloat( "upper", 0.0f ) );
        instance.Update( 0.3f );
        ASSERT_TRUE( instance.Evaluate( pose ) );
        ASSERT_TRUE( RotationsClose( pose.GetRotation( head ), AxisAngle( AxisX, 0.4f ) ) );

        // a profile mask needs the rig mapping
        const CORE::CString named = CORE::CString( layerText ).ReplaceSubstr( "{ \"include\": [ { \"bone\": \"head\", \"subtree\": true } ] }", "\"upper-body\"" );
        TAnimationGraphDefinitionPtr namedGraph = MakeGraph( named.C_String(), paths, clips, 3, problem );
        ASSERT_TRUE( !namedGraph.IsNULL() );
        CAnimationGraphInstance unmapped;
        ASSERT_FALSE( unmapped.Instantiate( namedGraph, skeleton, TRigMappingPtr(), GUCEF_NULL, &problem ) );
        ASSERT_TRUE( Contains( problem, "nodes[3] 'layers': layers[0]: mask: the profile mask \"upper-body\" needs the rig mapping" ) );

        // two clip nodes of different lengths in one sync group
        static const char* const syncText =
            "{ \"format\": \"animgraph\", \"version\": 1, \"root\": \"mixed\",\n"
            "  \"parameters\": [ { \"name\": \"mix\", \"type\": \"float\", \"default\": 0.7 } ],\n"
            "  \"nodes\": [ { \"id\": \"walk\", \"kind\": \"clip\", \"clip\": \"walk\", \"sync\": \"feet\" },\n"
            "    { \"id\": \"run\", \"kind\": \"clip\", \"clip\": \"run\", \"sync\": \"feet\", \"speed\": 1.3 },\n"
            "    { \"id\": \"mixed\", \"kind\": \"blend\", \"inputs\": [ \"walk\", \"run\" ], \"alphaParam\": \"mix\" } ] }\n";
        static const char* const syncPaths[] = { "walk", "run" };
        const TAnimationClipPtr syncClips[] = { fullClips[ 1 ], fullClips[ 2 ] };
        TAnimationGraphDefinitionPtr syncGraph = MakeGraph( syncText, syncPaths, syncClips, 2, problem );
        ASSERT_TRUE( !syncGraph.IsNULL() );
        CAnimationGraphInstance synced;
        ASSERT_TRUE( synced.Instantiate( syncGraph, skeleton, TRigMappingPtr(), GUCEF_NULL, &problem ) );
        CClipNode* walk = static_cast< CClipNode* >( synced.FindNode( "walk" ) );
        CClipNode* run = static_cast< CClipNode* >( synced.FindNode( "run" ) );
        for ( UInt32 i=0; i<300; ++i )
        {
            synced.GetParameters().SetFloat( "mix", 0.5f + 0.4f * sinf( 0.03f * static_cast< Float32 >( i ) ) );
            synced.Update( 0.021f );
            ASSERT_TRUE( synced.Evaluate( pose ) );
            UInt32 walkFrom = 0, walkTo = 0, runFrom = 0, runTo = 0;
            Float64 walkPhase = 0.0, runPhase = 0.0;
            ASSERT_TRUE( CAnimationSyncGroup::GetMarkerPhase( walk->GetPlayer(), walk->GetPlayer().GetTime(), walkFrom, walkTo, walkPhase ) );
            ASSERT_TRUE( CAnimationSyncGroup::GetMarkerPhase( run->GetPlayer(), run->GetPlayer().GetTime(), runFrom, runTo, runPhase ) );
            if ( walkFrom == runFrom )
                ASSERT_TRUE( fabs( walkPhase - runPhase ) < 1.0e-3 );
            else
                ASSERT_TRUE( ( walkPhase < 1.0e-3 || walkPhase > 1.0 - 1.0e-3 ) && ( runPhase < 1.0e-3 || runPhase > 1.0 - 1.0e-3 ) );
        }
        // the run leads when it weighs most and plays at its own speed then
        ASSERT_TRUE( 1.3f == run->GetPlayer().GetSpeed() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Graph: Events and clip ends reach observers only through DispatchEvents, in order; triggers restart clips" )
    try
    {
        ASSERT_TRUE( ready );
        static const STestEvent steps[] = { { 0.1f, "footL", "left" }, { 0.3f, "footR", GUCEF_NULL } };
        static const char* const eventText =
            "{ \"format\": \"animgraph\", \"version\": 1, \"root\": \"step\",\n"
            "  \"parameters\": [ { \"name\": \"again\", \"type\": \"trigger\" } ],\n"
            "  \"nodes\": [ { \"id\": \"step\", \"kind\": \"clip\", \"clip\": \"step\", \"loop\": \"once\", \"restartOn\": \"again\", \"eventWeight\": 0.0 } ] }\n";
        static const char* const paths[] = { "step" };
        const TAnimationClipPtr clips[] = { RampClip( "step", "spine", AxisX, 1.0f, 0.5f, false, steps, 2 ) };
        CORE::CString problem;
        TAnimationGraphDefinitionPtr graph = MakeGraph( eventText, paths, clips, 1, problem );
        ASSERT_TRUE( !graph.IsNULL() );
        CAnimationGraphInstance instance;
        ASSERT_TRUE( instance.Instantiate( graph, skeleton, TRigMappingPtr(), GUCEF_NULL, &problem ) );
        CGraphEventRecorder recorder;
        recorder.Attach( instance );

        instance.Update( 0.2f );
        ASSERT_TRUE( 1 == instance.GetEventBuffer().GetCount() && 1 == instance.GetPendingEventCount() );
        ASSERT_TRUE( 0 == recorder.notifies );
        ASSERT_TRUE( instance.DispatchEvents() );
        ASSERT_TRUE( 1 == recorder.notifies && 0 == instance.GetPendingEventCount() );
        ASSERT_TRUE( instance.DispatchEvents() );
        ASSERT_TRUE( 1 == recorder.notifies );

        // the second step and the end of the clip in one update: the step first
        instance.Update( 0.4f );
        ASSERT_TRUE( 0 == recorder.clipEnds );
        ASSERT_TRUE( instance.DispatchEvents() );
        ASSERT_TRUE( 2 == recorder.notifies && 1 == recorder.clipEnds );
        instance.Update( 0.1f );
        ASSERT_TRUE( instance.DispatchEvents() );
        ASSERT_TRUE( 1 == recorder.clipEnds );

        // the trigger restarts the clip, which ends once more; an update without dispatch drops its events
        ASSERT_TRUE( instance.GetParameters().SetTrigger( "again" ) );
        instance.Update( 0.15f );
        ASSERT_FALSE( instance.GetParameters().IsTriggerSet( instance.GetParameters().GetParameterIndex( "again" ) ) );
        instance.Update( 0.5f );
        ASSERT_TRUE( instance.DispatchEvents() );
        ASSERT_TRUE( 2 == recorder.clipEnds );

        static const char* const order[] = { "footL@step/left", "footR@step/", "ended@step", "footR@step/", "ended@step" };
        ASSERT_TRUE( 5 == recorder.sequence.size() );
        for ( UInt32 i=0; i<recorder.sequence.size() && i<5; ++i )
            ASSERT_TRUE( recorder.sequence[ i ] == order[ i ] );

        // the data of an event survives as a clone
        instance.GetParameters().SetTrigger( "again" );
        instance.Update( 0.2f );
        CAnimationGraphEventData data;
        data.SetNotify( 7, &CORE::CString::Empty, 1, 2.0f, GUCEF_NULL, 0, &graph->GetNode( 0 ).id, 0.5f, 0.1f );
        CORE::CICloneable* clone = data.Clone();
        ASSERT_TRUE( "step" == static_cast< CAnimationGraphEventData* >( clone )->GetSourceNodeId() );
        GUCEF_DELETE clone;
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Graph: LoadGraph reads the graph and its clips through the VFS" )
    try
    {
        ASSERT_TRUE( ready );
        CORE::CString directory = CORE::RelativePath( "$CURWORKDIR$" );
        CORE::AppendToPath( directory, "gucefANIMATION_TestApp_Graphs" );
        CORE::CreateDirs( directory );
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        ASSERT_TRUE( vfs.AddRoot( directory, "graphtest", true, false, "graphtest" ) );

        CAnimationCodecRegistry::TCodecPtr clipCodec = CAnimationGlobal::Instance()->GetCodecRegistry().CreateCodec( "gucanim" );
        ASSERT_TRUE( !clipCodec.IsNULL() );
        CORE::CString text( FullGraph );
        for ( UInt32 c=0; c<FullClipCount; ++c )
        {
            const CORE::CString path = CORE::CString( "graphtest/" ) + CORE::CString( FullClipPaths[ c ] ).ReplaceSubstr( "clips/", "" ) + ".gucanim";
            text = text.ReplaceSubstr( CORE::CString( "\"" ) + FullClipPaths[ c ] + "\"", "\"" + path + "\"" );
            CORE::CDynamicBuffer data;
            {
                CORE::CDynamicBufferAccess access( &data, false );
                ASSERT_TRUE( clipCodec->WriteClip( *fullClips[ c ], access ) );
            }
            ASSERT_TRUE( vfs.StoreAsFile( path, data, 0, true ) );
        }
        CORE::CDynamicBuffer graphData;
        graphData.CopyFrom( text.ByteSize() - 1, text.C_String() );
        ASSERT_TRUE( vfs.StoreAsFile( "graphtest/hero.animgraph.json", graphData, 0, true ) );
        const CORE::CString broken = text.ReplaceSubstr( "graphtest/nod.gucanim", "graphtest/missing.gucanim" );
        CORE::CDynamicBuffer brokenData;
        brokenData.CopyFrom( broken.ByteSize() - 1, broken.C_String() );
        ASSERT_TRUE( vfs.StoreAsFile( "graphtest/broken.animgraph.json", brokenData, 0, true ) );

        CAnimationResourceLoader loader;
        TAnimationGraphDefinitionPtr graph;
        CORE::CString reason;
        ASSERT_TRUE( loader.LoadGraph( "graphtest/hero.animgraph.json", graph, &reason ) );
        ASSERT_TRUE( !graph.IsNULL() && graph->HasAllClips() );
        CAnimationGraphInstance instance;
        ASSERT_TRUE( instance.Instantiate( graph, skeleton, TRigMappingPtr(), GUCEF_NULL, &reason ) );
        CPose pose( skeleton->GetBoneCount() );
        instance.Update( 0.1f );
        ASSERT_TRUE( instance.Evaluate( pose ) );

        // a missing clip fails the load
        TAnimationGraphDefinitionPtr untouched;
        ASSERT_FALSE( loader.LoadGraph( "graphtest/broken.animgraph.json", untouched, &reason ) );
        ASSERT_TRUE( untouched.IsNULL() && Contains( reason, "missing" ) );
        ASSERT_TRUE( vfs.UnmountArchiveByName( "graphtest" ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Graph: Update, Evaluate and DispatchEvents of instances allocate nothing once warm" )
    try
    {
        ASSERT_TRUE( ready );
        CORE::CString problem;
        TAnimationGraphDefinitionPtr graph = MakeGraph( FullGraph, FullClipPaths, fullClips, FullClipCount, problem );
        ASSERT_TRUE( !graph.IsNULL() );
        static const UInt32 InstanceCount = 10;
        CAnimationGraphInstance instances[ InstanceCount ];
        CGraphEventRecorder recorder;
        recorder.record = false;
        CAnimationBindingCache bindings( CAnimationGlobal::Instance()->GetRigProfileRegistry() );
        for ( UInt32 n=0; n<InstanceCount; ++n )
        {
            ASSERT_TRUE( instances[ n ].Instantiate( graph, skeleton, TRigMappingPtr(), &bindings, &problem ) );
            recorder.Attach( instances[ n ] );
        }
        // the clips are bound once and shared by every instance
        ASSERT_TRUE( FullClipCount == bindings.GetClipBindingCount() );

        CPose pose( skeleton->GetBoneCount() );
        bool ok = true;
        UInt32 allocations = 0;
        for ( UInt32 pass=0; pass<2; ++pass )
        {
            if ( 1 == pass )
                StartCountingAllocations();
            for ( UInt32 i=0; i<1000; ++i )
            {
                const Float32 t = static_cast< Float32 >( i ) * 0.01f;
                for ( UInt32 n=0; n<InstanceCount; ++n )
                {
                    CAnimationGraphInstance& instance = instances[ n ];
                    CAnimationParameterBlock& parameters = instance.GetParameters();
                    parameters.SetFloat( 0, 2.25f + 2.25f * sinf( t + static_cast< Float32 >( n ) ) );
                    parameters.SetVector2( 1, cosf( 0.7f * t ), 0.0f );
                    parameters.SetInt( 3, ( i / 100 + n ) % 2 );
                    parameters.SetFloat( 4, 0.5f + 0.5f * sinf( 1.3f * t ) );
                    if ( 0 == ( i + n ) % 50 )
                        parameters.SetTrigger( 6 );
                    instance.Update( 0.0167f );
                    ok = ok && instance.Evaluate( pose );
                    ok = ok && instance.DispatchEvents();
                }
            }
            if ( 1 == pass )
                allocations = StopCountingAllocations();
        }
        ASSERT_TRUE( ok );
        ASSERT_TRUE( recorder.notifies > 0 && recorder.clipEnds > 0 );
        for ( UInt32 n=0; n<InstanceCount; ++n )
            ASSERT_TRUE( 0 == instances[ n ].GetPoseStack().GetOverflowCount() && 0 == instances[ n ].GetEventBuffer().GetTotalOverflowCount() );
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "TestGraph: allocations of " << InstanceCount << " instances over 1000 warm updates with evaluation and dispatch: " <<
                   allocations << " (" << recorder.notifies << " notify events, " << recorder.clipEnds << " clip ends)" );
        ASSERT_TRUE( 0 == allocations );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Graph: State machines are validated with the path of the node; plugins register node kinds" )
    try
    {
        ASSERT_TRUE( ready );
        static const char* const machine =
            "{ \"format\": \"animgraph\", \"version\": 1, \"root\": \"sm\",\n"
            "  \"parameters\": [ { \"name\": \"go\", \"type\": \"trigger\" }, { \"name\": \"speed\", \"type\": \"float\" } ],\n"
            "  \"nodes\": [ { \"id\": \"a\", \"kind\": \"clip\", \"clip\": \"a\" }, { \"id\": \"b\", \"kind\": \"clip\", \"clip\": \"b\" },\n"
            "    { \"id\": \"sm\", \"kind\": \"stateMachine\", \"states\": [ { \"id\": \"A\", \"node\": \"a\" }, { \"id\": \"B\", \"node\": \"b\" } ],\n"
            "      \"transitions\": [ TRANSITIONS ] } ] }\n";
        struct SCase { const char* from; const char* to; const char* expected; };
        static const SCase cases[] = {
            { "TRANSITIONS", "{ \"from\": \"A\", \"to\": \"C\", \"when\": [ [ { \"param\": \"go\" } ] ] }", "nodes[2] 'sm': transitions[0]: to: \"C\" is not a state" },
            { "TRANSITIONS", "{ \"from\": \"A\", \"to\": \"B\" }", "nodes[2] 'sm': transitions[0]: a transition needs \"when\", \"exitTime\" or both" },
            { "TRANSITIONS", "{ \"from\": \"A\", \"to\": \"B\", \"exitTime\": 0.5, \"interruption\": \"sometimes\" }", "transitions[0]: interruption: \"sometimes\" is not" },
            { "TRANSITIONS", "{ \"from\": \"B\", \"to\": \"A\", \"exitTime\": 1 }, { \"from\": \"A\", \"to\": \"B\", \"when\": [ [ { \"param\": \"nope\" } ] ] }", "transitions[1]: when[0][0]: unknown parameter \"nope\"" },
            { "TRANSITIONS", "{ \"from\": \"X\", \"to\": \"B\", \"exitTime\": 1 }", "transitions[0]: from: \"X\" is not a state or \"any\"" },
            { "TRANSITIONS", "{ \"from\": \"A\", \"to\": \"B\", \"exitTime\": 0.5, \"curve\": \"Wobble\" }", "transitions[0]: curve: unknown easing \"Wobble\"" },
            { "{ \"id\": \"B\", \"node\": \"b\" }", "{ \"id\": \"A\", \"node\": \"b\" }", "nodes[2] 'sm': states[1]: id: the state \"A\" is defined already" },
            { "{ \"id\": \"B\", \"node\": \"b\" }", "{ \"id\": \"B\", \"node\": \"a\" }", "the input \"a\" is the input of \"sm\" already" },
            { "\"kind\": \"stateMachine\",", "\"kind\": \"stateMachine\", \"stackCapacity\": 0,", "stackCapacity: not a whole number from 1 to 64" },
            { "\"kind\": \"stateMachine\",", "\"kind\": \"stateMachine\", \"entry\": \"Z\",", "entry: \"Z\" is not a state" },
            { "\"states\": [ { \"id\": \"A\", \"node\": \"a\" }, { \"id\": \"B\", \"node\": \"b\" } ]", "\"states\": []", "states: at least one state is required" } };
        for ( UInt32 c=0; c<sizeof( cases ) / sizeof( cases[ 0 ] ); ++c )
        {
            CORE::CString text = CORE::CString( machine ).ReplaceSubstr( cases[ c ].from, cases[ c ].to );
            text = text.ReplaceSubstr( "TRANSITIONS", "{ \"from\": \"A\", \"to\": \"B\", \"exitTime\": 0.5 }" );
            CAnimationGraphDefinition graph;
            CORE::CString problem;
            const bool read = ReadGraphText( text.C_String(), graph, problem );
            if ( read || !Contains( problem, cases[ c ].expected ) )
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "TestGraph: state machine case " << c << " gave: " << problem );
            ASSERT_FALSE( read );
            ASSERT_TRUE( Contains( problem, cases[ c ].expected ) );
        }
        // a valid machine: candidates by priority, then by place; any-state transitions are candidates of every state
        {
            const CORE::CString text = CORE::CString( machine ).ReplaceSubstr( "TRANSITIONS",
                "{ \"from\": \"A\", \"to\": \"B\", \"exitTime\": 0.5 }, { \"from\": \"any\", \"to\": \"A\", \"when\": [ [ { \"param\": \"go\" } ] ], \"priority\": -1 },"
                " { \"from\": \"A\", \"to\": \"B\", \"when\": [ [ { \"param\": \"speed\", \"op\": \">\", \"value\": 1 } ] ] }" );
            CAnimationGraphDefinition graph;
            CORE::CString problem;
            ASSERT_TRUE( ReadGraphText( text.C_String(), graph, problem ) );
            CAnimationStateMachineDefinition stateMachine;
            ASSERT_TRUE( stateMachine.Read( graph.GetNode( 2 ), graph.GetParameters(), problem ) );
            const UInt32* candidates = GUCEF_NULL;
            UInt32 count = 0;
            stateMachine.GetCandidates( 0, candidates, count );
            ASSERT_TRUE( 3 == count && 1 == candidates[ 0 ] && 0 == candidates[ 1 ] && 2 == candidates[ 2 ] );
            stateMachine.GetCandidates( 1, candidates, count );
            ASSERT_TRUE( 1 == count && 1 == candidates[ 0 ] );
            ASSERT_TRUE( 4 == stateMachine.GetStackCapacity() && 0 == stateMachine.GetEntryState() );
            ASSERT_TRUE( stateMachine.IsReachable( 1 ) );
            ASSERT_TRUE( ANIMATIONTRANSITIONINTERRUPTION_NONE == stateMachine.GetTransition( 0 ).interruption );
        }

        // the registry: the built-in kinds, a kind of a plugin, and its removal
        CAnimationGraphNodeRegistry& registry = CAnimationGlobal::Instance()->GetGraphNodeRegistry();
        CORE::CString::StringSet kinds;
        registry.ObtainKindNames( kinds );
        static const char* const builtIn[] = { "clip", "blendSpace1D", "blendSpace2D", "blend", "select", "additive", "layer", "stateMachine", "subGraph", "externalPose" };
        for ( UInt32 k=0; k<10; ++k )
            ASSERT_TRUE( kinds.end() != kinds.find( builtIn[ k ] ) );
        static const char* const pluginText =
            "{ \"format\": \"animgraph\", \"version\": 1, \"root\": \"turn\",\n"
            "  \"nodes\": [ { \"id\": \"turn\", \"kind\": \"testTurn\", \"angle\": 0.3 } ] }\n";
        CORE::CString problem;
        CAnimationGraphDefinition unknown;
        ASSERT_FALSE( ReadGraphText( pluginText, unknown, problem ) );
        ASSERT_TRUE( Contains( problem, "nodes[0] 'turn': unknown node kind \"testTurn\"" ) );
        CORE::CTFactory< CIAnimationGraphNode, CTestTurnNode, MT::CMutex > turnFactory;
        ASSERT_TRUE( registry.RegisterNodeKind( "testTurn", turnFactory ) );
        ASSERT_TRUE( registry.IsRegistered( "testTurn" ) );
        {
            CAnimationGraphDefinition invalid;
            ASSERT_FALSE( ReadGraphText( CORE::CString( pluginText ).ReplaceSubstr( "\"angle\": 0.3", "\"angel\": 0.3" ).C_String(), invalid, problem ) );
            ASSERT_TRUE( Contains( problem, "nodes[0] 'turn': angle: a number is required" ) );
            TAnimationGraphDefinitionPtr graph = MakeGraph( pluginText, GUCEF_NULL, GUCEF_NULL, 0, problem );
            ASSERT_TRUE( !graph.IsNULL() );
            CAnimationGraphInstance instance;
            ASSERT_TRUE( instance.Instantiate( graph, skeleton, TRigMappingPtr(), GUCEF_NULL, &problem ) );
            CPose pose( skeleton->GetBoneCount() );
            instance.Update( 0.1f );
            ASSERT_TRUE( instance.Evaluate( pose ) );
            ASSERT_TRUE( RotationsClose( pose.GetRotation( head ), AxisAngle( AxisX, 0.3f ) ) );
        }
        registry.UnregisterNodeKind( "testTurn" );
        ASSERT_FALSE( registry.IsRegistered( "testTurn" ) );
        ASSERT_FALSE( ReadGraphText( pluginText, unknown, problem ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Graph: Transitions fire on conditions, triggers and exit times in priority order and blend over their duration" )
    try
    {
        ASSERT_TRUE( ready );
        static const char* const spineOnly[] = { "spine" };
        static const char* const text =
            "{ \"format\": \"animgraph\", \"version\": 1, \"root\": \"sm\",\n"
            "  \"parameters\": [ { \"name\": \"go\", \"type\": \"trigger\" }, { \"name\": \"speed\", \"type\": \"float\" } ],\n"
            "  \"nodes\": [ { \"id\": \"a\", \"kind\": \"clip\", \"clip\": \"a\" }, { \"id\": \"b\", \"kind\": \"clip\", \"clip\": \"b\" },\n"
            "    { \"id\": \"c\", \"kind\": \"clip\", \"clip\": \"c\", \"loop\": \"once\" },\n"
            "    { \"id\": \"sm\", \"kind\": \"stateMachine\", \"entry\": \"A\",\n"
            "      \"states\": [ { \"id\": \"A\", \"node\": \"a\" }, { \"id\": \"B\", \"node\": \"b\" }, { \"id\": \"C\", \"node\": \"c\" } ],\n"
            "      \"transitions\": [\n"
            "        { \"from\": \"A\", \"to\": \"B\", \"when\": [ [ { \"param\": \"speed\", \"op\": \">\", \"value\": 1 } ] ], \"duration\": 0.2 },\n"
            "        { \"from\": \"B\", \"to\": \"A\", \"when\": [ [ { \"param\": \"speed\", \"op\": \"<\", \"value\": 0.5 } ] ] },\n"
            "        { \"from\": \"any\", \"to\": \"C\", \"when\": [ [ { \"param\": \"go\" } ] ], \"duration\": 0.1, \"priority\": -1 },\n"
            "        { \"from\": \"C\", \"to\": \"A\", \"exitTime\": 1.0, \"duration\": 0.1 },\n"
            "        { \"from\": \"A\", \"to\": \"C\", \"when\": [ [ { \"param\": \"speed\", \"op\": \">\", \"value\": 1 } ] ], \"priority\": 5 } ] } ] }\n";
        static const char* const paths[] = { "a", "b", "c" };
        const TQuaternion qa = AxisAngle( AxisX, 0.4f );
        const TQuaternion qb = AxisAngle( AxisX, 1.2f );
        const TAnimationClipPtr clips[] = { ConstantClip( "a", spineOnly, 1, qa ), ConstantClip( "b", spineOnly, 1, qb ),
                                            RampClip( "c", "spine", AxisZ, 1.0f, 0.5f, false ) };
        CORE::CString problem;
        TAnimationGraphDefinitionPtr graph = MakeGraph( text, paths, clips, 3, problem );
        ASSERT_TRUE( !graph.IsNULL() );
        CAnimationGraphInstance instance;
        ASSERT_TRUE( instance.Instantiate( graph, skeleton, TRigMappingPtr(), GUCEF_NULL, &problem ) );
        CGraphEventRecorder recorder;
        recorder.AttachStates( instance );
        CStateMachineNode* machine = StateMachineOf( instance, "sm" );
        ASSERT_TRUE( GUCEF_NULL != machine );
        CAnimationParameterBlock& parameters = instance.GetParameters();
        const UInt32 speed = parameters.GetParameterIndex( "speed" );
        const UInt32 go = parameters.GetParameterIndex( "go" );
        CPose pose( skeleton->GetBoneCount() );

        instance.Update( 0.1f );
        ASSERT_TRUE( instance.Evaluate( pose ) && RotationsClose( pose.GetRotation( spine ), qa ) );
        ASSERT_TRUE( instance.DispatchEvents() );
        ASSERT_TRUE( 1 == recorder.sequence.size() && recorder.Has( "enter:sm/A" ) );

        // A to B over 0.2 s, linear: halfway after 0.1 s; A>C of priority 5 holds as well but comes later
        parameters.SetFloat( speed, 2.0f );
        instance.Update( 0.1f );
        ASSERT_TRUE( 1 == machine->GetCurrentState() && 1 == machine->GetRunningTransitionCount() );
        ASSERT_TRUE( instance.DispatchEvents() );
        instance.Update( 0.1f );
        ASSERT_TRUE( fabsf( machine->GetStateWeight( 1 ) - 0.5f ) < 1.0e-4f && fabsf( machine->GetStateWeight( 0 ) - 0.5f ) < 1.0e-4f );
        ASSERT_TRUE( instance.Evaluate( pose ) && fabsf( AngleAboutX( pose.GetRotation( spine ) ) - 0.8f ) < 1.0e-3f );
        ASSERT_TRUE( instance.DispatchEvents() );
        instance.Update( 0.1f );
        ASSERT_TRUE( 0 == machine->GetRunningTransitionCount() && 1.0f == machine->GetStateWeight( 1 ) && 0.0f == machine->GetStateWeight( 0 ) );
        ASSERT_TRUE( instance.Evaluate( pose ) && RotationsClose( pose.GetRotation( spine ), qb ) );
        ASSERT_TRUE( instance.DispatchEvents() );
        ASSERT_TRUE( recorder.Find( "start:sm/A>B" ) >= 0 && recorder.Find( "start:sm/A>B" ) < recorder.Find( "enter:sm/B" ) );
        ASSERT_TRUE( recorder.Find( "end:sm/A>B" ) < recorder.Find( "exit:sm/A" ) && recorder.Find( "enter:sm/B" ) < recorder.Find( "end:sm/A>B" ) );

        // a cut back: duration 0
        parameters.SetFloat( speed, 0.2f );
        instance.Update( 0.05f );
        ASSERT_TRUE( 0 == machine->GetCurrentState() && 0 == machine->GetRunningTransitionCount() );
        ASSERT_TRUE( instance.Evaluate( pose ) && RotationsClose( pose.GetRotation( spine ), qa ) );

        // the trigger: the any-state transition of priority -1 wins over A>B, which holds too, and consumes it
        parameters.SetFloat( speed, 2.0f );
        parameters.SetTrigger( go );
        recorder.sequence.clear();
        instance.Update( 0.05f );
        ASSERT_TRUE( 2 == machine->GetCurrentState() );
        ASSERT_FALSE( parameters.IsTriggerSet( go ) );
        ASSERT_TRUE( instance.DispatchEvents() );
        ASSERT_TRUE( recorder.Has( "start:sm/A>C" ) && recorder.Has( "enter:sm/C" ) );

        // no transition to itself from any without canTransitionToSelf; C ends at 0.5 s and the exit time of 1 takes it back to A
        parameters.SetFloat( speed, 0.0f );
        UInt32 updates = 0;
        while ( 0 != machine->GetCurrentState() && updates < 40 )
        {
            parameters.SetTrigger( go );
            instance.Update( 0.05f );
            ++updates;
        }
        ASSERT_TRUE( 0 == machine->GetCurrentState() && updates >= 10 && updates <= 12 );
        ASSERT_TRUE( instance.DispatchEvents() );
        ASSERT_TRUE( recorder.Has( "start:sm/C>A" ) && !recorder.Has( "start:sm/C>C" ) );
        // once C>A completed (interruption none), go leaves A for C once more
        instance.Update( 0.05f );
        instance.Update( 0.05f );
        ASSERT_TRUE( 0 == machine->GetRunningTransitionCount() );
        parameters.SetTrigger( go );
        instance.Update( 0.05f );
        ASSERT_TRUE( 2 == machine->GetCurrentState() );

        // Reset() goes back to the entry state, entered at the next update
        instance.Reset();
        recorder.sequence.clear();
        instance.Update( 0.01f );
        ASSERT_TRUE( 0 == machine->GetCurrentState() && instance.DispatchEvents() && recorder.Has( "enter:sm/A" ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Graph: Interruption modes, the transition stack, freezing beyond its capacity, restarts and the debug state" )
    try
    {
        ASSERT_TRUE( ready );
        static const char* const spineOnly[] = { "spine" };
        static const char* const text =
            "{ \"format\": \"animgraph\", \"version\": 1, \"root\": \"sm\",\n"
            "  \"parameters\": [ { \"name\": \"tA\", \"type\": \"trigger\" }, { \"name\": \"tB\", \"type\": \"trigger\" }, { \"name\": \"tC\", \"type\": \"trigger\" },\n"
            "                    { \"name\": \"tD\", \"type\": \"trigger\" }, { \"name\": \"self\", \"type\": \"trigger\" } ],\n"
            "  \"nodes\": [ { \"id\": \"a\", \"kind\": \"clip\", \"clip\": \"a\" }, { \"id\": \"b\", \"kind\": \"clip\", \"clip\": \"b\" },\n"
            "    { \"id\": \"c\", \"kind\": \"clip\", \"clip\": \"c\" }, { \"id\": \"d\", \"kind\": \"clip\", \"clip\": \"d\" },\n"
            "    { \"id\": \"sm\", \"kind\": \"stateMachine\", \"stackCapacity\": 2,\n"
            "      \"states\": [ { \"id\": \"A\", \"node\": \"a\" }, { \"id\": \"B\", \"node\": \"b\" }, { \"id\": \"C\", \"node\": \"c\" }, { \"id\": \"D\", \"node\": \"d\" } ],\n"
            "      \"transitions\": [\n"
            "        { \"from\": \"A\", \"to\": \"B\", \"when\": [ [ { \"param\": \"tB\" } ] ], \"duration\": 1, \"interruption\": \"MODE\" },\n"
            "        { \"from\": \"B\", \"to\": \"C\", \"when\": [ [ { \"param\": \"tC\" } ] ], \"duration\": 1, \"interruption\": \"both\" },\n"
            "        { \"from\": \"A\", \"to\": \"D\", \"when\": [ [ { \"param\": \"tD\" } ] ], \"duration\": 1, \"interruption\": \"both\" },\n"
            "        { \"from\": \"C\", \"to\": \"D\", \"when\": [ [ { \"param\": \"tD\" } ] ], \"duration\": 1, \"interruption\": \"both\" },\n"
            "        { \"from\": \"any\", \"to\": \"A\", \"when\": [ [ { \"param\": \"tA\" } ] ], \"duration\": 1, \"interruption\": \"both\" },\n"
            "        { \"from\": \"any\", \"to\": \"A\", \"when\": [ [ { \"param\": \"self\" } ] ], \"duration\": 0.5, \"canTransitionToSelf\": true } ] } ] }\n";
        static const char* const paths[] = { "a", "b", "c", "d" };
        const TAnimationClipPtr clips[] = { ConstantClip( "a", spineOnly, 1, AxisAngle( AxisX, 0.0f ) ), ConstantClip( "b", spineOnly, 1, AxisAngle( AxisX, 0.4f ) ),
                                            ConstantClip( "c", spineOnly, 1, AxisAngle( AxisX, 0.8f ) ), ConstantClip( "d", spineOnly, 1, AxisAngle( AxisX, 1.2f ) ) };
        static const char* const modes[] = { "none", "source", "destination", "both" };
        CPose pose( skeleton->GetBoneCount() );
        for ( UInt32 m=0; m<4; ++m )
        {
            CORE::CString problem;
            TAnimationGraphDefinitionPtr graph = MakeGraph( CORE::CString( text ).ReplaceSubstr( "MODE", modes[ m ] ).C_String(), paths, clips, 4, problem );
            ASSERT_TRUE( !graph.IsNULL() );
            CAnimationGraphInstance instance;
            ASSERT_TRUE( instance.Instantiate( graph, skeleton, TRigMappingPtr(), GUCEF_NULL, &problem ) );
            CGraphEventRecorder recorder;
            recorder.AttachStates( instance );
            CStateMachineNode* machine = StateMachineOf( instance, "sm" );
            CAnimationParameterBlock& parameters = instance.GetParameters();
            instance.Update( 0.1f );
            parameters.SetTrigger( "tB" );
            instance.Update( 0.1f );
            instance.Update( 0.25f );
            ASSERT_TRUE( 1 == machine->GetCurrentState() && 1 == machine->GetRunningTransitionCount() );
            // B>C may interrupt from the destination B, A>D from the source A
            parameters.SetTrigger( "tC" );
            parameters.SetTrigger( "tD" );
            instance.Update( 0.25f );
            ASSERT_TRUE( instance.DispatchEvents() );
            switch ( m )
            {
                case 0:     ASSERT_TRUE( 1 == machine->GetCurrentState() && 1 == machine->GetRunningTransitionCount() && 0 == recorder.interruptions ); break;
                case 1:     ASSERT_TRUE( 3 == machine->GetCurrentState() && 2 == machine->GetRunningTransitionCount() && recorder.Has( "end:sm/A>B!" ) && recorder.Has( "start:sm/A>D!" ) ); break;
                case 2:     ASSERT_TRUE( 2 == machine->GetCurrentState() && 2 == machine->GetRunningTransitionCount() && recorder.Has( "start:sm/B>C!" ) ); break;
                default:    ASSERT_TRUE( 3 == machine->GetCurrentState() && recorder.Has( "start:sm/A>D!" ) ); break;
            }
            // the triggers that did not fire are cleared: nothing more happens; the running transitions complete
            for ( UInt32 i=0; i<8; ++i )
                instance.Update( 0.25f );
            ASSERT_TRUE( 0 == machine->GetRunningTransitionCount() && 1.0f == machine->GetStateWeight( machine->GetCurrentState() ) );
            ASSERT_TRUE( instance.DispatchEvents() );
            ASSERT_TRUE( 0 == instance.GetPendingOverflowCount() );
        }

        // the stack: capacity 2, a third interruption freezes the oldest two states into one pose without a jump
        CORE::CString problem;
        TAnimationGraphDefinitionPtr graph = MakeGraph( CORE::CString( text ).ReplaceSubstr( "MODE", "both" ).C_String(), paths, clips, 4, problem );
        ASSERT_TRUE( !graph.IsNULL() );
        CAnimationGraphInstance instance;
        ASSERT_TRUE( instance.Instantiate( graph, skeleton, TRigMappingPtr(), GUCEF_NULL, &problem ) );
        CGraphEventRecorder recorder;
        recorder.AttachStates( instance );
        CStateMachineNode* machine = StateMachineOf( instance, "sm" );
        CAnimationParameterBlock& parameters = instance.GetParameters();
        instance.Update( 0.1f );
        parameters.SetTrigger( "tB" );
        instance.Update( 0.1f );
        instance.Update( 0.25f );
        parameters.SetTrigger( "tC" );
        instance.Update( 0.25f );
        instance.Update( 0.25f );
        ASSERT_TRUE( 2 == machine->GetCurrentState() && 2 == machine->GetRunningTransitionCount() && 0 == machine->GetFreezeCount() );
        ASSERT_TRUE( instance.Evaluate( pose ) );
        const Float32 before = AngleAboutX( pose.GetRotation( spine ) );
        parameters.SetTrigger( "tD" );
        instance.Update( 0.0f );
        ASSERT_TRUE( 3 == machine->GetCurrentState() && 2 == machine->GetRunningTransitionCount() && 1 == machine->GetFreezeCount() );
        ASSERT_TRUE( machine->GetFrozenWeight() > 0.0f && machine->GetFrozenWeight() < 1.0f );
        const Float32 sum = machine->GetFrozenWeight() + machine->GetStateWeight( 2 ) + machine->GetStateWeight( 3 );
        ASSERT_TRUE( fabsf( sum - 1.0f ) < 1.0e-5f && 0.0f == machine->GetStateWeight( 0 ) && 0.0f == machine->GetStateWeight( 1 ) );
        ASSERT_TRUE( instance.Evaluate( pose ) );
        ASSERT_TRUE( fabsf( AngleAboutX( pose.GetRotation( spine ) ) - before ) < 1.0e-3f );
        ASSERT_TRUE( instance.DispatchEvents() );
        ASSERT_TRUE( recorder.Has( "exit:sm/A" ) && recorder.Has( "exit:sm/B" ) && recorder.Has( "end:sm/B>C!" ) && recorder.Has( "start:sm/C>D!" ) );

        // the debug state of that moment, refilled without allocations
        CAnimationGraphDebugState debug;
        instance.Update( 0.25f );
        instance.GetDebugState( debug );
        ASSERT_TRUE( debug.GetUpdateSerial() == instance.GetUpdateSerial() );
        ASSERT_TRUE( 5 == debug.GetNodeCount() && 1 == debug.GetStateMachineCount() );
        const CAnimationGraphDebugState::SStateMachineRecord& record = debug.GetStateMachine( 0 );
        ASSERT_TRUE( 4 == record.node && 3 == record.currentState && GUCEF_NULL != record.currentStateId && "D" == *record.currentStateId );
        ASSERT_TRUE( 2 == record.stateCount && 2 == record.runningTransitions && record.frozenWeight > 0.0f );
        const CAnimationGraphDebugState::SStateRecord& c = debug.GetState( record.firstState );
        const CAnimationGraphDebugState::SStateRecord& d = debug.GetState( record.firstState + 1 );
        ASSERT_TRUE( 2 == c.state && c.interrupted && 1 == c.transitionFrom && 3 == d.state && !d.interrupted && 2 == d.transitionFrom );
        ASSERT_TRUE( fabsf( d.transitionElapsed - 0.25f ) < 1.0e-5f && 1.0f == d.transitionDuration && fabsf( d.transitionProgress - 0.25f ) < 1.0e-5f );
        ASSERT_TRUE( fabsf( record.frozenWeight + c.weight + d.weight - 1.0f ) < 1.0e-5f );
        const CAnimationGraphDebugState::SNodeRecord* nodeD = debug.FindNode( 3 );
        const CAnimationGraphDebugState::SNodeRecord* nodeA = debug.FindNode( 0 );
        ASSERT_TRUE( GUCEF_NULL != nodeD && fabsf( nodeD->weight - d.weight ) < 1.0e-5f && GUCEF_NULL != nodeA && 0.0f == nodeA->weight );
        ASSERT_TRUE( 1.0f == debug.FindNode( 4 )->weight && "sm" == *debug.FindNode( 4 )->id );
        StartCountingAllocations();
        instance.GetDebugState( debug );
        ASSERT_TRUE( 0 == StopCountingAllocations() );

        // a restart of the current state freezes the whole stack and plays it from the start; the candidates of the
        // source D come first in mode both, so the restart reports D as its source
        for ( UInt32 i=0; i<8; ++i )
            instance.Update( 0.25f );
        parameters.SetTrigger( "tA" );
        instance.Update( 0.25f );
        instance.Update( 0.5f );
        ASSERT_TRUE( 0 == machine->GetCurrentState() && 1 == machine->GetRunningTransitionCount() );
        const UInt32 freezes = machine->GetFreezeCount();
        recorder.sequence.clear();
        parameters.SetTrigger( "self" );
        instance.Update( 0.1f );
        ASSERT_TRUE( 0 == machine->GetCurrentState() && freezes + 1 == machine->GetFreezeCount() && 1 == machine->GetRunningTransitionCount() );
        ASSERT_TRUE( instance.DispatchEvents() );
        ASSERT_TRUE( recorder.Has( "start:sm/D>A!" ) && recorder.Find( "exit:sm/A" ) < recorder.Find( "enter:sm/A" ) );
        // without "canTransitionToSelf" the current state does not restart
        parameters.SetTrigger( "tA" );
        instance.Update( 0.1f );
        ASSERT_TRUE( freezes + 1 == machine->GetFreezeCount() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Graph: Sub-graphs join the graph under the id of their node, parameters bound by name; external pose slots" )
    try
    {
        ASSERT_TRUE( ready );
        static const char* const spineOnly[] = { "spine" };
        static const char* const childText =
            "{ \"format\": \"animgraph\", \"version\": 1, \"root\": \"mix\",\n"
            "  \"parameters\": [ { \"name\": \"lean\", \"type\": \"float\" } ],\n"
            "  \"nodes\": [ { \"id\": \"x\", \"kind\": \"clip\", \"clip\": \"x\" }, { \"id\": \"z\", \"kind\": \"clip\", \"clip\": \"z\" },\n"
            "    { \"id\": \"mix\", \"kind\": \"blend\", \"inputs\": [ \"x\", \"z\" ], \"alphaParam\": \"lean\" } ] }\n";
        static const char* const parentText =
            "{ \"format\": \"animgraph\", \"version\": 1, \"root\": \"root\",\n"
            "  \"parameters\": [ { \"name\": \"lean\", \"type\": \"float\" }, { \"name\": \"ragdoll\", \"type\": \"float\" } ],\n"
            "  \"nodes\": [ { \"id\": \"move\", \"kind\": \"subGraph\", \"graph\": \"graphs/lean\" }, { \"id\": \"physics\", \"kind\": \"externalPose\" },\n"
            "    { \"id\": \"root\", \"kind\": \"blend\", \"inputs\": [ \"move\", \"physics\" ], \"alphaParam\": \"ragdoll\" } ] }\n";
        static const char* const paths[] = { "x", "z" };
        const TQuaternion qx = AxisAngle( AxisX, 0.5f );
        const TQuaternion qz = AxisAngle( AxisZ, 0.5f );
        const TAnimationClipPtr clips[] = { ConstantClip( "x", spineOnly, 1, qx ), ConstantClip( "z", spineOnly, 1, qz ) };
        CORE::CString problem;
        TAnimationGraphDefinitionPtr child = MakeGraph( childText, paths, clips, 2, problem );
        ASSERT_TRUE( !child.IsNULL() );
        CAnimationGraphDefinition* parent = GUCEF_NEW CAnimationGraphDefinition();
        TAnimationGraphDefinitionPtr parentPtr = Share( parent );
        parent->SetSubGraph( "graphs/lean", child );
        ASSERT_TRUE( ReadGraphText( parentText, *parent, problem ) );
        ASSERT_TRUE( 3 == parent->GetAuthoredNodeCount() && 6 == parent->GetNodeCount() );
        const Int32 nodeX = parent->FindNode( "move/x" );
        ASSERT_TRUE( nodeX >= 3 && parent->FindNode( "move/mix" ) >= 3 && "move/" == parent->GetNode( static_cast< UInt32 >( nodeX ) ).scope );
        ASSERT_TRUE( parent->HasAllClips() );
        // the file form keeps the sub-graph node, not the nodes it adds
        CORE::CString written;
        ASSERT_TRUE( WriteGraphText( *parent, written ) );
        ASSERT_TRUE( Contains( written, "graphs/lean" ) && !Contains( written, "move/x" ) );
        {
            CAnimationGraphDefinition again;
            again.SetSubGraph( "graphs/lean", child );
            ASSERT_TRUE( ReadGraphText( written.C_String(), again, problem ) && 6 == again.GetNodeCount() );
        }
        // nested: the nodes of the sub-graph of a sub-graph carry both prefixes
        {
            static const char* const outerText =
                "{ \"format\": \"animgraph\", \"version\": 1, \"root\": \"outer\",\n"
                "  \"parameters\": [ { \"name\": \"ragdoll\", \"type\": \"float\" }, { \"name\": \"lean\", \"type\": \"float\" } ],\n"
                "  \"nodes\": [ { \"id\": \"outer\", \"kind\": \"subGraph\", \"graph\": \"graphs/parent\" } ] }\n";
            CAnimationGraphDefinition* outer = GUCEF_NEW CAnimationGraphDefinition();
            TAnimationGraphDefinitionPtr outerPtr = Share( outer );
            outer->SetSubGraph( "graphs/parent", parentPtr );
            ASSERT_TRUE( ReadGraphText( outerText, *outer, problem ) );
            ASSERT_TRUE( 7 == outer->GetNodeCount() && outer->FindNode( "outer/move/x" ) > 0 && outer->FindNode( "outer/physics" ) > 0 );
            CAnimationGraphInstance nested;
            ASSERT_TRUE( nested.Instantiate( outerPtr, skeleton, TRigMappingPtr(), GUCEF_NULL, &problem ) );
            CPose pose( skeleton->GetBoneCount() );
            nested.GetParameters().SetFloat( "lean", 1.0f );
            nested.Update( 0.1f );
            ASSERT_TRUE( nested.Evaluate( pose ) && RotationsClose( pose.GetRotation( spine ), qz ) );
        }

        CAnimationGraphInstance instance;
        ASSERT_TRUE( instance.Instantiate( parentPtr, skeleton, TRigMappingPtr(), GUCEF_NULL, &problem ) );
        CAnimationParameterBlock& parameters = instance.GetParameters();
        CPose pose( skeleton->GetBoneCount() );
        instance.Update( 0.1f );
        ASSERT_TRUE( instance.Evaluate( pose ) && RotationsClose( pose.GetRotation( spine ), qx ) );
        parameters.SetFloat( "lean", 1.0f );
        instance.Update( 0.1f );
        ASSERT_TRUE( instance.Evaluate( pose ) && RotationsClose( pose.GetRotation( spine ), qz ) );

        // the external pose slot holds the bind pose until the caller writes it
        CPose bind;
        skeleton->GetBindPose( bind );
        parameters.SetFloat( "ragdoll", 1.0f );
        instance.Update( 0.1f );
        ASSERT_TRUE( instance.Evaluate( pose ) && RotationsClose( pose.GetRotation( spine ), bind.GetRotation( spine ) ) );
        CExternalPoseNode* physics = static_cast< CExternalPoseNode* >( instance.FindNode( "physics" ) );
        ASSERT_TRUE( GUCEF_NULL != physics );
        CPose external( bind );
        const TQuaternion qy = AxisAngle( TVector( 0.0f, 1.0f, 0.0f ), 1.0f );
        external.SetRotation( spine, qy );
        ASSERT_TRUE( physics->SetPose( external ) && 1 == physics->GetWriteCount() );
        CPose small( 2 );
        ASSERT_FALSE( physics->SetPose( small ) );
        instance.Update( 0.1f );
        ASSERT_TRUE( instance.Evaluate( pose ) && RotationsClose( pose.GetRotation( spine ), qy ) );
        instance.Reset();
        parameters.SetFloat( "ragdoll", 1.0f );
        instance.Update( 0.1f );
        ASSERT_TRUE( instance.Evaluate( pose ) && RotationsClose( pose.GetRotation( spine ), qy ) );

        // refusals: a sub-graph that is not held and not in the VFS, an unbound parameter, a parameter of another type
        {
            CAnimationGraphDefinition missing;
            ASSERT_FALSE( ReadGraphText( parentText, missing, problem ) );
            ASSERT_TRUE( Contains( problem, "the sub-graph \"graphs/lean\" cannot be loaded" ) );
            CAnimationGraphDefinition unbound;
            unbound.SetSubGraph( "graphs/lean", child );
            ASSERT_FALSE( ReadGraphText( CORE::CString( parentText ).ReplaceSubstr( "{ \"name\": \"lean\", \"type\": \"float\" }, ", "" ).C_String(), unbound, problem ) );
            ASSERT_TRUE( Contains( problem, "nodes[0] 'move': graph: the parameter \"lean\" of the sub-graph \"graphs/lean\" is not a parameter of this graph" ) );
            CAnimationGraphDefinition typed;
            typed.SetSubGraph( "graphs/lean", child );
            ASSERT_FALSE( ReadGraphText( CORE::CString( parentText ).ReplaceSubstr( "\"lean\", \"type\": \"float\"", "\"lean\", \"type\": \"int\"" ).C_String(), typed, problem ) );
            ASSERT_TRUE( Contains( problem, "has another type in this graph" ) );
        }

        // through the VFS: the sub-graph file and its clips load with the graph; a graph that includes itself is refused
        CORE::CString directory = CORE::RelativePath( "$CURWORKDIR$" );
        CORE::AppendToPath( directory, "gucefANIMATION_TestApp_SubGraphs" );
        CORE::CreateDirs( directory );
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        ASSERT_TRUE( vfs.AddRoot( directory, "subgraphtest", true, false, "subgraphtest" ) );
        CAnimationCodecRegistry::TCodecPtr clipCodec = CAnimationGlobal::Instance()->GetCodecRegistry().CreateCodec( "gucanim" );
        ASSERT_TRUE( !clipCodec.IsNULL() );
        CORE::CString childFile( childText );
        for ( UInt32 c=0; c<2; ++c )
        {
            const CORE::CString path = CORE::CString( "subgraphtest/" ) + paths[ c ] + ".gucanim";
            childFile = childFile.ReplaceSubstr( CORE::CString( "\"clip\": \"" ) + paths[ c ] + "\"", "\"clip\": \"" + path + "\"" );
            CORE::CDynamicBuffer data;
            {
                CORE::CDynamicBufferAccess access( &data, false );
                ASSERT_TRUE( clipCodec->WriteClip( *clips[ c ], access ) );
            }
            ASSERT_TRUE( vfs.StoreAsFile( path, data, 0, true ) );
        }
        const CORE::CString parentFile = CORE::CString( parentText ).ReplaceSubstr( "graphs/lean", "subgraphtest/lean.animgraph.json" );
        static const char* const selfFile =
            "{ \"format\": \"animgraph\", \"version\": 1, \"root\": \"s\",\n"
            "  \"nodes\": [ { \"id\": \"s\", \"kind\": \"subGraph\", \"graph\": \"subgraphtest/self.animgraph.json\" } ] }\n";
        const CORE::CString files[] = { childFile, parentFile, CORE::CString( selfFile ) };
        const char* const names[] = { "subgraphtest/lean.animgraph.json", "subgraphtest/hero.animgraph.json", "subgraphtest/self.animgraph.json" };
        for ( UInt32 f=0; f<3; ++f )
        {
            CORE::CDynamicBuffer data;
            data.CopyFrom( files[ f ].ByteSize() - 1, files[ f ].C_String() );
            ASSERT_TRUE( vfs.StoreAsFile( names[ f ], data, 0, true ) );
        }
        CAnimationResourceLoader loader;
        TAnimationGraphDefinitionPtr loaded;
        CORE::CString reason;
        ASSERT_TRUE( loader.LoadGraph( "subgraphtest/hero.animgraph.json", loaded, &reason ) );
        ASSERT_TRUE( !loaded.IsNULL() && 6 == loaded->GetNodeCount() && loaded->HasAllClips() );
        {
            CAnimationGraphInstance fromFiles;
            ASSERT_TRUE( fromFiles.Instantiate( loaded, skeleton, TRigMappingPtr(), GUCEF_NULL, &reason ) );
            fromFiles.GetParameters().SetFloat( "lean", 1.0f );
            fromFiles.Update( 0.1f );
            ASSERT_TRUE( fromFiles.Evaluate( pose ) && RotationsClose( pose.GetRotation( spine ), qz ) );
        }
        TAnimationGraphDefinitionPtr self;
        ASSERT_FALSE( loader.LoadGraph( "subgraphtest/self.animgraph.json", self, &reason ) );
        ASSERT_TRUE( self.IsNULL() );
        ASSERT_TRUE( vfs.UnmountArchiveByName( "subgraphtest" ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Graph: An unused trigger is cleared at the end of the update, or kept for one more update when the instance says so" )
    try
    {
        ASSERT_TRUE( ready );
        static const char* const spineOnly[] = { "spine" };
        static const char* const text =
            "{ \"format\": \"animgraph\", \"version\": 1, \"root\": \"sm\",\n"
            "  \"parameters\": [ { \"name\": \"go\", \"type\": \"trigger\" }, { \"name\": \"speed\", \"type\": \"float\" } ],\n"
            "  \"nodes\": [ { \"id\": \"a\", \"kind\": \"clip\", \"clip\": \"a\" }, { \"id\": \"b\", \"kind\": \"clip\", \"clip\": \"b\", \"loop\": \"once\", \"restartOn\": \"go\" },\n"
            "    { \"id\": \"sm\", \"kind\": \"stateMachine\", \"states\": [ { \"id\": \"A\", \"node\": \"a\" }, { \"id\": \"B\", \"node\": \"b\" } ],\n"
            "      \"transitions\": [ { \"from\": \"A\", \"to\": \"B\", \"when\": [ [ { \"param\": \"go\" }, { \"param\": \"speed\", \"op\": \">\", \"value\": 1 } ] ] } ] } ] }\n";
        static const char* const paths[] = { "a", "b" };
        const TAnimationClipPtr clips[] = { ConstantClip( "a", spineOnly, 1, TQuaternion() ), RampClip( "b", "spine", AxisX, 1.0f, 2.0f, false ) };
        CORE::CString problem;
        TAnimationGraphDefinitionPtr graph = MakeGraph( text, paths, clips, 2, problem );
        ASSERT_TRUE( !graph.IsNULL() );
        CAnimationGraphInstance instance;
        ASSERT_TRUE( instance.Instantiate( graph, skeleton, TRigMappingPtr(), GUCEF_NULL, &problem ) );
        ASSERT_FALSE( instance.GetKeepUnusedTriggers() );
        CStateMachineNode* machine = StateMachineOf( instance, "sm" );
        CAnimationParameterBlock& parameters = instance.GetParameters();
        const UInt32 go = parameters.GetParameterIndex( "go" );
        const UInt32 speed = parameters.GetParameterIndex( "speed" );
        for ( UInt32 keep=0; keep<2; ++keep )
        {
            instance.SetKeepUnusedTriggers( 1 == keep );
            instance.Reset();
            instance.Update( 0.1f );
            parameters.SetTrigger( go );
            instance.Update( 0.1f );
            ASSERT_TRUE( 0 == machine->GetCurrentState() );
            ASSERT_TRUE( ( 1 == keep ) == parameters.IsTriggerSet( go ) );
            ASSERT_FALSE( parameters.IsTriggerFresh( go ) );
            parameters.SetFloat( speed, 2.0f );
            instance.Update( 0.1f );
            ASSERT_TRUE( keep == machine->GetCurrentState() );
            ASSERT_FALSE( parameters.IsTriggerSet( go ) );
        }
        // kept for one more update only
        instance.Reset();
        instance.Update( 0.1f );
        parameters.SetTrigger( go );
        instance.Update( 0.1f );
        instance.Update( 0.1f );
        parameters.SetFloat( speed, 2.0f );
        instance.Update( 0.1f );
        ASSERT_TRUE( 0 == machine->GetCurrentState() );
        // a kept trigger restarts a clip once: B plays on from the restart of the update it was set in
        parameters.SetTrigger( go );
        instance.Update( 0.1f );
        ASSERT_TRUE( 1 == machine->GetCurrentState() );
        instance.Update( 0.5f );
        parameters.SetTrigger( go );
        instance.Update( 0.5f );
        instance.Update( 0.5f );
        ASSERT_TRUE( fabsf( instance.FindNode( "b" )->GetNormalizedTime() - 0.5f ) < 1.0e-4f );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Graph: The humanoid example graph of the data files: locomotion blend space, jump, dodge roll and wave states, an upper-body shoot layer" )
    try
    {
        ASSERT_TRUE( ready );
        TRigMappingPtr mapping;
        const TSkeletonDefinitionPtr humanoid = MakeHumanoid( mapping );
        ASSERT_TRUE( !humanoid.IsNULL() );
        const Int32 hipsBone = humanoid->FindBone( "Hips" );
        const Int32 legBone = humanoid->FindBone( "LeftUpperLeg" );
        const Int32 armBone = humanoid->FindBone( "RightUpperArm" );
        ASSERT_TRUE( hipsBone >= 0 && legBone >= 0 && armBone >= 0 );
        const UInt32 hips = static_cast< UInt32 >( hipsBone );
        const UInt32 leg = static_cast< UInt32 >( legBone );
        const UInt32 arm = static_cast< UInt32 >( armBone );
        TAnimationClipPtr clips[ HumanoidClipCount ];
        MakeHumanoidClips( clips );
        CORE::CString problem;
        TAnimationGraphDefinitionPtr graph = LoadHumanoidExample( clips, problem );
        if ( graph.IsNULL() )
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "TestGraph: the example graph: " << problem );
        ASSERT_TRUE( !graph.IsNULL() && graph->HasAllClips() );
        ASSERT_TRUE( "humanoid" == graph->GetProfileId() );

        // two characters on the same script; the second aims, so its shoot layer has weight
        CAnimationGraphInstance hero;
        CAnimationGraphInstance aiming;
        ASSERT_TRUE( hero.Instantiate( graph, humanoid, mapping, GUCEF_NULL, &problem ) );
        ASSERT_TRUE( aiming.Instantiate( graph, humanoid, mapping, GUCEF_NULL, &problem ) );
        CGraphEventRecorder recorder;
        recorder.Attach( hero );
        recorder.AttachStates( hero );
        CStateMachineNode* states = StateMachineOf( hero, "baseStates" );
        ASSERT_TRUE( GUCEF_NULL != states && 4 == states->GetDefinition().GetStateCount() );
        aiming.GetParameters().SetFloat( "aim", 1.0f );
        CPose pose( humanoid->GetBoneCount() );
        CPose aimed( humanoid->GetBoneCount() );
        CPose bind;
        humanoid->GetBindPose( bind );
        const Float32 dt = 1.0f / 30.0f;
        CAnimationGraphInstance* const both[] = { &hero, &aiming };

        struct SScript
        {
            static void Run( CAnimationGraphInstance* const* instances, UInt32 updates, Float32 dt )
            {
                for ( UInt32 u=0; u<updates; ++u )
                {
                    for ( UInt32 n=0; n<2; ++n )
                    {
                        instances[ n ]->Update( dt );
                        instances[ n ]->DispatchEvents();
                    }
                }
            }
            static void Set( CAnimationGraphInstance* const* instances, const char* name, Float32 value )
            {
                for ( UInt32 n=0; n<2; ++n )
                    instances[ n ]->GetParameters().SetFloat( name, value );
            }
            static void Trigger( CAnimationGraphInstance* const* instances, const char* name )
            {
                for ( UInt32 n=0; n<2; ++n )
                    instances[ n ]->GetParameters().SetTrigger( name );
            }
        };

        // idle: the legs keep their bind pose
        SScript::Run( both, 15, dt );
        ASSERT_TRUE( "Move" == states->GetCurrentStateName() );
        ASSERT_TRUE( hero.Evaluate( pose ) && RotationsClose( pose.GetRotation( leg ), bind.GetRotation( leg ) ) );
        // running: the legs swing and the footsteps sound
        SScript::Set( both, "speed", 4.0f );
        const UInt32 notifiesBefore = recorder.notifies;
        SScript::Run( both, 30, dt );
        ASSERT_TRUE( hero.Evaluate( pose ) && !RotationsClose( pose.GetRotation( leg ), bind.GetRotation( leg ), 1.0e-3f ) );
        ASSERT_TRUE( recorder.notifies > notifiesBefore + 1 );

        // jump: Move to Jump at once, back to Move after the exit time
        SScript::Trigger( both, "jump" );
        SScript::Run( both, 1, dt );
        ASSERT_TRUE( "Jump" == states->GetCurrentStateName() && 1 == states->GetRunningTransitionCount() );
        SScript::Run( both, 30, dt );
        ASSERT_TRUE( "Move" == states->GetCurrentStateName() );
        ASSERT_TRUE( recorder.Has( "start:baseStates/Move>Jump" ) && recorder.Has( "start:baseStates/Jump>Move" ) && recorder.Has( "takeoff@jumpClip/" ) );

        // dodge roll; a second dodge during the recovery interrupts it (interruption destination) and restarts the roll
        SScript::Trigger( both, "dodge" );
        SScript::Run( both, 1, dt );
        ASSERT_TRUE( "Dodge" == states->GetCurrentStateName() );
        UInt32 updates = 0;
        while ( "Move" != states->GetCurrentStateName() && updates < 60 )
        {
            SScript::Run( both, 1, dt );
            ++updates;
        }
        ASSERT_TRUE( updates >= 16 && updates <= 19 && 1 == states->GetRunningTransitionCount() );
        const UInt32 freezes = states->GetFreezeCount();
        SScript::Run( both, 2, dt );
        SScript::Trigger( both, "dodge" );
        SScript::Run( both, 1, dt );
        ASSERT_TRUE( "Dodge" == states->GetCurrentStateName() && freezes + 1 == states->GetFreezeCount() );
        ASSERT_TRUE( recorder.Has( "end:baseStates/Dodge>Move!" ) && recorder.Has( "start:baseStates/Move>Dodge!" ) );
        SScript::Run( both, 45, dt );
        ASSERT_TRUE( "Move" == states->GetCurrentStateName() && 0 == states->GetRunningTransitionCount() );

        // wave only when standing; walking off cancels it; a dodge interrupts its start (interruption source)
        SScript::Trigger( both, "wave" );
        SScript::Run( both, 1, dt );
        ASSERT_TRUE( "Move" == states->GetCurrentStateName() );
        SScript::Set( both, "speed", 0.0f );
        SScript::Run( both, 10, dt );
        SScript::Trigger( both, "wave" );
        SScript::Run( both, 1, dt );
        ASSERT_TRUE( "Wave" == states->GetCurrentStateName() );
        SScript::Run( both, 2, dt );
        SScript::Trigger( both, "dodge" );
        SScript::Run( both, 1, dt );
        ASSERT_TRUE( "Dodge" == states->GetCurrentStateName() && 2 == states->GetRunningTransitionCount() );
        ASSERT_TRUE( recorder.Has( "end:baseStates/Move>Wave!" ) );
        SScript::Run( both, 45, dt );
        SScript::Trigger( both, "wave" );
        SScript::Run( both, 10, dt );
        ASSERT_TRUE( "Wave" == states->GetCurrentStateName() );
        SScript::Set( both, "speed", 2.0f );
        SScript::Run( both, 1, dt );
        ASSERT_TRUE( "Move" == states->GetCurrentStateName() );
        ASSERT_TRUE( recorder.Has( "start:baseStates/Wave>Move" ) );
        // no jump in the air
        SScript::Run( both, 15, dt );
        hero.GetParameters().SetBool( hero.GetParameters().GetParameterIndex( "grounded" ), false );
        hero.GetParameters().SetTrigger( "jump" );
        hero.Update( dt );
        ASSERT_TRUE( "Move" == states->GetCurrentStateName() );
        hero.GetParameters().SetBool( hero.GetParameters().GetParameterIndex( "grounded" ), true );
        aiming.Update( dt );

        // shoot: the layer moves the upper body of the aiming character only, through the profile mask upper-body
        SScript::Trigger( both, "shoot" );
        SScript::Run( both, 4, dt );
        ASSERT_TRUE( hero.Evaluate( pose ) && aiming.Evaluate( aimed ) );
        ASSERT_TRUE( RotationsClose( pose.GetRotation( leg ), aimed.GetRotation( leg ) ) );
        ASSERT_TRUE( RotationsClose( pose.GetRotation( hips ), aimed.GetRotation( hips ) ) );
        ASSERT_TRUE( !RotationsClose( pose.GetRotation( arm ), aimed.GetRotation( arm ), 1.0e-3f ) );
        ASSERT_TRUE( RotationsClose( aimed.GetRotation( arm ), AxisAngle( AxisX, 3.0f * 4.0f * dt ), 1.0e-3f ) );
        ASSERT_TRUE( 0 == hero.GetPendingOverflowCount() && 0 == hero.GetEventBuffer().GetTotalOverflowCount() );
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "TestGraph: the humanoid example: " << recorder.stateEvents << " state events, " << recorder.interruptions <<
                   " interrupted transitions, " << states->GetFreezeCount() << " freezes, " << states->GetTransitionsStarted() << " transitions" );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Graph: State machines with interrupted and frozen transitions allocate nothing once warm" )
    try
    {
        ASSERT_TRUE( ready );
        TRigMappingPtr mapping;
        const TSkeletonDefinitionPtr humanoid = MakeHumanoid( mapping );
        ASSERT_TRUE( !humanoid.IsNULL() );
        TAnimationClipPtr clips[ HumanoidClipCount ];
        MakeHumanoidClips( clips );
        CORE::CString problem;
        TAnimationGraphDefinitionPtr graph = LoadHumanoidExample( clips, problem );
        ASSERT_TRUE( !graph.IsNULL() );
        static const UInt32 InstanceCount = 20;
        CAnimationGraphInstance instances[ InstanceCount ];
        CGraphEventRecorder recorder;
        recorder.record = false;
        CAnimationBindingCache bindings( CAnimationGlobal::Instance()->GetRigProfileRegistry() );
        for ( UInt32 n=0; n<InstanceCount; ++n )
        {
            ASSERT_TRUE( instances[ n ].Instantiate( graph, humanoid, mapping, &bindings, &problem ) );
            instances[ n ].SetKeepUnusedTriggers( 0 == n % 2 );
            recorder.Attach( instances[ n ] );
            recorder.AttachStates( instances[ n ] );
        }
        const UInt32 speed = instances[ 0 ].GetParameters().GetParameterIndex( "speed" );
        const UInt32 aim = instances[ 0 ].GetParameters().GetParameterIndex( "aim" );
        const UInt32 jump = instances[ 0 ].GetParameters().GetParameterIndex( "jump" );
        const UInt32 dodge = instances[ 0 ].GetParameters().GetParameterIndex( "dodge" );
        const UInt32 wave = instances[ 0 ].GetParameters().GetParameterIndex( "wave" );
        const UInt32 shoot = instances[ 0 ].GetParameters().GetParameterIndex( "shoot" );
        CAnimationGraphDebugState debug;
        debug.Reserve( graph->GetNodeCount(), 4, 32 );
        CPose pose( humanoid->GetBoneCount() );
        bool ok = true;
        UInt32 allocations = 0;
        for ( UInt32 pass=0; pass<2; ++pass )
        {
            if ( 1 == pass )
                StartCountingAllocations();
            for ( UInt32 i=0; i<1000; ++i )
            {
                const Float32 t = static_cast< Float32 >( i ) * 0.0333f;
                for ( UInt32 n=0; n<InstanceCount; ++n )
                {
                    CAnimationGraphInstance& instance = instances[ n ];
                    CAnimationParameterBlock& parameters = instance.GetParameters();
                    const UInt32 k = i + 7 * n;
                    parameters.SetFloat( speed, 0 == ( k / 120 ) % 3 ? 0.0f : 3.0f + 2.5f * sinf( t + static_cast< Float32 >( n ) ) );
                    parameters.SetFloat( aim, 0 == ( k / 200 ) % 2 ? 0.0f : 1.0f );
                    if ( 0 == k % 23 )
                        parameters.SetTrigger( jump );
                    if ( 0 == k % 17 || 9 == k % 37 )
                        parameters.SetTrigger( dodge );
                    if ( 0 == k % 13 )
                        parameters.SetTrigger( wave );
                    if ( 0 == k % 11 )
                        parameters.SetTrigger( shoot );
                    instance.Update( 0.0333f );
                    ok = ok && instance.Evaluate( pose );
                    ok = ok && instance.DispatchEvents();
                }
                instances[ i % InstanceCount ].GetDebugState( debug );
            }
            if ( 1 == pass )
                allocations = StopCountingAllocations();
        }
        ASSERT_TRUE( ok );
        UInt32 freezes = 0;
        UInt32 transitions = 0;
        for ( UInt32 n=0; n<InstanceCount; ++n )
        {
            const CStateMachineNode* machine = StateMachineOf( instances[ n ], "baseStates" );
            freezes += machine->GetFreezeCount();
            transitions += machine->GetTransitionsStarted();
            ASSERT_TRUE( 0 == instances[ n ].GetPoseStack().GetOverflowCount() && 0 == instances[ n ].GetEventBuffer().GetTotalOverflowCount() );
            ASSERT_TRUE( 0 == instances[ n ].GetPendingOverflowCount() );
        }
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "TestGraph: allocations of " << InstanceCount << " humanoid state machine instances over 1000 warm updates: " <<
                   allocations << " (" << transitions << " transitions, " << recorder.interruptions << " interrupted, " << freezes << " freezes, " <<
                   recorder.stateEvents << " state events, " << recorder.notifies << " notify events)" );
        ASSERT_TRUE( recorder.interruptions > 0 && freezes > 0 && recorder.notifies > 0 );
        ASSERT_TRUE( 0 == allocations );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Graph: The timing of a 2D blend space with sync and a masked override layer, with and without look-at and two foot IK, on a full-body humanoid (reported)" )
    try
    {
        ASSERT_TRUE( ready );
        TRigMappingPtr mapping;
        const TSkeletonDefinitionPtr humanoid = MakeFullHumanoid( mapping );
        ASSERT_TRUE( !humanoid.IsNULL() );
        static const STestEvent walkMarkers[] = { { 0.1f, "LeftFootDown", GUCEF_NULL }, { 0.6f, "RightFootDown", GUCEF_NULL } };
        static const STestEvent runMarkers[] = { { 0.05f, "LeftFootDown", GUCEF_NULL }, { 0.35f, "RightFootDown", GUCEF_NULL } };
        TAnimationClipPtr clips[ TimingClipCount ];
        clips[ 0 ] = FullBodyClip( *humanoid, "idle", 0.05f, 2.0f, GUCEF_NULL, 0 );
        clips[ 1 ] = FullBodyClip( *humanoid, "walk", 0.3f, 1.0f, walkMarkers, 2 );
        clips[ 2 ] = FullBodyClip( *humanoid, "run", 0.5f, 0.6f, runMarkers, 2 );
        clips[ 3 ] = FullBodyClip( *humanoid, "strafe", 0.3f, 1.0f, walkMarkers, 2 );
        clips[ 4 ] = FullBodyClip( *humanoid, "shoot", 0.2f, 0.5f, GUCEF_NULL, 0 );
        for ( UInt32 c=0; c<TimingClipCount; ++c )
            ASSERT_TRUE( !clips[ c ].IsNULL() );
        CORE::CString problem;
        const CORE::CString text( TimingGraphText );
        const TAnimationGraphDefinitionPtr plain = MakeGraph( text.ReplaceSubstr( "POST", "" ).C_String(), TimingClipPaths, clips, TimingClipCount, problem );
        const TAnimationGraphDefinitionPtr modified = MakeGraph( text.ReplaceSubstr( "POST", ", \"post\": [ \"lookAt\", \"leftFoot\", \"rightFoot\" ]" ).C_String(),
                                                                 TimingClipPaths, clips, TimingClipCount, problem );
        if ( plain.IsNULL() || modified.IsNULL() )
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "TestGraph: the timing graph: " << problem );
        ASSERT_TRUE( !plain.IsNULL() && !modified.IsNULL() );

        // ten characters of each, updated in turn as in a batch; 3 samples of the blend space are active
        static const UInt32 InstanceCount = 10;
        CAnimationGraphInstance plainInstances[ InstanceCount ];
        CAnimationGraphInstance modifiedInstances[ InstanceCount ];
        CAnimationBindingCache bindings( CAnimationGlobal::Instance()->GetRigProfileRegistry() );
        for ( UInt32 n=0; n<InstanceCount; ++n )
        {
            ASSERT_TRUE( plainInstances[ n ].Instantiate( plain, humanoid, mapping, &bindings, &problem ) );
            ASSERT_TRUE( modifiedInstances[ n ].Instantiate( modified, humanoid, mapping, &bindings, &problem ) );
            CAnimationGraphInstance* const both[ 2 ] = { &plainInstances[ n ], &modifiedInstances[ n ] };
            for ( UInt32 g=0; g<2; ++g )
            {
                CAnimationParameterBlock& parameters = both[ g ]->GetParameters();
                parameters.SetVector2( parameters.GetParameterIndex( "direction" ), -0.4f, 0.0f );
                // targets in reach, ahead of the head and below the hips
                if ( 1 == g )
                {
                    parameters.SetVector3( parameters.GetParameterIndex( "lookTarget" ), 0.5f, 1.6f, 2.0f );
                    parameters.SetVector3( parameters.GetParameterIndex( "leftFootTarget" ), 0.1f, 0.15f, 0.1f );
                    parameters.SetVector3( parameters.GetParameterIndex( "rightFootTarget" ), -0.1f, 0.1f, -0.05f );
                }
            }
        }
        CPose pose( humanoid->GetBoneCount() );
        CModelSpacePose model( humanoid->GetBoneCount() );
        CSkinningPalette palette;
        palette.Bind( *humanoid );
        TimeInstances( plainInstances, InstanceCount, 30, pose );
        TimeInstances( modifiedInstances, InstanceCount, 30, pose );
        const Float64 plainMicroseconds = TimeInstances( plainInstances, InstanceCount, 300, pose );
        const Float64 modifiedMicroseconds = TimeInstances( modifiedInstances, InstanceCount, 300, pose );
        ASSERT_TRUE( modifiedInstances[ 0 ].Evaluate( pose ) );
        const UInt32 iterations = 2000;
        const UInt64 start = MT::PrecisionTickCount();
        for ( UInt32 i=0; i<iterations; ++i )
        {
            CTransformHierarchySolver::LocalToModel( *humanoid, pose, model );
            palette.Compute( model );
        }
        const Float64 skinMicroseconds = 1.0e6 * static_cast< Float64 >( MT::PrecisionTickCount() - start ) / static_cast< Float64 >( MT::PrecisionTimerResolution() ) / iterations;
        GUCEF_LOG( CORE::LOGLEVEL_IMPORTANT, "TestGraph: timings for " << humanoid->GetBoneCount() << " bones in microseconds per character: 2D blend space of 3 active samples with sync and a masked override layer " <<
                   plainMicroseconds << ", with look-at and two foot IK " << modifiedMicroseconds << " (the modifiers " << ( modifiedMicroseconds - plainMicroseconds ) <<
                   "), local to model plus palette " << skinMicroseconds << ", total " << ( modifiedMicroseconds + skinMicroseconds ) );
        ASSERT_TRUE( plainMicroseconds > 0.0 && modifiedMicroseconds > 0.0 );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Graph: Blend space nodes clamp or wrap their input to a range, take the settings of triangles and grids and play samples at their own speed" )
    try
    {
        ASSERT_TRUE( ready );
        static const char* const spineOnly[] = { "spine" };
        static const char* const paths[] = { "a", "b", "c", "d" };
        const TAnimationClipPtr clips[] = { ConstantClip( "a", spineOnly, 1, AxisAngle( AxisX, 0.2f ) ), ConstantClip( "b", spineOnly, 1, AxisAngle( AxisX, 0.9f ) ),
                                            ConstantClip( "c", spineOnly, 1, AxisAngle( AxisZ, 0.3f ) ), ConstantClip( "d", spineOnly, 1, AxisAngle( AxisZ, 0.6f ) ) };
        CORE::CString problem;

        // the range clamps
        static const char* const clamped =
            "{ \"format\": \"animgraph\", \"version\": 1, \"root\": \"bs\", \"parameters\": [ { \"name\": \"p\", \"type\": \"float\" } ],\n"
            "  \"nodes\": [ { \"id\": \"bs\", \"kind\": \"blendSpace1D\", \"parameter\": \"p\", \"range\": [ 0, 90 ],\n"
            "    \"samples\": [ { \"clip\": \"a\", \"at\": 0 }, { \"clip\": \"b\", \"at\": 90 } ] } ] }\n";
        TAnimationGraphDefinitionPtr graph = MakeGraph( clamped, paths, clips, 4, problem );
        ASSERT_TRUE( !graph.IsNULL() );
        CAnimationGraphInstance instance;
        ASSERT_TRUE( instance.Instantiate( graph, skeleton, TRigMappingPtr(), GUCEF_NULL, &problem ) );
        CBlendSpaceNode* space = static_cast< CBlendSpaceNode* >( instance.FindNode( "bs" ) );
        ASSERT_TRUE( GUCEF_NULL != space );
        const UInt32 p = instance.GetParameters().GetParameterIndex( "p" );
        instance.GetParameters().SetFloat( p, 120.0f );
        instance.Update( 0.01f );
        ASSERT_TRUE( 1.0f == space->GetSampleWeight( 1 ) && 0.0f == space->GetSampleWeight( 0 ) );
        instance.GetParameters().SetFloat( p, 45.0f );
        instance.Update( 0.01f );
        ASSERT_TRUE( fabsf( space->GetSampleWeight( 0 ) - 0.5f ) < 1.0e-5f );

        // the range wraps: 270 is -90 in [ -180, 180 )
        static const char* const wrapped =
            "{ \"format\": \"animgraph\", \"version\": 1, \"root\": \"bs\", \"parameters\": [ { \"name\": \"p\", \"type\": \"float\" } ],\n"
            "  \"nodes\": [ { \"id\": \"bs\", \"kind\": \"blendSpace1D\", \"parameter\": \"p\", \"range\": [ -180, 180 ], \"wrap\": true,\n"
            "    \"samples\": [ { \"clip\": \"a\", \"at\": -90 }, { \"clip\": \"b\", \"at\": 90 } ] } ] }\n";
        graph = MakeGraph( wrapped, paths, clips, 4, problem );
        ASSERT_TRUE( !graph.IsNULL() );
        CAnimationGraphInstance wrapping;
        ASSERT_TRUE( wrapping.Instantiate( graph, skeleton, TRigMappingPtr(), GUCEF_NULL, &problem ) );
        space = static_cast< CBlendSpaceNode* >( wrapping.FindNode( "bs" ) );
        wrapping.GetParameters().SetFloat( wrapping.GetParameters().GetParameterIndex( "p" ), 270.0f );
        wrapping.Update( 0.01f );
        ASSERT_TRUE( 1.0f == space->GetSampleWeight( 0 ) && 0.0f == space->GetSampleWeight( 1 ) );
        wrapping.GetParameters().SetFloat( wrapping.GetParameters().GetParameterIndex( "p" ), -270.0f );
        wrapping.Update( 0.01f );
        ASSERT_TRUE( 1.0f == space->GetSampleWeight( 1 ) );

        // wrapping needs a range
        static const char* const noRange =
            "{ \"format\": \"animgraph\", \"version\": 1, \"root\": \"bs\", \"parameters\": [ { \"name\": \"p\", \"type\": \"float\" } ],\n"
            "  \"nodes\": [ { \"id\": \"bs\", \"kind\": \"blendSpace1D\", \"parameter\": \"p\", \"wrap\": true,\n"
            "    \"samples\": [ { \"clip\": \"a\", \"at\": 0 } ] } ] }\n";
        ASSERT_TRUE( MakeGraph( noRange, paths, clips, 4, problem ).IsNULL() && problem.HasSubstr( "wrapping needs" ) > -1 );

        // explicit triangles of a 2D space: the other diagonal than the computed one
        static const char* const triangles =
            "{ \"format\": \"animgraph\", \"version\": 1, \"root\": \"bs\", \"parameters\": [ { \"name\": \"x\", \"type\": \"float\" }, { \"name\": \"y\", \"type\": \"float\" } ],\n"
            "  \"nodes\": [ { \"id\": \"bs\", \"kind\": \"blendSpace2D\", \"parameterX\": \"x\", \"parameterY\": \"y\", \"triangles\": [ [ 0, 1, 3 ], [ 1, 2, 3 ] ],\n"
            "    \"samples\": [ { \"clip\": \"a\", \"at\": [ 0, 0 ] }, { \"clip\": \"b\", \"at\": [ 1, 0 ] }, { \"clip\": \"c\", \"at\": [ 1, 1 ] }, { \"clip\": \"d\", \"at\": [ 0, 1 ] } ] } ] }\n";
        graph = MakeGraph( triangles, paths, clips, 4, problem );
        ASSERT_TRUE( !graph.IsNULL() );
        CAnimationGraphInstance triangled;
        ASSERT_TRUE( triangled.Instantiate( graph, skeleton, TRigMappingPtr(), GUCEF_NULL, &problem ) );
        space = static_cast< CBlendSpaceNode* >( triangled.FindNode( "bs" ) );
        triangled.GetParameters().SetFloat( triangled.GetParameters().GetParameterIndex( "x" ), 0.25f );
        triangled.GetParameters().SetFloat( triangled.GetParameters().GetParameterIndex( "y" ), 0.25f );
        triangled.Update( 0.01f );
        ASSERT_TRUE( fabsf( space->GetSampleWeight( 0 ) - 0.5f ) < 1.0e-5f && fabsf( space->GetSampleWeight( 1 ) - 0.25f ) < 1.0e-5f &&
                     0.0f == space->GetSampleWeight( 2 ) && fabsf( space->GetSampleWeight( 3 ) - 0.25f ) < 1.0e-5f );
        ASSERT_TRUE( MakeGraph( "{ \"format\": \"animgraph\", \"version\": 1, \"root\": \"bs\", \"parameters\": [ { \"name\": \"x\", \"type\": \"float\" }, { \"name\": \"y\", \"type\": \"float\" } ],\n"
                                "  \"nodes\": [ { \"id\": \"bs\", \"kind\": \"blendSpace2D\", \"parameterX\": \"x\", \"parameterY\": \"y\", \"triangles\": [ [ 0, 1, 7 ] ],\n"
                                "    \"samples\": [ { \"clip\": \"a\", \"at\": [ 0, 0 ] }, { \"clip\": \"b\", \"at\": [ 1, 0 ] }, { \"clip\": \"c\", \"at\": [ 1, 1 ] } ] } ] }\n",
                                paths, clips, 4, problem ).IsNULL() && problem.HasSubstr( "triangles[0]" ) > -1 );

        // a grid of a 1D space
        static const char* const grid =
            "{ \"format\": \"animgraph\", \"version\": 1, \"root\": \"bs\", \"parameters\": [ { \"name\": \"p\", \"type\": \"float\" } ],\n"
            "  \"nodes\": [ { \"id\": \"bs\", \"kind\": \"blendSpace1D\", \"parameter\": \"p\",\n"
            "    \"grid\": { \"divisions\": [ 2 ], \"min\": [ 0 ], \"max\": [ 200 ], \"elements\": [ [ [ 0, 1 ] ], [ [ 0, 0.5 ], [ 1, 0.5 ] ], [ [ 1, 1 ] ] ] },\n"
            "    \"samples\": [ { \"clip\": \"a\", \"at\": 0 }, { \"clip\": \"b\", \"at\": 200 } ] } ] }\n";
        graph = MakeGraph( grid, paths, clips, 4, problem );
        ASSERT_TRUE( !graph.IsNULL() );
        CAnimationGraphInstance gridded;
        ASSERT_TRUE( gridded.Instantiate( graph, skeleton, TRigMappingPtr(), GUCEF_NULL, &problem ) );
        space = static_cast< CBlendSpaceNode* >( gridded.FindNode( "bs" ) );
        gridded.GetParameters().SetFloat( gridded.GetParameters().GetParameterIndex( "p" ), 50.0f );
        gridded.Update( 0.01f );
        ASSERT_TRUE( fabsf( space->GetSampleWeight( 0 ) - 0.75f ) < 1.0e-5f && fabsf( space->GetSampleWeight( 1 ) - 0.25f ) < 1.0e-5f );
        CPose pose( skeleton->GetBoneCount() );
        ASSERT_TRUE( gridded.Evaluate( pose ) );
        ASSERT_TRUE( MakeGraph( "{ \"format\": \"animgraph\", \"version\": 1, \"root\": \"bs\", \"parameters\": [ { \"name\": \"p\", \"type\": \"float\" } ],\n"
                                "  \"nodes\": [ { \"id\": \"bs\", \"kind\": \"blendSpace1D\", \"parameter\": \"p\",\n"
                                "    \"grid\": { \"divisions\": [ 2 ], \"min\": [ 0 ], \"max\": [ 200 ], \"elements\": [ [ [ 0, 1 ] ] ] },\n"
                                "    \"samples\": [ { \"clip\": \"a\", \"at\": 0 } ] } ] }\n", paths, clips, 4, problem ).IsNULL() && problem.HasSubstr( "grid.elements" ) > -1 );

        // the speed of a sample: a clip of 1 s that plays at 2 covers half of it in 0.25 s
        static const char* const fast =
            "{ \"format\": \"animgraph\", \"version\": 1, \"root\": \"bs\", \"parameters\": [ { \"name\": \"p\", \"type\": \"float\" } ],\n"
            "  \"nodes\": [ { \"id\": \"bs\", \"kind\": \"blendSpace1D\", \"parameter\": \"p\", \"samples\": [ { \"clip\": \"a\", \"at\": 0, \"speed\": 2 } ] } ] }\n";
        graph = MakeGraph( fast, paths, clips, 4, problem );
        ASSERT_TRUE( !graph.IsNULL() );
        CAnimationGraphInstance racing;
        ASSERT_TRUE( racing.Instantiate( graph, skeleton, TRigMappingPtr(), GUCEF_NULL, &problem ) );
        racing.Update( 0.25f );
        ASSERT_TRUE( fabsf( racing.FindNode( "bs" )->GetNormalizedTime() - 0.5f ) < 1.0e-4f );
        ASSERT_TRUE( MakeGraph( "{ \"format\": \"animgraph\", \"version\": 1, \"root\": \"bs\", \"parameters\": [ { \"name\": \"p\", \"type\": \"float\" } ],\n"
                                "  \"nodes\": [ { \"id\": \"bs\", \"kind\": \"blendSpace1D\", \"parameter\": \"p\", \"samples\": [ { \"clip\": \"a\", \"at\": 0, \"speed\": 0 } ] } ] }\n",
                                paths, clips, 4, problem ).IsNULL() && problem.HasSubstr( "speed" ) > -1 );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Graph: Blend space nodes smooth their input and move the sample weights towards the weights of the input at a set speed" )
    try
    {
        ASSERT_TRUE( ready );
        static const char* const spineOnly[] = { "spine" };
        static const char* const paths[] = { "a", "b" };
        const TAnimationClipPtr clips[] = { ConstantClip( "a", spineOnly, 1, AxisAngle( AxisX, 0.2f ) ), ConstantClip( "b", spineOnly, 1, AxisAngle( AxisX, 0.9f ) ) };
        CORE::CString problem;

        // weights move by 'weightSpeed' per second without easing
        static const char* const moving =
            "{ \"format\": \"animgraph\", \"version\": 1, \"root\": \"bs\", \"parameters\": [ { \"name\": \"p\", \"type\": \"float\" } ],\n"
            "  \"nodes\": [ { \"id\": \"bs\", \"kind\": \"blendSpace1D\", \"parameter\": \"p\", \"weightSpeed\": 2, \"weightEaseInOut\": false,\n"
            "    \"samples\": [ { \"clip\": \"a\", \"at\": 0 }, { \"clip\": \"b\", \"at\": 100 } ] } ] }\n";
        TAnimationGraphDefinitionPtr graph = MakeGraph( moving, paths, clips, 2, problem );
        ASSERT_TRUE( !graph.IsNULL() );
        CAnimationGraphInstance instance;
        ASSERT_TRUE( instance.Instantiate( graph, skeleton, TRigMappingPtr(), GUCEF_NULL, &problem ) );
        CBlendSpaceNode* space = static_cast< CBlendSpaceNode* >( instance.FindNode( "bs" ) );
        ASSERT_TRUE( GUCEF_NULL != space );
        const UInt32 p = instance.GetParameters().GetParameterIndex( "p" );
        instance.Update( 0.1f );
        ASSERT_TRUE( 1.0f == space->GetSampleWeight( 0 ) );
        instance.GetParameters().SetFloat( p, 100.0f );
        instance.Update( 0.25f );
        ASSERT_TRUE( fabsf( space->GetSampleWeight( 0 ) - 0.5f ) < 1.0e-5f && fabsf( space->GetSampleWeight( 1 ) - 0.5f ) < 1.0e-5f );
        instance.Update( 0.25f );
        ASSERT_TRUE( 0.0f == space->GetSampleWeight( 0 ) && fabsf( space->GetSampleWeight( 1 ) - 1.0f ) < 1.0e-5f );

        // with easing a share of the remaining distance per update
        static const char* const easing =
            "{ \"format\": \"animgraph\", \"version\": 1, \"root\": \"bs\", \"parameters\": [ { \"name\": \"p\", \"type\": \"float\" } ],\n"
            "  \"nodes\": [ { \"id\": \"bs\", \"kind\": \"blendSpace1D\", \"parameter\": \"p\", \"weightSpeed\": 2,\n"
            "    \"samples\": [ { \"clip\": \"a\", \"at\": 0 }, { \"clip\": \"b\", \"at\": 100 } ] } ] }\n";
        graph = MakeGraph( easing, paths, clips, 2, problem );
        ASSERT_TRUE( !graph.IsNULL() );
        CAnimationGraphInstance eased;
        ASSERT_TRUE( eased.Instantiate( graph, skeleton, TRigMappingPtr(), GUCEF_NULL, &problem ) );
        space = static_cast< CBlendSpaceNode* >( eased.FindNode( "bs" ) );
        eased.Update( 0.1f );
        eased.GetParameters().SetFloat( eased.GetParameters().GetParameterIndex( "p" ), 100.0f );
        eased.Update( 0.25f );
        ASSERT_TRUE( fabsf( space->GetSampleWeight( 1 ) - 0.5f ) < 1.0e-5f );
        eased.Update( 0.25f );
        ASSERT_TRUE( fabsf( space->GetSampleWeight( 1 ) - 0.75f ) < 1.0e-5f );

        // smoothing of the input: a step of the parameter reaches the blend over the filter time
        static const char* const smoothed =
            "{ \"format\": \"animgraph\", \"version\": 1, \"root\": \"bs\", \"parameters\": [ { \"name\": \"p\", \"type\": \"float\" } ],\n"
            "  \"nodes\": [ { \"id\": \"bs\", \"kind\": \"blendSpace1D\", \"parameter\": \"p\", \"smoothing\": [ { \"type\": \"average\", \"time\": 0.5 } ],\n"
            "    \"samples\": [ { \"clip\": \"a\", \"at\": 0 }, { \"clip\": \"b\", \"at\": 100 } ] } ] }\n";
        graph = MakeGraph( smoothed, paths, clips, 2, problem );
        ASSERT_TRUE( !graph.IsNULL() );
        CAnimationGraphInstance smooth;
        ASSERT_TRUE( smooth.Instantiate( graph, skeleton, TRigMappingPtr(), GUCEF_NULL, &problem ) );
        space = static_cast< CBlendSpaceNode* >( smooth.FindNode( "bs" ) );
        const UInt32 q = smooth.GetParameters().GetParameterIndex( "p" );
        for ( UInt32 i=0; i<10; ++i )
            smooth.Update( 0.1f );
        smooth.GetParameters().SetFloat( q, 100.0f );
        smooth.Update( 0.1f );
        ASSERT_TRUE( fabsf( space->GetSampleWeight( 1 ) - 0.2f ) < 1.0e-4f );
        for ( UInt32 i=0; i<4; ++i )
            smooth.Update( 0.1f );
        ASSERT_TRUE( fabsf( space->GetSampleWeight( 1 ) - 1.0f ) < 1.0e-4f );

        // invalid settings are refused with the member in the problem
        ASSERT_TRUE( MakeGraph( "{ \"format\": \"animgraph\", \"version\": 1, \"root\": \"bs\", \"parameters\": [ { \"name\": \"p\", \"type\": \"float\" } ],\n"
                                "  \"nodes\": [ { \"id\": \"bs\", \"kind\": \"blendSpace1D\", \"parameter\": \"p\", \"smoothing\": [ { \"type\": \"bouncy\", \"time\": 1 } ],\n"
                                "    \"samples\": [ { \"clip\": \"a\", \"at\": 0 } ] } ] }\n", paths, clips, 2, problem ).IsNULL() && problem.HasSubstr( "smoothing[0].type" ) > -1 );
        ASSERT_TRUE( MakeGraph( "{ \"format\": \"animgraph\", \"version\": 1, \"root\": \"bs\", \"parameters\": [ { \"name\": \"p\", \"type\": \"float\" } ],\n"
                                "  \"nodes\": [ { \"id\": \"bs\", \"kind\": \"blendSpace1D\", \"parameter\": \"p\", \"weightSpeed\": -1,\n"
                                "    \"samples\": [ { \"clip\": \"a\", \"at\": 0 } ] } ] }\n", paths, clips, 2, problem ).IsNULL() && problem.HasSubstr( "weightSpeed" ) > -1 );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Graph: Transitions fire by remaining seconds, blend over a share of the source, start the destination at an offset and wait for exit times beyond one loop" )
    try
    {
        ASSERT_TRUE( ready );
        ASSERT_TRUE( "SmoothStep" == EasingToString( MATH::EASING_SMOOTHSTEP ) );
        MATH::TEasingFunction easing = MATH::EASING_LINEAR;
        ASSERT_TRUE( EasingFromString( "SmoothStep", easing ) && MATH::EASING_SMOOTHSTEP == easing );
        ASSERT_TRUE( fabsf( MATH::Ease( easing, 0.25f ) - 0.15625f ) < 1.0e-6f );

        static const char* const paths[] = { "a", "b" };
        const TAnimationClipPtr clips[] = { RampClip( "a", "spine", AxisX, 1.0f, 2.0f, true ), RampClip( "b", "spine", AxisZ, 1.0f, 2.0f, true ) };
        static const char* const shortPaths[] = { "a", "b" };
        const TAnimationClipPtr shortClips[] = { RampClip( "a", "spine", AxisX, 1.0f, 1.0f, true ), RampClip( "b", "spine", AxisZ, 1.0f, 1.0f, true ) };
        static const char* const head =
            "{ \"format\": \"animgraph\", \"version\": 1, \"root\": \"sm\",\n"
            "  \"parameters\": [ { \"name\": \"go\", \"type\": \"trigger\" }, { \"name\": \"flag\", \"type\": \"bool\" } ],\n"
            "  \"nodes\": [ { \"id\": \"a\", \"kind\": \"clip\", \"clip\": \"a\" }, { \"id\": \"b\", \"kind\": \"clip\", \"clip\": \"b\" },\n"
            "    { \"id\": \"sm\", \"kind\": \"stateMachine\", \"entry\": \"A\",\n"
            "      \"states\": [ { \"id\": \"A\", \"node\": \"a\" }, { \"id\": \"B\", \"node\": \"b\" } ],\n"
            "      \"transitions\": [ ";
        static const char* const tail = " ] } ] }\n";
        CORE::CString problem;

        // remaining seconds: the source is 2 s long and loops, the transition may fire in the last 0.5 s of a loop
        {
            const CORE::CString text = CORE::CString( head ) + "{ \"from\": \"A\", \"to\": \"B\", \"exitRemaining\": 0.5 }" + tail;
            TAnimationGraphDefinitionPtr graph = MakeGraph( text.C_String(), paths, clips, 2, problem );
            ASSERT_TRUE( !graph.IsNULL() );
            CAnimationGraphInstance instance;
            ASSERT_TRUE( instance.Instantiate( graph, skeleton, TRigMappingPtr(), GUCEF_NULL, &problem ) );
            CStateMachineNode* machine = StateMachineOf( instance, "sm" );
            ASSERT_TRUE( GUCEF_NULL != machine );
            instance.Update( 1.4f );
            ASSERT_TRUE( 0 == machine->GetCurrentState() );
            instance.Update( 0.2f );
            ASSERT_TRUE( 1 == machine->GetCurrentState() );
        }

        // a duration as a share of the source: 0.25 of 2 s, half way after 0.25 s
        {
            const CORE::CString text = CORE::CString( head ) + "{ \"from\": \"A\", \"to\": \"B\", \"when\": [ [ { \"param\": \"go\" } ] ], \"durationFraction\": 0.25, \"duration\": 9 }" + tail;
            TAnimationGraphDefinitionPtr graph = MakeGraph( text.C_String(), paths, clips, 2, problem );
            ASSERT_TRUE( !graph.IsNULL() );
            CAnimationGraphInstance instance;
            ASSERT_TRUE( instance.Instantiate( graph, skeleton, TRigMappingPtr(), GUCEF_NULL, &problem ) );
            CStateMachineNode* machine = StateMachineOf( instance, "sm" );
            instance.Update( 0.01f );
            instance.GetParameters().SetTrigger( instance.GetParameters().GetParameterIndex( "go" ) );
            instance.Update( 0.01f );
            ASSERT_TRUE( 1 == machine->GetCurrentState() && 1 == machine->GetRunningTransitionCount() );
            instance.Update( 0.25f );
            ASSERT_TRUE( fabsf( machine->GetStateWeight( 1 ) - 0.5f ) < 1.0e-4f );
            instance.Update( 0.25f );
            ASSERT_TRUE( 0 == machine->GetRunningTransitionCount() );
        }

        // an offset: the destination starts half way through its clip
        {
            const CORE::CString text = CORE::CString( head ) + "{ \"from\": \"A\", \"to\": \"B\", \"when\": [ [ { \"param\": \"go\" } ] ], \"offset\": 0.5 }" + tail;
            TAnimationGraphDefinitionPtr graph = MakeGraph( text.C_String(), paths, clips, 2, problem );
            ASSERT_TRUE( !graph.IsNULL() );
            CAnimationGraphInstance instance;
            ASSERT_TRUE( instance.Instantiate( graph, skeleton, TRigMappingPtr(), GUCEF_NULL, &problem ) );
            instance.Update( 0.01f );
            instance.GetParameters().SetTrigger( instance.GetParameters().GetParameterIndex( "go" ) );
            instance.Update( 0.01f );
            ASSERT_TRUE( fabsf( instance.FindNode( "b" )->GetNormalizedTime() - 0.5f ) < 1.0e-4f );
            instance.Update( 0.5f );
            ASSERT_TRUE( fabsf( instance.FindNode( "b" )->GetNormalizedTime() - 0.75f ) < 1.0e-3f );
        }

        // an exit time beyond one: the source loops every second, 1.5 is reached half way through the second loop
        {
            const CORE::CString text = CORE::CString( head ) + "{ \"from\": \"A\", \"to\": \"B\", \"exitTime\": 1.5 }" + tail;
            TAnimationGraphDefinitionPtr graph = MakeGraph( text.C_String(), shortPaths, shortClips, 2, problem );
            ASSERT_TRUE( !graph.IsNULL() );
            CAnimationGraphInstance instance;
            ASSERT_TRUE( instance.Instantiate( graph, skeleton, TRigMappingPtr(), GUCEF_NULL, &problem ) );
            CStateMachineNode* machine = StateMachineOf( instance, "sm" );
            instance.Update( 0.9f );
            ASSERT_TRUE( 0 == machine->GetCurrentState() );
            instance.Update( 0.3f );
            ASSERT_TRUE( 0 == machine->GetCurrentState() );
            instance.Update( 0.35f );
            ASSERT_TRUE( 1 == machine->GetCurrentState() );
        }

        // an exit time below one that a condition blocked in the first loop fires at that share of the second
        {
            const CORE::CString text = CORE::CString( head ) + "{ \"from\": \"A\", \"to\": \"B\", \"exitTime\": 0.9, \"when\": [ [ { \"param\": \"flag\" } ] ] }" + tail;
            TAnimationGraphDefinitionPtr graph = MakeGraph( text.C_String(), shortPaths, shortClips, 2, problem );
            ASSERT_TRUE( !graph.IsNULL() );
            CAnimationGraphInstance instance;
            ASSERT_TRUE( instance.Instantiate( graph, skeleton, TRigMappingPtr(), GUCEF_NULL, &problem ) );
            CStateMachineNode* machine = StateMachineOf( instance, "sm" );
            instance.Update( 0.95f );
            instance.Update( 0.1f );
            instance.GetParameters().SetBool( instance.GetParameters().GetParameterIndex( "flag" ), true );
            instance.Update( 0.5f );
            ASSERT_TRUE( 0 == machine->GetCurrentState() );
            instance.Update( 0.4f );
            ASSERT_TRUE( 1 == machine->GetCurrentState() );
        }

        // the new members are checked
        {
            const CORE::CString text = CORE::CString( head ) + "{ \"from\": \"A\", \"to\": \"B\", \"exitRemaining\": -1 }" + tail;
            ASSERT_TRUE( MakeGraph( text.C_String(), paths, clips, 2, problem ).IsNULL() && problem.HasSubstr( "exitRemaining" ) > -1 );
            const CORE::CString offset = CORE::CString( head ) + "{ \"from\": \"A\", \"to\": \"B\", \"exitTime\": 1, \"offset\": 2 }" + tail;
            ASSERT_TRUE( MakeGraph( offset.C_String(), paths, clips, 2, problem ).IsNULL() && problem.HasSubstr( "offset" ) > -1 );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Graph: The rate scale in the extras of a clip multiplies the speed of the clip node" )
    try
    {
        ASSERT_TRUE( ready );
        static const char* const rateText =
            "{ \"format\": \"animgraph\", \"version\": 1, \"root\": \"ramp\",\n"
            "  \"nodes\": [ { \"id\": \"ramp\", \"kind\": \"clip\", \"clip\": \"ramp\", \"loop\": \"once\", \"speed\": 1.5 } ] }\n";
        static const char* const paths[] = { "ramp" };
        CORE::CString problem;
        for ( UInt32 pass=0; pass<2; ++pass )
        {
            // the clip turns the spine at 0.2 radians per second; pass 1 carries the rate scale 2
            const TAnimationClipPtr clips[] = { RampClip( "ramp", "spine", AxisX, 0.2f, 4.0f, false ) };
            ASSERT_TRUE( !clips[ 0 ].IsNULL() );
            if ( 1 == pass )
                const_cast< CAnimationClip& >( *clips[ 0 ] ).GetExtras().SetAttribute( "rateScale", 2.0f );
            TAnimationGraphDefinitionPtr graph = MakeGraph( rateText, paths, clips, 1, problem );
            ASSERT_TRUE( !graph.IsNULL() );
            CAnimationGraphInstance instance;
            ASSERT_TRUE( instance.Instantiate( graph, skeleton, TRigMappingPtr(), GUCEF_NULL, &problem ) );
            instance.Update( 1.0f );
            CPose pose( skeleton->GetBoneCount() );
            ASSERT_TRUE( instance.Evaluate( pose ) );
            // one second of the clip node speed 1.5, times the rate scale of the clip
            const Float32 seconds = 1.5f * ( 0 == pass ? 1.0f : 2.0f );
            ASSERT_TRUE( RotationsClose( pose.GetRotation( spine ), AxisAngle( AxisX, 0.2f * seconds ), 1.0e-4f ) );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
