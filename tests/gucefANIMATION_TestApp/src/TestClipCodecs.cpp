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

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#ifndef GUCEF_CORE_CTFACTORY_H
#include "CTFactory.h"
#define GUCEF_CORE_CTFACTORY_H
#endif /* GUCEF_CORE_CTFACTORY_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_VFS_CVFSBLOCKCACHE_H
#include "gucefVFS_CVfsBlockCache.h"
#define GUCEF_VFS_CVFSBLOCKCACHE_H
#endif /* GUCEF_VFS_CVFSBLOCKCACHE_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_ANIMATION_H
#include "gucefANIMATION.h"
#define GUCEF_ANIMATION_H
#endif /* GUCEF_ANIMATION_H ? */

#include "TestAnimationSupport.h"

#include "TestClipCodecs.h"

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

typedef MATH::TFloat32Quaternion TQuat;
typedef MATH::TFloat32Vector3D TVec;

static const Float32 Pi = 3.14159265358979323846f;

/*-------------------------------------------------------------------------*/

/** Deterministic values in [ -1, 1 ] */
static Float32
Random( UInt32& state )
{
    state = state * 1664525U + 1013904223U;
    return static_cast< Float32 >( ( state >> 8 ) & 0xFFFFU ) / 32767.5f - 1.0f;
}

/*-------------------------------------------------------------------------*/

static TQuat
RandomRotation( UInt32& state )
{
    for ( ;; )
    {
        const Float32 x = Random( state );
        const Float32 y = Random( state );
        const Float32 z = Random( state );
        const Float32 w = Random( state );
        const TQuat q = TQuat::FromXYZW( x, y, z, w );
        if ( q.Dot( q ) > 0.01f )
            return q.Normalized();
    }
}

/*-------------------------------------------------------------------------*/

static Float32
Larger( Float32 a, Float32 b )
{
    return a > b ? a : b;
}

/*-------------------------------------------------------------------------*/

static Float32
AngleBetween( const TQuat& a, const TQuat& b )
{
    // through the difference of the components: accurate for small angles, unlike the arc cosine of the dot product
    const TQuat c = a.Dot( b ) < 0.0f ? -b : b;
    const Float32 x = a.x - c.x;
    const Float32 y = a.y - c.y;
    const Float32 z = a.z - c.z;
    const Float32 w = a.w - c.w;
    return 2.0f * sqrtf( x*x + y*y + z*z + w*w );
}

/*-------------------------------------------------------------------------*/

static bool
Differ( CORE::CString& difference, const CORE::CString& what )
{
    difference = what;
    return false;
}

/*-------------------------------------------------------------------------*/

static bool
SameValue( const TQuat& a, const TQuat& b, Float32 angleTolerance, Float32 )
{
    return 0.0f == angleTolerance ? a == b : AngleBetween( a, b ) <= angleTolerance;
}

static bool
SameValue( const TVec& a, const TVec& b, Float32, Float32 vectorTolerance )
{
    return fabsf( a.x - b.x ) <= vectorTolerance && fabsf( a.y - b.y ) <= vectorTolerance && fabsf( a.z - b.z ) <= vectorTolerance;
}

static bool
SameValue( Float32 a, Float32 b, Float32, Float32 )
{
    return a == b;
}

/*-------------------------------------------------------------------------*/

