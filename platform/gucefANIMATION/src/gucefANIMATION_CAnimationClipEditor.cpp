/*
 *  gucefANIMATION: GUCEF module providing skeletal animation: skeletons, poses, clips and retargeting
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

#ifndef GUCEF_ANIMATION_CANIMATIONGLOBAL_H
#include "gucefANIMATION_CAnimationGlobal.h"
#define GUCEF_ANIMATION_CANIMATIONGLOBAL_H
#endif /* GUCEF_ANIMATION_CANIMATIONGLOBAL_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONCODECREGISTRY_H
#include "gucefANIMATION_CAnimationCodecRegistry.h"
#define GUCEF_ANIMATION_CANIMATIONCODECREGISTRY_H
#endif /* GUCEF_ANIMATION_CANIMATIONCODECREGISTRY_H ? */

#ifndef GUCEF_ANIMATION_CIANIMATIONEDITCOMMAND_H
#include "gucefANIMATION_CIAnimationEditCommand.h"
#define GUCEF_ANIMATION_CIANIMATIONEDITCOMMAND_H
#endif /* GUCEF_ANIMATION_CIANIMATIONEDITCOMMAND_H ? */

#include "gucefANIMATION_CAnimationClipEditor.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CEvent CAnimationClipEditor::ClipChangedEvent = "GUCEF::ANIMATION::CAnimationClipEditor::ClipChangedEvent";

const Float32 CAnimationClipEditor::KeyTimeTolerance = 1.0e-5f;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

typedef MATH::TFloat32Quaternion TQuaternion;
typedef MATH::TFloat32Vector3D TVector;

