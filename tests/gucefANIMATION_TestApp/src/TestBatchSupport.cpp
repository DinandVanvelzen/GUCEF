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
#include <string.h>

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#include "gucefCORE_CTEventHandlerFunctor.h"
#define GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#endif /* GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#include "TestRigSupport.h"
#include "TestBatchSupport.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ANIMATION;

typedef MATH::TFloat32Vector3D TVector;
typedef MATH::TFloat32Quaternion TQuaternion;

namespace {

template < typename T >
CORE::CTSharedPtr< const T, MT::CMutex >
Share( T* object )
{
    return CORE::CTSharedPtr< const T, MT::CMutex >( CORE::CTSharedPtr< T, MT::CMutex >( object ) );
}

TQuaternion
AxisAngle( const TVector& axis, Float32 radians )
{
    const TVector a = axis.Normalized();
    const Float32 s = sinf( 0.5f * radians );
    return TQuaternion::FromXYZW( a.x * s, a.y * s, a.z * s, cosf( 0.5f * radians ) );
}

struct STestEvent
{
    Float32 time;
    const char* name;
    const char* text;
};

/** A skeleton space clip in which 'bone' turns about 'axis' at 'rate' radians per second, with events and markers */
bool
MakeRampClip( CAnimationClip& clip                    ,
              const CSkeletonDefinition& skeleton     ,
              const char* name                        ,
              const char* bone                        ,
              const TVector& axis                     ,
              Float32 rate                            ,
              Float32 duration                        ,
              bool loop                               ,
              const STestEvent* events                ,
              UInt32 eventCount                       ,
              const STestEvent* markers               ,
              UInt32 markerCount                      )
{
    clip.Clear();
    clip.GetInfo().name = name;
    clip.GetInfo().duration = duration;
    clip.GetInfo().frameRate = 30.0f;
    clip.GetInfo().loop = loop;
    clip.GetInfo().space = ANIMATIONCLIPSPACE_SKELETON;
    const Int32 boneIndex = skeleton.FindBone( bone );
    if ( boneIndex < 0 )
        return false;
    const TQuaternion bind = skeleton.GetBone( static_cast< UInt32 >( boneIndex ) ).bindLocal.rotation;
    const UInt32 frames = static_cast< UInt32 >( floorf( duration * 30.0f + 0.5f ) ) + 1;
    GUCEF::vector< TQuaternion > rotations( frames );
    for ( UInt32 f=0; f<frames; ++f )
        rotations[ f ] = bind * AxisAngle( axis, rate * static_cast< Float32 >( f ) / 30.0f );
    CRotationTrack track;
    if ( !track.SetUniform( 30.0f, &rotations[ 0 ], frames ) || !clip.AddRotationTrack( bone, track ) )
        return false;
    for ( UInt32 e=0; e<eventCount; ++e )
    {
        if ( !clip.GetEvents().AddEvent( events[ e ].time, events[ e ].name, static_cast< Int32 >( e ), 0.5f,
                                         GUCEF_NULL != events[ e ].text ? CORE::CString( events[ e ].text ) : CORE::CString::Empty ) )
            return false;
    }
    for ( UInt32 m=0; m<markerCount; ++m )
    {
        if ( !clip.GetSyncMarkers().AddMarker( markers[ m ].time, markers[ m ].name ) )
            return false;
    }
    return true;
}

const UInt32 SceneClipCount = 7;
const char* const SceneClipPaths[ SceneClipCount ] = {
    "clips/humanoid/locomotion/idle.gucanim", "clips/humanoid/locomotion/walk.gucanim", "clips/humanoid/locomotion/run.gucanim",
    "clips/humanoid/locomotion/jump.gucanim", "clips/humanoid/combat/dodge-roll.gucanim", "clips/humanoid/gestures/wave.gucanim",
    "clips/humanoid/combat/shoot.gucanim" };

/** The clips: idle, walk and run in role space (played through the retarget binding), the others in skeleton space */
bool
MakeSceneClips( const CSkeletonDefinition& skeleton, const CRigMapping& mapping, TAnimationClipPtr* clips, CORE::CString& problem )
{
    static const STestEvent walkSteps[] = { { 0.1f, "footstep", "left" }, { 0.6f, "footstep", "right" } };
    static const STestEvent runSteps[] = { { 0.05f, "footstep", "left" }, { 0.35f, "footstep", "right" } };
    static const STestEvent walkMarkers[] = { { 0.1f, "LeftFootDown", GUCEF_NULL }, { 0.6f, "RightFootDown", GUCEF_NULL } };
    static const STestEvent runMarkers[] = { { 0.05f, "LeftFootDown", GUCEF_NULL }, { 0.35f, "RightFootDown", GUCEF_NULL } };
    static const STestEvent jumpEvents[] = { { 0.1f, "takeoff", GUCEF_NULL }, { 0.6f, "land", GUCEF_NULL } };
    static const STestEvent rollEvents[] = { { 0.3f, "roll", GUCEF_NULL } };
    static const STestEvent shootEvents[] = { { 0.05f, "fire", "rifle" } };
    const TVector axisX( 1.0f, 0.0f, 0.0f );
    const TVector axisZ( 0.0f, 0.0f, 1.0f );

    CAnimationClip source[ SceneClipCount ];
    bool ok = MakeRampClip( source[ 0 ], skeleton, "idle", "Spine", axisX, 0.1f, 1.0f, true, GUCEF_NULL, 0, GUCEF_NULL, 0 ) &&
              MakeRampClip( source[ 1 ], skeleton, "walk", "LeftUpperLeg", axisX, 1.0f, 1.0f, true, walkSteps, 2, walkMarkers, 2 ) &&
              MakeRampClip( source[ 2 ], skeleton, "run", "LeftUpperLeg", axisX, 2.5f, 0.6f, true, runSteps, 2, runMarkers, 2 ) &&
              MakeRampClip( source[ 3 ], skeleton, "jump", "Hips", axisZ, 0.5f, 0.8f, false, jumpEvents, 2, GUCEF_NULL, 0 ) &&
              MakeRampClip( source[ 4 ], skeleton, "dodge-roll", "Hips", axisX, 6.0f, 0.7f, false, rollEvents, 1, GUCEF_NULL, 0 ) &&
              MakeRampClip( source[ 5 ], skeleton, "wave", "RightUpperArm", axisZ, 2.0f, 1.2f, false, GUCEF_NULL, 0, GUCEF_NULL, 0 ) &&
              MakeRampClip( source[ 6 ], skeleton, "shoot", "RightUpperArm", axisX, 3.0f, 0.3f, false, shootEvents, 1, GUCEF_NULL, 0 );
    if ( !ok )
    {
        problem = "the scene clips could not be made";
        return false;
    }
    CRetargeter retargeter( CAnimationGlobal::Instance()->GetRigProfileRegistry() );
    for ( UInt32 c=0; c<SceneClipCount; ++c )
    {
        if ( c < 3 )
        {
            CAnimationClip* roleClip = GUCEF_NEW CAnimationClip();
            clips[ c ] = Share( roleClip );
            if ( !retargeter.ToRoleSpace( source[ c ], skeleton, mapping, "humanoid", *roleClip ) )
            {
                problem = "the role space form of a locomotion clip could not be made";
                return false;
            }
        }
        else
        {
            clips[ c ] = Share( GUCEF_NEW CAnimationClip( source[ c ] ) );
        }
    }
    return true;
}

const char* const SceneGraphText =
    "{\n"
    "  \"format\": \"animgraph\", \"version\": 1, \"profile\": \"humanoid\",\n"
    "  \"parameters\": [\n"
    "    { \"name\": \"speed\", \"type\": \"float\", \"default\": 0.0, \"min\": 0.0, \"max\": 6.0 },\n"
    "    { \"name\": \"grounded\", \"type\": \"bool\", \"default\": true },\n"
    "    { \"name\": \"aim\", \"type\": \"float\", \"default\": 0.0, \"min\": 0.0, \"max\": 1.0 },\n"
    "    { \"name\": \"jump\", \"type\": \"trigger\" },\n"
    "    { \"name\": \"dodge\", \"type\": \"trigger\" },\n"
    "    { \"name\": \"wave\", \"type\": \"trigger\" },\n"
    "    { \"name\": \"shoot\", \"type\": \"trigger\" },\n"
    "    { \"name\": \"look\", \"type\": \"float\", \"default\": 0.0, \"min\": 0.0, \"max\": 1.0 },\n"
    "    { \"name\": \"lookTarget\", \"type\": \"vector3\" },\n"
    "    { \"name\": \"footTarget\", \"type\": \"vector3\" }\n"
    "  ],\n"
    "  \"root\": \"layers\",\n"
    "  \"nodes\": [\n"
    "    { \"id\": \"locomotion\", \"kind\": \"blendSpace1D\", \"parameter\": \"speed\",\n"
    "      \"samples\": [ { \"clip\": \"clips/humanoid/locomotion/idle.gucanim\", \"at\": 0.0 },\n"
    "                   { \"clip\": \"clips/humanoid/locomotion/walk.gucanim\", \"at\": 1.5 },\n"
    "                   { \"clip\": \"clips/humanoid/locomotion/run.gucanim\", \"at\": 4.5 } ] },\n"
    "    { \"id\": \"jumpClip\", \"kind\": \"clip\", \"clip\": \"clips/humanoid/locomotion/jump.gucanim\", \"loop\": \"once\" },\n"
    "    { \"id\": \"dodgeClip\", \"kind\": \"clip\", \"clip\": \"clips/humanoid/combat/dodge-roll.gucanim\", \"loop\": \"once\" },\n"
    "    { \"id\": \"waveClip\", \"kind\": \"clip\", \"clip\": \"clips/humanoid/gestures/wave.gucanim\", \"loop\": \"once\" },\n"
    "    { \"id\": \"baseStates\", \"kind\": \"stateMachine\", \"entry\": \"Move\", \"stackCapacity\": 4,\n"
    "      \"states\": [ { \"id\": \"Move\", \"node\": \"locomotion\" }, { \"id\": \"Jump\", \"node\": \"jumpClip\" },\n"
    "                  { \"id\": \"Dodge\", \"node\": \"dodgeClip\" }, { \"id\": \"Wave\", \"node\": \"waveClip\" } ],\n"
    "      \"transitions\": [\n"
    "        { \"from\": \"any\", \"to\": \"Dodge\", \"when\": [ [ { \"param\": \"dodge\" }, { \"param\": \"grounded\" } ] ], \"duration\": 0.1, \"curve\": \"EaseOutQuad\", \"priority\": -10 },\n"
    "        { \"from\": \"any\", \"to\": \"Jump\", \"when\": [ [ { \"param\": \"jump\" }, { \"param\": \"grounded\" } ] ], \"duration\": 0.1, \"priority\": -5 },\n"
    "        { \"from\": \"Move\", \"to\": \"Wave\", \"when\": [ [ { \"param\": \"wave\" }, { \"param\": \"speed\", \"op\": \"<\", \"value\": 0.5 } ] ], \"duration\": 0.2, \"interruption\": \"source\" },\n"
    "        { \"from\": \"Wave\", \"to\": \"Move\", \"when\": [ [ { \"param\": \"speed\", \"op\": \">\", \"value\": 1.0 } ] ], \"duration\": 0.2 },\n"
    "        { \"from\": \"Wave\", \"to\": \"Move\", \"exitTime\": 0.9, \"duration\": 0.25 },\n"
    "        { \"from\": \"Jump\", \"to\": \"Move\", \"exitTime\": 0.85, \"duration\": 0.15 },\n"
    "        { \"from\": \"Dodge\", \"to\": \"Move\", \"exitTime\": 0.85, \"duration\": 0.2, \"interruption\": \"destination\" } ] },\n"
    "    { \"id\": \"shootClip\", \"kind\": \"clip\", \"clip\": \"clips/humanoid/combat/shoot.gucanim\", \"loop\": \"once\", \"restartOn\": \"shoot\" },\n"
    "    { \"id\": \"breathing\", \"kind\": \"modifier\", \"type\": \"breathing\",\n"
    "      \"settings\": { \"bones\": [ \"Spine\", \"Chest\" ], \"weights\": [ 0.4, 1.0 ], \"rate\": 12, \"depth\": 1.5 } },\n"
    "    { \"id\": \"lookAt\", \"kind\": \"modifier\", \"type\": \"lookAt\", \"weightParam\": \"look\",\n"
    "      \"settings\": { \"target\": \"lookTarget\", \"chain\": [ \"Chest\", \"Neck\", \"Head\" ], \"weights\": [ 0.2, 0.3, 0.5 ],\n"
    "                    \"maxAngle\": 80, \"fadeAngle\": 20, \"smoothTime\": 0.15 } },\n"
    "    { \"id\": \"leftFoot\", \"kind\": \"modifier\", \"type\": \"twoBoneIk\",\n"
    "      \"settings\": { \"upper\": \"LeftUpperLeg\", \"lower\": \"LeftLowerLeg\", \"end\": \"LeftFoot\", \"target\": \"footTarget\", \"poleOffset\": [ 0, 0, 1 ] } },\n"
    "    { \"id\": \"layers\", \"kind\": \"layer\", \"base\": \"baseStates\",\n"
    "      \"layers\": [ { \"input\": \"shootClip\", \"mode\": \"override\", \"mask\": \"upper-body\", \"weightParam\": \"aim\" } ],\n"
    "      \"post\": [ \"breathing\", \"lookAt\", \"leftFoot\" ] }\n"
    "  ]\n"
    "}\n";

const char* const PureGraphText =
    "{\n"
    "  \"format\": \"animgraph\", \"version\": 1, \"profile\": \"humanoid\",\n"
    "  \"parameters\": [\n"
    "    { \"name\": \"speed\", \"type\": \"float\", \"default\": 2.0, \"min\": 0.0, \"max\": 6.0 },\n"
    "    { \"name\": \"aim\", \"type\": \"float\", \"default\": 0.5, \"min\": 0.0, \"max\": 1.0 }\n"
    "  ],\n"
    "  \"root\": \"layers\",\n"
    "  \"nodes\": [\n"
    "    { \"id\": \"locomotion\", \"kind\": \"blendSpace1D\", \"parameter\": \"speed\",\n"
    "      \"samples\": [ { \"clip\": \"clips/humanoid/locomotion/idle.gucanim\", \"at\": 0.0 },\n"
    "                   { \"clip\": \"clips/humanoid/locomotion/walk.gucanim\", \"at\": 1.5 },\n"
    "                   { \"clip\": \"clips/humanoid/locomotion/run.gucanim\", \"at\": 4.5 } ] },\n"
    "    { \"id\": \"waveClip\", \"kind\": \"clip\", \"clip\": \"clips/humanoid/gestures/wave.gucanim\" },\n"
    "    { \"id\": \"layers\", \"kind\": \"layer\", \"base\": \"locomotion\",\n"
    "      \"layers\": [ { \"input\": \"waveClip\", \"mode\": \"override\", \"mask\": \"upper-body\", \"weightParam\": \"aim\" } ] }\n"
    "  ]\n"
    "}\n";

TAnimationGraphDefinitionPtr
ReadSceneGraph( const char* text, const TAnimationClipPtr* clips, CORE::CString& problem )
{
    CAnimationGraphDefinition* graph = GUCEF_NEW CAnimationGraphDefinition();
    const TAnimationGraphDefinitionPtr graphPtr = Share( graph );
    const CORE::CString source( text );
    CORE::CDynamicBuffer buffer;
    buffer.CopyFrom( source.ByteSize() - 1, source.C_String() );
    CORE::CDynamicBufferAccess access( buffer );
    if ( !CAnimationJsonCodec().ReadGraph( access, *graph, &problem ) )
        return TAnimationGraphDefinitionPtr();
    for ( UInt32 c=0; c<SceneClipCount; ++c )
        graph->SetClip( SceneClipPaths[ c ], clips[ c ] );
    return graphPtr;
}

}  /* namespace */

