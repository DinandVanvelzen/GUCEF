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

#ifndef GUCEF_CORE_COBSERVER_H
#include "CObserver.h"
#define GUCEF_CORE_COBSERVER_H
#endif /* GUCEF_CORE_COBSERVER_H ? */

#ifndef GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#include "gucefCORE_CTEventHandlerFunctor.h"
#define GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#endif /* GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H ? */

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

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

#include "TestBatchSupport.h"
#include "TestClipEditor.h"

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

namespace {

typedef MATH::TFloat32Vector3D TVector;
typedef MATH::TFloat32Quaternion TQuaternion;

TQuaternion
AxisAngle( const TVector& axis, Float32 radians )
{
    const TVector a = axis.Normalized();
    const Float32 s = sinf( 0.5f * radians );
    return TQuaternion::FromXYZW( a.x * s, a.y * s, a.z * s, cosf( 0.5f * radians ) );
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
ArraysEqual( const T* a, const T* b, UInt32 count )
{
    if ( ( GUCEF_NULL == a ) != ( GUCEF_NULL == b ) )
        return false;
    return GUCEF_NULL == a || 0 == memcmp( a, b, count * sizeof( T ) );
}

template < typename TTrack >
bool
ValueTracksEqual( const TTrack& a, const TTrack& b )
{
    if ( a.GetEncoding() != b.GetEncoding() || a.GetKeyCount() != b.GetKeyCount() || a.GetFrameRate() != b.GetFrameRate() )
        return false;
    const UInt32 count = a.GetKeyCount();
    return ArraysEqual( a.GetTimes(), b.GetTimes(), count ) && ArraysEqual( a.GetValues(), b.GetValues(), count ) &&
           ArraysEqual( a.GetInTangents(), b.GetInTangents(), count ) && ArraysEqual( a.GetOutTangents(), b.GetOutTangents(), count );
}

bool
ScalarTracksEqual( const CScalarTrack& a, const CScalarTrack& b )
{
    if ( ANIMATIONTRACKENCODING_KEYED_CUBIC != a.GetEncoding() )
        return ValueTracksEqual( a, b );
    if ( a.GetEncoding() != b.GetEncoding() || a.GetKeyCount() != b.GetKeyCount() )
        return false;
    for ( UInt32 k=0; k<a.GetKeyCount(); ++k )
    {
        const CScalarTrack::TCurve::SKey x = a.GetCurve().GetKey( k );
        const CScalarTrack::TCurve::SKey y = b.GetCurve().GetKey( k );
        if ( x.time != y.time || x.value != y.value || x.inTangent != y.inTangent || x.outTangent != y.outTangent )
            return false;
    }
    return true;
}

/** Whether two clips are the same in every part a command can change, bit for bit */
bool
ClipsEqual( const CAnimationClip& a, const CAnimationClip& b )
{
    const CAnimationClipInfo& x = a.GetInfo();
    const CAnimationClipInfo& y = b.GetInfo();
    if ( x.name != y.name || x.duration != y.duration || x.frameRate != y.frameRate || x.loop != y.loop || x.space != y.space ||
         x.profileId != y.profileId || x.tags != y.tags || x.licence != y.licence || x.source != y.source )
        return false;
    if ( a.GetTrackCount() != b.GetTrackCount() )
        return false;
    for ( UInt32 e=0; e<a.GetTrackCount(); ++e )
    {
        const CAnimationClip::STrackEntry& p = a.GetTrackEntry( e );
        const CAnimationClip::STrackEntry& q = b.GetTrackEntry( e );
        if ( p.target != q.target || p.channel != q.channel || p.chainSample != q.chainSample )
            return false;
        bool same = false;
        switch ( p.channel )
        {
            case ANIMATIONTRACKCHANNEL_ROTATION: same = ValueTracksEqual( *a.GetRotationTrack( e ), *b.GetRotationTrack( e ) ); break;
            case ANIMATIONTRACKCHANNEL_SCALAR: same = ScalarTracksEqual( *a.GetScalarTrack( e ), *b.GetScalarTrack( e ) ); break;
            default: same = ValueTracksEqual( *a.GetVectorTrack( e ), *b.GetVectorTrack( e ) ); break;
        }
        if ( !same )
            return false;
    }
    const CAnimationEventTrack& ea = a.GetEvents();
    const CAnimationEventTrack& eb = b.GetEvents();
    if ( ea.GetEventCount() != eb.GetEventCount() )
        return false;
    for ( UInt32 i=0; i<ea.GetEventCount(); ++i )
    {
        if ( ea.GetEvent( i ).time != eb.GetEvent( i ).time || ea.GetEventName( i ) != eb.GetEventName( i ) ||
             ea.GetEvent( i ).intValue != eb.GetEvent( i ).intValue || ea.GetEvent( i ).floatValue != eb.GetEvent( i ).floatValue ||
             ea.GetEventString( i ) != eb.GetEventString( i ) )
            return false;
    }
    const CSyncMarkerTrack& ma = a.GetSyncMarkers();
    const CSyncMarkerTrack& mb = b.GetSyncMarkers();
    if ( ma.GetMarkerCount() != mb.GetMarkerCount() )
        return false;
    for ( UInt32 i=0; i<ma.GetMarkerCount(); ++i )
    {
        if ( ma.GetMarker( i ).time != mb.GetMarker( i ).time || ma.GetMarkerName( i ) != mb.GetMarkerName( i ) )
            return false;
    }
    const CRootMotionTrack& ra = a.GetRootMotion();
    const CRootMotionTrack& rb = b.GetRootMotion();
    return ra.GetFlags() == rb.GetFlags() && ra.GetRate() == rb.GetRate() && ra.GetSampleCount() == rb.GetSampleCount() &&
           ra.GetXZ() == rb.GetXZ() && ra.GetY() == rb.GetY() && ra.GetYaw() == rb.GetYaw();
}

/*-------------------------------------------------------------------------*/

/** The value of a track of a clip at a time as up to four floats */
void
SampleFloats( const CAnimationClip& clip, UInt32 entry, Float32 time, Float32* out )
{
    switch ( clip.GetTrackEntry( entry ).channel )
    {
        case ANIMATIONTRACKCHANNEL_ROTATION:
        {
            const TQuaternion q = CTrackSampler::SampleRotation( *clip.GetRotationTrack( entry ), time );
            out[ 0 ] = q.x; out[ 1 ] = q.y; out[ 2 ] = q.z; out[ 3 ] = q.w;
            break;
        }
        case ANIMATIONTRACKCHANNEL_SCALAR:
        {
            out[ 0 ] = CTrackSampler::SampleScalar( *clip.GetScalarTrack( entry ), time );
            break;
        }
        default:
        {
            const TVector v = CTrackSampler::SampleVector( *clip.GetVectorTrack( entry ), time );
            out[ 0 ] = v.x; out[ 1 ] = v.y; out[ 2 ] = v.z;
            break;
        }
    }
}

/** The largest error (CClipBaker::Error) between the tracks of two clips with the same tracks at 'count' times */
Float32
LargestTrackError( const CAnimationClip& a, const CAnimationClip& b, const char* target, TAnimationTrackChannel channel, UInt32 count, Float32 duration )
{
    const Int32 ea = a.FindTrack( target, channel );
    const Int32 eb = b.FindTrack( target, channel );
    if ( ea < 0 || eb < 0 )
        return 1.0e9f;
    Float32 largest = 0.0f;
    const UInt32 components = CAnimationClipEditor::GetComponentCount( channel );
    for ( UInt32 i=0; i<count; ++i )
    {
        const Float32 t = duration * static_cast< Float32 >( i ) / static_cast< Float32 >( count - 1 );
        Float32 x[ 4 ], y[ 4 ];
        SampleFloats( a, (UInt32) ea, t, x );
        SampleFloats( b, (UInt32) eb, t, y );
        const Float32 error = CClipBaker::Error( x, y, components, channel );
        largest = error > largest ? error : largest;
    }
    return largest;
}

/*-------------------------------------------------------------------------*/

/** A role space clip of the humanoid profile: arms, spine, hips, a hand scale, a curve, events, markers and root motion */
bool
MakeRoleClip( CAnimationClip& clip )
{
    clip.Clear();
    CAnimationClipInfo& info = clip.GetInfo();
    info.name = "role-test";
    info.duration = 1.0f;
    info.frameRate = 30.0f;
    info.loop = true;
    info.space = ANIMATIONCLIPSPACE_ROLE;
    info.profileId = "humanoid";
    info.tags.push_back( "humanoid/test" );

    const TVector axisX( 1.0f, 0.0f, 0.0f ), axisY( 0.0f, 1.0f, 0.0f ), axisZ( 0.0f, 0.0f, 1.0f );
    TQuaternion uniform[ 31 ];
    for ( UInt32 f=0; f<31; ++f )
        uniform[ f ] = AxisAngle( axisZ + axisY * 0.3f, 0.8f * static_cast< Float32 >( f ) / 30.0f );
    CRotationTrack leftArm;
    const Float32 armTimes[] = { 0.0f, 0.4f, 1.0f };
    const TQuaternion armValues[] = { AxisAngle( axisX, 0.1f ), AxisAngle( axisX + axisZ, 0.7f ), AxisAngle( axisX, -0.2f ) };
    CRotationTrack rightArm;
    const Float32 spineTimes[] = { 0.0f, 0.5f, 1.0f };
    const TQuaternion spineValues[] = { AxisAngle( axisY, 0.0f ), AxisAngle( axisY, 0.3f ), AxisAngle( axisY, 0.0f ) };
    const TQuaternion spineIn[] = { TQuaternion::FromXYZW( 0.0f, 0.1f, 0.0f, 0.0f ), TQuaternion::FromXYZW( 0.0f, 0.0f, 0.0f, 0.0f ), TQuaternion::FromXYZW( 0.0f, -0.1f, 0.0f, 0.0f ) };
    CRotationTrack spine;
    const Float32 hipTimes[] = { 0.0f, 0.25f, 0.5f, 1.0f };
    const TVector hipValues[] = { TVector( 0.0f, 0.0f, 0.0f ), TVector( 0.05f, 0.01f, 0.1f ), TVector( 0.02f, -0.01f, 0.2f ), TVector( -0.03f, 0.0f, 0.4f ) };
    CVectorTrack hips;
    CVectorTrack handScale;
    const Float32 blinkTimes[] = { 0.0f, 0.3f, 0.35f, 1.0f };
    const Float32 blinkValues[] = { 0.0f, 0.0f, 1.0f, 0.0f };
    CScalarTrack blink;
    bool ok = leftArm.SetUniform( 30.0f, uniform, 31 ) && rightArm.SetKeyedLinear( armTimes, armValues, 3 ) &&
              spine.SetKeyedCubic( spineTimes, spineIn, spineValues, spineIn, 3 ) && hips.SetKeyedLinear( hipTimes, hipValues, 4 ) &&
              handScale.SetConstant( TVector( 1.0f, 1.1f, 1.0f ) ) && blink.SetKeyedLinear( blinkTimes, blinkValues, 4 );
    ok = ok && clip.AddRotationTrack( "LeftUpperArm", leftArm ) && clip.AddRotationTrack( "RightUpperArm", rightArm ) &&
         clip.AddRotationTrack( "Spine", spine ) && clip.AddTranslationTrack( "Hips", hips ) && clip.AddScaleTrack( "LeftHand", handScale ) &&
         clip.AddScalarTrack( "blink", blink );
    ok = ok && clip.GetEvents().AddEvent( 0.25f, "footstep", 1, 0.5f, "left" ) && clip.GetEvents().AddEvent( 0.75f, "footstep", 2, 0.5f, "right" );
    ok = ok && clip.GetSyncMarkers().AddMarker( 0.25f, "LeftFootDown" ) && clip.GetSyncMarkers().AddMarker( 0.75f, "RightFootDown" );
    Float32 xz[ 62 ];
    Float32 yaw[ 31 ];
    for ( UInt32 f=0; f<31; ++f )
    {
        xz[ 2 * f ] = 0.01f * static_cast< Float32 >( f );
        xz[ 2 * f + 1 ] = 0.05f * static_cast< Float32 >( f );
        yaw[ f ] = 0.002f * static_cast< Float32 >( f );
    }
    ok = ok && clip.GetRootMotion().Set( 30.0f, 31, xz, GUCEF_NULL, yaw, CRootMotionTrack::ROOTMOTIONFLAG_EXTRACT_XZ | CRootMotionTrack::ROOTMOTIONFLAG_EXTRACT_YAW );
    return ok && clip.Validate();
}

/*-------------------------------------------------------------------------*/

/** Records the data of the change events of an editor */
class CClipChangeRecorder : public CORE::CObserver
{
    public:

    UInt32 count;
    CAnimationClipChangedEventData last;

    CClipChangeRecorder( void ) : CORE::CObserver(), count( 0 ), last() {}

    virtual ~CClipChangeRecorder() { UnsubscribeAllFromObserver(); }

    void Attach( CAnimationClipEditor& editor )
    {
        CORE::CTEventHandlerFunctor< CClipChangeRecorder > callback( this, &CClipChangeRecorder::OnChange );
        SubscribeTo( &editor, CAnimationClipEditor::ClipChangedEvent, callback );
    }

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE
    {
        static const CORE::CString classTypeName = "CClipChangeRecorder";
        return classTypeName;
    }

    private:

    void OnChange( CORE::CNotifier* /*notifier*/, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
    {
        if ( CAnimationClipEditor::ClipChangedEvent != eventId || GUCEF_NULL == eventData )
            return;
        ++count;
        last = *static_cast< const CAnimationClipChangedEventData* >( eventData );
    }
};

/*-------------------------------------------------------------------------*/

/**
 *  Executes the command and checks the round trip: the clip changes, undo restores it exactly, redo gives the changed
 *  clip exactly. The command stays executed.
 */
bool
CheckDoUndoRedo( CAnimationClipEditor& editor, CIAnimationEditCommand& command )
{
    const TAnimationClipPtr before = editor.GetClip();
    if ( !editor.Execute( command ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "TestClipEditor: refused: " << command.GetDescription() );
        return false;
    }
    const TAnimationClipPtr done = editor.GetClip();
    const bool changed = !ClipsEqual( *before, *done );
    const bool undone = editor.Undo( command ) && ClipsEqual( *before, *editor.GetClip() );
    const bool redone = editor.Execute( command ) && ClipsEqual( *done, *editor.GetClip() );
    if ( !changed || !undone || !redone )
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "TestClipEditor: " << command.GetDescription() << ": changed " << changed << ", undone " << undone << ", redone " << redone );
    return changed && undone && redone;
}

}  /* namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformClipEditorTests( void )
{
    CAnimationClip roleClip;
    const bool roleReady = MakeRoleClip( roleClip );
    STestBatchScene scene;
    CORE::CString problem;
    const bool sceneReady = MakeTestBatchScene( scene, problem );

    GUCEF_TESTFW_TESTCASE( "ClipEditor: Open makes keyed tracks of every encoding; the published clip samples as the source" )
    try
    {
        ASSERT_TRUE( roleReady );
        CAnimationClipEditor editor;
        ASSERT_FALSE( editor.IsOpen() );
        ASSERT_TRUE( editor.Open( roleClip ) && editor.IsOpen() && !editor.GetClip().IsNULL() );
        ASSERT_TRUE( 6 == editor.GetTrackCount() );
        const Int32 left = editor.FindTrack( "LeftUpperArm", ANIMATIONTRACKCHANNEL_ROTATION );
        const Int32 spine = editor.FindTrack( "Spine", ANIMATIONTRACKCHANNEL_ROTATION );
        const Int32 hand = editor.FindTrack( "LeftHand", ANIMATIONTRACKCHANNEL_SCALE );
        ASSERT_TRUE( left >= 0 && spine >= 0 && hand >= 0 );
        if ( left >= 0 && spine >= 0 && hand >= 0 )
        {
            // a key per sample, one key for a constant track, cubic keys with their tangents
            ASSERT_TRUE( 31 == editor.GetTrack( left ).keys.size() && ANIMATIONTRACKENCODING_KEYED_LINEAR == editor.GetTrack( left ).interpolation );
            ASSERT_TRUE( 1 == editor.GetTrack( hand ).keys.size() );
            ASSERT_TRUE( ANIMATIONTRACKENCODING_KEYED_CUBIC == editor.GetTrack( spine ).interpolation && 0.1f == editor.GetTrack( spine ).keys[ 0 ].outTangent[ 1 ] );
        }
        const CAnimationClip& published = *editor.GetClip();
        ASSERT_TRUE( published.Validate() && 2 == published.GetEvents().GetEventCount() && 2 == published.GetSyncMarkers().GetMarkerCount() );
        ASSERT_TRUE( published.GetRootMotion().GetSampleCount() == 31 && published.GetInfo().profileId == "humanoid" );
        static const char* const targets[] = { "LeftUpperArm", "RightUpperArm", "Spine", "Hips", "LeftHand", "blink" };
        static const TAnimationTrackChannel channels[] = { ANIMATIONTRACKCHANNEL_ROTATION, ANIMATIONTRACKCHANNEL_ROTATION, ANIMATIONTRACKCHANNEL_ROTATION,
                                                           ANIMATIONTRACKCHANNEL_TRANSLATION, ANIMATIONTRACKCHANNEL_SCALE, ANIMATIONTRACKCHANNEL_SCALAR };
        Float32 largest = 0.0f;
        for ( UInt32 i=0; i<6; ++i )
        {
            const Float32 error = LargestTrackError( roleClip, published, targets[ i ], channels[ i ], 97, 1.0f );
            largest = error > largest ? error : largest;
        }
        ASSERT_TRUE( largest < 1.0e-4f );

        // on request the sampled tracks are reduced: the uniform arm track turns at a constant rate about one axis
        CClipBaker::SSettings settings;
        CAnimationClipEditor reduced;
        ASSERT_TRUE( reduced.Open( roleClip, &settings ) );
        const Int32 reducedLeft = reduced.FindTrack( "LeftUpperArm", ANIMATIONTRACKCHANNEL_ROTATION );
        ASSERT_TRUE( reducedLeft >= 0 && reduced.GetTrack( reducedLeft ).keys.size() < 31 );
        ASSERT_TRUE( LargestTrackError( roleClip, *reduced.GetClip(), "LeftUpperArm", ANIMATIONTRACKCHANNEL_ROTATION, 31, 1.0f ) <= settings.rotationTolerance + 1.0e-4f );
        // keyed tracks keep their keys
        const Int32 reducedRight = reduced.FindTrack( "RightUpperArm", ANIMATIONTRACKCHANNEL_ROTATION );
        ASSERT_TRUE( reducedRight >= 0 && 3 == reduced.GetTrack( reducedRight ).keys.size() );

        // an invalid clip is refused and the session stays
        CAnimationClip invalid;
        invalid.GetInfo().duration = -1.0f;
        ASSERT_FALSE( editor.Open( invalid ) );
        ASSERT_TRUE( editor.IsOpen() && 6 == editor.GetTrackCount() );
        editor.Close();
        ASSERT_FALSE( editor.IsOpen() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ClipEditor: Every command changes the clip, its undo restores the exact previous clip and its redo the changed one" )
    try
    {
        ASSERT_TRUE( roleReady && sceneReady );
        CAnimationClipEditor editor;
        ASSERT_TRUE( editor.Open( roleClip ) );
        const TAnimationClipPtr original = editor.GetClip();
        const TVector axisX( 1.0f, 0.0f, 0.0f );

        // the commands stay alive as on a command stack
        CSetKeyCommand setKey( "Spine", AxisAngle( axisX, 0.4f ), 0.25f );
        CSetKeyCommand replaceKey( "Spine", AxisAngle( axisX, -0.4f ), 0.5f );
        CSetKeyCommand newTrack( "Head", AxisAngle( axisX, 0.2f ), 0.6f );
        CSetKeyCommand translation( "Hips", ANIMATIONTRACKCHANNEL_TRANSLATION, TVector( 0.1f, 0.2f, 0.3f ), 0.8f );
        CSetKeyCommand curve( "blink", 0.5f, 0.6f );
        CRemoveKeyCommand removeSome( "LeftUpperArm", ANIMATIONTRACKCHANNEL_ROTATION, 0.3f, 0.6f );
        CRemoveKeyCommand removeAll( 0.95f, 1.0f );
        CMoveKeysCommand move( 0.1f, 0.2f, 0.05f );
        CMoveKeysCommand ripple( "Hips", ANIMATIONTRACKCHANNEL_TRANSLATION, 0.45f, 0.55f, 0.2f, true );
        CSetTangentCommand cubic( "Hips", ANIMATIONTRACKCHANNEL_TRANSLATION, ANIMATIONTRACKENCODING_KEYED_CUBIC );
        const Float32 in[] = { 0.5f, 0.0f, 0.0f };
        const Float32 out[] = { 0.0f, 0.5f, 0.0f };
        CSetTangentCommand explicitTangents( "Hips", ANIMATIONTRACKCHANNEL_TRANSLATION, 0.25f, in, out );
        CSetTangentCommand ease( "RightUpperArm", ANIMATIONTRACKCHANNEL_ROTATION, 0.0f, CORE::CString( "EaseInOutQuad" ) );
        CSetTangentCommand step( "blink", ANIMATIONTRACKCHANNEL_SCALAR, ANIMATIONTRACKENCODING_KEYED_STEP );
        CMirrorPoseCommand mirror( 0.2f, 0.5f );
        CAnimationClipEditor::SEvent event;
        event.time = 0.5f;
        event.name = "clap";
        event.intValue = 3;
        event.stringValue = "both";
        CSetEventCommand addEvent( event );
        event.time = 0.1f;
        CSetEventCommand moveEvent( 0, event );
        CSetEventCommand deleteEvent( 1 );
        CAnimationClipEditor::SMarker marker;
        marker.time = 0.5f;
        marker.name = "Pass";
        CSetSyncMarkerCommand addMarker( marker );
        marker.time = 0.6f;
        CSetSyncMarkerCommand moveMarker( 1, marker );
        CSetSyncMarkerCommand deleteMarker( 0 );
        CAnimationClipInfo info = editor.GetInfo();
        info.name = "renamed";
        info.loop = false;
        info.tags.push_back( "humanoid/edited" );
        info.space = ANIMATIONCLIPSPACE_SKELETON;       // ignored: the tracks are role tracks
        CRootMotionTrack rootMotion;
        const Float32 xz[] = { 0.0f, 0.0f, 0.0f, 1.0f };
        ASSERT_TRUE( rootMotion.Set( 1.0f, 2, xz, GUCEF_NULL, GUCEF_NULL, CRootMotionTrack::ROOTMOTIONFLAG_EXTRACT_XZ ) );
        CSetClipInfoCommand setInfo( info, rootMotion );

        CIAnimationEditCommand* commands[] = { &setKey, &replaceKey, &newTrack, &translation, &curve, &removeSome, &removeAll, &move, &ripple, &cubic,
                                               &explicitTangents, &ease, &step, &mirror, &addEvent, &moveEvent, &deleteEvent, &addMarker,
                                               &moveMarker, &deleteMarker, &setInfo };
        const UInt32 commandCount = sizeof( commands ) / sizeof( commands[ 0 ] );
        UInt32 passed = 0;
        for ( UInt32 c=0; c<commandCount; ++c )
        {
            const bool ok = CheckDoUndoRedo( editor, *commands[ c ] );
            ASSERT_TRUE( ok );
            passed += ok ? 1 : 0;
        }
        ASSERT_TRUE( commandCount == passed );
        ASSERT_TRUE( "renamed" == editor.GetClip()->GetInfo().name && ANIMATIONCLIPSPACE_ROLE == editor.GetClip()->GetInfo().space );
        ASSERT_TRUE( editor.GetClip()->FindTrack( "Head", ANIMATIONTRACKCHANNEL_ROTATION ) >= 0 );

        // undoing the whole stack gives the opened clip back
        bool undone = true;
        for ( UInt32 c=commandCount; c>0; --c )
            undone = editor.Undo( *commands[ c - 1 ] ) && undone;
        ASSERT_TRUE( undone );
        ASSERT_TRUE( ClipsEqual( *original, *editor.GetClip() ) );

        // refusals change nothing
        CRemoveKeyCommand nothing( "Spine", ANIMATIONTRACKCHANNEL_ROTATION, 0.6f, 0.7f );
        CMoveKeysCommand beforeZero( 0.0f, 0.1f, -0.5f );
        CSetTangentCommand noTrack( "Jaw", ANIMATIONTRACKCHANNEL_ROTATION, ANIMATIONTRACKENCODING_KEYED_CUBIC );
        CSetTangentCommand unknownEasing( "Spine", ANIMATIONTRACKCHANNEL_ROTATION, 0.0f, CORE::CString( "EaseSideways" ) );
        CSetEventCommand outOfRange( 7 );
        ASSERT_FALSE( editor.Execute( nothing ) );
        ASSERT_FALSE( editor.Execute( beforeZero ) );
        ASSERT_FALSE( editor.Execute( noTrack ) );
        ASSERT_FALSE( editor.Execute( unknownEasing ) );
        ASSERT_FALSE( editor.Execute( outOfRange ) );
        ASSERT_FALSE( editor.Undo( nothing ) );
        ASSERT_TRUE( ClipsEqual( *original, *editor.GetClip() ) );

        // the ease preset: flat start and end of the segment for an ease in-out
        CSetTangentCommand easeHips( "Hips", ANIMATIONTRACKCHANNEL_TRANSLATION, 0.25f, CORE::CString( "EaseInOutQuad" ) );
        ASSERT_TRUE( editor.Execute( easeHips ) );
        const Int32 hips = editor.FindTrack( "Hips", ANIMATIONTRACKCHANNEL_TRANSLATION );
        ASSERT_TRUE( hips >= 0 );
        if ( hips >= 0 )
        {
            const CAnimationClipEditor::STrack& track = editor.GetTrack( hips );
            ASSERT_TRUE( ANIMATIONTRACKENCODING_KEYED_CUBIC == track.interpolation );
            ASSERT_TRUE( fabsf( track.keys[ 1 ].outTangent[ 2 ] ) < 0.01f && fabsf( track.keys[ 2 ].inTangent[ 2 ] ) < 0.01f );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ClipEditor: Paste pose keys every bone or the masked bones of a skeleton space clip, from a pose of the skeleton" )
    try
    {
        ASSERT_TRUE( sceneReady );
        if ( !sceneReady )
            throw std::exception();
        const CSkeletonDefinition& skeleton = *scene.skeleton;
        CAnimationClip clip;
        clip.GetInfo().name = "pose-test";
        clip.GetInfo().duration = 1.0f;
        clip.GetInfo().frameRate = 30.0f;
        clip.GetInfo().space = ANIMATIONCLIPSPACE_SKELETON;
        CRotationTrack spine;
        ASSERT_TRUE( spine.SetConstant( TQuaternion() ) && clip.AddRotationTrack( "Spine", spine ) );
        CAnimationClipEditor editor;
        ASSERT_TRUE( editor.Open( clip ) );

        CPose pose;
        skeleton.GetBindPose( pose );
        const UInt32 head = (UInt32) skeleton.FindBone( "Head" );
        pose.SetRotation( head, AxisAngle( TVector( 0.0f, 1.0f, 0.0f ), 0.5f ) );
        CBoneMask mask( skeleton.GetBoneCount(), 0.0f );
        ASSERT_TRUE( mask.SetSubtreeWeight( skeleton, (UInt32) skeleton.FindBone( "Neck" ), 1.0f, 0 ) );
        CPastePoseCommand masked( pose, skeleton, 0.5f, &mask );
        ASSERT_TRUE( CheckDoUndoRedo( editor, masked ) );
        const Int32 headTrack = editor.GetClip()->FindTrack( "Head", ANIMATIONTRACKCHANNEL_ROTATION );
        ASSERT_TRUE( headTrack >= 0 );
        ASSERT_TRUE( editor.GetClip()->FindTrack( "Hips", ANIMATIONTRACKCHANNEL_ROTATION ) < 0 );
        if ( headTrack >= 0 )
        {
            const TQuaternion sampled = CTrackSampler::SampleRotation( *editor.GetClip()->GetRotationTrack( (UInt32) headTrack ), 0.5f );
            ASSERT_TRUE( sampled.EqualsRotation( pose.GetRotation( head ), MATH::CTRadian< Float32 >( 1.0e-5f ) ) );
        }
        CPastePoseCommand everything( pose, skeleton, 0.0f, GUCEF_NULL, true, true );
        ASSERT_TRUE( CheckDoUndoRedo( editor, everything ) );
        ASSERT_TRUE( editor.GetClip()->FindTrack( "Hips", ANIMATIONTRACKCHANNEL_SCALE ) >= 0 );

        // the key of the current pose of one bone
        CSetKeyCommand fromPose( "Head", ANIMATIONTRACKCHANNEL_ROTATION, pose, head, 0.9f );
        ASSERT_TRUE( CheckDoUndoRedo( editor, fromPose ) );

        // a role space clip has no bones to paste to
        CAnimationClipEditor roleEditor;
        ASSERT_TRUE( roleEditor.Open( roleClip ) );
        CPastePoseCommand refused( pose, skeleton, 0.5f );
        ASSERT_FALSE( roleEditor.Execute( refused ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ClipEditor: Mirroring swaps the mirror-pair roles and reflects across YZ; mirroring twice is the identity" )
    try
    {
        ASSERT_TRUE( roleReady );
        CAnimationClipEditor editor;
        ASSERT_TRUE( editor.Open( roleClip ) );
        const TAnimationClipPtr original = editor.GetClip();
        CMirrorPoseCommand whole( 0.0f, 1.0f );
        ASSERT_TRUE( editor.Execute( whole ) );
        const CAnimationClip& mirrored = *editor.GetClip();

        // the left arm plays what the right arm did, reflected: (x, y, z, w) to (x, -y, -z, w)
        const Int32 right = original->FindTrack( "RightUpperArm", ANIMATIONTRACKCHANNEL_ROTATION );
        const Int32 left = mirrored.FindTrack( "LeftUpperArm", ANIMATIONTRACKCHANNEL_ROTATION );
        ASSERT_TRUE( right >= 0 && left >= 0 );
        if ( right >= 0 && left >= 0 )
        {
            const TQuaternion r = CTrackSampler::SampleRotation( *original->GetRotationTrack( (UInt32) right ), 0.4f );
            const TQuaternion l = CTrackSampler::SampleRotation( *mirrored.GetRotationTrack( (UInt32) left ), 0.4f );
            ASSERT_TRUE( l.EqualsRotation( TQuaternion::FromXYZW( r.x, -r.y, -r.z, r.w ), MATH::CTRadian< Float32 >( 1.0e-5f ) ) );
        }
        // the hand scale moved to the right hand; translations reflect in x; root motion too
        ASSERT_TRUE( mirrored.FindTrack( "RightHand", ANIMATIONTRACKCHANNEL_SCALE ) >= 0 && mirrored.FindTrack( "LeftHand", ANIMATIONTRACKCHANNEL_SCALE ) < 0 );
        const Int32 hipsBefore = original->FindTrack( "Hips", ANIMATIONTRACKCHANNEL_TRANSLATION );
        const Int32 hipsAfter = mirrored.FindTrack( "Hips", ANIMATIONTRACKCHANNEL_TRANSLATION );
        if ( hipsBefore >= 0 && hipsAfter >= 0 )
        {
            const TVector a = CTrackSampler::SampleVector( *original->GetVectorTrack( (UInt32) hipsBefore ), 0.3f );
            const TVector b = CTrackSampler::SampleVector( *mirrored.GetVectorTrack( (UInt32) hipsAfter ), 0.3f );
            ASSERT_TRUE( b.x == -a.x && b.y == a.y && b.z == a.z );
        }
        ASSERT_TRUE( mirrored.GetRootMotion().GetXZ()[ 2 ] == -original->GetRootMotion().GetXZ()[ 2 ] );
        ASSERT_TRUE( mirrored.GetRootMotion().GetYaw()[ 3 ] == -original->GetRootMotion().GetYaw()[ 3 ] );

        // twice: the identity, for the whole clip and for a range
        CMirrorPoseCommand again( 0.0f, 1.0f );
        ASSERT_TRUE( editor.Execute( again ) );
        ASSERT_TRUE( ClipsEqual( *original, *editor.GetClip() ) );
        CMirrorPoseCommand rangeOnce( 0.2f, 0.55f );
        CMirrorPoseCommand rangeTwice( 0.2f, 0.55f );
        ASSERT_TRUE( editor.Execute( rangeOnce ) );
        ASSERT_FALSE( ClipsEqual( *original, *editor.GetClip() ) );
        ASSERT_TRUE( editor.Execute( rangeTwice ) );
        ASSERT_TRUE( ClipsEqual( *original, *editor.GetClip() ) );

        // a skeleton space clip mirrors through the rig mapping; twice gives it back up to the sampling of the bake
        ASSERT_TRUE( sceneReady );
        if ( sceneReady )
        {
            CAnimationClip skeletonClip;
            skeletonClip.GetInfo().name = "skeleton-mirror";
            skeletonClip.GetInfo().duration = 1.0f;
            skeletonClip.GetInfo().frameRate = 30.0f;
            skeletonClip.GetInfo().space = ANIMATIONCLIPSPACE_SKELETON;
            const UInt32 arm = (UInt32) scene.skeleton->FindBone( "LeftUpperArm" );
            const TQuaternion bind = scene.skeleton->GetBone( arm ).bindLocal.rotation;
            TQuaternion values[ 31 ];
            for ( UInt32 f=0; f<31; ++f )
                values[ f ] = bind * AxisAngle( TVector( 0.0f, 0.0f, 1.0f ), -0.6f * static_cast< Float32 >( f ) / 30.0f );
            CRotationTrack armTrack;
            ASSERT_TRUE( armTrack.SetUniform( 30.0f, values, 31 ) && skeletonClip.AddRotationTrack( "LeftUpperArm", armTrack ) );
            CAnimationClipEditor skeletonEditor;
            ASSERT_TRUE( skeletonEditor.Open( skeletonClip ) );
            const TAnimationClipPtr opened = skeletonEditor.GetClip();
            CMirrorPoseCommand first( 0.0f, 1.0f, scene.skeleton, scene.mapping );
            ASSERT_TRUE( skeletonEditor.Execute( first ) );
            const TAnimationClipPtr once = skeletonEditor.GetClip();
            // the right arm moves now, the left arm keeps its bind rotation
            const Int32 rightArm = once->FindTrack( "RightUpperArm", ANIMATIONTRACKCHANNEL_ROTATION );
            ASSERT_TRUE( rightArm >= 0 );
            const Int32 leftArm = once->FindTrack( "LeftUpperArm", ANIMATIONTRACKCHANNEL_ROTATION );
            if ( leftArm >= 0 )
            {
                const TQuaternion l = CTrackSampler::SampleRotation( *once->GetRotationTrack( (UInt32) leftArm ), 1.0f );
                ASSERT_TRUE( l.EqualsRotation( bind, MATH::CTRadian< Float32 >( 1.0e-3f ) ) );
            }
            CMirrorPoseCommand second( 0.0f, 1.0f, scene.skeleton, scene.mapping );
            ASSERT_TRUE( skeletonEditor.Execute( second ) );
            const Float32 error = LargestTrackError( skeletonClip, *skeletonEditor.GetClip(), "LeftUpperArm", ANIMATIONTRACKCHANNEL_ROTATION, 31, 1.0f );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "TestClipEditor: a skeleton space clip mirrored twice through its mapping differs by " << error << " degrees at most" );
            ASSERT_TRUE( error < 0.01f );
            ASSERT_TRUE( skeletonEditor.Undo( second ) && skeletonEditor.Undo( first ) && ClipsEqual( *opened, *skeletonEditor.GetClip() ) );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ClipEditor: ClipChangedEvent carries the clip, the changed targets and the time range, for undo as well" )
    try
    {
        ASSERT_TRUE( roleReady );
        CAnimationClipEditor editor;
        CClipChangeRecorder recorder;
        recorder.Attach( editor );
        ASSERT_TRUE( editor.Open( roleClip ) );
        ASSERT_TRUE( 1 == recorder.count && recorder.last.GetClip() == editor.GetClip() && 6 == recorder.last.GetTargets().size() );

        CSetKeyCommand setKey( "Spine", TQuaternion(), 0.5f );
        ASSERT_TRUE( editor.Execute( setKey ) );
        ASSERT_TRUE( 2 == recorder.count && 1 == recorder.last.GetTargets().size() && 1 == recorder.last.GetTargets().count( "Spine" ) );
        ASSERT_TRUE( recorder.last.HasTimeRange() && 0.5f == recorder.last.GetFrom() && 0.5f == recorder.last.GetTo() );
        ASSERT_FALSE( recorder.last.IsUndo() || recorder.last.IsInfoChanged() );
        ASSERT_TRUE( recorder.last.GetClip() == editor.GetClip() );
        ASSERT_TRUE( editor.Undo( setKey ) );
        ASSERT_TRUE( 3 == recorder.count && recorder.last.IsUndo() && 1 == recorder.last.GetTargets().count( "Spine" ) && 0.5f == recorder.last.GetFrom() );

        // moved keys: from the start of the range to the end of where they went
        CMoveKeysCommand move( 0.2f, 0.4f, 0.3f );
        ASSERT_TRUE( editor.Execute( move ) );
        ASSERT_TRUE( recorder.last.HasTimeRange() && fabsf( recorder.last.GetFrom() - 0.2f ) < 1.0e-6f && fabsf( recorder.last.GetTo() - 0.7f ) < 1.0e-5f );
        ASSERT_TRUE( 1 == recorder.last.GetTargets().count( "LeftUpperArm" ) && 1 == recorder.last.GetTargets().count( "Hips" ) &&
                     1 == recorder.last.GetTargets().count( "RightUpperArm" ) && 0 == recorder.last.GetTargets().count( "Spine" ) );

        // info and events: flagged, events with their times
        CAnimationClipInfo info = editor.GetInfo();
        info.loop = false;
        CSetClipInfoCommand setInfo( info );
        ASSERT_TRUE( editor.Execute( setInfo ) );
        ASSERT_TRUE( recorder.last.IsInfoChanged() && !recorder.last.HasTimeRange() && recorder.last.GetTargets().empty() );
        CSetEventCommand removeEvent( 1 );
        ASSERT_TRUE( editor.Execute( removeEvent ) );
        ASSERT_TRUE( recorder.last.IsInfoChanged() && recorder.last.HasTimeRange() && 0.75f == recorder.last.GetFrom() );
        // a refused command notifies nothing
        const UInt32 before = recorder.count;
        CRemoveKeyCommand nothing( 0.99f, 0.995f );
        ASSERT_FALSE( editor.Execute( nothing ) );
        ASSERT_TRUE( before == recorder.count );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ClipEditor: Save writes the edited clip through the codec registry and the VFS" )
    try
    {
        ASSERT_TRUE( roleReady );
        CORE::CString directory = CORE::RelativePath( "$CURWORKDIR$" );
        CORE::AppendToPath( directory, "gucefANIMATION_TestApp_Work" );
        CORE::CreateDirs( directory );
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        ASSERT_TRUE( vfs.AddRoot( directory, "animedit", true, false, "animedit" ) );
        CAnimationClipEditor editor;
        ASSERT_TRUE( editor.Open( roleClip ) );
        CSetKeyCommand setKey( "Spine", AxisAngle( TVector( 1.0f, 0.0f, 0.0f ), 0.3f ), 0.5f );
        ASSERT_TRUE( editor.Execute( setKey ) );
        CORE::CString reason;
        ASSERT_TRUE( editor.Save( "animedit/edited.gucanim", &reason ) );
        ASSERT_TRUE( editor.Save( "animedit/edited.gucanim.json", &reason ) );
        ASSERT_FALSE( editor.Save( "animedit/edited.unknown", &reason ) );
        CAnimationResourceLoader loader;
        TAnimationClipPtr binary;
        TAnimationClipPtr json;
        ASSERT_TRUE( loader.LoadClip( "animedit/edited.gucanim", binary, &reason ) );
        ASSERT_TRUE( loader.LoadClip( "animedit/edited.gucanim.json", json, &reason ) );
        // keyed tracks are stored as Float32: both forms give the edited clip back
        ASSERT_TRUE( !binary.IsNULL() && ClipsEqual( *editor.GetClip(), *binary ) );
        ASSERT_TRUE( !json.IsNULL() && json->GetTrackCount() == editor.GetClip()->GetTrackCount() );
        ASSERT_TRUE( vfs.UnmountArchiveByName( "animedit" ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ClipEditor: Baking samples at the rate, reduces keys within the tolerances, finds constant tracks and quantises" )
    try
    {
        ASSERT_TRUE( roleReady );
        CClipBaker::SSettings defaults;
        ASSERT_TRUE( 0.05f == defaults.rotationTolerance && 0.0001f == defaults.translationTolerance &&
                     0.001f == defaults.scaleTolerance && 0.001f == defaults.scalarTolerance );

        // a two second clip: a cubic spine, a wavy translation, a translation that varies below its tolerance
        CAnimationClip source;
        source.GetInfo().name = "bake-test";
        source.GetInfo().duration = 2.0f;
        source.GetInfo().frameRate = 30.0f;
        source.GetInfo().space = ANIMATIONCLIPSPACE_SKELETON;
        const TVector axisY( 0.0f, 1.0f, 0.0f );
        const Float32 times[] = { 0.0f, 0.7f, 1.3f, 2.0f };
        const TQuaternion values[] = { TQuaternion(), AxisAngle( axisY, 0.9f ), AxisAngle( axisY, -0.4f ), AxisAngle( axisY, 0.2f ) };
        const TQuaternion tangents[] = { TQuaternion::FromXYZW( 0.0f, 0.3f, 0.0f, 0.0f ), TQuaternion::FromXYZW( 0.0f, 0.0f, 0.0f, 0.0f ),
                                         TQuaternion::FromXYZW( 0.0f, -0.2f, 0.0f, 0.0f ), TQuaternion::FromXYZW( 0.0f, 0.1f, 0.0f, 0.0f ) };
        CRotationTrack spine;
        TVector wave[ 61 ];
        TVector still[ 61 ];
        for ( UInt32 f=0; f<61; ++f )
        {
            const Float32 t = static_cast< Float32 >( f ) / 30.0f;
            wave[ f ] = TVector( 0.1f * sinf( 3.0f * t ), 0.9f + 0.02f * t, 0.0f );
            still[ f ] = TVector( 0.3f + 0.00004f * sinf( 7.0f * t ), 0.0f, 0.0f );
        }
        CVectorTrack waveTrack;
        CVectorTrack stillTrack;
        ASSERT_TRUE( spine.SetKeyedCubic( times, tangents, values, tangents, 4 ) && source.AddRotationTrack( "Spine", spine ) );
        ASSERT_TRUE( waveTrack.SetUniform( 30.0f, wave, 61 ) && source.AddTranslationTrack( "Hips", waveTrack ) );
        ASSERT_TRUE( stillTrack.SetUniform( 30.0f, still, 61 ) && source.AddTranslationTrack( "Chest", stillTrack ) );
        ASSERT_TRUE( source.GetEvents().AddEvent( 1.0f, "mark" ) );

        CClipBaker baker;
        CAnimationClip reduced;
        CORE::CString reason;
        ASSERT_TRUE( baker.Bake( source, reduced, &reason ) );
        const Int32 spineEntry = reduced.FindTrack( "Spine", ANIMATIONTRACKCHANNEL_ROTATION );
        const Int32 hipsEntry = reduced.FindTrack( "Hips", ANIMATIONTRACKCHANNEL_TRANSLATION );
        const Int32 chestEntry = reduced.FindTrack( "Chest", ANIMATIONTRACKCHANNEL_TRANSLATION );
        ASSERT_TRUE( spineEntry >= 0 && hipsEntry >= 0 && chestEntry >= 0 );
        if ( spineEntry >= 0 && hipsEntry >= 0 && chestEntry >= 0 )
        {
            const CRotationTrack& bakedSpine = *reduced.GetRotationTrack( (UInt32) spineEntry );
            const CVectorTrack& bakedHips = *reduced.GetVectorTrack( (UInt32) hipsEntry );
            ASSERT_TRUE( ANIMATIONTRACKENCODING_KEYED_LINEAR == bakedSpine.GetEncoding() && bakedSpine.GetKeyCount() < 61 && bakedSpine.GetKeyCount() > 2 );
            ASSERT_TRUE( ANIMATIONTRACKENCODING_KEYED_LINEAR == bakedHips.GetEncoding() && bakedHips.GetKeyCount() < 61 );
            ASSERT_TRUE( ANIMATIONTRACKENCODING_CONSTANT == reduced.GetVectorTrack( (UInt32) chestEntry )->GetEncoding() );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "TestClipEditor: key reduction kept " << bakedSpine.GetKeyCount() << " of 61 spine samples and " <<
                       bakedHips.GetKeyCount() << " of 61 hips samples" );
        }
        // within tolerance at every sample time
        const Float32 spineError = LargestTrackError( source, reduced, "Spine", ANIMATIONTRACKCHANNEL_ROTATION, 61, 2.0f );
        const Float32 hipsError = LargestTrackError( source, reduced, "Hips", ANIMATIONTRACKCHANNEL_TRANSLATION, 61, 2.0f );
        const Float32 chestError = LargestTrackError( source, reduced, "Chest", ANIMATIONTRACKCHANNEL_TRANSLATION, 61, 2.0f );
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "TestClipEditor: baked errors: spine " << spineError << " degrees, hips " << hipsError << " m, chest " << chestError << " m" );
        ASSERT_TRUE( spineError <= defaults.rotationTolerance + 1.0e-3f );
        ASSERT_TRUE( hipsError <= defaults.translationTolerance + 1.0e-6f );
        ASSERT_TRUE( chestError <= defaults.translationTolerance + 1.0e-6f );
        ASSERT_TRUE( 1 == reduced.GetEvents().GetEventCount() && reduced.Validate() );

        // tighter tolerances keep more keys
        CClipBaker::SSettings tight;
        tight.rotationTolerance = 0.005f;
        CAnimationClip tighter;
        ASSERT_TRUE( baker.Bake( source, tighter, tight, &reason ) );
        if ( spineEntry >= 0 )
            ASSERT_TRUE( tighter.GetRotationTrack( (UInt32) tighter.FindTrack( "Spine", ANIMATIONTRACKCHANNEL_ROTATION ) )->GetKeyCount() > reduced.GetRotationTrack( (UInt32) spineEntry )->GetKeyCount() );

        // uniform tracks at another rate
        CClipBaker::SSettings uniform;
        uniform.reduceKeys = false;
        uniform.sampleRate = 60.0f;
        CAnimationClip sampled;
        ASSERT_TRUE( baker.Bake( source, sampled, uniform, &reason ) );
        const Int32 sampledSpine = sampled.FindTrack( "Spine", ANIMATIONTRACKCHANNEL_ROTATION );
        ASSERT_TRUE( sampledSpine >= 0 && ANIMATIONTRACKENCODING_UNIFORM == sampled.GetRotationTrack( (UInt32) sampledSpine )->GetEncoding() &&
                     121 == sampled.GetRotationTrack( (UInt32) sampledSpine )->GetKeyCount() );
        ASSERT_TRUE( LargestTrackError( source, sampled, "Spine", ANIMATIONTRACKCHANNEL_ROTATION, 121, 2.0f ) < 1.0e-2f );

        // quantised for the binary file: Pack48 rotations and half float vectors stay close
        uniform.quantize = true;
        CAnimationClip quantized;
        ASSERT_TRUE( baker.Bake( source, quantized, uniform, &reason ) );
        const Float32 quantizedError = LargestTrackError( sampled, quantized, "Spine", ANIMATIONTRACKCHANNEL_ROTATION, 121, 2.0f );
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "TestClipEditor: quantisation error of the spine: " << quantizedError << " degrees" );
        ASSERT_TRUE( quantizedError < 0.05f );

        // the reduce-samples block: a straight line needs its ends only
        const Float32 line[] = { 0.0f, 1.0f, 2.0f, 3.0f, 4.0f };
        GUCEF::vector< UInt32 > kept;
        CClipBaker::ReduceSamples( line, 1, 5, ANIMATIONTRACKCHANNEL_SCALAR, 0.001f, kept );
        ASSERT_TRUE( 2 == kept.size() && 0 == kept[ 0 ] && 4 == kept[ 1 ] );
        const Float32 bend[] = { 0.0f, 1.0f, 2.0f, 1.0f, 0.0f };
        CClipBaker::ReduceSamples( bend, 1, 5, ANIMATIONTRACKCHANNEL_SCALAR, 0.001f, kept );
        ASSERT_TRUE( 3 == kept.size() && 2 == kept[ 1 ] );

        // invalid input is refused
        CAnimationClip invalid;
        invalid.GetInfo().duration = -1.0f;
        ASSERT_FALSE( baker.Bake( invalid, sampled, &reason ) );
        CClipBaker::SSettings negative;
        negative.rotationTolerance = -1.0f;
        ASSERT_FALSE( baker.Bake( source, sampled, negative, &reason ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