namespace {

/** Copies the keys of a source track of 'components' floats per value into keys of the session */
template < typename TTrack >
void
ReadKeys( const TTrack& source, UInt32 components, CAnimationClipEditor::STrack& track, void (*toFloats)( const typename TTrack::TValueVector::value_type&, Float32* ) )
{
    const UInt32 count = source.GetKeyCount();
    const Float32* times = source.GetTimes();
    const Float32 rate = source.GetFrameRate();
    track.keys.resize( count );
    for ( UInt32 i=0; i<count; ++i )
    {
        CAnimationClipEditor::SKey& key = track.keys[ i ];
        if ( GUCEF_NULL != times )
            key.time = times[ i ];
        else
            key.time = rate > 0.0f ? static_cast< Float32 >( i ) / rate : 0.0f;
        toFloats( source.GetValues()[ i ], key.value );
        if ( GUCEF_NULL != source.GetInTangents() && GUCEF_NULL != source.GetOutTangents() )
        {
            toFloats( source.GetInTangents()[ i ], key.inTangent );
            toFloats( source.GetOutTangents()[ i ], key.outTangent );
        }
    }
    switch ( source.GetEncoding() )
    {
        case ANIMATIONTRACKENCODING_KEYED_STEP:
        case ANIMATIONTRACKENCODING_KEYED_CUBIC:
            track.interpolation = source.GetEncoding();
            break;
        default:
            track.interpolation = ANIMATIONTRACKENCODING_KEYED_LINEAR;
            break;
    }
}

void QuaternionToFloats( const TQuaternion& q, Float32* out ) { out[ 0 ] = q.x; out[ 1 ] = q.y; out[ 2 ] = q.z; out[ 3 ] = q.w; }
void VectorToFloats( const TVector& v, Float32* out ) { out[ 0 ] = v.x; out[ 1 ] = v.y; out[ 2 ] = v.z; }
void ScalarToFloats( const Float32& s, Float32* out ) { out[ 0 ] = s; }

TQuaternion FloatsToQuaternion( const Float32* f ) { return TQuaternion::FromXYZW( f[ 0 ], f[ 1 ], f[ 2 ], f[ 3 ] ); }
TVector FloatsToVector( const Float32* f ) { return TVector( f[ 0 ], f[ 1 ], f[ 2 ] ); }

/** Adds a track of the session to a clip */
bool
AddTrackToClip( const CAnimationClipEditor::STrack& track, CAnimationClip& clip )
{
    const UInt32 count = static_cast< UInt32 >( track.keys.size() );
    if ( 0 == count )
        return true;
    GUCEF::vector< Float32 > times( count );
    for ( UInt32 i=0; i<count; ++i )
        times[ i ] = track.keys[ i ].time;
    const bool cubic = ANIMATIONTRACKENCODING_KEYED_CUBIC == track.interpolation;
    const bool step = ANIMATIONTRACKENCODING_KEYED_STEP == track.interpolation;

    if ( ANIMATIONTRACKCHANNEL_ROTATION == track.channel )
    {
        GUCEF::vector< TQuaternion > values( count ), in( count ), out( count );
        for ( UInt32 i=0; i<count; ++i )
        {
            values[ i ] = FloatsToQuaternion( track.keys[ i ].value );
            in[ i ] = FloatsToQuaternion( track.keys[ i ].inTangent );
            out[ i ] = FloatsToQuaternion( track.keys[ i ].outTangent );
        }
        CRotationTrack result;
        const bool set = cubic ? result.SetKeyedCubic( &times[ 0 ], &in[ 0 ], &values[ 0 ], &out[ 0 ], count ) :
                         ( step ? result.SetKeyedStep( &times[ 0 ], &values[ 0 ], count ) : result.SetKeyedLinear( &times[ 0 ], &values[ 0 ], count ) );
        return set && clip.AddRotationTrack( track.target, result, track.chainSample );
    }
    if ( ANIMATIONTRACKCHANNEL_SCALAR == track.channel )
    {
        GUCEF::vector< Float32 > values( count ), in( count ), out( count );
        for ( UInt32 i=0; i<count; ++i )
        {
            values[ i ] = track.keys[ i ].value[ 0 ];
            in[ i ] = track.keys[ i ].inTangent[ 0 ];
            out[ i ] = track.keys[ i ].outTangent[ 0 ];
        }
        CScalarTrack result;
        const bool set = cubic ? result.SetKeyedCubic( &times[ 0 ], &in[ 0 ], &values[ 0 ], &out[ 0 ], count ) :
                         ( step ? result.SetKeyedStep( &times[ 0 ], &values[ 0 ], count ) : result.SetKeyedLinear( &times[ 0 ], &values[ 0 ], count ) );
        return set && clip.AddScalarTrack( track.target, result );
    }
    GUCEF::vector< TVector > values( count ), in( count ), out( count );
    for ( UInt32 i=0; i<count; ++i )
    {
        values[ i ] = FloatsToVector( track.keys[ i ].value );
        in[ i ] = FloatsToVector( track.keys[ i ].inTangent );
        out[ i ] = FloatsToVector( track.keys[ i ].outTangent );
    }
    CVectorTrack result;
    const bool set = cubic ? result.SetKeyedCubic( &times[ 0 ], &in[ 0 ], &values[ 0 ], &out[ 0 ], count ) :
                     ( step ? result.SetKeyedStep( &times[ 0 ], &values[ 0 ], count ) : result.SetKeyedLinear( &times[ 0 ], &values[ 0 ], count ) );
    if ( !set )
        return false;
    if ( ANIMATIONTRACKCHANNEL_TRANSLATION == track.channel )
        return clip.AddTranslationTrack( track.target, result, track.chainSample );
    return clip.AddScaleTrack( track.target, result, track.chainSample );
}

/** Whether the entry of the clip is a constant or sampled track, which reduction may change */
bool
IsSampledEntry( const CAnimationClip& clip, UInt32 entry )
{
    TAnimationTrackEncoding encoding = ANIMATIONTRACKENCODING_CONSTANT;
    switch ( clip.GetTrackEntry( entry ).channel )
    {
        case ANIMATIONTRACKCHANNEL_ROTATION: encoding = clip.GetRotationTrack( entry )->GetEncoding(); break;
        case ANIMATIONTRACKCHANNEL_SCALAR: encoding = clip.GetScalarTrack( entry )->GetEncoding(); break;
        default: encoding = clip.GetVectorTrack( entry )->GetEncoding(); break;
    }
    return ANIMATIONTRACKENCODING_CONSTANT == encoding || ANIMATIONTRACKENCODING_UNIFORM == encoding;
}

}  /* namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CAnimationClipEditor::SKey::SKey( void )
    : time( 0.0f )
{GUCEF_TRACE;

    for ( UInt32 c=0; c<4; ++c )
    {
        value[ c ] = 0.0f;
        inTangent[ c ] = 0.0f;
        outTangent[ c ] = 0.0f;
    }
}

/*-------------------------------------------------------------------------*/