/*-------------------------------------------------------------------------*/

bool
MakeTestBatchScene( STestBatchScene& scene, CORE::CString& problem )
{
    CTestRig rig;
    STestBodyOptions options;
    options.generic = false;
    options.fingers = false;
    TTestRoleMap bones;
    AddTestBody( rig, options, bones );
    CSkeletonDefinition* skeleton = GUCEF_NEW CSkeletonDefinition();
    scene.skeleton = Share( skeleton );
    if ( !rig.Build( *skeleton, "test/batch-humanoid" ) )
    {
        problem = "the humanoid could not be built";
        return false;
    }
    CRigMapping* mapping = GUCEF_NEW CRigMapping();
    scene.mapping = Share( mapping );
    mapping->SetSkeleton( *skeleton );
    CRigMapping::SBinding& binding = mapping->GetOrAddBinding( "humanoid" );
    TTestRoleMap::const_iterator i = bones.begin();
    while ( i != bones.end() )
    {
        if ( skeleton->FindBone( (*i).second ) >= 0 )
            binding.roles[ (*i).first ] = (*i).second;
        ++i;
    }

    TAnimationClipPtr clips[ SceneClipCount ];
    if ( !MakeSceneClips( *skeleton, *mapping, clips, problem ) )
        return false;
    scene.graph = ReadSceneGraph( SceneGraphText, clips, problem );
    if ( scene.graph.IsNULL() )
        return false;
    scene.pureGraph = ReadSceneGraph( PureGraphText, clips, problem );
    return !scene.pureGraph.IsNULL();
}