template < typename T >
static bool
SameKeys( const CTAnimationValueTrack< T >& a, const CTAnimationValueTrack< T >& b, Float32 angleTolerance, Float32 vectorTolerance )
{
    if ( a.GetEncoding() != b.GetEncoding() || a.GetKeyCount() != b.GetKeyCount() || a.GetFrameRate() != b.GetFrameRate() ||
         ( GUCEF_NULL == a.GetTimes() ) != ( GUCEF_NULL == b.GetTimes() ) )
        return false;
    for ( UInt32 i=0; i<a.GetKeyCount(); ++i )
    {
        if ( GUCEF_NULL != a.GetTimes() && a.GetTimes()[ i ] != b.GetTimes()[ i ] )
            return false;
        if ( !SameValue( a.GetValues()[ i ], b.GetValues()[ i ], angleTolerance, vectorTolerance ) )
            return false;
        if ( ANIMATIONTRACKENCODING_KEYED_CUBIC == a.GetEncoding() &&
             ( !SameValue( a.GetInTangents()[ i ], b.GetInTangents()[ i ], 0.0f, 0.0f ) || !SameValue( a.GetOutTangents()[ i ], b.GetOutTangents()[ i ], 0.0f, 0.0f ) ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

static bool
SameScalarTracks( const CScalarTrack& a, const CScalarTrack& b )
{
    if ( a.GetEncoding() != b.GetEncoding() || a.GetKeyCount() != b.GetKeyCount() )
        return false;
    if ( ANIMATIONTRACKENCODING_KEYED_CUBIC != a.GetEncoding() )
        return SameKeys( static_cast< const CTAnimationValueTrack< Float32 >& >( a ), static_cast< const CTAnimationValueTrack< Float32 >& >( b ), 0.0f, 0.0f );
    if ( a.GetCurve().GetPreWrapMode() != b.GetCurve().GetPreWrapMode() || a.GetCurve().GetPostWrapMode() != b.GetCurve().GetPostWrapMode() )
        return false;
    for ( UInt32 i=0; i<a.GetKeyCount(); ++i )
    {
        const CScalarTrack::TCurve::SKey x = a.GetCurve().GetKey( i );
        const CScalarTrack::TCurve::SKey y = b.GetCurve().GetKey( i );
        if ( x.time != y.time || x.value != y.value || x.inTangent != y.inTangent || x.outTangent != y.outTangent || x.mode != y.mode )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

static CORE::CString
Attribute( const CORE::CDataNode& node, const char* child, const char* name )
{
    const CORE::CDataNode* found = node.FindChild( child );
    return GUCEF_NULL == found ? CORE::CString() : found->GetAttributeValueOrChildValueByName( name ).AsString( CORE::CString::Empty, true );
}

/*-------------------------------------------------------------------------*/

static bool
WriteBinary( const CGucAnimBinaryCodec& codec, const CAnimationClip& clip, CORE::CDynamicBuffer& file )
{
    CORE::CString reason;
    const bool ok = codec.WriteClipToBuffer( clip, file, reason );
    if ( !ok )
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Test: writing failed: " << reason );
    return ok;
}

/*-------------------------------------------------------------------------*/

/** Reads a copy of exactly 'size' bytes, so that a sanitizer sees any read past the end */
static bool
ReadBinary( const UInt8* data, UInt32 size, CAnimationClip& clip, CORE::CString& reason )
{
    UInt8* copy = new UInt8[ size > 0 ? size : 1 ];
    if ( size > 0 )
        memcpy( copy, data, size );
    const bool ok = CGucAnimBinaryCodec().ReadClipFromMemory( copy, size, clip, reason );
    delete[] copy;
    return ok;
}

/*-------------------------------------------------------------------------*/

static UInt32
Get32( const UInt8* data )
{
    return static_cast< UInt32 >( data[ 0 ] ) | ( static_cast< UInt32 >( data[ 1 ] ) << 8 ) |
           ( static_cast< UInt32 >( data[ 2 ] ) << 16 ) | ( static_cast< UInt32 >( data[ 3 ] ) << 24 );
}

static void
Put32( UInt8* data, UInt32 value )
{
    for ( UInt32 i=0; i<4; ++i )
        data[ i ] = static_cast< UInt8 >( ( value >> ( 8*i ) ) & 0xFF );
}

/*-------------------------------------------------------------------------*/

/** The offset of the table entry of the chunk with this code, 0 when absent */
static UInt32
FindEntry( const UInt8* file, const char* fourCC )
{
    const UInt32 count = Get32( file + 16 );
    for ( UInt32 i=0; i<count; ++i )
    {
        const UInt32 entry = 32 + 24*i;
        if ( 0 == memcmp( file + entry, fourCC, 4 ) )
            return entry;
    }
    return 0;
}

/*-------------------------------------------------------------------------*/

/** Makes the CRCs of the chunks that lie inside the file and then the header CRC right again after a patch */
static void
FixCrcs( UInt8* file, UInt32 size, bool chunks )
{
    UInt32 count = Get32( file + 16 );
    if ( count > ( size - 32 ) / 24 )
        count = ( size - 32 ) / 24;
    for ( UInt32 i=0; chunks && i<count; ++i )
    {
        UInt8* entry = file + 32 + 24*i;
        const UInt32 offset = Get32( entry + 8 );
        const UInt32 length = Get32( entry + 16 );
        if ( offset <= size && length <= size - offset )
            Put32( entry + 20, VFS::CVfsBlockCache::Checksum( file + offset, length ) );
    }
    Put32( file + 20, 0 );
    Put32( file + 20, VFS::CVfsBlockCache::Checksum( file, 32 + 24*count ) );
}

/*-------------------------------------------------------------------------*/

/** True when the patched file is refused with a reason and the clip stays untouched */
static bool
Refused( const CORE::CDynamicBuffer& patched )
{
    CAnimationClip clip;
    clip.GetInfo().name = "untouched";
    CORE::CString reason;
    const bool read = ReadBinary( static_cast< const UInt8* >( patched.GetConstBufferPtr() ), patched.GetDataSize(), clip, reason );
    if ( !read )
        GUCEF_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "Test: refused as expected: " << reason );
    return !read && !reason.IsNULLOrEmpty() && clip.GetInfo().name == CORE::CString( "untouched" ) && 0 == clip.GetTrackCount();
}

/*-------------------------------------------------------------------------*/

/** A copy of the file with 4 bytes at 'position' (relative to a chunk when 'chunk' is given) replaced and the CRCs fixed */
static CORE::CDynamicBuffer
Patched( const CORE::CDynamicBuffer& file, const char* chunk, UInt32 position, UInt32 value )
{
    CORE::CDynamicBuffer copy;
    copy.CopyFrom( file.GetDataSize(), file.GetConstBufferPtr() );
    UInt8* bytes = static_cast< UInt8* >( copy.GetBufferPtr() );
    if ( GUCEF_NULL != chunk )
        position += Get32( bytes + FindEntry( bytes, chunk ) + 8 );
    Put32( bytes + position, value );
    FixCrcs( bytes, copy.GetDataSize(), true );
    return copy;
}

/*-------------------------------------------------------------------------*/

/** A codec as a plugin would add it */
class CTestSkeletonCodec : public CIAnimationCodec
{
    public:

    virtual CORE::CString GetType( void ) const GUCEF_VIRTUAL_OVERRIDE { return "test-skeleton"; }

    virtual bool CanHandle( TAnimationDefinitionKind kind ) const GUCEF_VIRTUAL_OVERRIDE { return ANIMATIONDEFINITIONKIND_SKELETON == kind; }

    virtual bool CanRead( const void* header, UInt32 headerSize ) const GUCEF_VIRTUAL_OVERRIDE
    {
        return headerSize >= 4 && 0 == memcmp( header, "TSKL", 4 );
    }
};

typedef CORE::CTFactory< CIAnimationCodec, CTestSkeletonCodec, MT::CMutex > TTestSkeletonCodecFactory;

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
BuildFullClip( CAnimationClip& clip )
{GUCEF_TRACE;

    clip.Clear();
    UInt32 state = 31;
    CAnimationClipInfo& info = clip.GetInfo();
    info.name = "run forward \xC3\xA9t\xC3\xA9";
    info.duration = 2.0f;
    info.frameRate = 30.0f;
    info.loop = true;
    info.additiveKind = ANIMATIONADDITIVEKIND_REFERENCE_FRAME;
    info.additiveReferenceTime = 1.0f / 3.0f;
    info.additiveReferenceClip = "humanoid/idle";
    info.space = ANIMATIONCLIPSPACE_ROLE;
    info.profileId = "humanoid";
    info.skeletonId = "models/hero.glb";
    info.skeletonHash = ( static_cast< UInt64 >( 0xFEDCBA98U ) << 32 ) | 0x76543210U;
    info.tags.push_back( "humanoid/locomotion/run" );
    info.tags.push_back( "humanoid/combat" );
    info.licence = "store:XYZ/123";
    info.source = "packs/locomotion/run_forward.fbx#Take 001";

    const UInt32 frames = 61;
    GUCEF::vector< TQuat > rotations( frames );
    GUCEF::vector< TVec > vectors( frames );
    GUCEF::vector< Float32 > scalars( frames );
    GUCEF::vector< Float32 > xz( 2*frames );
    GUCEF::vector< Float32 > y( frames );
    GUCEF::vector< Float32 > yaw( frames );
    for ( UInt32 i=0; i<frames; ++i )
    {
        rotations[ i ] = RandomRotation( state );
        const Float32 a = Random( state );
        const Float32 b = Random( state );
        const Float32 c = Random( state );
        vectors[ i ] = TVec( 4.0f * a, 100.0f + b, 0.001f * c );
        scalars[ i ] = Random( state );
        xz[ 2*i ] = Random( state );
        xz[ 2*i+1 ] = 0.1f * i;
        y[ i ] = Random( state );
        yaw[ i ] = Random( state ) * 10.0f;
    }
    const Float32 times[ 4 ] = { 0.0f, 0.1f, 1.0f / 3.0f * 2.0f, 1.987654f };
    const TQuat keys[ 4 ] = { rotations[ 1 ], rotations[ 2 ], rotations[ 3 ], rotations[ 4 ] };
    const TQuat tangents[ 4 ] = { TQuat::FromXYZW( 0.1f, 0.2f, 0.3f, 0.4f ), TQuat::FromXYZW( 0.0f, 0.0f, 0.0f, 0.0f ),
                                  TQuat::FromXYZW( -3.5f, 1.0f / 7.0f, 0.0f, 2.0f ), TQuat::FromXYZW( 1.0f, 1.0f, 1.0f, 1.0f ) };

    CRotationTrack rotation;
    CVectorTrack vector;
    CScalarTrack scalar;
    bool ok = rotation.SetUniform( 30.0f, &rotations[ 0 ], frames ) && clip.AddRotationTrack( "Hips", rotation );
    ok = ok && vector.SetKeyedCubic( times, &vectors[ 0 ], &vectors[ 4 ], &vectors[ 8 ], 4 ) && clip.AddTranslationTrack( "Hips", vector );
    ok = ok && rotation.SetKeyedLinear( times, keys, 4 ) && clip.AddRotationTrack( "Spine", rotation );
    ok = ok && vector.SetKeyedStep( times, &vectors[ 0 ], 4 ) && clip.AddScaleTrack( "Spine", vector );
    ok = ok && rotation.SetConstant( rotations[ 7 ] ) && clip.AddRotationTrack( "Tail", rotation, 0 );
    ok = ok && rotation.SetKeyedCubic( times, tangents, keys, tangents, 4 ) && clip.AddRotationTrack( "Tail", rotation, 1 );
    ok = ok && rotation.SetKeyedStep( times, keys, 4 ) && clip.AddRotationTrack( "Neck", rotation );
    ok = ok && vector.SetUniform( 30.0f, &vectors[ 0 ], frames ) && clip.AddTranslationTrack( "Neck", vector );
    ok = ok && vector.SetConstant( vectors[ 9 ] ) && clip.AddScaleTrack( "Neck", vector );
    ok = ok && vector.SetKeyedLinear( times, &vectors[ 12 ], 4 ) && clip.AddTranslationTrack( "Head", vector );

    ok = ok && scalar.SetUniform( 30.0f, &scalars[ 0 ], frames ) && clip.AddScalarTrack( "blink", scalar );
    CScalarTrack::TCurve curve;
    curve.AddKey( 0.0f, 0.25f );
    curve.AddKey( 0.5f, 1.0f, 0.75f, -2.0f );
    curve.AddKey( 1.5f, 1.0f / 3.0f );
    curve.AddKey( 2.0f, 0.0f );
    curve.SetTangentMode( 2, MATH::CURVETANGENT_CLAMPED_AUTO );
    curve.SetTangentMode( 3, MATH::CURVETANGENT_LINEAR );
    curve.SetPreWrapMode( MATH::CURVEWRAP_LOOP );
    curve.SetPostWrapMode( MATH::CURVEWRAP_PINGPONG );
    ok = ok && scalar.SetCurve( curve ) && clip.AddScalarTrack( "grip", scalar );
    ok = ok && scalar.SetKeyedLinear( times, &scalars[ 0 ], 4 ) && clip.AddScalarTrack( "ik", scalar );
    ok = ok && scalar.SetKeyedStep( times, &scalars[ 4 ], 4 ) && clip.AddScalarTrack( "visible", scalar );
    ok = ok && scalar.SetConstant( 0.1f ) && clip.AddScalarTrack( "one", scalar );

    ok = ok && clip.GetRootMotion().Set( 30.0f, frames, &xz[ 0 ], &y[ 0 ], &yaw[ 0 ], CRootMotionTrack::ROOTMOTIONFLAG_ALL );
    ok = ok && clip.GetEvents().AddEvent( 0.18f, "footstep", 0 );
    ok = ok && clip.GetEvents().AddEvent( 0.55f, "footstep", -7, 2.5f );
    ok = ok && clip.GetEvents().AddEvent( 1.25f, "sound", 3, -0.125f, "cue/\xC3\xBC grunt" );
    ok = ok && clip.GetSyncMarkers().AddMarker( 0.18f, "LeftFootDown" ) && clip.GetSyncMarkers().AddMarker( 0.55f, "RightFootDown" );
    const Float32 fractions[ 2 ] = { 0.25f, 1.0f };
    ok = ok && clip.AddChain( "Tail", fractions, 2 );

    CORE::CDataNode* note = clip.GetExtras().AddChild( CORE::CString( "importer" ), GUCEF_DATATYPE_OBJECT );
    ok = ok && GUCEF_NULL != note && note->SetAttribute( CORE::CString( "tool" ), CORE::CString( "converter 1.2" ) );
    const UInt8 unknown[ 5 ] = { 1, 2, 3, 0, 255 };
    clip.AddOpaqueChunk( CAnimationChunkWriter::MakeFourCC( "XTRA" ), 0, unknown, 5 );
    return ok && clip.Validate();
}

/*-------------------------------------------------------------------------*/

bool
SameClips( const CAnimationClip& a      ,
           const CAnimationClip& b      ,
           Float32 angleTolerance       ,
           Float32 vectorTolerance      ,
           CORE::CString& difference    )
{GUCEF_TRACE;

    const CAnimationClipInfo& x = a.GetInfo();
    const CAnimationClipInfo& y = b.GetInfo();
    if ( !( x.name == y.name ) )
        return Differ( difference, "name" );
    if ( x.duration != y.duration || x.frameRate != y.frameRate || x.loop != y.loop )
        return Differ( difference, "duration, frame rate or loop" );
    if ( x.additiveKind != y.additiveKind || x.additiveReferenceTime != y.additiveReferenceTime || !( x.additiveReferenceClip == y.additiveReferenceClip ) )
        return Differ( difference, "additive" );
    if ( x.space != y.space || !( x.profileId == y.profileId ) || !( x.skeletonId == y.skeletonId ) || x.skeletonHash != y.skeletonHash )
        return Differ( difference, "space, profile or skeleton" );
    if ( !( x.licence == y.licence ) || !( x.source == y.source ) || x.tags.size() != y.tags.size() )
        return Differ( difference, "provenance or tag count" );
    for ( size_t i=0; i<x.tags.size(); ++i )
    {
        if ( !( x.tags[ i ] == y.tags[ i ] ) )
            return Differ( difference, "tag" );
    }

    if ( a.GetTrackCount() != b.GetTrackCount() )
        return Differ( difference, "track count" );
    for ( UInt32 i=0; i<a.GetTrackCount(); ++i )
    {
        const CAnimationClip::STrackEntry& s = a.GetTrackEntry( i );
        const CAnimationClip::STrackEntry& t = b.GetTrackEntry( i );
        if ( !( s.target == t.target ) || s.chainSample != t.chainSample || s.channel != t.channel )
            return Differ( difference, CORE::CString( "directory entry of " ) + s.target );
        bool same = false;
        if ( ANIMATIONTRACKCHANNEL_ROTATION == s.channel )
            same = SameKeys( *a.GetRotationTrack( i ), *b.GetRotationTrack( i ), angleTolerance, vectorTolerance );
        else
        if ( ANIMATIONTRACKCHANNEL_SCALAR == s.channel )
            same = SameScalarTracks( *a.GetScalarTrack( i ), *b.GetScalarTrack( i ) );
        else
            same = SameKeys( *a.GetVectorTrack( i ), *b.GetVectorTrack( i ), angleTolerance, vectorTolerance );
        if ( !same )
            return Differ( difference, CORE::CString( "keys of " ) + s.target + " " + ToString( s.channel ) );
    }

    const CRootMotionTrack& r = a.GetRootMotion();
    const CRootMotionTrack& q = b.GetRootMotion();
    if ( r.GetFlags() != q.GetFlags() || r.GetRate() != q.GetRate() || r.GetSampleCount() != q.GetSampleCount() ||
         r.GetXZ() != q.GetXZ() || r.GetY() != q.GetY() || r.GetYaw() != q.GetYaw() )
        return Differ( difference, "root motion" );

    if ( a.GetEvents().GetEventCount() != b.GetEvents().GetEventCount() )
        return Differ( difference, "event count" );
    for ( UInt32 i=0; i<a.GetEvents().GetEventCount(); ++i )
    {
        const CAnimationEventTrack::SEvent& e = a.GetEvents().GetEvent( i );
        const CAnimationEventTrack::SEvent& f = b.GetEvents().GetEvent( i );
        if ( e.time != f.time || e.id != f.id || e.intValue != f.intValue || e.floatValue != f.floatValue ||
             !( a.GetEvents().GetEventString( i ) == b.GetEvents().GetEventString( i ) ) )
            return Differ( difference, "event" );
    }
    if ( a.GetSyncMarkers().GetMarkerCount() != b.GetSyncMarkers().GetMarkerCount() )
        return Differ( difference, "marker count" );
    for ( UInt32 i=0; i<a.GetSyncMarkers().GetMarkerCount(); ++i )
    {
        if ( a.GetSyncMarkers().GetMarker( i ).time != b.GetSyncMarkers().GetMarker( i ).time ||
             a.GetSyncMarkers().GetMarker( i ).id != b.GetSyncMarkers().GetMarker( i ).id )
            return Differ( difference, "marker" );
    }
    if ( a.GetChainCount() != b.GetChainCount() )
        return Differ( difference, "chain count" );
    for ( UInt32 i=0; i<a.GetChainCount(); ++i )
    {
        if ( !( a.GetChain( i ).role == b.GetChain( i ).role ) || a.GetChain( i ).arcFractions != b.GetChain( i ).arcFractions )
            return Differ( difference, "chain" );
    }
    if ( a.HasExtras() != b.HasExtras() || !( Attribute( a.GetExtras(), "importer", "tool" ) == Attribute( b.GetExtras(), "importer", "tool" ) ) )
        return Differ( difference, "extras" );
    if ( a.GetOpaqueChunkCount() != b.GetOpaqueChunkCount() )
        return Differ( difference, "unknown chunk count" );
    for ( UInt32 i=0; i<a.GetOpaqueChunkCount(); ++i )
    {
        const CAnimationClip::SOpaqueChunk& c = a.GetOpaqueChunk( i );
        const CAnimationClip::SOpaqueChunk& d = b.GetOpaqueChunk( i );
        if ( c.fourCC != d.fourCC || c.flags != d.flags || c.data.GetDataSize() != d.data.GetDataSize() ||
             ( c.data.GetDataSize() > 0 && 0 != memcmp( c.data.GetConstBufferPtr(), d.data.GetConstBufferPtr(), c.data.GetDataSize() ) ) )
            return Differ( difference, "unknown chunk" );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

static void
PerformJsonClipTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "ClipCodecs: JSON round trip of every field, directly and through the codec" )
    try
    {
        ASSERT_TRUE( LoadJsonCodecForTests() );
        CAnimationClip clip;
        ASSERT_TRUE( BuildFullClip( clip ) );
        CORE::CString difference;

        CORE::CDataNodeSerializableSettings settings;
        CORE::CDataNode tree( CORE::CString( "clip" ), GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( clip.Serialize( tree, settings ) );
        CAnimationClip direct;
        ASSERT_TRUE( direct.Deserialize( tree, settings ) );
        const bool sameDirect = SameClips( clip, direct, 0.0f, 0.0f, difference );
        if ( !sameDirect )
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Test: DataNode round trip differs: " << difference );
        ASSERT_TRUE( sameDirect );

        CAnimationJsonCodec codec;
        CORE::CDynamicBuffer text;
        {
            CORE::CDynamicBufferAccess access( &text, false );
            ASSERT_TRUE( codec.WriteClip( clip, access ) );
        }
        ASSERT_TRUE( CAnimationJsonCodec::IsDocumentOfFormat( text.GetConstBufferPtr(), text.GetDataSize(), CAnimationClip::FormatName ) );
        CAnimationClip parsed;
        {
            CORE::CDynamicBufferAccess access( text );
            ASSERT_TRUE( codec.ReadClip( access, parsed ) );
        }
        const bool same = SameClips( clip, parsed, 0.0f, 0.0f, difference );
        if ( !same )
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Test: JSON round trip differs: " << difference );
        ASSERT_TRUE( same );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ClipCodecs: An abbreviated JSON clip reads, invalid JSON clips are refused" )
    try
    {
        ASSERT_TRUE( LoadJsonCodecForTests() );
        const CORE::CString text =
            "{ \"format\": \"gucanim\", \"version\": 1,"
            "  \"info\": { \"name\": \"run_forward\", \"duration\": 0.7333, \"frameRate\": 30, \"loop\": true,"
            "             \"space\": \"role\", \"profile\": \"humanoid\", \"tags\": [ \"humanoid/locomotion/run\" ],"
            "             \"licence\": \"store:XYZ/123\", \"source\": \"packs/locomotion/run_forward.fbx#Take 001\" },"
            "  \"tracks\": ["
            "    { \"role\": \"LeftUpperLeg\", \"channel\": \"rotation\", \"encoding\": \"uniform\","
            "      \"values\": [ 0.0, 0.0, 0.0, 1.0, 0.012, 0.0, 0.0, 0.9999 ] },"
            "    { \"role\": \"Hips\", \"channel\": \"translation\", \"encoding\": \"keyed-cubic\","
            "      \"keys\": [ { \"t\": 0.0, \"v\": [ 0.0, 0.98, 0.0 ], \"in\": [ 0, 0, 0 ], \"out\": [ 0, 0, 0 ] } ] }"
            "  ],"
            "  \"rootMotion\": { \"extract\": [ \"xz\", \"yaw\" ], \"rate\": 30, \"xz\": [ 0.0, 0.0, 0.0, 0.11 ], \"yaw\": [ 0.0, 0.0 ] },"
            "  \"events\": [ { \"t\": 0.18, \"name\": \"footstep\", \"int\": 0 }, { \"t\": 0.55, \"name\": \"footstep\", \"int\": 1 } ],"
            "  \"syncMarkers\": [ { \"t\": 0.18, \"name\": \"LeftFootDown\" }, { \"t\": 0.55, \"name\": \"RightFootDown\" } ]"
            "}";
        CORE::CDynamicBuffer buffer;
        buffer.CopyFrom( text.ByteSize() - 1, text.C_String() );
        CAnimationClip clip;
        {
            CORE::CDynamicBufferAccess access( buffer );
            ASSERT_TRUE( CAnimationJsonCodec().ReadClip( access, clip ) );
        }
        ASSERT_TRUE( clip.GetInfo().loop && ANIMATIONCLIPSPACE_ROLE == clip.GetInfo().space && 1 == clip.GetInfo().tags.size() );
        ASSERT_TRUE( 2 == clip.GetTrackCount() && 2 == clip.GetEvents().GetEventCount() && 2 == clip.GetSyncMarkers().GetMarkerCount() );
        const Int32 leg = clip.FindTrack( "LeftUpperLeg", ANIMATIONTRACKCHANNEL_ROTATION );
        ASSERT_TRUE( leg >= 0 && 30.0f == clip.GetRotationTrack( leg )->GetFrameRate() && 2 == clip.GetRotationTrack( leg )->GetKeyCount() );
        ASSERT_TRUE( 2 == clip.GetRootMotion().GetSampleCount() && 1 == clip.GetEvents().GetEvent( 1 ).intValue );

        // each of these changes makes the clip invalid
        const char* const changes[][ 2 ] =
        {
            { "\"format\": \"gucanim\"", "\"format\": \"other\"" },
            { "\"version\": 1", "\"version\": 99" },
            { "\"duration\": 0.7333,", "" },
            { "\"duration\": 0.7333", "\"duration\": 0.1" },
            { "\"channel\": \"rotation\"", "\"channel\": \"spin\"" },
            { "\"encoding\": \"uniform\"", "\"encoding\": \"keyed-linear\"" },
            { "0.012, 0.0, 0.0, 0.9999", "0.012, 0.0, 0.0" },
            { "\"v\": [ 0.0, 0.98, 0.0 ]", "\"v\": [ 0.0, \"x\", 0.0 ]" },
            { "\"yaw\": [ 0.0, 0.0 ]", "\"yaw\": [ 0.0 ]" },
            { "\"name\": \"LeftFootDown\"", "\"name\": \"\"" }
        };
        for ( UInt32 i=0; i<sizeof( changes ) / sizeof( changes[ 0 ] ); ++i )
        {
            const CORE::CString changed = text.ReplaceSubstr( changes[ i ][ 0 ], changes[ i ][ 1 ] );
            ASSERT_FALSE( changed == text );
            CORE::CDynamicBuffer data;
            data.CopyFrom( changed.ByteSize() - 1, changed.C_String() );
            CORE::CDynamicBufferAccess access( data );
            CAnimationClip refused;
            const bool read = CAnimationJsonCodec().ReadClip( access, refused );
            if ( read )
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Test: change " << i << " was accepted" );
            ASSERT_FALSE( read );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
PerformBinaryClipTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "ClipCodecs: Binary round trip of every field without quantisation, little endian layout" )
    try
    {
        ASSERT_TRUE( LoadJsonCodecForTests() );
        CAnimationClip clip;
        ASSERT_TRUE( BuildFullClip( clip ) );
        CGucAnimBinaryCodec codec;
        codec.SetPackSampledRotations( false );
        CORE::CDynamicBuffer file;
        ASSERT_TRUE( WriteBinary( codec, clip, file ) );

        // the header layout, least significant byte first on every host
        const UInt8* bytes = static_cast< const UInt8* >( file.GetConstBufferPtr() );
        ASSERT_TRUE( 0 == memcmp( bytes, "GUCANIM\0", 8 ) );
        ASSERT_TRUE( 1 == bytes[ 8 ] && 0 == bytes[ 9 ] && 0 == bytes[ 10 ] && 0 == bytes[ 11 ] );
        ASSERT_TRUE( 7 == Get32( bytes + 12 ) );     // role space, additive, root motion
        ASSERT_TRUE( file.GetDataSize() == Get32( bytes + 24 ) && 0 == Get32( bytes + 28 ) );
        const char* const chunks[] = { "INFO", "STRS", "TDIR", "DATA", "ROOT", "EVNT", "SYNC", "CHAI", "TAGS", "PROV", "META", "XTRA" };
        ASSERT_TRUE( 12 == Get32( bytes + 16 ) );
        for ( UInt32 i=0; i<12; ++i )
        {
            const UInt32 entry = FindEntry( bytes, chunks[ i ] );
            ASSERT_TRUE( 0 != entry && 0 == Get32( bytes + entry + 8 ) % 16 );
            ASSERT_TRUE( ( i < 4 ? 1U : 0U ) == Get32( bytes + entry + 4 ) );
        }

        CAnimationClip read;
        CORE::CString reason;
        ASSERT_TRUE( ReadBinary( bytes, file.GetDataSize(), read, reason ) );
        CORE::CString difference;
        const bool same = SameClips( clip, read, 0.0f, 0.0f, difference );
        if ( !same )
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Test: binary round trip differs: " << difference );
        ASSERT_TRUE( same );

        // unknown optional chunks are kept: writing what was read gives the same file
        CORE::CDynamicBuffer again;
        ASSERT_TRUE( WriteBinary( codec, read, again ) );
        ASSERT_TRUE( again.GetDataSize() == file.GetDataSize() && 0 == memcmp( again.GetConstBufferPtr(), bytes, file.GetDataSize() ) );

        // and through the I/O access interface of the codec
        CORE::CDynamicBuffer stream;
        {
            CORE::CDynamicBufferAccess access( &stream, false );
            ASSERT_TRUE( codec.WriteClip( clip, access ) );
        }
        CAnimationClip fromStream;
        {
            CORE::CDynamicBufferAccess access( stream );
            ASSERT_TRUE( codec.ReadClip( access, fromStream ) );
        }
        ASSERT_TRUE( SameClips( clip, fromStream, 0.0f, 0.0f, difference ) );

        // a clip without any optional part
        CAnimationClip empty;
        ASSERT_TRUE( WriteBinary( codec, empty, file ) );
        ASSERT_TRUE( ReadBinary( static_cast< const UInt8* >( file.GetConstBufferPtr() ), file.GetDataSize(), read, reason ) );
        ASSERT_TRUE( SameClips( empty, read, 0.0f, 0.0f, difference ) );

        // an invalid clip is not written
        empty.GetEvents().AddEvent( 5.0f, "late" );
        ASSERT_FALSE( codec.WriteClipToBuffer( empty, file, reason ) );
        ASSERT_FALSE( reason.IsNULLOrEmpty() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ClipCodecs: Pack48 rotations and half float vectors stay within their error bounds" )
    try
    {
        ASSERT_TRUE( LoadJsonCodecForTests() );
        CAnimationClip clip;
        ASSERT_TRUE( BuildFullClip( clip ) );
        CGucAnimBinaryCodec plain;
        plain.SetPackSampledRotations( false );
        CGucAnimBinaryCodec packed;
        ASSERT_TRUE( packed.GetPackSampledRotations() && !packed.GetUseHalfFloatVectors() );
        packed.SetUseHalfFloatVectors( true );
        CORE::CDynamicBuffer plainFile;
        CORE::CDynamicBuffer packedFile;
        ASSERT_TRUE( WriteBinary( plain, clip, plainFile ) && WriteBinary( packed, clip, packedFile ) );
        ASSERT_TRUE( packedFile.GetDataSize() + 800 < plainFile.GetDataSize() );

        CAnimationClip read;
        CORE::CString reason;
        ASSERT_TRUE( ReadBinary( static_cast< const UInt8* >( packedFile.GetConstBufferPtr() ), packedFile.GetDataSize(), read, reason ) );
        CORE::CString difference;
        // 15 bits per kept component give a step of 4.3e-5; vectors: 2^-11 of the half extent of at most 4
        const bool within = SameClips( clip, read, 2.0e-4f, 4.0f / 2048.0f, difference );
        if ( !within )
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Test: quantised round trip out of bounds: " << difference );
        ASSERT_TRUE( within );
        ASSERT_FALSE( SameClips( clip, read, 0.0f, 0.0f, difference ) );

        // per component the half floats are within 2^-11 of the half extent of that component
        const Int32 entry = clip.FindTrack( "Neck", ANIMATIONTRACKCHANNEL_TRANSLATION );
        ASSERT_TRUE( entry >= 0 );
        const CVectorTrack& original = *clip.GetVectorTrack( entry );
        const CVectorTrack& decoded = *read.GetVectorTrack( entry );
        Float32 worst[ 3 ] = { 0.0f, 0.0f, 0.0f };
        for ( UInt32 i=0; i<original.GetKeyCount(); ++i )
        {
            worst[ 0 ] = Larger( worst[ 0 ], fabsf( original.GetValues()[ i ].x - decoded.GetValues()[ i ].x ) );
            worst[ 1 ] = Larger( worst[ 1 ], fabsf( original.GetValues()[ i ].y - decoded.GetValues()[ i ].y ) );
            worst[ 2 ] = Larger( worst[ 2 ], fabsf( original.GetValues()[ i ].z - decoded.GetValues()[ i ].z ) );
        }
        ASSERT_TRUE( worst[ 0 ] <= 4.0f / 2048.0f && worst[ 1 ] <= 1.0f / 2048.0f + 8.0e-6f && worst[ 2 ] <= 0.001f / 2048.0f );

        // sampled rotations stay in one hemisphere after decoding
        const CRotationTrack& hips = *read.GetRotationTrack( read.FindTrack( "Hips", ANIMATIONTRACKCHANNEL_ROTATION ) );
        for ( UInt32 i=1; i<hips.GetKeyCount(); ++i )
            ASSERT_TRUE( hips.GetValues()[ i-1 ].Dot( hips.GetValues()[ i ] ) >= 0.0f );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ClipCodecs: Required unknown chunks, other major versions, CRC errors and truncation are refused" )
    try
    {
        ASSERT_TRUE( LoadJsonCodecForTests() );
        CAnimationClip clip;
        ASSERT_TRUE( BuildFullClip( clip ) );
        CGucAnimBinaryCodec codec;
        CORE::CDynamicBuffer file;
        ASSERT_TRUE( WriteBinary( codec, clip, file ) );
        const UInt8* bytes = static_cast< const UInt8* >( file.GetConstBufferPtr() );
        const UInt32 size = file.GetDataSize();
        CAnimationClip read;
        CORE::CString reason;

        CAnimationClip newer( clip );
        newer.AddOpaqueChunk( CAnimationChunkWriter::MakeFourCC( "NEED" ), CAnimationChunkWriter::CHUNKFLAG_REQUIRED, "abc", 3 );
        CORE::CDynamicBuffer required;
        ASSERT_TRUE( WriteBinary( codec, newer, required ) );
        ASSERT_TRUE( Refused( required ) );

        ASSERT_TRUE( Refused( Patched( file, GUCEF_NULL, 8, 2 ) ) );                       // major 2
        ASSERT_TRUE( Refused( Patched( file, GUCEF_NULL, 8, 0x00000100 ) ) );              // the bytes of a big endian writer
        const CORE::CDynamicBuffer minor = Patched( file, GUCEF_NULL, 8, 0x00050001 );
        ASSERT_TRUE( ReadBinary( static_cast< const UInt8* >( minor.GetConstBufferPtr() ), size, read, reason ) );

        // any changed byte of the header, the table or a chunk fails a check (padding between chunks carries nothing)
        UInt32 accepted = 0;
        for ( UInt32 entry=32; entry < 32 + 24 * Get32( bytes + 16 ); entry+=24 )
        {
            const UInt32 offset = Get32( bytes + entry + 8 );
            const UInt32 length = Get32( bytes + entry + 16 );
            const UInt32 positions[ 4 ] = { entry, offset, offset + length / 2, offset + length - 1 };
            for ( UInt32 i=0; i<4; ++i )
            {
                CORE::CDynamicBuffer corrupt;
                corrupt.CopyFrom( size, bytes );
                static_cast< UInt8* >( corrupt.GetBufferPtr() )[ positions[ i ] ] ^= 0x10;
                if ( !Refused( corrupt ) )
                    ++accepted;
            }
        }
        for ( UInt32 position=0; position<32; ++position )
        {
            CORE::CDynamicBuffer corrupt;
            corrupt.CopyFrom( size, bytes );
            static_cast< UInt8* >( corrupt.GetBufferPtr() )[ position ] ^= 0x01;
            if ( !Refused( corrupt ) )
                ++accepted;
        }
        ASSERT_TRUE( 0 == accepted );

        // every truncation, and data after the end
        for ( UInt32 length=0; length<size; ++length )
        {
            if ( ReadBinary( bytes, length, read, reason ) )
                ++accepted;
        }
        ASSERT_TRUE( 0 == accepted );
        CORE::CDynamicBuffer longer;
        longer.CopyFrom( size, bytes );
        longer.Append( "tail", 4 );
        ASSERT_TRUE( Refused( longer ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ClipCodecs: Offsets, sizes and counts that do not fit are refused although the CRCs are right" )
    try
    {
        ASSERT_TRUE( LoadJsonCodecForTests() );
        CAnimationClip clip;
        ASSERT_TRUE( BuildFullClip( clip ) );
        CGucAnimBinaryCodec codec;
        CORE::CDynamicBuffer file;
        ASSERT_TRUE( WriteBinary( codec, clip, file ) );
        const UInt8* bytes = static_cast< const UInt8* >( file.GetConstBufferPtr() );
        const UInt32 size = file.GetDataSize();

        // the patch helper itself keeps a file valid
        CAnimationClip read;
        CORE::CString reason;
        const CORE::CDynamicBuffer unchanged = Patched( file, GUCEF_NULL, 12, Get32( bytes + 12 ) );
        ASSERT_TRUE( ReadBinary( static_cast< const UInt8* >( unchanged.GetConstBufferPtr() ), size, read, reason ) );

        const UInt32 data = FindEntry( bytes, "DATA" );
        ASSERT_TRUE( Refused( Patched( file, GUCEF_NULL, 16, 0xFFFFFFFFU ) ) );            // chunk count
        ASSERT_TRUE( Refused( Patched( file, GUCEF_NULL, data + 8, 0xFFFFFFF0U ) ) );      // offset beyond the file
        ASSERT_TRUE( Refused( Patched( file, GUCEF_NULL, data + 8, size - 16 ) ) );        // data beyond the file
        ASSERT_TRUE( Refused( Patched( file, GUCEF_NULL, data + 8, 0 ) ) );                // data inside the header
        ASSERT_TRUE( Refused( Patched( file, GUCEF_NULL, data + 8, Get32( bytes + data + 8 ) + 1 ) ) );   // alignment
        ASSERT_TRUE( Refused( Patched( file, GUCEF_NULL, data + 12, 1 ) ) );               // offset above 32 bits
        ASSERT_TRUE( Refused( Patched( file, GUCEF_NULL, data + 16, 0xFFFFFFFFU ) ) );     // size

        const char* const counted[] = { "STRS", "TDIR", "EVNT", "SYNC", "CHAI", "TAGS" };
        for ( UInt32 i=0; i<6; ++i )
        {
            ASSERT_TRUE( Refused( Patched( file, counted[ i ], 0, 0xFFFFFFFFU ) ) );
            ASSERT_TRUE( Refused( Patched( file, counted[ i ], 0, 0x00100000U ) ) );
        }
        ASSERT_TRUE( Refused( Patched( file, "STRS", 4, 0xFFFFFFFFU ) ) );                 // a string length
        ASSERT_TRUE( Refused( Patched( file, "INFO", 0, 0xFFFFU ) ) );                     // a string index
        ASSERT_TRUE( Refused( Patched( file, "INFO", 4, 0x7FC00000U ) ) );                 // a duration that is not a number
        ASSERT_TRUE( Refused( Patched( file, "ROOT", 8, 0xFFFFFFFFU ) ) );                 // root motion sample count
        ASSERT_TRUE( Refused( Patched( file, "CHAI", 8, 0xFFFFFFFFU ) ) );                 // chain sample count
        // the first track record: name, key count, data offset, data size
        ASSERT_TRUE( Refused( Patched( file, "TDIR", 4 + 4, 0xFFFFU ) ) );
        ASSERT_TRUE( Refused( Patched( file, "TDIR", 4 + 12, 0xFFFFFFFFU ) ) );
        ASSERT_TRUE( Refused( Patched( file, "TDIR", 4 + 16, 0xFFFFFFF0U ) ) );
        ASSERT_TRUE( Refused( Patched( file, "TDIR", 4 + 20, 0xFFFFFFFFU ) ) );

        // neither chunks nor the data blocks of tracks may share bytes
        ASSERT_TRUE( Refused( Patched( file, GUCEF_NULL, data + 8, Get32( bytes + FindEntry( bytes, "INFO" ) + 8 ) ) ) );
        ASSERT_TRUE( Refused( Patched( file, "TDIR", 4 + 32 + 16, 0 ) ) );

        // random damage with right CRCs: refused or read, never a read outside the data
        UInt32 state = 1234;
        UInt32 refused = 0;
        const CORE::CString quiet;
        for ( UInt32 i=0; i<1500; ++i )
        {
            CORE::CDynamicBuffer damaged;
            damaged.CopyFrom( size, bytes );
            UInt8* target = static_cast< UInt8* >( damaged.GetBufferPtr() );
            for ( UInt32 n=0; n<=i%4; ++n )
            {
                state = state * 1664525U + 1013904223U;
                const UInt32 position = 12 + ( state >> 7 ) % ( size - 12 );
                state = state * 1664525U + 1013904223U;
                target[ position ] = static_cast< UInt8 >( state >> 13 );
            }
            FixCrcs( target, size, true );
            if ( !ReadBinary( target, size, read, reason ) )
                ++refused;
        }
        GUCEF_LOG( CORE::LOGLEVEL_IMPORTANT, "ClipCodecs: " << refused << " of 1500 randomly damaged files with correct CRCs were refused, the others read" );
        ASSERT_TRUE( refused > 0 );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
PerformCodecRegistryTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "CodecRegistry: Built-in codecs, selection by content and extension, codecs added by others" )
    try
    {
        CAnimationCodecRegistry& registry = CAnimationGlobal::Instance()->GetCodecRegistry();
        ASSERT_TRUE( registry.IsRegistered( "gucanim" ) && registry.IsRegistered( "gucanim-json" ) && registry.IsRegistered( "gucskel-json" ) );
        CAnimationCodecRegistry::TCodecPtr codec = registry.CreateCodec( "gucanim" );
        ASSERT_TRUE( !codec.IsNULL() && codec->GetType() == CORE::CString( "gucanim" ) );
        ASSERT_TRUE( codec->CanHandle( ANIMATIONDEFINITIONKIND_CLIP ) && !codec->CanHandle( ANIMATIONDEFINITIONKIND_SKELETON ) );
        ASSERT_TRUE( registry.CreateCodec( "nothing" ).IsNULL() );
        CSkeletonDefinition skeleton;
        CORE::CDynamicBuffer none;
        CORE::CDynamicBufferAccess access( &none, false );
        ASSERT_FALSE( codec->WriteSkeleton( skeleton, access ) );

        CORE::CString type;
        ASSERT_TRUE( registry.TryGetTypeByHeader( "GUCANIM\0....", 12, ANIMATIONDEFINITIONKIND_CLIP, type ) && type == CORE::CString( "gucanim" ) );
        const char clipText[] = "\xEF\xBB\xBF \r\n{ \"format\" : \"gucanim\" }";
        ASSERT_TRUE( registry.TryGetTypeByHeader( clipText, sizeof( clipText ) - 1, ANIMATIONDEFINITIONKIND_CLIP, type ) && type == CORE::CString( "gucanim-json" ) );
        const char skeletonText[] = "{\"format\":\"gucskel\",\"bones\":[]}";
        ASSERT_TRUE( registry.TryGetTypeByHeader( skeletonText, sizeof( skeletonText ) - 1, ANIMATIONDEFINITIONKIND_SKELETON, type ) && type == CORE::CString( "gucskel-json" ) );
        ASSERT_FALSE( registry.TryGetTypeByHeader( skeletonText, sizeof( skeletonText ) - 1, ANIMATIONDEFINITIONKIND_CLIP, type ) );
        ASSERT_FALSE( registry.TryGetTypeByHeader( skeletonText, 12, ANIMATIONDEFINITIONKIND_SKELETON, type ) );
        ASSERT_FALSE( registry.TryGetTypeByHeader( "GUCAN", 5, ANIMATIONDEFINITIONKIND_CLIP, type ) );

        ASSERT_TRUE( registry.TryGetTypeByPath( "a/b/run.gucanim", ANIMATIONDEFINITIONKIND_CLIP, type ) && type == CORE::CString( "gucanim" ) );
        ASSERT_TRUE( registry.TryGetTypeByPath( "a/b/Run.GucAnim.JSON", ANIMATIONDEFINITIONKIND_CLIP, type ) && type == CORE::CString( "gucanim-json" ) );
        ASSERT_TRUE( registry.TryGetTypeByPath( "hero.gucskel.json", ANIMATIONDEFINITIONKIND_SKELETON, type ) && type == CORE::CString( "gucskel-json" ) );
        ASSERT_FALSE( registry.TryGetTypeByPath( "hero.gucskel.json", ANIMATIONDEFINITIONKIND_CLIP, type ) );
        ASSERT_FALSE( registry.TryGetTypeByPath( "run.json", ANIMATIONDEFINITIONKIND_CLIP, type ) );
        ASSERT_FALSE( registry.TryGetTypeByPath( "gucanim", ANIMATIONDEFINITIONKIND_CLIP, type ) );

        TTestSkeletonCodecFactory factory;
        CORE::CString::StringSet extensions;
        extensions.insert( "TSkel" );
        ASSERT_TRUE( registry.RegisterCodec( "test-skeleton", factory, extensions ) );
        ASSERT_TRUE( registry.TryGetTypeByPath( "hero.tskel", ANIMATIONDEFINITIONKIND_SKELETON, type ) && type == CORE::CString( "test-skeleton" ) );
        codec = registry.CreateCodecForReading( "TSKL", 4, "hero.gucskel.json", ANIMATIONDEFINITIONKIND_SKELETON );
        ASSERT_TRUE( !codec.IsNULL() && codec->GetType() == CORE::CString( "test-skeleton" ) );     // the content wins
        codec = registry.CreateCodecForReading( "????", 4, "hero.gucskel.json", ANIMATIONDEFINITIONKIND_SKELETON );
        ASSERT_TRUE( !codec.IsNULL() && codec->GetType() == CORE::CString( "gucskel-json" ) );
        codec.Unlink();
        registry.UnregisterCodec( "test-skeleton" );
        ASSERT_TRUE( !registry.IsRegistered( "test-skeleton" ) && registry.CreateCodec( "test-skeleton" ).IsNULL() );
        ASSERT_FALSE( registry.TryGetTypeByPath( "hero.tskel", ANIMATIONDEFINITIONKIND_SKELETON, type ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
PerformClipCodecTests( void )
{GUCEF_TRACE;

    PerformJsonClipTests();
    PerformBinaryClipTests();
    PerformCodecRegistryTests();
}

/*-------------------------------------------------------------------------*/
