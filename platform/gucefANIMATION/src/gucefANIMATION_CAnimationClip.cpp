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

#include <limits>

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_ANIMATION_ENUMSTRINGS_H
#include "gucefANIMATION_EnumStrings.h"
#define GUCEF_ANIMATION_ENUMSTRINGS_H
#endif /* GUCEF_ANIMATION_ENUMSTRINGS_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONGLOBAL_H
#include "gucefANIMATION_CAnimationGlobal.h"
#define GUCEF_ANIMATION_CANIMATIONGLOBAL_H
#endif /* GUCEF_ANIMATION_CANIMATIONGLOBAL_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONNAMETABLE_H
#include "gucefANIMATION_CAnimationNameTable.h"
#define GUCEF_ANIMATION_CANIMATIONNAMETABLE_H
#endif /* GUCEF_ANIMATION_CANIMATIONNAMETABLE_H ? */

#include "gucefANIMATION_CAnimationClip.h"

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

const char* const CAnimationClip::FormatName = "gucanim";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef CAnimationClip::TFloat32Vector TFloats;

/* keys are read and written as runs of components */
GUCEF_ANIMATION_STATIC_ASSERT( sizeof( MATH::TFloat32Quaternion ) == 4 * sizeof( Float32 ), AnimationClip_quaternions_are_4_floats );
GUCEF_ANIMATION_STATIC_ASSERT( sizeof( MATH::TFloat32Vector3D ) == 3 * sizeof( Float32 ), AnimationClip_vectors_are_3_floats );

/** The flat component arrays of the keys of a track with 'Components' values per key */
template < UInt32 Components >
struct SKeys
{
    TFloats times;
    TFloats values;
    TFloats in;
    TFloats out;
};

/*-------------------------------------------------------------------------*/

bool
Refuse( CORE::CString* reason, const char* why )
{GUCEF_TRACE;

    if ( GUCEF_NULL != reason )
        *reason = why;
    return false;
}

/*-------------------------------------------------------------------------*/

const Float32*
Data( const TFloats& values )
{GUCEF_TRACE;

    return values.empty() ? GUCEF_NULL : &values[ 0 ];
}

/*-------------------------------------------------------------------------*/

bool
SetText( CORE::CDataNode& node, const char* name, const CORE::CString& value )
{GUCEF_TRACE;

    return node.SetAttribute( CORE::CString( name ), value );
}

/*-------------------------------------------------------------------------*/

bool
SetNumber( CORE::CDataNode& node, const char* name, const CORE::CVariant& value )
{GUCEF_TRACE;

    return node.SetAttribute( CORE::CString( name ), value, false );
}

/*-------------------------------------------------------------------------*/

CORE::CString
GetText( const CORE::CDataNode& node, const char* name )
{GUCEF_TRACE;

    return node.GetAttributeValueOrChildValueByName( name ).AsString( CORE::CString::Empty, true );
}

/*-------------------------------------------------------------------------*/