/*-------------------------------------------------------------------------*/

void
DriveTestBatchParameters( CAnimationGraphInstance& instance, UInt32 character, UInt32 frame )
{
    // the indices of the parameters of the scene graph, looked up on the first call (warm-up)
    static bool resolved = false;
    static UInt32 Speed = 0, Aim = 0, Jump = 0, Dodge = 0, Wave = 0, Shoot = 0, Look = 0, LookTarget = 0, FootTarget = 0;
    CAnimationParameterBlock& parameters = instance.GetParameters();
    if ( !resolved )
    {
        Speed = parameters.GetParameterIndex( "speed" );
        Aim = parameters.GetParameterIndex( "aim" );
        Jump = parameters.GetParameterIndex( "jump" );
        Dodge = parameters.GetParameterIndex( "dodge" );
        Wave = parameters.GetParameterIndex( "wave" );
        Shoot = parameters.GetParameterIndex( "shoot" );
        Look = parameters.GetParameterIndex( "look" );
        LookTarget = parameters.GetParameterIndex( "lookTarget" );
        FootTarget = parameters.GetParameterIndex( "footTarget" );
        resolved = true;
    }
    const Float32 t = static_cast< Float32 >( frame ) * 0.0333f;
    const Float32 phase = static_cast< Float32 >( character );
    const UInt32 k = frame + 7 * character;
    parameters.SetFloat( Speed, 0 == ( k / 120 ) % 3 ? 0.0f : 3.0f + 2.5f * sinf( t + phase ) );
    parameters.SetFloat( Aim, 0 == ( k / 200 ) % 2 ? 0.0f : 1.0f );
    parameters.SetFloat( Look, 0.5f + 0.5f * sinf( 0.7f * t + phase ) );
    parameters.SetVector3( LookTarget, 2.0f * sinf( 0.3f * t + phase ), 1.6f, 2.0f );
    parameters.SetVector3( FootTarget, 0.1f + 0.05f * sinf( t ), 0.15f + 0.1f * sinf( 2.0f * t + phase ), 0.1f );
    if ( 0 == k % 23 )
        parameters.SetTrigger( Jump );
    if ( 0 == k % 17 || 9 == k % 37 )
        parameters.SetTrigger( Dodge );
    if ( 0 == k % 13 )
        parameters.SetTrigger( Wave );
    if ( 0 == k % 11 )
        parameters.SetTrigger( Shoot );
}