CAnimationClipEditor::STrack::STrack( void )
    : target()
    , chainSample( -1 )
    , channel( ANIMATIONTRACKCHANNEL_ROTATION )
    , interpolation( ANIMATIONTRACKENCODING_KEYED_LINEAR )
    , keys()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

UInt32
CAnimationClipEditor::STrack::GetComponentCount( void ) const
{GUCEF_TRACE;

    return CAnimationClipEditor::GetComponentCount( channel );
}

/*-------------------------------------------------------------------------*/

Int32
CAnimationClipEditor::STrack::FindKey( Float32 time ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<keys.size(); ++i )
    {
        if ( fabsf( keys[ i ].time - time ) <= KeyTimeTolerance )
            return static_cast< Int32 >( i );
    }
    return -1;
}

/*-------------------------------------------------------------------------*/

UInt32
CAnimationClipEditor::STrack::SetKey( const SKey& key )
{GUCEF_TRACE;

    const Int32 existing = FindKey( key.time );
    if ( existing >= 0 )
    {
        keys[ existing ] = key;
        return static_cast< UInt32 >( existing );
    }
    size_t position = keys.size();
    while ( position > 0 && keys[ position - 1 ].time > key.time )
        --position;
    keys.insert( keys.begin() + position, key );
    return static_cast< UInt32 >( position );
}

/*-------------------------------------------------------------------------*/

CAnimationClipEditor::SEvent::SEvent( void )
    : time( 0.0f )
    , name()
    , intValue( 0 )
    , floatValue( 0.0f )
    , stringValue()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAnimationClipEditor::SMarker::SMarker( void )
    : time( 0.0f )
    , name()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CAnimationClipEditor::RegisterEvents( void )
{GUCEF_TRACE;

    ClipChangedEvent.Initialize();
}

/*-------------------------------------------------------------------------*/

CAnimationClipEditor::CAnimationClipEditor( void )
    : CORE::CNotifier()
    , m_open( false )
    , m_base()
    , m_info()
    , m_rootMotion()
    , m_tracks()
    , m_events()
    , m_markers()
    , m_clip()
    , m_change()
{GUCEF_TRACE;

    RegisterEvents();
}

/*-------------------------------------------------------------------------*/

CAnimationClipEditor::~CAnimationClipEditor()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

UInt32
CAnimationClipEditor::GetComponentCount( TAnimationTrackChannel channel )
{GUCEF_TRACE;

    switch ( channel )
    {
        case ANIMATIONTRACKCHANNEL_ROTATION: return 4;
        case ANIMATIONTRACKCHANNEL_SCALAR: return 1;
        default: return 3;
    }
}

/*-------------------------------------------------------------------------*/