/** A finite number; false leaves 'value' unchanged */
bool
ToFloat( const CORE::CVariant& variant, Float32& value )
{GUCEF_TRACE;

    const Float32 parsed = variant.AsFloat32( std::numeric_limits< Float32 >::quiet_NaN(), true );
    if ( !( 0.0f == parsed - parsed ) )
        return false;
    value = parsed;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
GetFloat( const CORE::CDataNode& node, const char* name, Float32& value )
{GUCEF_TRACE;

    return ToFloat( node.GetAttributeValueOrChildValueByName( name ), value );
}

/*-------------------------------------------------------------------------*/

bool
AddFloats( CORE::CDataNode& arrayNode, const Float32* values, size_t count )
{GUCEF_TRACE;

    for ( size_t i=0; i<count; ++i )
    {
        if ( GUCEF_NULL == arrayNode.AddValueAsChild( CORE::CVariant( values[ i ] ) ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
SetFloats( CORE::CDataNode& node, const char* name, const Float32* values, size_t count )
{GUCEF_TRACE;

    CORE::CDataNode* arrayNode = node.AddChild( CORE::CString( name ), GUCEF_DATATYPE_ARRAY );
    return GUCEF_NULL != arrayNode && AddFloats( *arrayNode, values, count );
}

/*-------------------------------------------------------------------------*/

bool
SetFloats( CORE::CDataNode& node, const char* name, const TFloats& values )
{GUCEF_TRACE;

    return SetFloats( node, name, Data( values ), values.size() );
}

/*-------------------------------------------------------------------------*/

/** Appends the numbers of the array member 'name' */
bool
GetFloats( const CORE::CDataNode& node, const char* name, TFloats& values )
{GUCEF_TRACE;

    const CORE::CDataNode* arrayNode = node.FindChild( name );
    if ( GUCEF_NULL == arrayNode )
        return false;
    CORE::CDataNode::const_iterator i = arrayNode->ConstBegin();
    while ( i != arrayNode->ConstEnd() )
    {
        Float32 value = 0.0f;
        if ( !ToFloat( (*i)->GetValue(), value ) )
            return false;
        values.push_back( value );
        ++i;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

const Float32*
Components( const MATH::TFloat32Quaternion& value ) { return &value.x; }

const Float32*
Components( const MATH::TFloat32Vector3D& value ) { return &value.x; }

const Float32*
Components( const Float32& value ) { return &value; }

/*-------------------------------------------------------------------------*/

/** One member of a key: an array of numbers, or a plain number for tracks of one component */
bool
SetKeyMember( CORE::CDataNode& key, const char* name, const Float32* values, size_t components )
{GUCEF_TRACE;

    if ( 1 == components )
        return SetNumber( key, name, CORE::CVariant( values[ 0 ] ) );
    return SetFloats( key, name, values, components );
}

/*-------------------------------------------------------------------------*/

/** The members encoding, rate, values or keys of a track other than a cubic scalar track */
template < typename T >
bool
SerializeKeys( CORE::CDataNode& node, const CTAnimationValueTrack< T >& track )
{GUCEF_TRACE;

    const size_t components = sizeof( T ) / sizeof( Float32 );
    const TAnimationTrackEncoding encoding = track.GetEncoding();
    const UInt32 count = track.GetKeyCount();
    if ( !SetText( node, "encoding", CORE::CString( ToString( encoding ) ) ) )
        return false;
    if ( ANIMATIONTRACKENCODING_CONSTANT == encoding || ANIMATIONTRACKENCODING_UNIFORM == encoding )
    {
        if ( ANIMATIONTRACKENCODING_UNIFORM == encoding && !SetNumber( node, "rate", CORE::CVariant( track.GetFrameRate() ) ) )
            return false;
        CORE::CDataNode* values = node.AddChild( CORE::CString( "values" ), GUCEF_DATATYPE_ARRAY );
        if ( GUCEF_NULL == values )
            return false;
        for ( UInt32 i=0; i<count; ++i )
        {
            if ( !AddFloats( *values, Components( track.GetValues()[ i ] ), components ) )
                return false;
        }
        return true;
    }

    CORE::CDataNode* keys = node.AddChild( CORE::CString( "keys" ), GUCEF_DATATYPE_ARRAY );
    if ( GUCEF_NULL == keys )
        return false;
    for ( UInt32 i=0; i<count; ++i )
    {
        CORE::CDataNode* key = keys->AddChild( CORE::CString( "key" ), GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL == key || !SetNumber( *key, "t", CORE::CVariant( track.GetTimes()[ i ] ) ) ||
             !SetKeyMember( *key, "v", Components( track.GetValues()[ i ] ), components ) )
            return false;
        if ( ANIMATIONTRACKENCODING_KEYED_CUBIC == encoding &&
             ( !SetKeyMember( *key, "in", Components( track.GetInTangents()[ i ] ), components ) ||
               !SetKeyMember( *key, "out", Components( track.GetOutTangents()[ i ] ), components ) ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** One member of a key: an array of numbers, or a plain number for tracks of one component */
bool
ReadKeyMember( const CORE::CDataNode& key, const char* name, size_t components, TFloats& values )
{GUCEF_TRACE;

    const size_t before = values.size();
    if ( 1 == components )
    {
        Float32 value = 0.0f;
        if ( !GetFloat( key, name, value ) )
            return false;
        values.push_back( value );
        return true;
    }
    return GetFloats( key, name, values ) && values.size() - before == components;
}

/*-------------------------------------------------------------------------*/

template < UInt32 Count >
bool
ReadKeys( const CORE::CDataNode& node, TAnimationTrackEncoding encoding, SKeys< Count >& result )
{GUCEF_TRACE;

    if ( ANIMATIONTRACKENCODING_CONSTANT == encoding || ANIMATIONTRACKENCODING_UNIFORM == encoding )
        return GetFloats( node, "values", result.values ) && !result.values.empty() && 0 == result.values.size() % Count;

    const CORE::CDataNode* keys = node.FindChild( "keys" );
    if ( GUCEF_NULL == keys )
        return false;
    CORE::CDataNode::const_iterator i = keys->ConstBegin();
    while ( i != keys->ConstEnd() )
    {
        const CORE::CDataNode& key = *(*i);
        Float32 time = 0.0f;
        if ( !GetFloat( key, "t", time ) || !ReadKeyMember( key, "v", Count, result.values ) )
            return false;
        result.times.push_back( time );
        if ( ANIMATIONTRACKENCODING_KEYED_CUBIC == encoding &&
             ( !ReadKeyMember( key, "in", Count, result.in ) || !ReadKeyMember( key, "out", Count, result.out ) ) )
            return false;
        ++i;
    }
    return !result.times.empty();
}

/*-------------------------------------------------------------------------*/

void
ToQuaternions( const TFloats& flat, GUCEF::vector< MATH::TFloat32Quaternion >& result )
{GUCEF_TRACE;

    for ( size_t i=0; i+3<flat.size(); i+=4 )
        result.push_back( MATH::TFloat32Quaternion::FromXYZW( flat[ i ], flat[ i+1 ], flat[ i+2 ], flat[ i+3 ] ) );
}

/*-------------------------------------------------------------------------*/

void
ToVectors( const TFloats& flat, GUCEF::vector< MATH::TFloat32Vector3D >& result )
{GUCEF_TRACE;

    for ( size_t i=0; i+2<flat.size(); i+=3 )
        result.push_back( MATH::TFloat32Vector3D( flat[ i ], flat[ i+1 ], flat[ i+2 ] ) );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CAnimationClip::CAnimationClip( void )
    : CORE::CIDataNodeSerializable()
    , m_info()
    , m_entries()
    , m_rotationTracks()
    , m_vectorTracks()
    , m_scalarTracks()
    , m_rootMotion()
    , m_events()
    , m_syncMarkers()
    , m_chains()
    , m_extras( CORE::CString( "extras" ), GUCEF_DATATYPE_OBJECT )
    , m_opaqueChunks()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAnimationClip::CAnimationClip( const CAnimationClip& src )
    : CORE::CIDataNodeSerializable( src )
    , m_info( src.m_info )
    , m_entries( src.m_entries )
    , m_rotationTracks( src.m_rotationTracks )
    , m_vectorTracks( src.m_vectorTracks )
    , m_scalarTracks( src.m_scalarTracks )
    , m_rootMotion( src.m_rootMotion )
    , m_events( src.m_events )
    , m_syncMarkers( src.m_syncMarkers )
    , m_chains( src.m_chains )
    , m_extras( src.m_extras )
    , m_opaqueChunks( src.m_opaqueChunks )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAnimationClip::~CAnimationClip()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAnimationClip&
CAnimationClip::operator=( const CAnimationClip& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        CORE::CIDataNodeSerializable::operator=( src );
        m_info = src.m_info;
        m_entries = src.m_entries;
        m_rotationTracks = src.m_rotationTracks;
        m_vectorTracks = src.m_vectorTracks;
        m_scalarTracks = src.m_scalarTracks;
        m_rootMotion = src.m_rootMotion;
        m_events = src.m_events;
        m_syncMarkers = src.m_syncMarkers;
        m_chains = src.m_chains;
        m_extras = src.m_extras;
        m_opaqueChunks = src.m_opaqueChunks;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

void
CAnimationClip::Clear( void )
{GUCEF_TRACE;

    *this = CAnimationClip();
}

/*-------------------------------------------------------------------------*/

CAnimationClipInfo&
CAnimationClip::GetInfo( void )
{GUCEF_TRACE;

    return m_info;
}

/*-------------------------------------------------------------------------*/

const CAnimationClipInfo&
CAnimationClip::GetInfo( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_info;
}

/*-------------------------------------------------------------------------*/

bool
CAnimationClip::FindInsertPosition( const CORE::CString& target, TAnimationTrackChannel channel, Int32 chainSample, size_t& position ) const
{GUCEF_TRACE;

    size_t low = 0;
    size_t high = m_entries.size();
    while ( low < high )
    {
        const size_t middle = low + ( high - low ) / 2;
        const STrackEntry& entry = m_entries[ middle ];
        bool before = false;
        if ( entry.target < target )
            before = true;
        else
        if ( !( target < entry.target ) )
        {
            if ( entry.chainSample != chainSample )
                before = entry.chainSample < chainSample;
            else
                before = static_cast< Int32 >( entry.channel ) < static_cast< Int32 >( channel );
        }
        if ( before )
            low = middle + 1;
        else
            high = middle;
    }
    position = low;
    return low == m_entries.size() || !( m_entries[ low ].target == target && m_entries[ low ].chainSample == chainSample && m_entries[ low ].channel == channel );
}

/*-------------------------------------------------------------------------*/

bool
CAnimationClip::InsertEntry( const CORE::CString& target, TAnimationTrackChannel channel, Int32 chainSample, UInt32 trackIndex )
{GUCEF_TRACE;

    size_t position = 0;
    if ( !FindInsertPosition( target, channel, chainSample, position ) )
        return false;
    STrackEntry entry;
    entry.target = target;
    entry.targetId = CAnimationGlobal::Instance()->GetNameTable().GetOrAddId( target );
    entry.chainSample = chainSample;
    entry.channel = channel;
    entry.trackIndex = trackIndex;
    m_entries.insert( m_entries.begin() + position, entry );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAnimationClip::AddRotationTrack( const CORE::CString& target, const CRotationTrack& track, Int32 chainSample )
{GUCEF_TRACE;

    if ( target.IsNULLOrEmpty() || 0 == track.GetKeyCount() || chainSample < -1 ||
         !InsertEntry( target, ANIMATIONTRACKCHANNEL_ROTATION, chainSample, static_cast< UInt32 >( m_rotationTracks.size() ) ) )
        return false;
    m_rotationTracks.push_back( track );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAnimationClip::AddVectorTrack( const CORE::CString& target, TAnimationTrackChannel channel, const CVectorTrack& track, Int32 chainSample )
{GUCEF_TRACE;

    if ( target.IsNULLOrEmpty() || 0 == track.GetKeyCount() || chainSample < -1 ||
         !InsertEntry( target, channel, chainSample, static_cast< UInt32 >( m_vectorTracks.size() ) ) )
        return false;
    m_vectorTracks.push_back( track );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAnimationClip::AddTranslationTrack( const CORE::CString& target, const CVectorTrack& track, Int32 chainSample )
{GUCEF_TRACE;

    return AddVectorTrack( target, ANIMATIONTRACKCHANNEL_TRANSLATION, track, chainSample );
}

/*-------------------------------------------------------------------------*/

bool
CAnimationClip::AddScaleTrack( const CORE::CString& target, const CVectorTrack& track, Int32 chainSample )
{GUCEF_TRACE;

    return AddVectorTrack( target, ANIMATIONTRACKCHANNEL_SCALE, track, chainSample );
}

/*-------------------------------------------------------------------------*/

bool
CAnimationClip::AddScalarTrack( const CORE::CString& curveName, const CScalarTrack& track )
{GUCEF_TRACE;

    if ( curveName.IsNULLOrEmpty() || 0 == track.GetKeyCount() ||
         !InsertEntry( curveName, ANIMATIONTRACKCHANNEL_SCALAR, -1, static_cast< UInt32 >( m_scalarTracks.size() ) ) )
        return false;
    m_scalarTracks.push_back( track );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAnimationClip::SetScalarTrack( UInt32 entry, const CScalarTrack& track )
{GUCEF_TRACE;

    if ( 0 == track.GetKeyCount() || entry >= m_entries.size() || ANIMATIONTRACKCHANNEL_SCALAR != m_entries[ entry ].channel )
        return false;
    m_scalarTracks[ m_entries[ entry ].trackIndex ] = track;
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CAnimationClip::GetTrackCount( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return static_cast< UInt32 >( m_entries.size() );
}

/*-------------------------------------------------------------------------*/

const CAnimationClip::STrackEntry&
CAnimationClip::GetTrackEntry( UInt32 entry ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_entries[ entry ];
}

/*-------------------------------------------------------------------------*/

const CRotationTrack*
CAnimationClip::GetRotationTrack( UInt32 entry ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( entry >= m_entries.size() || ANIMATIONTRACKCHANNEL_ROTATION != m_entries[ entry ].channel )
        return GUCEF_NULL;
    return &m_rotationTracks[ m_entries[ entry ].trackIndex ];
}

/*-------------------------------------------------------------------------*/

const CVectorTrack*
CAnimationClip::GetVectorTrack( UInt32 entry ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( entry >= m_entries.size() ||
         ( ANIMATIONTRACKCHANNEL_TRANSLATION != m_entries[ entry ].channel && ANIMATIONTRACKCHANNEL_SCALE != m_entries[ entry ].channel ) )
        return GUCEF_NULL;
    return &m_vectorTracks[ m_entries[ entry ].trackIndex ];
}

/*-------------------------------------------------------------------------*/

const CScalarTrack*
CAnimationClip::GetScalarTrack( UInt32 entry ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( entry >= m_entries.size() || ANIMATIONTRACKCHANNEL_SCALAR != m_entries[ entry ].channel )
        return GUCEF_NULL;
    return &m_scalarTracks[ m_entries[ entry ].trackIndex ];
}

/*-------------------------------------------------------------------------*/

Int32
CAnimationClip::FindTrack( const CORE::CString& target, TAnimationTrackChannel channel, Int32 chainSample ) const
{GUCEF_TRACE;

    size_t position = 0;
    return FindInsertPosition( target, channel, chainSample, position ) ? -1 : static_cast< Int32 >( position );
}

/*-------------------------------------------------------------------------*/

CRootMotionTrack&
CAnimationClip::GetRootMotion( void )
{GUCEF_TRACE;

    return m_rootMotion;
}

/*-------------------------------------------------------------------------*/

const CRootMotionTrack&
CAnimationClip::GetRootMotion( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_rootMotion;
}

/*-------------------------------------------------------------------------*/

CAnimationEventTrack&
CAnimationClip::GetEvents( void )
{GUCEF_TRACE;

    return m_events;
}

/*-------------------------------------------------------------------------*/

const CAnimationEventTrack&
CAnimationClip::GetEvents( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_events;
}

/*-------------------------------------------------------------------------*/

CSyncMarkerTrack&
CAnimationClip::GetSyncMarkers( void )
{GUCEF_TRACE;

    return m_syncMarkers;
}

/*-------------------------------------------------------------------------*/

const CSyncMarkerTrack&
CAnimationClip::GetSyncMarkers( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_syncMarkers;
}

/*-------------------------------------------------------------------------*/

bool
CAnimationClip::AddChain( const CORE::CString& role, const Float32* arcFractions, UInt32 sampleCount )
{GUCEF_TRACE;

    if ( role.IsNULLOrEmpty() || GUCEF_NULL == arcFractions || 0 == sampleCount )
        return false;
    for ( UInt32 i=0; i<sampleCount; ++i )
    {
        if ( !( arcFractions[ i ] >= 0.0f && arcFractions[ i ] <= 1.0f ) )
            return false;
    }
    for ( size_t i=0; i<m_chains.size(); ++i )
    {
        if ( m_chains[ i ].role == role )
            return false;
    }
    SChain chain;
    chain.role = role;
    chain.arcFractions.assign( arcFractions, arcFractions + sampleCount );
    m_chains.push_back( chain );
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CAnimationClip::GetChainCount( void ) const
{GUCEF_TRACE;

    return static_cast< UInt32 >( m_chains.size() );
}

/*-------------------------------------------------------------------------*/

const CAnimationClip::SChain&
CAnimationClip::GetChain( UInt32 index ) const
{GUCEF_TRACE;

    return m_chains[ index ];
}

/*-------------------------------------------------------------------------*/

CORE::CDataNode&
CAnimationClip::GetExtras( void )
{GUCEF_TRACE;

    return m_extras;
}

/*-------------------------------------------------------------------------*/

const CORE::CDataNode&
CAnimationClip::GetExtras( void ) const
{GUCEF_TRACE;

    return m_extras;
}

/*-------------------------------------------------------------------------*/

bool
CAnimationClip::HasExtras( void ) const
{GUCEF_TRACE;

    return m_extras.ConstBegin() != m_extras.ConstEnd() || m_extras.GetAttCount() > 0;
}

/*-------------------------------------------------------------------------*/

void
CAnimationClip::AddOpaqueChunk( UInt32 fourCC, UInt32 flags, const void* data, UInt32 size )
{GUCEF_TRACE;

    m_opaqueChunks.push_back( SOpaqueChunk() );
    SOpaqueChunk& chunk = m_opaqueChunks.back();
    chunk.fourCC = fourCC;
    chunk.flags = flags;
    if ( size > 0 && GUCEF_NULL != data )
        chunk.data.CopyFrom( size, data );
}

/*-------------------------------------------------------------------------*/

UInt32
CAnimationClip::GetOpaqueChunkCount( void ) const
{GUCEF_TRACE;

    return static_cast< UInt32 >( m_opaqueChunks.size() );
}

/*-------------------------------------------------------------------------*/

const CAnimationClip::SOpaqueChunk&
CAnimationClip::GetOpaqueChunk( UInt32 index ) const
{GUCEF_TRACE;

    return m_opaqueChunks[ index ];
}

/*-------------------------------------------------------------------------*/

bool
CAnimationClip::Validate( CORE::CString* reason ) const
{GUCEF_TRACE;

    if ( !( m_info.duration >= 0.0f && m_info.duration <= 1.0e9f ) )
        return Refuse( reason, "the duration is not a finite time" );
    if ( !( m_info.frameRate >= 0.0f && m_info.frameRate <= 1.0e6f ) )
        return Refuse( reason, "the frame rate is not valid" );
    if ( static_cast< Int32 >( m_info.space ) < 0 || m_info.space >= ANIMATIONCLIPSPACE_COUNT )
        return Refuse( reason, "the clip space is not valid" );
    if ( static_cast< Int32 >( m_info.additiveKind ) < 0 || m_info.additiveKind >= ANIMATIONADDITIVEKIND_COUNT )
        return Refuse( reason, "the additive kind is not valid" );
    const Float32 limit = m_info.duration + 0.001f + m_info.duration * 1.0e-6f;
    if ( ANIMATIONADDITIVEKIND_REFERENCE_FRAME == m_info.additiveKind && !( m_info.additiveReferenceTime >= 0.0f && m_info.additiveReferenceTime <= limit ) )
        return Refuse( reason, "the additive reference time lies outside the clip" );
    if ( ANIMATIONADDITIVEKIND_REFERENCE_CLIP == m_info.additiveKind && m_info.additiveReferenceClip.IsNULLOrEmpty() )
        return Refuse( reason, "an additive clip with a reference clip names none" );

    for ( UInt32 i=0; i<GetTrackCount(); ++i )
    {
        const STrackEntry& entry = m_entries[ i ];
        Float32 end = 0.0f;
        if ( ANIMATIONTRACKCHANNEL_ROTATION == entry.channel )
            end = m_rotationTracks[ entry.trackIndex ].GetEndTime();
        else
        if ( ANIMATIONTRACKCHANNEL_SCALAR == entry.channel )
            end = m_scalarTracks[ entry.trackIndex ].GetEndTime();
        else
            end = m_vectorTracks[ entry.trackIndex ].GetEndTime();
        if ( !( end <= limit ) )
            return Refuse( reason, "a track has keys after the duration" );
        if ( entry.chainSample >= 0 && ANIMATIONCLIPSPACE_ROLE != m_info.space )
            return Refuse( reason, "chain samples exist in role space only" );
    }
    if ( m_events.GetEventCount() > 0 && !( m_events.GetTimes()[ m_events.GetEventCount()-1 ] <= limit ) )
        return Refuse( reason, "an event lies after the duration" );
    if ( m_syncMarkers.GetMarkerCount() > 0 && !( m_syncMarkers.GetTimes()[ m_syncMarkers.GetMarkerCount()-1 ] <= limit ) )
        return Refuse( reason, "a sync marker lies after the duration" );
    if ( !( m_rootMotion.GetDuration() <= limit ) )
        return Refuse( reason, "the root motion is longer than the duration" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAnimationClip::SerializeTrack( CORE::CDataNode& trackNode, const STrackEntry& entry ) const
{GUCEF_TRACE;

    const char* targetMember = ANIMATIONTRACKCHANNEL_SCALAR == entry.channel ? "curve" : ( ANIMATIONCLIPSPACE_ROLE == m_info.space ? "role" : "bone" );
    if ( !SetText( trackNode, targetMember, entry.target ) ||
         !SetText( trackNode, "channel", CORE::CString( ToString( entry.channel ) ) ) )
        return false;
    if ( entry.chainSample >= 0 && !SetNumber( trackNode, "sample", CORE::CVariant( entry.chainSample ) ) )
        return false;

    if ( ANIMATIONTRACKCHANNEL_ROTATION == entry.channel )
        return SerializeKeys( trackNode, m_rotationTracks[ entry.trackIndex ] );
    if ( ANIMATIONTRACKCHANNEL_SCALAR != entry.channel )
        return SerializeKeys( trackNode, m_vectorTracks[ entry.trackIndex ] );

    const CScalarTrack& track = m_scalarTracks[ entry.trackIndex ];
    if ( ANIMATIONTRACKENCODING_KEYED_CUBIC != track.GetEncoding() )
        return SerializeKeys( trackNode, static_cast< const CTAnimationValueTrack< Float32 >& >( track ) );

    const CScalarTrack::TCurve& curve = track.GetCurve();
    if ( !SetText( trackNode, "encoding", CORE::CString( ToString( track.GetEncoding() ) ) )                ||
         !SetNumber( trackNode, "preWrap", CORE::CVariant( static_cast< UInt32 >( curve.GetPreWrapMode() ) ) ) ||
         !SetNumber( trackNode, "postWrap", CORE::CVariant( static_cast< UInt32 >( curve.GetPostWrapMode() ) ) ) )
        return false;
    CORE::CDataNode* keys = trackNode.AddChild( CORE::CString( "keys" ), GUCEF_DATATYPE_ARRAY );
    if ( GUCEF_NULL == keys )
        return false;
    for ( UInt32 i=0; i<curve.GetKeyCount(); ++i )
    {
        const CScalarTrack::TCurve::SKey key = curve.GetKey( i );
        CORE::CDataNode* keyNode = keys->AddChild( CORE::CString( "key" ), GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL == keyNode                                                                 ||
             !SetNumber( *keyNode, "t", CORE::CVariant( key.time ) )                               ||
             !SetNumber( *keyNode, "v", CORE::CVariant( key.value ) )                              ||
             !SetNumber( *keyNode, "in", CORE::CVariant( key.inTangent ) )                         ||
             !SetNumber( *keyNode, "out", CORE::CVariant( key.outTangent ) )                       ||
             !SetNumber( *keyNode, "mode", CORE::CVariant( static_cast< UInt32 >( key.mode ) ) ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAnimationClip::DeserializeTrack( const CORE::CDataNode& trackNode )
{GUCEF_TRACE;

    TAnimationTrackChannel channel = ANIMATIONTRACKCHANNEL_COUNT;
    TAnimationTrackEncoding encoding = ANIMATIONTRACKENCODING_COUNT;
    if ( !FromString( GetText( trackNode, "channel" ), channel ) || !FromString( GetText( trackNode, "encoding" ), encoding ) )
        return false;
    const CORE::CString target = GetText( trackNode, ANIMATIONTRACKCHANNEL_SCALAR == channel ? "curve" : ( ANIMATIONCLIPSPACE_ROLE == m_info.space ? "role" : "bone" ) );
    const Int32 chainSample = trackNode.GetAttributeValueOrChildValueByName( "sample" ).AsInt32( -1, true );

    // a uniform track without a rate has the frame rate of the clip
    Float32 rate = m_info.frameRate;
    GetFloat( trackNode, "rate", rate );

    if ( ANIMATIONTRACKCHANNEL_ROTATION == channel )
    {
        SKeys< 4 > keys;
        if ( !ReadKeys( trackNode, encoding, keys ) )
            return false;
        GUCEF::vector< MATH::TFloat32Quaternion > values;
        GUCEF::vector< MATH::TFloat32Quaternion > in;
        GUCEF::vector< MATH::TFloat32Quaternion > out;
        ToQuaternions( keys.values, values );
        ToQuaternions( keys.in, in );
        ToQuaternions( keys.out, out );
        const UInt32 count = static_cast< UInt32 >( values.size() );
        CRotationTrack track;
        bool ok = false;
        switch ( encoding )
        {
            case ANIMATIONTRACKENCODING_CONSTANT:     ok = 1 == count && track.SetConstant( values[ 0 ] ); break;
            case ANIMATIONTRACKENCODING_UNIFORM:      ok = count > 0 && track.SetUniform( rate, &values[ 0 ], count ); break;
            case ANIMATIONTRACKENCODING_KEYED_LINEAR: ok = count > 0 && track.SetKeyedLinear( &keys.times[ 0 ], &values[ 0 ], count ); break;
            case ANIMATIONTRACKENCODING_KEYED_STEP:   ok = count > 0 && track.SetKeyedStep( &keys.times[ 0 ], &values[ 0 ], count ); break;
            case ANIMATIONTRACKENCODING_KEYED_CUBIC:  ok = count > 0 && track.SetKeyedCubic( &keys.times[ 0 ], &in[ 0 ], &values[ 0 ], &out[ 0 ], count ); break;
            default: break;
        }
        return ok && AddRotationTrack( target, track, chainSample );
    }

    if ( ANIMATIONTRACKCHANNEL_SCALAR != channel )
    {
        SKeys< 3 > keys;
        if ( !ReadKeys( trackNode, encoding, keys ) )
            return false;
        GUCEF::vector< MATH::TFloat32Vector3D > values;
        GUCEF::vector< MATH::TFloat32Vector3D > in;
        GUCEF::vector< MATH::TFloat32Vector3D > out;
        ToVectors( keys.values, values );
        ToVectors( keys.in, in );
        ToVectors( keys.out, out );
        const UInt32 count = static_cast< UInt32 >( values.size() );
        CVectorTrack track;
        bool ok = false;
        switch ( encoding )
        {
            case ANIMATIONTRACKENCODING_CONSTANT:     ok = 1 == count && track.SetConstant( values[ 0 ] ); break;
            case ANIMATIONTRACKENCODING_UNIFORM:      ok = count > 0 && track.SetUniform( rate, &values[ 0 ], count ); break;
            case ANIMATIONTRACKENCODING_KEYED_LINEAR: ok = count > 0 && track.SetKeyedLinear( &keys.times[ 0 ], &values[ 0 ], count ); break;
            case ANIMATIONTRACKENCODING_KEYED_STEP:   ok = count > 0 && track.SetKeyedStep( &keys.times[ 0 ], &values[ 0 ], count ); break;
            case ANIMATIONTRACKENCODING_KEYED_CUBIC:  ok = count > 0 && track.SetKeyedCubic( &keys.times[ 0 ], &in[ 0 ], &values[ 0 ], &out[ 0 ], count ); break;
            default: break;
        }
        return ok && AddVectorTrack( target, channel, track, chainSample );
    }

    CScalarTrack track;
    if ( ANIMATIONTRACKENCODING_KEYED_CUBIC == encoding )
    {
        const CORE::CDataNode* keys = trackNode.FindChild( "keys" );
        if ( GUCEF_NULL == keys )
            return false;
        const UInt32 preWrap = trackNode.GetAttributeValueOrChildValueByName( "preWrap" ).AsUInt32( MATH::CURVEWRAP_CLAMP, true );
        const UInt32 postWrap = trackNode.GetAttributeValueOrChildValueByName( "postWrap" ).AsUInt32( MATH::CURVEWRAP_CLAMP, true );
        if ( preWrap > MATH::CURVEWRAP_OFFSET_LOOP || postWrap > MATH::CURVEWRAP_OFFSET_LOOP )
            return false;
        CScalarTrack::TCurve curve;
        curve.SetPreWrapMode( static_cast< MATH::TCurveWrapMode >( preWrap ) );
        curve.SetPostWrapMode( static_cast< MATH::TCurveWrapMode >( postWrap ) );
        Float32 previous = -1.0f;
        CORE::CDataNode::const_iterator i = keys->ConstBegin();
        while ( i != keys->ConstEnd() )
        {
            const CORE::CDataNode& keyNode = *(*i);
            Float32 time = 0.0f;
            Float32 value = 0.0f;
            if ( !GetFloat( keyNode, "t", time ) || !GetFloat( keyNode, "v", value ) || !( time > previous ) )
                return false;
            previous = time;
            Float32 in = 0.0f;
            Float32 out = 0.0f;
            GetFloat( keyNode, "in", in );
            GetFloat( keyNode, "out", out );
            const UInt32 defaultMode = MATH::CURVETANGENT_FREE;
            const UInt32 mode = keyNode.GetAttributeValueOrChildValueByName( "mode" ).AsUInt32( defaultMode, true );
            if ( mode > MATH::CURVETANGENT_CLAMPED_AUTO )
                return false;
            const UInt32 index = curve.AddKey( time, value, in, out );
            if ( static_cast< UInt32 >( CScalarTrack::TCurve::INVALID_INDEX ) == index || !curve.SetTangentMode( index, static_cast< MATH::TCurveTangentMode >( mode ) ) )
                return false;
            ++i;
        }
        return track.SetCurve( curve ) && AddScalarTrack( target, track );
    }

    SKeys< 1 > keys;
    if ( !ReadKeys( trackNode, encoding, keys ) )
        return false;
    const UInt32 count = static_cast< UInt32 >( keys.values.size() );
    bool ok = false;
    switch ( encoding )
    {
        case ANIMATIONTRACKENCODING_CONSTANT:     ok = 1 == count && track.SetConstant( keys.values[ 0 ] ); break;
        case ANIMATIONTRACKENCODING_UNIFORM:      ok = count > 0 && track.SetUniform( rate, &keys.values[ 0 ], count ); break;
        case ANIMATIONTRACKENCODING_KEYED_LINEAR: ok = count > 0 && track.SetKeyedLinear( &keys.times[ 0 ], &keys.values[ 0 ], count ); break;
        case ANIMATIONTRACKENCODING_KEYED_STEP:   ok = count > 0 && track.SetKeyedStep( &keys.times[ 0 ], &keys.values[ 0 ], count ); break;
        default: break;
    }
    return ok && AddScalarTrack( target, track );
}

/*-------------------------------------------------------------------------*/

bool
CAnimationClip::Serialize( CORE::CDataNode& domRootNode                        ,
                           const CORE::CDataNodeSerializableSettings& settings ) const
{GUCEF_TRACE;

    if ( !SetText( domRootNode, "format", CORE::CString( FormatName ) ) ||
         !SetNumber( domRootNode, "version", CORE::CVariant( static_cast< UInt32 >( FormatVersion ) ) ) )
        return false;

    CORE::CDataNode* info = domRootNode.AddChild( CORE::CString( "info" ), GUCEF_DATATYPE_OBJECT );
    if ( GUCEF_NULL == info                                                                  ||
         !SetText( *info, "name", m_info.name )                                              ||
         !SetNumber( *info, "duration", CORE::CVariant( m_info.duration ) )                  ||
         !SetNumber( *info, "frameRate", CORE::CVariant( m_info.frameRate ) )                ||
         !SetNumber( *info, "loop", CORE::CVariant( m_info.loop ) )                          ||
         !SetText( *info, "additive", CORE::CString( ToString( m_info.additiveKind ) ) )     ||
         !SetNumber( *info, "referenceTime", CORE::CVariant( m_info.additiveReferenceTime ) ) ||
         !SetText( *info, "referenceClip", m_info.additiveReferenceClip )                    ||
         !SetText( *info, "space", CORE::CString( ToString( m_info.space ) ) )               ||
         !SetText( *info, "profile", m_info.profileId )                                      ||
         !SetText( *info, "skeletonId", m_info.skeletonId )                                  ||
         !SetText( *info, "skeletonHash", CORE::CVariant( m_info.skeletonHash ).AsString() ) ||
         !SetText( *info, "licence", m_info.licence )                                        ||
         !SetText( *info, "source", m_info.source ) )
        return false;
    CORE::CDataNode* tags = info->AddChild( CORE::CString( "tags" ), GUCEF_DATATYPE_ARRAY );
    if ( GUCEF_NULL == tags )
        return false;
    for ( size_t i=0; i<m_info.tags.size(); ++i )
    {
        if ( GUCEF_NULL == tags->AddValueAsChild( m_info.tags[ i ] ) )
            return false;
    }

    CORE::CDataNode* tracks = domRootNode.AddChild( CORE::CString( "tracks" ), GUCEF_DATATYPE_ARRAY );
    if ( GUCEF_NULL == tracks )
        return false;
    for ( size_t i=0; i<m_entries.size(); ++i )
    {
        CORE::CDataNode* trackNode = tracks->AddChild( CORE::CString( "track" ), GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL == trackNode || !SerializeTrack( *trackNode, m_entries[ i ] ) )
            return false;
    }

    if ( !m_rootMotion.IsEmpty() )
    {
        CORE::CDataNode* root = domRootNode.AddChild( CORE::CString( "rootMotion" ), GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL == root || !SetNumber( *root, "rate", CORE::CVariant( m_rootMotion.GetRate() ) ) ||
             !SetNumber( *root, "lockFirstFrame", CORE::CVariant( 0 != ( m_rootMotion.GetFlags() & CRootMotionTrack::ROOTMOTIONFLAG_LOCK_FIRST_FRAME ) ) ) )
            return false;
        CORE::CDataNode* extract = root->AddChild( CORE::CString( "extract" ), GUCEF_DATATYPE_ARRAY );
        if ( GUCEF_NULL == extract )
            return false;
        if ( 0 != ( m_rootMotion.GetFlags() & CRootMotionTrack::ROOTMOTIONFLAG_EXTRACT_XZ ) )
        {
            if ( GUCEF_NULL == extract->AddValueAsChild( CORE::CString( "xz" ) ) || !SetFloats( *root, "xz", m_rootMotion.GetXZ() ) )
                return false;
        }
        if ( 0 != ( m_rootMotion.GetFlags() & CRootMotionTrack::ROOTMOTIONFLAG_EXTRACT_Y ) )
        {
            if ( GUCEF_NULL == extract->AddValueAsChild( CORE::CString( "y" ) ) || !SetFloats( *root, "y", m_rootMotion.GetY() ) )
                return false;
        }
        if ( 0 != ( m_rootMotion.GetFlags() & CRootMotionTrack::ROOTMOTIONFLAG_EXTRACT_YAW ) )
        {
            if ( GUCEF_NULL == extract->AddValueAsChild( CORE::CString( "yaw" ) ) || !SetFloats( *root, "yaw", m_rootMotion.GetYaw() ) )
                return false;
        }
    }

    if ( m_events.GetEventCount() > 0 )
    {
        CORE::CDataNode* events = domRootNode.AddChild( CORE::CString( "events" ), GUCEF_DATATYPE_ARRAY );
        if ( GUCEF_NULL == events )
            return false;
        for ( UInt32 i=0; i<m_events.GetEventCount(); ++i )
        {
            const CAnimationEventTrack::SEvent& event = m_events.GetEvent( i );
            CORE::CDataNode* eventNode = events->AddChild( CORE::CString( "event" ), GUCEF_DATATYPE_OBJECT );
            if ( GUCEF_NULL == eventNode                                              ||
                 !SetNumber( *eventNode, "t", CORE::CVariant( event.time ) )          ||
                 !SetText( *eventNode, "name", m_events.GetEventName( i ) )           ||
                 !SetNumber( *eventNode, "int", CORE::CVariant( event.intValue ) )    ||
                 !SetNumber( *eventNode, "float", CORE::CVariant( event.floatValue ) ) )
                return false;
            if ( event.stringIndex >= 0 && !SetText( *eventNode, "string", m_events.GetEventString( i ) ) )
                return false;
        }
    }

    if ( m_syncMarkers.GetMarkerCount() > 0 )
    {
        CORE::CDataNode* markers = domRootNode.AddChild( CORE::CString( "syncMarkers" ), GUCEF_DATATYPE_ARRAY );
        if ( GUCEF_NULL == markers )
            return false;
        for ( UInt32 i=0; i<m_syncMarkers.GetMarkerCount(); ++i )
        {
            CORE::CDataNode* marker = markers->AddChild( CORE::CString( "marker" ), GUCEF_DATATYPE_OBJECT );
            if ( GUCEF_NULL == marker                                                     ||
                 !SetNumber( *marker, "t", CORE::CVariant( m_syncMarkers.GetMarker( i ).time ) ) ||
                 !SetText( *marker, "name", m_syncMarkers.GetMarkerName( i ) ) )
                return false;
        }
    }

    if ( !m_chains.empty() )
    {
        CORE::CDataNode* chains = domRootNode.AddChild( CORE::CString( "chains" ), GUCEF_DATATYPE_ARRAY );
        if ( GUCEF_NULL == chains )
            return false;
        for ( size_t i=0; i<m_chains.size(); ++i )
        {
            CORE::CDataNode* chain = chains->AddChild( CORE::CString( "chain" ), GUCEF_DATATYPE_OBJECT );
            if ( GUCEF_NULL == chain || !SetText( *chain, "role", m_chains[ i ].role ) || !SetFloats( *chain, "arcFractions", m_chains[ i ].arcFractions ) )
                return false;
        }
    }

    if ( !m_opaqueChunks.empty() )
    {
        CORE::CDataNode* chunks = domRootNode.AddChild( CORE::CString( "binaryChunks" ), GUCEF_DATATYPE_ARRAY );
        if ( GUCEF_NULL == chunks )
            return false;
        for ( size_t i=0; i<m_opaqueChunks.size(); ++i )
        {
            const SOpaqueChunk& opaque = m_opaqueChunks[ i ];
            CORE::CDataNode* chunk = chunks->AddChild( CORE::CString( "chunk" ), GUCEF_DATATYPE_OBJECT );
            const CORE::CString encoded = opaque.data.GetDataSize() > 0 ? CORE::Base64Encode( opaque.data.GetConstBufferPtr(), opaque.data.GetDataSize() ) : CORE::CString();
            if ( GUCEF_NULL == chunk                                               ||
                 !SetNumber( *chunk, "fourCC", CORE::CVariant( opaque.fourCC ) )   ||
                 !SetNumber( *chunk, "flags", CORE::CVariant( opaque.flags ) )     ||
                 !SetNumber( *chunk, "size", CORE::CVariant( opaque.data.GetDataSize() ) ) ||
                 !SetText( *chunk, "data", encoded ) )
                return false;
        }
    }

    if ( HasExtras() && GUCEF_NULL == domRootNode.AddChild( m_extras ) )
        return false;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAnimationClip::Deserialize( const CORE::CDataNode& domRootNode                  ,
                             const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    const CORE::CString format = GetText( domRootNode, "format" );
    const UInt32 version = domRootNode.GetAttributeValueOrChildValueByName( "version" ).AsUInt32( 0, true );
    if ( format != CORE::CString( FormatName ) || version < 1 || version > FormatVersion )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "AnimationClip: Not a clip of a known version, format \"" << format << "\" version " << version );
        return false;
    }
    const CORE::CDataNode* info = domRootNode.FindChild( "info" );
    if ( GUCEF_NULL == info )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "AnimationClip: The clip has no info member" );
        return false;
    }

    CAnimationClip clip;
    CAnimationClipInfo& target = clip.m_info;
    target.name = GetText( *info, "name" );
    if ( !GetFloat( *info, "duration", target.duration ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "AnimationClip: Clip \"" << target.name << "\" has no valid duration" );
        return false;
    }
    GetFloat( *info, "frameRate", target.frameRate );
    target.loop = info->GetAttributeValueOrChildValueByName( "loop" ).AsBool( false, true );
    const CORE::CString additive = GetText( *info, "additive" );
    const CORE::CString space = GetText( *info, "space" );
    if ( ( !additive.IsNULLOrEmpty() && !FromString( additive, target.additiveKind ) ) ||
         ( !space.IsNULLOrEmpty() && !FromString( space, target.space ) ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "AnimationClip: Clip \"" << target.name << "\" has an unknown additive kind or space" );
        return false;
    }
    GetFloat( *info, "referenceTime", target.additiveReferenceTime );
    target.additiveReferenceClip = GetText( *info, "referenceClip" );
    target.profileId = GetText( *info, "profile" );
    target.skeletonId = GetText( *info, "skeletonId" );
    target.skeletonHash = info->GetAttributeValueOrChildValueByName( "skeletonHash" ).AsUInt64( 0, true );
    target.licence = GetText( *info, "licence" );
    target.source = GetText( *info, "source" );
    const CORE::CDataNode* tags = info->FindChild( "tags" );
    if ( GUCEF_NULL != tags )
    {
        CORE::CDataNode::const_iterator i = tags->ConstBegin();
        while ( i != tags->ConstEnd() )
        {
            target.tags.push_back( (*i)->GetValue().AsString( CORE::CString::Empty, true ) );
            ++i;
        }
    }

    const CORE::CDataNode* tracks = domRootNode.FindChild( "tracks" );
    if ( GUCEF_NULL != tracks )
    {
        UInt32 index = 0;
        CORE::CDataNode::const_iterator i = tracks->ConstBegin();
        while ( i != tracks->ConstEnd() )
        {
            if ( !clip.DeserializeTrack( *(*i) ) )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "AnimationClip: Clip \"" << target.name << "\" has an invalid or repeated track at index " << index );
                return false;
            }
            ++index;
            ++i;
        }
    }

    const CORE::CDataNode* root = domRootNode.FindChild( "rootMotion" );
    if ( GUCEF_NULL != root )
    {
        UInt32 flags = 0;
        const CORE::CDataNode* extract = root->FindChild( "extract" );
        if ( GUCEF_NULL != extract )
        {
            CORE::CDataNode::const_iterator i = extract->ConstBegin();
            while ( i != extract->ConstEnd() )
            {
                const CORE::CString part = (*i)->GetValue().AsString( CORE::CString::Empty, true );
                if ( part == CORE::CString( "xz" ) )
                    flags |= CRootMotionTrack::ROOTMOTIONFLAG_EXTRACT_XZ;
                else
                if ( part == CORE::CString( "y" ) )
                    flags |= CRootMotionTrack::ROOTMOTIONFLAG_EXTRACT_Y;
                else
                if ( part == CORE::CString( "yaw" ) )
                    flags |= CRootMotionTrack::ROOTMOTIONFLAG_EXTRACT_YAW;
                ++i;
            }
        }
        if ( root->GetAttributeValueOrChildValueByName( "lockFirstFrame" ).AsBool( false, true ) )
            flags |= CRootMotionTrack::ROOTMOTIONFLAG_LOCK_FIRST_FRAME;

        TFloat32Vector xz;
        TFloat32Vector y;
        TFloat32Vector yaw;
        Float32 rate = target.frameRate;
        GetFloat( *root, "rate", rate );
        bool ok = true;
        size_t count = 0;
        if ( 0 != ( flags & CRootMotionTrack::ROOTMOTIONFLAG_EXTRACT_XZ ) )
        {
            ok = GetFloats( *root, "xz", xz ) && !xz.empty() && 0 == xz.size() % 2;
            count = xz.size() / 2;
        }
        if ( ok && 0 != ( flags & CRootMotionTrack::ROOTMOTIONFLAG_EXTRACT_Y ) )
        {
            ok = GetFloats( *root, "y", y ) && !y.empty() && ( 0 == count || count == y.size() );
            count = y.size();
        }
        if ( ok && 0 != ( flags & CRootMotionTrack::ROOTMOTIONFLAG_EXTRACT_YAW ) )
        {
            ok = GetFloats( *root, "yaw", yaw ) && !yaw.empty() && ( 0 == count || count == yaw.size() );
            count = yaw.size();
        }
        if ( !ok || !clip.m_rootMotion.Set( rate, static_cast< UInt32 >( count ), Data( xz ), Data( y ), Data( yaw ), flags ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "AnimationClip: Clip \"" << target.name << "\" has invalid root motion" );
            return false;
        }
    }

    const CORE::CDataNode* events = domRootNode.FindChild( "events" );
    if ( GUCEF_NULL != events )
    {
        CORE::CDataNode::const_iterator i = events->ConstBegin();
        while ( i != events->ConstEnd() )
        {
            const CORE::CDataNode& eventNode = *(*i);
            Float32 time = 0.0f;
            Float32 floatValue = 0.0f;
            GetFloat( eventNode, "float", floatValue );
            if ( !GetFloat( eventNode, "t", time ) ||
                 !clip.m_events.AddEvent( time, GetText( eventNode, "name" ), eventNode.GetAttributeValueOrChildValueByName( "int" ).AsInt32( 0, true ), floatValue, GetText( eventNode, "string" ) ) )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "AnimationClip: Clip \"" << target.name << "\" has an invalid event" );
                return false;
            }
            ++i;
        }
    }

    const CORE::CDataNode* markers = domRootNode.FindChild( "syncMarkers" );
    if ( GUCEF_NULL != markers )
    {
        CORE::CDataNode::const_iterator i = markers->ConstBegin();
        while ( i != markers->ConstEnd() )
        {
            Float32 time = 0.0f;
            if ( !GetFloat( *(*i), "t", time ) || !clip.m_syncMarkers.AddMarker( time, GetText( *(*i), "name" ) ) )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "AnimationClip: Clip \"" << target.name << "\" has an invalid sync marker" );
                return false;
            }
            ++i;
        }
    }

    const CORE::CDataNode* chains = domRootNode.FindChild( "chains" );
    if ( GUCEF_NULL != chains )
    {
        CORE::CDataNode::const_iterator i = chains->ConstBegin();
        while ( i != chains->ConstEnd() )
        {
            TFloat32Vector fractions;
            if ( !GetFloats( *(*i), "arcFractions", fractions ) || !clip.AddChain( GetText( *(*i), "role" ), Data( fractions ), static_cast< UInt32 >( fractions.size() ) ) )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "AnimationClip: Clip \"" << target.name << "\" has an invalid chain" );
                return false;
            }
            ++i;
        }
    }

    const CORE::CDataNode* chunks = domRootNode.FindChild( "binaryChunks" );
    if ( GUCEF_NULL != chunks )
    {
        CORE::CDataNode::const_iterator i = chunks->ConstBegin();
        while ( i != chunks->ConstEnd() )
        {
            const CORE::CDataNode& chunk = *(*i);
            const UInt32 fourCC = chunk.GetAttributeValueOrChildValueByName( "fourCC" ).AsUInt32( 0, true );
            const UInt32 flags = chunk.GetAttributeValueOrChildValueByName( "flags" ).AsUInt32( 0, true );
            const UInt32 size = chunk.GetAttributeValueOrChildValueByName( "size" ).AsUInt32( 0, true );
            const CORE::CString encoded = GetText( chunk, "data" );
            // base64 expands by a third, so a size above the length of the text is not believable
            const UInt32 encodedBytes = encoded.ByteSize() > 0 ? encoded.ByteSize() - 1 : 0;
            CORE::CDynamicBuffer decoded;
            UInt32 used = 0;
            if ( size > encodedBytes || ( size > 0 && ( !decoded.SetBufferSize( encodedBytes ) ||
                 !CORE::Base64Decode( encoded, decoded.GetBufferPtr(), encodedBytes, used ) || used != size ) ) )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "AnimationClip: Clip \"" << target.name << "\" has an invalid binary chunk" );
                return false;
            }
            clip.AddOpaqueChunk( fourCC, flags, size > 0 ? decoded.GetConstBufferPtr() : GUCEF_NULL, size );
            ++i;
        }
    }

    const CORE::CDataNode* extras = domRootNode.FindChild( "extras" );
    if ( GUCEF_NULL != extras )
        clip.m_extras = *extras;

    CORE::CString reason;
    if ( !clip.Validate( &reason ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "AnimationClip: Clip \"" << target.name << "\" is invalid: " << reason );
        return false;
    }
    *this = clip;
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CAnimationClip::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CAnimationClip( *this );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CAnimationClip::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ANIMATION::CAnimationClip";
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