/*-------------------------------------------------------------------------*/

bool
TestPosesBitEqual( const CPose& a, const CPose& b )
{
    if ( a.GetBoneCount() != b.GetBoneCount() )
        return false;
    const UInt32 count = a.GetBoneCount();
    if ( 0 == count )
        return true;
    return 0 == memcmp( a.GetRotations(), b.GetRotations(), count * sizeof( TQuaternion ) ) &&
           0 == memcmp( a.GetTranslations(), b.GetTranslations(), count * sizeof( MATH::TFloat32Vector4D ) );
}

/*-------------------------------------------------------------------------*/

Float32
TestLargestPoseDifference( const CPose& a, const CPose& b )
{
    if ( a.GetBoneCount() != b.GetBoneCount() )
        return 1.0e9f;
    Float32 largest = 0.0f;
    for ( UInt32 n=0; n<a.GetBoneCount(); ++n )
    {
        const TQuaternion& p = a.GetRotation( n );
        TQuaternion q = b.GetRotation( n );
        if ( p.x * q.x + p.y * q.y + p.z * q.z + p.w * q.w < 0.0f )
            q = TQuaternion::FromXYZW( -q.x, -q.y, -q.z, -q.w );
        const Float32 r[ 4 ] = { fabsf( p.x - q.x ), fabsf( p.y - q.y ), fabsf( p.z - q.z ), fabsf( p.w - q.w ) };
        const TVector s = a.GetTranslation( n ) - b.GetTranslation( n );
        const Float32 v[ 3 ] = { fabsf( s.x ), fabsf( s.y ), fabsf( s.z ) };
        for ( UInt32 i=0; i<4; ++i )
            largest = r[ i ] > largest ? r[ i ] : largest;
        for ( UInt32 i=0; i<3; ++i )
            largest = v[ i ] > largest ? v[ i ] : largest;
    }
    return largest;
}