bool
CAnimationClipEditor::Open( const CAnimationClip& clip, const CClipBaker::SSettings* reduceSampledTracks )
{GUCEF_TRACE;

    CORE::CString reason;
    if ( !clip.Validate( &reason ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "AnimationClipEditor: Cannot open the clip \"" << clip.GetInfo().name << "\": " << reason );
        return false;
    }

    // the sampled tracks reduced on request: the baker reduces every track, keyed tracks are taken from the original
    CAnimationClip reduced;
    if ( GUCEF_NULL != reduceSampledTracks )
    {
        CClipBaker::SSettings settings = *reduceSampledTracks;
        settings.reduceKeys = true;
        settings.quantize = false;
        if ( !CClipBaker().Bake( clip, reduced, settings, &reason ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "AnimationClipEditor: Cannot reduce the clip \"" << clip.GetInfo().name << "\": " << reason );
            return false;
        }
    }

    CAnimationClip base;
    if ( !CClipBaker::CopyAllButTracks( clip, base ) )
        return false;
    base.GetEvents().Clear();
    base.GetSyncMarkers().Clear();

    TTrackVector tracks;
    for ( UInt32 e=0; e<clip.GetTrackCount(); ++e )
    {
        const bool useReduced = GUCEF_NULL != reduceSampledTracks && IsSampledEntry( clip, e );
        const CAnimationClip& from = useReduced ? reduced : clip;
        const CAnimationClip::STrackEntry& entry = clip.GetTrackEntry( e );
        const Int32 index = useReduced ? reduced.FindTrack( entry.target, entry.channel, entry.chainSample ) : static_cast< Int32 >( e );
        if ( index < 0 )
            return false;
        STrack* track = GUCEF_NEW STrack();
        tracks.push_back( TTrackPtr( CORE::CTSharedPtr< STrack, MT::CMutex >( track ) ) );
        track->target = entry.target;
        track->chainSample = entry.chainSample;
        track->channel = entry.channel;
        switch ( entry.channel )
        {
            case ANIMATIONTRACKCHANNEL_ROTATION:
                ReadKeys( *from.GetRotationTrack( (UInt32) index ), 4, *track, &QuaternionToFloats );
                break;
            case ANIMATIONTRACKCHANNEL_SCALAR:
            {
                const CScalarTrack& scalar = *from.GetScalarTrack( (UInt32) index );
                if ( ANIMATIONTRACKENCODING_KEYED_CUBIC == scalar.GetEncoding() )
                {
                    // cubic scalar keys live in the curve of the track
                    const CScalarTrack::TCurve& curve = scalar.GetCurve();
                    track->interpolation = ANIMATIONTRACKENCODING_KEYED_CUBIC;
                    track->keys.resize( curve.GetKeyCount() );
                    for ( UInt32 k=0; k<curve.GetKeyCount(); ++k )
                    {
                        const CScalarTrack::TCurve::SKey key = curve.GetKey( k );
                        track->keys[ k ].time = key.time;
                        track->keys[ k ].value[ 0 ] = key.value;
                        track->keys[ k ].inTangent[ 0 ] = key.inTangent;
                        track->keys[ k ].outTangent[ 0 ] = key.outTangent;
                    }
                }
                else
                {
                    ReadKeys( scalar, 1, *track, &ScalarToFloats );
                }
                break;
            }
            default:
                ReadKeys( *from.GetVectorTrack( (UInt32) index ), 3, *track, &VectorToFloats );
                break;
        }
    }

    TEventVector events;
    const CAnimationEventTrack& sourceEvents = clip.GetEvents();
    for ( UInt32 i=0; i<sourceEvents.GetEventCount(); ++i )
    {
        SEvent event;
        event.time = sourceEvents.GetEvent( i ).time;
        event.name = sourceEvents.GetEventName( i );
        event.intValue = sourceEvents.GetEvent( i ).intValue;
        event.floatValue = sourceEvents.GetEvent( i ).floatValue;
        event.stringValue = sourceEvents.GetEventString( i );
        events.push_back( event );
    }
    TMarkerVector markers;
    const CSyncMarkerTrack& sourceMarkers = clip.GetSyncMarkers();
    for ( UInt32 i=0; i<sourceMarkers.GetMarkerCount(); ++i )
    {
        SMarker marker;
        marker.time = sourceMarkers.GetMarker( i ).time;
        marker.name = sourceMarkers.GetMarkerName( i );
        markers.push_back( marker );
    }

    m_base = base;
    m_info = clip.GetInfo();
    m_rootMotion = clip.GetRootMotion();
    m_tracks.swap( tracks );
    m_events.swap( events );
    m_markers.swap( markers );
    m_open = true;
    m_change.Reset();
    m_change.SetInfoChanged();
    for ( size_t t=0; t<m_tracks.size(); ++t )
        m_change.AddChange( m_tracks[ t ]->target, 0.0f, m_info.duration );
    return Publish( false );
}