/*-------------------------------------------------------------------------*/

CTestBatchEventRecorder::CTestBatchEventRecorder( void )
    : CORE::CObserver()
    , events( 0 )
    , record( true )
    , sequence()
    , m_characters()
{
}

/*-------------------------------------------------------------------------*/

CTestBatchEventRecorder::~CTestBatchEventRecorder()
{
    UnsubscribeAllFromObserver();
}

/*-------------------------------------------------------------------------*/

void
CTestBatchEventRecorder::Attach( CAnimationGraphInstance& instance, UInt32 character )
{
    typedef CORE::CTEventHandlerFunctor< CTestBatchEventRecorder > TEventCallback;
    m_characters[ &instance ] = character;
    TEventCallback callback( this, &CTestBatchEventRecorder::OnEvent );
    SubscribeTo( &instance, CAnimationGraphInstance::AnimationNotifyEvent, callback );
    SubscribeTo( &instance, CAnimationGraphInstance::ClipEndedEvent, callback );
    SubscribeTo( &instance, CAnimationGraphInstance::StateEnteredEvent, callback );
    SubscribeTo( &instance, CAnimationGraphInstance::StateExitedEvent, callback );
    SubscribeTo( &instance, CAnimationGraphInstance::TransitionStartedEvent, callback );
    SubscribeTo( &instance, CAnimationGraphInstance::TransitionEndedEvent, callback );
}

/*-------------------------------------------------------------------------*/

void
CTestBatchEventRecorder::OnEvent( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{
    const char* kind = GUCEF_NULL;
    if ( CAnimationGraphInstance::AnimationNotifyEvent == eventId )
        kind = "notify";
    else
    if ( CAnimationGraphInstance::ClipEndedEvent == eventId )
        kind = "ended";
    else
    if ( CAnimationGraphInstance::StateEnteredEvent == eventId )
        kind = "enter";
    else
    if ( CAnimationGraphInstance::StateExitedEvent == eventId )
        kind = "exit";
    else
    if ( CAnimationGraphInstance::TransitionStartedEvent == eventId )
        kind = "start";
    else
    if ( CAnimationGraphInstance::TransitionEndedEvent == eventId )
        kind = "end";
    if ( GUCEF_NULL == kind || GUCEF_NULL == eventData )
        return;
    ++events;
    if ( !record )
        return;
    const CAnimationGraphEventData* data = static_cast< const CAnimationGraphEventData* >( eventData );
    TCharacterMap::const_iterator i = m_characters.find( notifier );
    const UInt32 character = i != m_characters.end() ? (*i).second : 0xFFFFFFFF;
    sequence.push_back( CORE::ToString( character ) + ":" + kind + ":" + data->GetEventName() + "@" + data->GetSourceNodeId() + "/" +
                        data->GetStringValue() + "/" + data->GetFromState() + ">" + data->GetToState() );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CTestBatchEventRecorder::GetClassTypeName( void ) const
{
    static const CORE::CString classTypeName = "CTestBatchEventRecorder";
    return classTypeName;
}

/*-------------------------------------------------------------------------*/