/*-------------------------------------------------------------------------*/

void
CAnimationClipEditor::Close( void )
{GUCEF_TRACE;

    m_open = false;
    m_base.Clear();
    m_info = CAnimationClipInfo();
    m_rootMotion.Clear();
    m_tracks.clear();
    m_events.clear();
    m_markers.clear();
    m_clip = TAnimationClipPtr();
}

/*-------------------------------------------------------------------------*/

bool
CAnimationClipEditor::IsOpen( void ) const
{GUCEF_TRACE;

    return m_open;
}

/*-------------------------------------------------------------------------*/

const TAnimationClipPtr&
CAnimationClipEditor::GetClip( void ) const
{GUCEF_TRACE;

    return m_clip;
}

/*-------------------------------------------------------------------------*/

bool
CAnimationClipEditor::BuildClip( CAnimationClip& clip, CORE::CString* reason ) const
{GUCEF_TRACE;

    CAnimationClip result;
    if ( !CClipBaker::CopyAllButTracks( m_base, result ) )
    {
        if ( GUCEF_NULL != reason )
            *reason = "the parts of the clip could not be copied";
        return false;
    }
    result.GetInfo() = m_info;
    result.GetRootMotion() = m_rootMotion;

    // the duration covers every key, event and marker
    Float32 end = m_info.duration;
    for ( size_t t=0; t<m_tracks.size(); ++t )
    {
        const STrack& track = *m_tracks[ t ];
        if ( !track.keys.empty() && track.keys[ track.keys.size() - 1 ].time > end )
            end = track.keys[ track.keys.size() - 1 ].time;
        if ( !AddTrackToClip( track, result ) )
        {
            if ( GUCEF_NULL != reason )
                *reason = "the track of \"" + track.target + "\" is not valid";
            return false;
        }
    }
    for ( size_t e=0; e<m_events.size(); ++e )
    {
        const SEvent& event = m_events[ e ];
        end = event.time > end ? event.time : end;
        if ( !result.GetEvents().AddEvent( event.time, event.name, event.intValue, event.floatValue, event.stringValue ) )
        {
            if ( GUCEF_NULL != reason )
                *reason = "the event \"" + event.name + "\" is not valid";
            return false;
        }
    }
    for ( size_t m=0; m<m_markers.size(); ++m )
    {
        const SMarker& marker = m_markers[ m ];
        end = marker.time > end ? marker.time : end;
        if ( !result.GetSyncMarkers().AddMarker( marker.time, marker.name ) )
        {
            if ( GUCEF_NULL != reason )
                *reason = "the marker \"" + marker.name + "\" is not valid";
            return false;
        }
    }
    result.GetInfo().duration = end;
    if ( !result.Validate( reason ) )
        return false;
    clip = result;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAnimationClipEditor::Publish( bool undo )
{GUCEF_TRACE;

    CAnimationClip* clip = GUCEF_NEW CAnimationClip();
    CORE::CTSharedPtr< CAnimationClip, MT::CMutex > owned( clip );
    CORE::CString reason;
    if ( !BuildClip( *clip, &reason ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "AnimationClipEditor: The edited clip \"" << m_info.name << "\" is not valid: " << reason );
        return false;
    }
    m_clip = TAnimationClipPtr( owned );
    m_change.SetClip( m_clip );
    m_change.SetUndo( undo );
    // an observer that destroys the editor ends the notification; nothing of the editor is touched after it
    NotifyObservers( ClipChangedEvent, &m_change );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAnimationClipEditor::Execute( CIAnimationEditCommand& command )
{GUCEF_TRACE;

    if ( !m_open )
        return false;
    m_change.Reset();
    if ( !command.Do( *this ) )
        return false;
    if ( !Publish( false ) )
    {
        // the state does not make a clip: back to the one before
        m_change.Reset();
        command.Undo( *this );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAnimationClipEditor::Undo( CIAnimationEditCommand& command )
{GUCEF_TRACE;

    if ( !m_open )
        return false;
    m_change.Reset();
    if ( !command.Undo( *this ) )
        return false;
    return Publish( true );
}

/*-------------------------------------------------------------------------*/

bool
CAnimationClipEditor::Save( const CORE::CString& vfsPath, CORE::CString* reason ) const
{GUCEF_TRACE;

    if ( m_clip.IsNULL() )
    {
        if ( GUCEF_NULL != reason )
            *reason = "no clip is open";
        return false;
    }
    const CAnimationCodecRegistry& codecs = CAnimationGlobal::Instance()->GetCodecRegistry();
    CORE::CString typeName;
    if ( !codecs.TryGetTypeByPath( vfsPath, ANIMATIONDEFINITIONKIND_CLIP, typeName ) )
    {
        if ( GUCEF_NULL != reason )
            *reason = "no clip codec for the extension of \"" + vfsPath + "\"";
        return false;
    }
    CAnimationCodecRegistry::TCodecPtr codec = codecs.CreateCodec( typeName );
    CORE::CDynamicBuffer data;
    {
        CORE::CDynamicBufferAccess access( &data, false );
        if ( codec.IsNULL() || !codec->WriteClip( *m_clip, access ) )
        {
            if ( GUCEF_NULL != reason )
                *reason = "the codec \"" + typeName + "\" could not write the clip";
            return false;
        }
    }
    if ( !VFS::CVfsGlobal::Instance()->GetVfs().StoreAsFile( vfsPath, data, 0, true ) )
    {
        if ( GUCEF_NULL != reason )
            *reason = "the VFS could not store \"" + vfsPath + "\"";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

CAnimationClipInfo&
CAnimationClipEditor::GetInfo( void )
{GUCEF_TRACE;

    return m_info;
}

/*-------------------------------------------------------------------------*/

const CAnimationClipInfo&
CAnimationClipEditor::GetInfo( void ) const
{GUCEF_TRACE;

    return m_info;
}

/*-------------------------------------------------------------------------*/

CRootMotionTrack&
CAnimationClipEditor::GetRootMotion( void )
{GUCEF_TRACE;

    return m_rootMotion;
}

/*-------------------------------------------------------------------------*/

CAnimationClipEditor::TEventVector&
CAnimationClipEditor::GetEvents( void )
{GUCEF_TRACE;

    return m_events;
}

/*-------------------------------------------------------------------------*/

const CAnimationClipEditor::TEventVector&
CAnimationClipEditor::GetEvents( void ) const
{GUCEF_TRACE;

    return m_events;
}

/*-------------------------------------------------------------------------*/

CAnimationClipEditor::TMarkerVector&
CAnimationClipEditor::GetMarkers( void )
{GUCEF_TRACE;

    return m_markers;
}

/*-------------------------------------------------------------------------*/

const CAnimationClipEditor::TMarkerVector&
CAnimationClipEditor::GetMarkers( void ) const
{GUCEF_TRACE;

    return m_markers;
}

/*-------------------------------------------------------------------------*/

void
CAnimationClipEditor::SortEventsAndMarkers( void )
{GUCEF_TRACE;

    // insertion sort: stable, and the lists are short and nearly sorted
    for ( size_t i=1; i<m_events.size(); ++i )
    {
        size_t j = i;
        while ( j > 0 && m_events[ j - 1 ].time > m_events[ j ].time )
        {
            const SEvent swap = m_events[ j - 1 ];
            m_events[ j - 1 ] = m_events[ j ];
            m_events[ j ] = swap;
            --j;
        }
    }
    for ( size_t i=1; i<m_markers.size(); ++i )
    {
        size_t j = i;
        while ( j > 0 && m_markers[ j - 1 ].time > m_markers[ j ].time )
        {
            const SMarker swap = m_markers[ j - 1 ];
            m_markers[ j - 1 ] = m_markers[ j ];
            m_markers[ j ] = swap;
            --j;
        }
    }
}

/*-------------------------------------------------------------------------*/

const CAnimationClipEditor::TTrackVector&
CAnimationClipEditor::GetTracks( void ) const
{GUCEF_TRACE;

    return m_tracks;
}

/*-------------------------------------------------------------------------*/

void
CAnimationClipEditor::SetTracks( const TTrackVector& tracks )
{GUCEF_TRACE;

    m_tracks = tracks;
}

/*-------------------------------------------------------------------------*/

UInt32
CAnimationClipEditor::GetTrackCount( void ) const
{GUCEF_TRACE;

    return static_cast< UInt32 >( m_tracks.size() );
}

/*-------------------------------------------------------------------------*/

const CAnimationClipEditor::STrack&
CAnimationClipEditor::GetTrack( UInt32 index ) const
{GUCEF_TRACE;

    return *m_tracks[ index ];
}

/*-------------------------------------------------------------------------*/

Int32
CAnimationClipEditor::FindTrack( const CORE::CString& target, TAnimationTrackChannel channel, Int32 chainSample ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<m_tracks.size(); ++i )
    {
        const STrack& track = *m_tracks[ i ];
        if ( track.channel == channel && track.chainSample == chainSample && track.target == target )
            return static_cast< Int32 >( i );
    }
    return -1;
}

/*-------------------------------------------------------------------------*/

CAnimationClipEditor::STrack&
CAnimationClipEditor::EditTrack( UInt32 index )
{GUCEF_TRACE;

    // copy on write: the previous object stays with the commands that refer to it
    STrack* copy = GUCEF_NEW STrack( *m_tracks[ index ] );
    m_tracks[ index ] = TTrackPtr( CORE::CTSharedPtr< STrack, MT::CMutex >( copy ) );
    return *copy;
}

/*-------------------------------------------------------------------------*/

UInt32
CAnimationClipEditor::AddTrack( const CORE::CString& target, TAnimationTrackChannel channel, Int32 chainSample )
{GUCEF_TRACE;

    STrack* track = GUCEF_NEW STrack();
    track->target = target;
    track->channel = channel;
    track->chainSample = chainSample;
    m_tracks.push_back( TTrackPtr( CORE::CTSharedPtr< STrack, MT::CMutex >( track ) ) );
    return static_cast< UInt32 >( m_tracks.size() - 1 );
}

/*-------------------------------------------------------------------------*/

void
CAnimationClipEditor::RemoveTrack( UInt32 index )
{GUCEF_TRACE;

    if ( index < m_tracks.size() )
        m_tracks.erase( m_tracks.begin() + index );
}

/*-------------------------------------------------------------------------*/

bool
CAnimationClipEditor::SetKey( const CORE::CString& target, TAnimationTrackChannel channel, Int32 chainSample, Float32 time, const Float32* value )
{GUCEF_TRACE;

    if ( target.IsNULLOrEmpty() || GUCEF_NULL == value || !( time >= 0.0f && time <= 1.0e9f ) )
        return false;
    const UInt32 components = GetComponentCount( channel );
    for ( UInt32 c=0; c<components; ++c )
    {
        if ( !( value[ c ] - value[ c ] == 0.0f ) )
            return false;
    }
    Int32 index = FindTrack( target, channel, chainSample );
    if ( index < 0 )
        index = static_cast< Int32 >( AddTrack( target, channel, chainSample ) );
    STrack& track = EditTrack( static_cast< UInt32 >( index ) );
    SKey key;
    const Int32 existing = track.FindKey( time );
    if ( existing >= 0 )
        key = track.keys[ existing ];
    key.time = existing >= 0 ? track.keys[ existing ].time : time;
    for ( UInt32 c=0; c<components; ++c )
        key.value[ c ] = value[ c ];
    track.SetKey( key );
    NoteChange( target, time, time );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CAnimationClipEditor::NoteChange( const CORE::CString& target, Float32 from, Float32 to )
{GUCEF_TRACE;

    m_change.AddChange( target, from, to );
}

/*-------------------------------------------------------------------------*/

void
CAnimationClipEditor::NoteInfoChange( void )
{GUCEF_TRACE;

    m_change.SetInfoChanged();
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CAnimationClipEditor::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ANIMATION::CAnimationClipEditor";
    return classTypeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
