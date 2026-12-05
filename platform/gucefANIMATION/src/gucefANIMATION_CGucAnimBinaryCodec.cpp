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

#include <string.h>

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_CDSTORECODECREGISTRY_H
#include "CDStoreCodecRegistry.h"
#define GUCEF_CORE_CDSTORECODECREGISTRY_H
#endif /* GUCEF_CORE_CDSTORECODECREGISTRY_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CBINARYWIREREADER_H
#include "gucefCORE_CBinaryWireReader.h"
#define GUCEF_CORE_CBINARYWIREREADER_H
#endif /* GUCEF_CORE_CBINARYWIREREADER_H ? */

#ifndef GUCEF_CORE_CBINARYWIREWRITER_H
#include "gucefCORE_CBinaryWireWriter.h"
#define GUCEF_CORE_CBINARYWIREWRITER_H
#endif /* GUCEF_CORE_CBINARYWIREWRITER_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_MATH_CFLOAT16_H
#include "gucefMATH_CFloat16.h"
#define GUCEF_MATH_CFLOAT16_H
#endif /* GUCEF_MATH_CFLOAT16_H ? */

#ifndef GUCEF_MATH_CQUATERNIONPACKING_H
#include "gucefMATH_CQuaternionPacking.h"
#define GUCEF_MATH_CQUATERNIONPACKING_H
#endif /* GUCEF_MATH_CQUATERNIONPACKING_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONCHUNKREADER_H
#include "gucefANIMATION_CAnimationChunkReader.h"
#define GUCEF_ANIMATION_CANIMATIONCHUNKREADER_H
#endif /* GUCEF_ANIMATION_CANIMATIONCHUNKREADER_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONCHUNKWRITER_H
#include "gucefANIMATION_CAnimationChunkWriter.h"
#define GUCEF_ANIMATION_CANIMATIONCHUNKWRITER_H
#endif /* GUCEF_ANIMATION_CANIMATIONCHUNKWRITER_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONCLIP_H
#include "gucefANIMATION_CAnimationClip.h"
#define GUCEF_ANIMATION_CANIMATIONCLIP_H
#endif /* GUCEF_ANIMATION_CANIMATIONCLIP_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONJSONCODEC_H
#include "gucefANIMATION_CAnimationJsonCodec.h"
#define GUCEF_ANIMATION_CANIMATIONJSONCODEC_H
#endif /* GUCEF_ANIMATION_CANIMATIONJSONCODEC_H ? */

#ifndef GUCEF_CORE_CUTF8STRING_H
#include "gucefCORE_CUtf8String.h"
#define GUCEF_CORE_CUTF8STRING_H
#endif /* GUCEF_CORE_CUTF8STRING_H ? */

#include "gucefANIMATION_CGucAnimBinaryCodec.h"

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

const char* const CGucAnimBinaryCodec::TypeName = "gucanim";
const char* const CGucAnimBinaryCodec::FileExtension = "gucanim";
const char* const CGucAnimBinaryCodec::Magic = "GUCANIM";     /* with its terminator 8 bytes */

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef CAnimationClip::TFloat32Vector TFloats;

/* key data is read and written as runs of components */
GUCEF_ANIMATION_STATIC_ASSERT( sizeof( MATH::TFloat32Quaternion ) == 4 * sizeof( Float32 ), GucAnimBinaryCodec_quaternions_are_4_floats );
GUCEF_ANIMATION_STATIC_ASSERT( sizeof( MATH::TFloat32Vector3D ) == 3 * sizeof( Float32 ), GucAnimBinaryCodec_vectors_are_3_floats );

/** The string index of an event without a string payload */
const UInt32 NoString = 0xFFFFFFFFU;

/** The target kinds of the track directory */
enum ETargetKind
{
    TARGETKIND_BONE = 0     ,
    TARGETKIND_ROLE         ,
    TARGETKIND_CURVE
};

/*-------------------------------------------------------------------------*/

UInt8
GetTargetKind( TAnimationTrackChannel channel, TAnimationClipSpace space )
{GUCEF_TRACE;

    if ( ANIMATIONTRACKCHANNEL_SCALAR == channel )
        return TARGETKIND_CURVE;
    return static_cast< UInt8 >( ANIMATIONCLIPSPACE_ROLE == space ? TARGETKIND_ROLE : TARGETKIND_BONE );
}

/*-------------------------------------------------------------------------*/

bool
Refuse( CORE::CString& reason, const char* why )
{GUCEF_TRACE;

    reason = why;
    return false;
}

/*-------------------------------------------------------------------------*/

bool
Refuse( CORE::CString& reason, const CORE::CString& why )
{GUCEF_TRACE;

    reason = why;
    return false;
}

/*-------------------------------------------------------------------------*/

/** The strings of a file; every distinct one is stored once */
class CStringTable
{
    public:

    UInt32 Add( const CORE::CString& text )
    {GUCEF_TRACE;

        TIndexMap::const_iterator i = m_indices.find( text );
        if ( i != m_indices.end() )
            return (*i).second;
        const UInt32 index = static_cast< UInt32 >( m_strings.size() );
        m_strings.push_back( text );
        m_indices[ text ] = index;
        return index;
    }

    bool Get( UInt32 index, CORE::CString& text ) const
    {GUCEF_TRACE;

        if ( index >= m_strings.size() )
            return false;
        text = m_strings[ index ];
        return true;
    }

    void Write( CORE::CDynamicBuffer& chunk ) const
    {GUCEF_TRACE;

        CORE::CBinaryWireWriter writer( chunk );
        writer.WriteFixed32( static_cast< UInt32 >( m_strings.size() ) );
        for ( size_t i=0; i<m_strings.size(); ++i )
        {
            // the length on disk counts bytes: CString::Length() counts code points
            const UInt32 byteLength = m_strings[ i ].ByteSize() > 0 ? m_strings[ i ].ByteSize() - 1 : 0;
            writer.WriteFixed32( byteLength );
            writer.WriteBytes( m_strings[ i ].C_String(), byteLength );
        }
    }

    bool Read( const void* data, UInt32 size )
    {GUCEF_TRACE;

        CORE::CBinaryWireReader reader( data, size );
        UInt32 count = 0;
        if ( !reader.ReadFixed32( count ) || count > reader.GetRemaining() / 4 )
            return false;
        for ( UInt32 i=0; i<count; ++i )
        {
            UInt32 byteLength = 0;
            if ( !reader.ReadFixed32( byteLength ) || byteLength > reader.GetRemaining() )
                return false;
            const UInt8* bytes = reader.GetCurrentPtr();
            if ( !CORE::CUtf8String::IsValidUtf8( reinterpret_cast< const char* >( bytes ), byteLength ) || ( byteLength > 0 && GUCEF_NULL != memchr( bytes, 0, byteLength ) ) )
                return false;
            if ( byteLength > 0 )
                m_strings.push_back( CORE::ToString( CORE::CUtf8String( reinterpret_cast< const char* >( bytes ), byteLength ) ) );
            else
                m_strings.push_back( CORE::CString() );
            reader.SkipBytes( byteLength );
        }
        return true;
    }

    private:

    typedef GUCEF::map< CORE::CString, UInt32 > TIndexMap;

    GUCEF::vector< CORE::CString > m_strings;
    TIndexMap m_indices;
};

/*-------------------------------------------------------------------------*/

/** One record of the track directory */
struct STrackRecord
{
    static const UInt32 Size = 32;

    UInt8 targetKind;
    UInt8 channel;
    UInt8 encoding;
    UInt8 valueFormat;
    UInt32 nameIndex;
    Int32 chainSample;
    UInt32 keyCount;
    UInt32 dataOffset;
    UInt32 dataSize;
    Float32 frameRate;
    UInt8 preWrap;
    UInt8 postWrap;

    STrackRecord( void )
        : targetKind( 0 ), channel( 0 ), encoding( 0 ), valueFormat( CGucAnimBinaryCodec::VALUEFORMAT_FLOAT32 ), nameIndex( 0 )
        , chainSample( -1 ), keyCount( 0 ), dataOffset( 0 ), dataSize( 0 ), frameRate( 0.0f ), preWrap( 0 ), postWrap( 0 )
    {
    }

    void SetTrack( TAnimationTrackEncoding trackEncoding, UInt32 count, Float32 rate )
    {GUCEF_TRACE;

        encoding = static_cast< UInt8 >( trackEncoding );
        keyCount = count;
        frameRate = rate;
    }

    void Write( CORE::CBinaryWireWriter& writer ) const
    {GUCEF_TRACE;

        writer.WriteUInt8( targetKind );
        writer.WriteUInt8( channel );
        writer.WriteUInt8( encoding );
        writer.WriteUInt8( valueFormat );
        writer.WriteFixed32( nameIndex );
        writer.WriteFixed32( static_cast< UInt32 >( chainSample ) );
        writer.WriteFixed32( keyCount );
        writer.WriteFixed32( dataOffset );
        writer.WriteFixed32( dataSize );
        writer.WriteFloat32( frameRate );
        writer.WriteUInt8( preWrap );
        writer.WriteUInt8( postWrap );
        writer.WriteUInt8( 0 );
        writer.WriteUInt8( 0 );
    }

    bool Read( CORE::CBinaryWireReader& reader )
    {GUCEF_TRACE;

        UInt32 sample = 0;
        reader.ReadUInt8( targetKind );
        reader.ReadUInt8( channel );
        reader.ReadUInt8( encoding );
        reader.ReadUInt8( valueFormat );
        reader.ReadFixed32( nameIndex );
        reader.ReadFixed32( sample );
        reader.ReadFixed32( keyCount );
        reader.ReadFixed32( dataOffset );
        reader.ReadFixed32( dataSize );
        reader.ReadFloat32( frameRate );
        reader.ReadUInt8( preWrap );
        reader.ReadUInt8( postWrap );
        reader.SkipBytes( 2 );
        chainSample = static_cast< Int32 >( sample );
        return !reader.HasFailed();
    }
};

/*-------------------------------------------------------------------------*/

const Float32*
Data( const TFloats& values )
{GUCEF_TRACE;

    return values.empty() ? GUCEF_NULL : &values[ 0 ];
}

/*-------------------------------------------------------------------------*/

void
WriteFloats( CORE::CBinaryWireWriter& writer, const Float32* values, size_t count )
{GUCEF_TRACE;

    for ( size_t i=0; i<count; ++i )
        writer.WriteFloat32( values[ i ] );
}

/*-------------------------------------------------------------------------*/

void
WriteFloats( CORE::CBinaryWireWriter& writer, const TFloats& values )
{GUCEF_TRACE;

    WriteFloats( writer, Data( values ), values.size() );
}

/*-------------------------------------------------------------------------*/

/** False when the data holds fewer; nothing is allocated before that is known */
bool
ReadFloats( CORE::CBinaryWireReader& reader, UInt32 count, TFloats& values )
{GUCEF_TRACE;

    if ( count > reader.GetRemaining() / 4 )
        return false;
    values.resize( count );
    for ( UInt32 i=0; i<count; ++i )
        reader.ReadFloat32( values[ i ] );
    return !reader.HasFailed();
}

/*-------------------------------------------------------------------------*/

/** Times, values and tangents of a track as Float32 */
template < typename T >
void
WriteTrackData( CORE::CBinaryWireWriter& writer, const CTAnimationValueTrack< T >& track )
{GUCEF_TRACE;

    const size_t components = sizeof( T ) / sizeof( Float32 );
    const UInt32 count = track.GetKeyCount();
    if ( GUCEF_NULL != track.GetTimes() )
        WriteFloats( writer, track.GetTimes(), count );
    WriteFloats( writer, reinterpret_cast< const Float32* >( track.GetValues() ), count * components );
    if ( ANIMATIONTRACKENCODING_KEYED_CUBIC == track.GetEncoding() )
    {
        WriteFloats( writer, reinterpret_cast< const Float32* >( track.GetInTangents() ), count * components );
        WriteFloats( writer, reinterpret_cast< const Float32* >( track.GetOutTangents() ), count * components );
    }
}

/*-------------------------------------------------------------------------*/

void
WritePack48( CORE::CBinaryWireWriter& writer, UInt64 code )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<6; ++i )
        writer.WriteUInt8( static_cast< UInt8 >( ( code >> ( 8 * i ) ) & 0xFF ) );
}

/*-------------------------------------------------------------------------*/

UInt64
ReadPack48( CORE::CBinaryWireReader& reader )
{GUCEF_TRACE;

    UInt64 code = 0;
    for ( UInt32 i=0; i<6; ++i )
    {
        UInt8 byte = 0;
        reader.ReadUInt8( byte );
        code |= static_cast< UInt64 >( byte ) << ( 8 * i );
    }
    return code;
}

/*-------------------------------------------------------------------------*/

/** 3 centres, 3 half extents, then per key 3 half floats in [ -1, 1 ] */
void
WriteHalfFloatVectors( CORE::CBinaryWireWriter& writer, const MATH::TFloat32Vector3D* values, UInt32 count )
{GUCEF_TRACE;

    const Float32* flat = &values[ 0 ].x;
    Float32 centre[ 3 ];
    Float32 half[ 3 ];
    for ( UInt32 c=0; c<3; ++c )
    {
        Float32 low = flat[ c ];
        Float32 high = flat[ c ];
        for ( UInt32 k=1; k<count; ++k )
        {
            const Float32 value = flat[ 3*k+c ];
            if ( value < low )
                low = value;
            if ( value > high )
                high = value;
        }
        centre[ c ] = low * 0.5f + high * 0.5f;
        half[ c ] = high * 0.5f - low * 0.5f;
    }
    WriteFloats( writer, centre, 3 );
    WriteFloats( writer, half, 3 );
    for ( UInt32 k=0; k<count; ++k )
    {
        for ( UInt32 c=0; c<3; ++c )
        {
            const Float32 normalized = half[ c ] > 0.0f ? ( flat[ 3*k+c ] - centre[ c ] ) / half[ c ] : 0.0f;
            const UInt16 bits = MATH::CFloat16::FromFloat32( normalized ).GetBits();
            writer.WriteUInt8( static_cast< UInt8 >( bits & 0xFF ) );
            writer.WriteUInt8( static_cast< UInt8 >( bits >> 8 ) );
        }
    }
}

/*-------------------------------------------------------------------------*/

bool
ReadHalfFloatVectors( CORE::CBinaryWireReader& reader, UInt32 count, TFloats& values )
{GUCEF_TRACE;

    TFloats range;
    if ( !ReadFloats( reader, 6, range ) || count > reader.GetRemaining() / 6 )
        return false;
    values.resize( count * 3 );
    for ( UInt32 i=0; i<count*3; ++i )
    {
        UInt8 low = 0;
        UInt8 high = 0;
        reader.ReadUInt8( low );
        reader.ReadUInt8( high );
        const MATH::CFloat16 half = MATH::CFloat16::FromBits( static_cast< UInt16 >( low | ( high << 8 ) ) );
        values[ i ] = range[ i % 3 ] + half.ToFloat32() * range[ 3 + i % 3 ];
    }
    return !reader.HasFailed();
}

/*-------------------------------------------------------------------------*/

/** The size the data of a track record must have, 0 for a combination that does not exist */
UInt64
GetTrackDataSize( const STrackRecord& record )
{GUCEF_TRACE;

    const UInt64 count = record.keyCount;
    const UInt64 components = ANIMATIONTRACKCHANNEL_ROTATION == record.channel ? 4 : ( ANIMATIONTRACKCHANNEL_SCALAR == record.channel ? 1 : 3 );
    const bool uniform = ANIMATIONTRACKENCODING_UNIFORM == record.encoding;
    if ( 0 == count || ( ANIMATIONTRACKENCODING_CONSTANT == record.encoding && 1 != count ) )
        return 0;

    if ( CGucAnimBinaryCodec::VALUEFORMAT_PACK48 == record.valueFormat )
        return uniform && ANIMATIONTRACKCHANNEL_ROTATION == record.channel ? count * 6 : 0;
    if ( CGucAnimBinaryCodec::VALUEFORMAT_FLOAT16 == record.valueFormat )
        return uniform && 3 == components ? 24 + count * 6 : 0;
    if ( CGucAnimBinaryCodec::VALUEFORMAT_FLOAT32 != record.valueFormat )
        return 0;

    UInt64 size = count * components * 4;
    if ( !uniform && ANIMATIONTRACKENCODING_CONSTANT != record.encoding )
        size += count * 4;                          // times
    if ( ANIMATIONTRACKENCODING_KEYED_CUBIC == record.encoding )
    {
        size += count * components * 8;             // tangents
        if ( ANIMATIONTRACKCHANNEL_SCALAR == record.channel )
            size += count;                          // tangent modes
    }
    return size;
}

/*-------------------------------------------------------------------------*/

/** Decodes the data of a record, whose range was checked to lie inside the DATA chunk, and adds the track */
bool
ReadTrack( const STrackRecord& record, const UInt8* data, const CORE::CString& target, CAnimationClip& clip )
{GUCEF_TRACE;

    // the size ties the key count to bytes that exist, before anything is allocated for it
    const UInt64 expected = GetTrackDataSize( record );
    if ( 0 == expected || expected != record.dataSize )
        return false;

    const TAnimationTrackEncoding encoding = static_cast< TAnimationTrackEncoding >( record.encoding );
    const TAnimationTrackChannel channel = static_cast< TAnimationTrackChannel >( record.channel );
    const UInt32 count = record.keyCount;
    const UInt32 components = ANIMATIONTRACKCHANNEL_ROTATION == channel ? 4 : ( ANIMATIONTRACKCHANNEL_SCALAR == channel ? 1 : 3 );
    const bool keyed = ANIMATIONTRACKENCODING_CONSTANT != encoding && ANIMATIONTRACKENCODING_UNIFORM != encoding;
    const bool cubic = ANIMATIONTRACKENCODING_KEYED_CUBIC == encoding;

    CORE::CBinaryWireReader reader( data, record.dataSize );
    TFloats times;
    TFloats values;
    TFloats in;
    TFloats out;
    if ( keyed && !ReadFloats( reader, count, times ) )
        return false;
    if ( CGucAnimBinaryCodec::VALUEFORMAT_PACK48 == record.valueFormat )
    {
        values.resize( count * 4 );
        for ( UInt32 i=0; i<count; ++i )
        {
            MATH::TFloat32Quaternion q;
            MATH::CQuaternionPacking::Unpack48( ReadPack48( reader ), q );
            values[ 4*i ] = q.x;
            values[ 4*i+1 ] = q.y;
            values[ 4*i+2 ] = q.z;
            values[ 4*i+3 ] = q.w;
        }
    }
    else
    if ( CGucAnimBinaryCodec::VALUEFORMAT_FLOAT16 == record.valueFormat )
    {
        if ( !ReadHalfFloatVectors( reader, count, values ) )
            return false;
    }
    else
    {
        if ( !ReadFloats( reader, count * components, values ) )
            return false;
    }
    if ( cubic && ( !ReadFloats( reader, count * components, in ) || !ReadFloats( reader, count * components, out ) ) )
        return false;

    const Float32* t = Data( times );
    if ( ANIMATIONTRACKCHANNEL_ROTATION == channel )
    {
        const MATH::TFloat32Quaternion* v = reinterpret_cast< const MATH::TFloat32Quaternion* >( &values[ 0 ] );
        CRotationTrack track;
        bool ok = false;
        switch ( encoding )
        {
            case ANIMATIONTRACKENCODING_CONSTANT:     ok = track.SetConstant( v[ 0 ] ); break;
            case ANIMATIONTRACKENCODING_UNIFORM:      ok = track.SetUniform( record.frameRate, v, count ); break;
            case ANIMATIONTRACKENCODING_KEYED_LINEAR: ok = track.SetKeyedLinear( t, v, count ); break;
            case ANIMATIONTRACKENCODING_KEYED_STEP:   ok = track.SetKeyedStep( t, v, count ); break;
            case ANIMATIONTRACKENCODING_KEYED_CUBIC:  ok = track.SetKeyedCubic( t, reinterpret_cast< const MATH::TFloat32Quaternion* >( &in[ 0 ] ), v, reinterpret_cast< const MATH::TFloat32Quaternion* >( &out[ 0 ] ), count ); break;
            default: break;
        }
        return ok && clip.AddRotationTrack( target, track, record.chainSample );
    }

    if ( ANIMATIONTRACKCHANNEL_SCALAR != channel )
    {
        const MATH::TFloat32Vector3D* v = reinterpret_cast< const MATH::TFloat32Vector3D* >( &values[ 0 ] );
        CVectorTrack track;
        bool ok = false;
        switch ( encoding )
        {
            case ANIMATIONTRACKENCODING_CONSTANT:     ok = track.SetConstant( v[ 0 ] ); break;
            case ANIMATIONTRACKENCODING_UNIFORM:      ok = track.SetUniform( record.frameRate, v, count ); break;
            case ANIMATIONTRACKENCODING_KEYED_LINEAR: ok = track.SetKeyedLinear( t, v, count ); break;
            case ANIMATIONTRACKENCODING_KEYED_STEP:   ok = track.SetKeyedStep( t, v, count ); break;
            case ANIMATIONTRACKENCODING_KEYED_CUBIC:  ok = track.SetKeyedCubic( t, reinterpret_cast< const MATH::TFloat32Vector3D* >( &in[ 0 ] ), v, reinterpret_cast< const MATH::TFloat32Vector3D* >( &out[ 0 ] ), count ); break;
            default: break;
        }
        if ( !ok )
            return false;
        return ANIMATIONTRACKCHANNEL_TRANSLATION == channel ? clip.AddTranslationTrack( target, track, record.chainSample )
                                                            : clip.AddScaleTrack( target, track, record.chainSample );
    }

    CScalarTrack track;
    bool ok = false;
    switch ( encoding )
    {
        case ANIMATIONTRACKENCODING_CONSTANT:     ok = track.SetConstant( values[ 0 ] ); break;
        case ANIMATIONTRACKENCODING_UNIFORM:      ok = track.SetUniform( record.frameRate, &values[ 0 ], count ); break;
        case ANIMATIONTRACKENCODING_KEYED_LINEAR: ok = track.SetKeyedLinear( t, &values[ 0 ], count ); break;
        case ANIMATIONTRACKENCODING_KEYED_STEP:   ok = track.SetKeyedStep( t, &values[ 0 ], count ); break;
        case ANIMATIONTRACKENCODING_KEYED_CUBIC:
        {
            if ( record.preWrap > MATH::CURVEWRAP_OFFSET_LOOP || record.postWrap > MATH::CURVEWRAP_OFFSET_LOOP || !CScalarTrack::AreValidTimes( t, count ) )
                return false;
            CScalarTrack::TCurve curve;
            curve.SetPreWrapMode( static_cast< MATH::TCurveWrapMode >( record.preWrap ) );
            curve.SetPostWrapMode( static_cast< MATH::TCurveWrapMode >( record.postWrap ) );
            for ( UInt32 i=0; i<count; ++i )
            {
                UInt8 mode = 0;
                if ( !reader.ReadUInt8( mode ) || mode > MATH::CURVETANGENT_CLAMPED_AUTO )
                    return false;
                // the times ascend, so every key is added at the end with index i
                if ( i != curve.AddKey( t[ i ], values[ i ], in[ i ], out[ i ] ) || !curve.SetTangentMode( i, static_cast< MATH::TCurveTangentMode >( mode ) ) )
                    return false;
            }
            ok = track.SetCurve( curve );
            break;
        }
        default: break;
    }
    return ok && -1 == record.chainSample && clip.AddScalarTrack( target, track );
}

/*-------------------------------------------------------------------------*/

bool
IsKnownChunk( UInt32 fourCC )
{GUCEF_TRACE;

    static const char* const known[] = { "INFO", "STRS", "TDIR", "DATA", "ROOT", "EVNT", "SYNC", "CHAI", "TAGS", "PROV", "META" };
    for ( size_t i=0; i<sizeof( known )/sizeof( known[ 0 ] ); ++i )
    {
        if ( CAnimationChunkWriter::MakeFourCC( known[ i ] ) == fourCC )
            return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

const CAnimationChunkReader::SChunk*
FindChunk( const CAnimationChunkReader& file, const char* fourCC )
{GUCEF_TRACE;

    return file.FindChunk( CAnimationChunkWriter::MakeFourCC( fourCC ) );
}

/*-------------------------------------------------------------------------*/

void
AddChunk( CAnimationChunkWriter& file, const char* fourCC, UInt32 flags, const CORE::CDynamicBuffer& data )
{GUCEF_TRACE;

    file.AddChunk( CAnimationChunkWriter::MakeFourCC( fourCC ), flags, data.GetConstBufferPtr(), data.GetDataSize() );
}

/*-------------------------------------------------------------------------*/

void
AddOptionalChunk( CAnimationChunkWriter& file, const char* fourCC, const CORE::CDynamicBuffer& data )
{GUCEF_TRACE;

    if ( data.GetDataSize() > 0 )
        AddChunk( file, fourCC, 0, data );
}

/*-------------------------------------------------------------------------*/

bool
LookupJsonCodec( CORE::CDStoreCodecRegistry::TDStoreCodecPtr& codec )
{GUCEF_TRACE;

    return CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry().TryLookup( CAnimationJsonCodec::DataStoreCodecType, codec, false ) && !codec.IsNULL();
}

/*-------------------------------------------------------------------------*/

bool
WriteExtras( const CORE::CDataNode& extras, CORE::CDynamicBuffer& chunk )
{GUCEF_TRACE;

    CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
    if ( !LookupJsonCodec( codec ) )
        return false;
    CORE::CDataNode document( CORE::CString( "meta" ), GUCEF_DATATYPE_OBJECT );
    if ( GUCEF_NULL == document.AddChild( extras ) )
        return false;
    CORE::CDynamicBuffer text;
    {
        CORE::CDynamicBufferAccess access( &text, false );
        if ( !codec->StoreDataTree( &document, &access ) )
            return false;
    }
    UInt32 size = text.GetDataSize();
    const char* bytes = static_cast< const char* >( text.GetConstBufferPtr() );
    while ( size > 0 && '\0' == bytes[ size-1 ] )
        --size;
    if ( 0 == size )
        return false;
    chunk.CopyFrom( size, bytes );
    return true;
}

/*-------------------------------------------------------------------------*/

/** The node, the given one included, that has the child "extras" */
const CORE::CDataNode*
FindExtrasNode( const CORE::CDataNode& node )
{GUCEF_TRACE;

    const CORE::CDataNode* extras = node.FindChild( "extras" );
    if ( GUCEF_NULL != extras )
        return extras;
    CORE::CDataNode::const_iterator i = node.ConstBegin();
    while ( i != node.ConstEnd() )
    {
        extras = (*i)->FindChild( "extras" );
        if ( GUCEF_NULL != extras )
            return extras;
        ++i;
    }
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
ReadExtras( const void* data, UInt32 size, CORE::CDataNode& extras )
{GUCEF_TRACE;

    CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
    if ( !LookupJsonCodec( codec ) || 0 == size )
        return false;
    CORE::CDynamicBuffer text;
    text.CopyFrom( size, data );
    CORE::CDynamicBufferAccess access( text );
    CORE::CDataNode tree;
    if ( !codec->BuildDataTree( &tree, &access ) )
        return false;
    const CORE::CDataNode* found = FindExtrasNode( tree );
    if ( GUCEF_NULL == found )
        return false;
    extras = *found;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
ParseInfoChunk( const void* data, UInt32 size, const CStringTable& strings, CAnimationClipInfo& info )
{GUCEF_TRACE;

    CORE::CBinaryWireReader reader( data, size );
    UInt32 name = 0;
    UInt8 loop = 0;
    UInt8 additive = 0;
    UInt8 space = 0;
    UInt8 reserved = 0;
    UInt32 referenceClip = 0;
    UInt32 profile = 0;
    UInt32 skeleton = 0;
    reader.ReadFixed32( name );
    reader.ReadFloat32( info.duration );
    reader.ReadFloat32( info.frameRate );
    reader.ReadUInt8( loop );
    reader.ReadUInt8( additive );
    reader.ReadUInt8( space );
    reader.ReadUInt8( reserved );
    reader.ReadFloat32( info.additiveReferenceTime );
    reader.ReadFixed32( referenceClip );
    reader.ReadFixed32( profile );
    reader.ReadFixed32( skeleton );
    reader.ReadFixed64( info.skeletonHash );
    if ( reader.HasFailed() || loop > 1 || additive >= ANIMATIONADDITIVEKIND_COUNT || space >= ANIMATIONCLIPSPACE_COUNT ||
         !strings.Get( name, info.name ) || !strings.Get( referenceClip, info.additiveReferenceClip ) ||
         !strings.Get( profile, info.profileId ) || !strings.Get( skeleton, info.skeletonId ) )
        return false;
    info.loop = 1 == loop;
    info.additiveKind = static_cast< TAnimationAdditiveKind >( additive );
    info.space = static_cast< TAnimationClipSpace >( space );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
ParseTagsChunk( const void* data, UInt32 size, const CStringTable& strings, CAnimationClipInfo& info, CORE::CString& reason )
{GUCEF_TRACE;

    CORE::CBinaryWireReader reader( data, size );
    UInt32 count = 0;
    if ( !reader.ReadFixed32( count ) || count > reader.GetRemaining() / 4 )
        return Refuse( reason, "the TAGS chunk is shorter than its tag count" );
    for ( UInt32 i=0; i<count; ++i )
    {
        UInt32 tag = 0;
        CORE::CString tagText;
        if ( !reader.ReadFixed32( tag ) || !strings.Get( tag, tagText ) )
            return Refuse( reason, "a tag is invalid" );
        info.tags.push_back( tagText );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
ParseProvenanceChunk( const void* data, UInt32 size, const CStringTable& strings, CAnimationClipInfo& info )
{GUCEF_TRACE;

    CORE::CBinaryWireReader reader( data, size );
    UInt32 licence = 0;
    UInt32 source = 0;
    reader.ReadFixed32( licence );
    reader.ReadFixed32( source );
    return !reader.HasFailed() && strings.Get( licence, info.licence ) && strings.Get( source, info.source );
}

/*-------------------------------------------------------------------------*/

/** 'size' bytes from 'offset' of the data; false when they cannot all be read */
bool
ReadRange( CORE::CIOAccess& in, UInt64 offset, UInt32 size, CORE::CDynamicBuffer& buffer )
{GUCEF_TRACE;

    buffer.Clear( true );
    if ( !buffer.SetBufferSize( size > 0 ? size : 1, false, true ) || 0 != in.Setpos( offset ) )
        return false;
    buffer.SetDataSize( size );
    return 0 == size || size == in.Read( buffer.GetBufferPtr(), 1, size );
}

/*-------------------------------------------------------------------------*/

/** A chunk by its code, read and checked; false with the reason, 'present' says whether the file has it */
bool
ReadChunk( CORE::CIOAccess& in, const CAnimationChunkReader::TEntryVector& entries, const char* fourCC, UInt64 start,
           CORE::CDynamicBuffer& buffer, bool& present, CORE::CString& reason )
{GUCEF_TRACE;

    present = false;
    const UInt32 code = CAnimationChunkWriter::MakeFourCC( fourCC );
    for ( size_t i=0; i<entries.size(); ++i )
    {
        if ( entries[ i ].fourCC != code )
            continue;
        if ( !ReadRange( in, start + entries[ i ].offset, entries[ i ].size, buffer ) )
            return Refuse( reason, "a chunk cannot be read" );
        if ( !CAnimationChunkReader::IsChunkIntact( entries[ i ], buffer.GetConstBufferPtr() ) )
            return Refuse( reason, "the CRC of a chunk does not match" );
        present = true;
        return true;
    }
    return true;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CGucAnimBinaryCodec::CGucAnimBinaryCodec( void )
    : CIAnimationCodec()
    , m_packSampledRotations( true )
    , m_useHalfFloatVectors( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CGucAnimBinaryCodec::~CGucAnimBinaryCodec()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CGucAnimBinaryCodec::SetPackSampledRotations( bool pack )
{GUCEF_TRACE;

    m_packSampledRotations = pack;
}

/*-------------------------------------------------------------------------*/

bool
CGucAnimBinaryCodec::GetPackSampledRotations( void ) const
{GUCEF_TRACE;

    return m_packSampledRotations;
}

/*-------------------------------------------------------------------------*/

void
CGucAnimBinaryCodec::SetUseHalfFloatVectors( bool useHalfFloats )
{GUCEF_TRACE;

    m_useHalfFloatVectors = useHalfFloats;
}

/*-------------------------------------------------------------------------*/

bool
CGucAnimBinaryCodec::GetUseHalfFloatVectors( void ) const
{GUCEF_TRACE;

    return m_useHalfFloatVectors;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CGucAnimBinaryCodec::GetType( void ) const
{GUCEF_TRACE;

    return CORE::CString( TypeName );
}

/*-------------------------------------------------------------------------*/

bool
CGucAnimBinaryCodec::CanHandle( TAnimationDefinitionKind kind ) const
{GUCEF_TRACE;

    return ANIMATIONDEFINITIONKIND_CLIP == kind;
}

/*-------------------------------------------------------------------------*/

bool
CGucAnimBinaryCodec::CanRead( const void* header, UInt32 headerSize ) const
{GUCEF_TRACE;

    return CAnimationChunkReader::HasMagic( header, headerSize, Magic );
}

/*-------------------------------------------------------------------------*/

bool
CGucAnimBinaryCodec::ReadClip( CORE::CIOAccess& in, CAnimationClip& clip ) const
{GUCEF_TRACE;

    CORE::CDynamicBuffer buffer;
    buffer.Append( in );
    CORE::CString reason;
    if ( !ReadClipFromMemory( buffer.GetConstBufferPtr(), buffer.GetDataSize(), clip, reason ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "GucAnimBinaryCodec: Refused a clip of " << buffer.GetDataSize() << " bytes: " << reason );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGucAnimBinaryCodec::WriteClip( const CAnimationClip& clip, CORE::CIOAccess& out ) const
{GUCEF_TRACE;

    CORE::CDynamicBuffer buffer;
    CORE::CString reason;
    if ( !WriteClipToBuffer( clip, buffer, reason ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "GucAnimBinaryCodec: Failed to write clip \"" << clip.GetInfo().name << "\": " << reason );
        return false;
    }
    if ( 1 != out.Write( buffer.GetConstBufferPtr(), buffer.GetDataSize(), 1 ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "GucAnimBinaryCodec: Failed to write the " << buffer.GetDataSize() << " bytes of clip \"" << clip.GetInfo().name << "\"" );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGucAnimBinaryCodec::WriteClipToBuffer( const CAnimationClip& clip, CORE::CDynamicBuffer& out, CORE::CString& reason ) const
{GUCEF_TRACE;

    CORE::CString invalid;
    if ( !clip.Validate( &invalid ) )
        return Refuse( reason, CORE::CString( "the clip is invalid: " ) + invalid );

    const CAnimationClipInfo& info = clip.GetInfo();
    CStringTable strings;
    CAnimationChunkWriter file;

    // key data and the directory that points into it
    CORE::CDynamicBuffer data;
    CORE::CDynamicBuffer directory;
    {
        CORE::CBinaryWireWriter dataWriter( data );
        CORE::CBinaryWireWriter dir( directory );
        dir.WriteFixed32( clip.GetTrackCount() );
        for ( UInt32 i=0; i<clip.GetTrackCount(); ++i )
        {
            const CAnimationClip::STrackEntry& entry = clip.GetTrackEntry( i );
            while ( 0 != dataWriter.GetOffset() % CAnimationChunkWriter::ChunkAlignment && !dataWriter.HasFailed() )
                dataWriter.WriteUInt8( 0 );

            STrackRecord record;
            record.channel = static_cast< UInt8 >( entry.channel );
            record.targetKind = static_cast< UInt8 >( GetTargetKind( entry.channel, info.space ) );
            record.nameIndex = strings.Add( entry.target );
            record.chainSample = entry.chainSample;
            record.dataOffset = dataWriter.GetOffset();

            if ( ANIMATIONTRACKCHANNEL_ROTATION == entry.channel )
            {
                const CRotationTrack& track = *clip.GetRotationTrack( i );
                record.SetTrack( track.GetEncoding(), track.GetKeyCount(), track.GetFrameRate() );
                if ( m_packSampledRotations && ANIMATIONTRACKENCODING_UNIFORM == track.GetEncoding() )
                {
                    record.valueFormat = VALUEFORMAT_PACK48;
                    for ( UInt32 k=0; k<track.GetKeyCount(); ++k )
                        WritePack48( dataWriter, MATH::CQuaternionPacking::Pack48( track.GetValues()[ k ] ) );
                }
                else
                {
                    WriteTrackData( dataWriter, track );
                }
            }
            else
            if ( ANIMATIONTRACKCHANNEL_SCALAR != entry.channel )
            {
                const CVectorTrack& track = *clip.GetVectorTrack( i );
                record.SetTrack( track.GetEncoding(), track.GetKeyCount(), track.GetFrameRate() );
                if ( m_useHalfFloatVectors && ANIMATIONTRACKENCODING_UNIFORM == track.GetEncoding() )
                {
                    record.valueFormat = VALUEFORMAT_FLOAT16;
                    WriteHalfFloatVectors( dataWriter, track.GetValues(), track.GetKeyCount() );
                }
                else
                {
                    WriteTrackData( dataWriter, track );
                }
            }
            else
            {
                const CScalarTrack& track = *clip.GetScalarTrack( i );
                record.SetTrack( track.GetEncoding(), track.GetKeyCount(), track.GetFrameRate() );
                if ( ANIMATIONTRACKENCODING_KEYED_CUBIC == track.GetEncoding() )
                {
                    const CScalarTrack::TCurve& curve = track.GetCurve();
                    record.preWrap = static_cast< UInt8 >( curve.GetPreWrapMode() );
                    record.postWrap = static_cast< UInt8 >( curve.GetPostWrapMode() );
                    for ( UInt32 k=0; k<curve.GetKeyCount(); ++k )
                        dataWriter.WriteFloat32( curve.GetKey( k ).time );
                    for ( UInt32 k=0; k<curve.GetKeyCount(); ++k )
                        dataWriter.WriteFloat32( curve.GetKey( k ).value );
                    for ( UInt32 k=0; k<curve.GetKeyCount(); ++k )
                        dataWriter.WriteFloat32( curve.GetKey( k ).inTangent );
                    for ( UInt32 k=0; k<curve.GetKeyCount(); ++k )
                        dataWriter.WriteFloat32( curve.GetKey( k ).outTangent );
                    for ( UInt32 k=0; k<curve.GetKeyCount(); ++k )
                        dataWriter.WriteUInt8( static_cast< UInt8 >( curve.GetKey( k ).mode ) );
                }
                else
                {
                    WriteTrackData( dataWriter, static_cast< const CTAnimationValueTrack< Float32 >& >( track ) );
                }
            }
            record.dataSize = dataWriter.GetOffset() - record.dataOffset;
            record.Write( dir );
        }
        if ( dataWriter.HasFailed() || dir.HasFailed() )
            return Refuse( reason, "the key data does not fit" );
    }

    CORE::CDynamicBuffer infoChunk;
    {
        CORE::CBinaryWireWriter writer( infoChunk );
        writer.WriteFixed32( strings.Add( info.name ) );
        writer.WriteFloat32( info.duration );
        writer.WriteFloat32( info.frameRate );
        writer.WriteUInt8( info.loop ? 1 : 0 );
        writer.WriteUInt8( static_cast< UInt8 >( info.additiveKind ) );
        writer.WriteUInt8( static_cast< UInt8 >( info.space ) );
        writer.WriteUInt8( 0 );
        writer.WriteFloat32( info.additiveReferenceTime );
        writer.WriteFixed32( strings.Add( info.additiveReferenceClip ) );
        writer.WriteFixed32( strings.Add( info.profileId ) );
        writer.WriteFixed32( strings.Add( info.skeletonId ) );
        writer.WriteFixed64( info.skeletonHash );
    }

    CORE::CDynamicBuffer rootChunk;
    const CRootMotionTrack& root = clip.GetRootMotion();
    if ( !root.IsEmpty() )
    {
        CORE::CBinaryWireWriter writer( rootChunk );
        writer.WriteFixed32( root.GetFlags() );
        writer.WriteFloat32( root.GetRate() );
        writer.WriteFixed32( root.GetSampleCount() );
        WriteFloats( writer, root.GetXZ() );
        WriteFloats( writer, root.GetY() );
        WriteFloats( writer, root.GetYaw() );
    }

    CORE::CDynamicBuffer eventChunk;
    const CAnimationEventTrack& events = clip.GetEvents();
    if ( events.GetEventCount() > 0 )
    {
        CORE::CBinaryWireWriter writer( eventChunk );
        writer.WriteFixed32( events.GetEventCount() );
        for ( UInt32 i=0; i<events.GetEventCount(); ++i )
        {
            const CAnimationEventTrack::SEvent& event = events.GetEvent( i );
            writer.WriteFloat32( event.time );
            writer.WriteFixed32( strings.Add( events.GetEventName( i ) ) );
            writer.WriteFixed32( static_cast< UInt32 >( event.intValue ) );
            writer.WriteFloat32( event.floatValue );
            writer.WriteFixed32( event.stringIndex >= 0 ? strings.Add( events.GetEventString( i ) ) : NoString );
        }
    }

    CORE::CDynamicBuffer syncChunk;
    const CSyncMarkerTrack& markers = clip.GetSyncMarkers();
    if ( markers.GetMarkerCount() > 0 )
    {
        CORE::CBinaryWireWriter writer( syncChunk );
        writer.WriteFixed32( markers.GetMarkerCount() );
        for ( UInt32 i=0; i<markers.GetMarkerCount(); ++i )
        {
            writer.WriteFloat32( markers.GetMarker( i ).time );
            writer.WriteFixed32( strings.Add( markers.GetMarkerName( i ) ) );
        }
    }

    CORE::CDynamicBuffer chainChunk;
    if ( clip.GetChainCount() > 0 )
    {
        CORE::CBinaryWireWriter writer( chainChunk );
        writer.WriteFixed32( clip.GetChainCount() );
        for ( UInt32 i=0; i<clip.GetChainCount(); ++i )
        {
            const CAnimationClip::SChain& chain = clip.GetChain( i );
            writer.WriteFixed32( strings.Add( chain.role ) );
            writer.WriteFixed32( static_cast< UInt32 >( chain.arcFractions.size() ) );
            WriteFloats( writer, chain.arcFractions );
        }
    }

    CORE::CDynamicBuffer tagChunk;
    if ( !info.tags.empty() )
    {
        CORE::CBinaryWireWriter writer( tagChunk );
        writer.WriteFixed32( static_cast< UInt32 >( info.tags.size() ) );
        for ( size_t i=0; i<info.tags.size(); ++i )
            writer.WriteFixed32( strings.Add( info.tags[ i ] ) );
    }

    CORE::CDynamicBuffer provenanceChunk;
    if ( !info.licence.IsNULLOrEmpty() || !info.source.IsNULLOrEmpty() )
    {
        CORE::CBinaryWireWriter writer( provenanceChunk );
        writer.WriteFixed32( strings.Add( info.licence ) );
        writer.WriteFixed32( strings.Add( info.source ) );
    }

    CORE::CDynamicBuffer metaChunk;
    if ( clip.HasExtras() && !WriteExtras( clip.GetExtras(), metaChunk ) )
        return Refuse( reason, "the extras of the clip cannot be written, the data store codec \"json\" is needed" );

    CORE::CDynamicBuffer stringChunk;
    strings.Write( stringChunk );

    const UInt32 required = CAnimationChunkWriter::CHUNKFLAG_REQUIRED;
    AddChunk( file, "INFO", required, infoChunk );
    AddChunk( file, "STRS", required, stringChunk );
    AddChunk( file, "TDIR", required, directory );
    AddChunk( file, "DATA", required, data );
    AddOptionalChunk( file, "ROOT", rootChunk );
    AddOptionalChunk( file, "EVNT", eventChunk );
    AddOptionalChunk( file, "SYNC", syncChunk );
    AddOptionalChunk( file, "CHAI", chainChunk );
    AddOptionalChunk( file, "TAGS", tagChunk );
    AddOptionalChunk( file, "PROV", provenanceChunk );
    AddOptionalChunk( file, "META", metaChunk );
    for ( UInt32 i=0; i<clip.GetOpaqueChunkCount(); ++i )
    {
        // a META chunk that was kept because it could not be read gives way to extras that are set now
        const CAnimationClip::SOpaqueChunk& opaque = clip.GetOpaqueChunk( i );
        if ( IsKnownChunk( opaque.fourCC ) && !( CAnimationChunkWriter::MakeFourCC( "META" ) == opaque.fourCC && 0 == metaChunk.GetDataSize() ) )
            continue;
        file.AddChunk( opaque.fourCC, opaque.flags, opaque.data.GetConstBufferPtr(), opaque.data.GetDataSize() );
    }

    UInt32 fileFlags = 0;
    if ( ANIMATIONCLIPSPACE_ROLE == info.space )
        fileFlags |= FILEFLAG_ROLE_SPACE;
    if ( ANIMATIONADDITIVEKIND_NONE != info.additiveKind )
        fileFlags |= FILEFLAG_ADDITIVE;
    if ( !root.IsEmpty() )
        fileFlags |= FILEFLAG_ROOT_MOTION;
    if ( !file.Write( Magic, VersionMajor, VersionMinor, fileFlags, out ) )
        return Refuse( reason, "the file does not fit" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGucAnimBinaryCodec::ReadClipFromMemory( const void* data, UInt32 size, CAnimationClip& clip, CORE::CString& reason ) const
{GUCEF_TRACE;

    CAnimationChunkReader file;
    if ( !file.Open( data, size, Magic, VersionMajor, reason ) )
        return false;

    // unknown chunks first: a required one means the file cannot be understood
    CAnimationClip result;
    for ( UInt32 i=0; i<file.GetChunkCount(); ++i )
    {
        const CAnimationChunkReader::SChunk& chunk = file.GetChunk( i );
        if ( IsKnownChunk( chunk.fourCC ) )
        {
            if ( file.FindChunk( chunk.fourCC ) != &chunk )
                return Refuse( reason, "a chunk occurs twice" );
        }
        else
        {
            if ( 0 != ( chunk.flags & CAnimationChunkWriter::CHUNKFLAG_REQUIRED ) )
                return Refuse( reason, "the file has a required chunk that this version does not know" );
            result.AddOpaqueChunk( chunk.fourCC, chunk.flags, chunk.data, chunk.size );
        }
    }

    const CAnimationChunkReader::SChunk* infoChunk = FindChunk( file, "INFO" );
    const CAnimationChunkReader::SChunk* stringChunk = FindChunk( file, "STRS" );
    const CAnimationChunkReader::SChunk* directoryChunk = FindChunk( file, "TDIR" );
    const CAnimationChunkReader::SChunk* dataChunk = FindChunk( file, "DATA" );
    if ( GUCEF_NULL == infoChunk || GUCEF_NULL == stringChunk || GUCEF_NULL == directoryChunk || GUCEF_NULL == dataChunk )
        return Refuse( reason, "one of the chunks INFO, STRS, TDIR and DATA is missing" );

    CStringTable strings;
    if ( !strings.Read( stringChunk->data, stringChunk->size ) )
        return Refuse( reason, "the string table is invalid" );

    CAnimationClipInfo& info = result.GetInfo();
    if ( !ParseInfoChunk( infoChunk->data, infoChunk->size, strings, info ) )
        return Refuse( reason, "the INFO chunk is invalid" );

    {
        CORE::CBinaryWireReader reader( directoryChunk->data, directoryChunk->size );
        UInt32 trackCount = 0;
        if ( !reader.ReadFixed32( trackCount ) || trackCount > reader.GetRemaining() / STrackRecord::Size )
            return Refuse( reason, "the track directory is shorter than its track count" );
        UInt32 previousEnd = 0;
        for ( UInt32 i=0; i<trackCount; ++i )
        {
            STrackRecord record;
            CORE::CString target;
            if ( !record.Read( reader ) || !strings.Get( record.nameIndex, target ) ||
                 record.channel >= ANIMATIONTRACKCHANNEL_COUNT || record.encoding >= ANIMATIONTRACKENCODING_COUNT ||
                 record.targetKind != GetTargetKind( static_cast< TAnimationTrackChannel >( record.channel ), info.space ) )
                return Refuse( reason, "a track record is invalid" );
            if ( record.dataOffset > dataChunk->size || record.dataSize > dataChunk->size - record.dataOffset )
                return Refuse( reason, "the data of a track lies outside the DATA chunk" );
            if ( record.dataOffset < previousEnd )
                return Refuse( reason, "the data blocks of tracks overlap or are out of order" );
            previousEnd = record.dataOffset + record.dataSize;
            if ( !ReadTrack( record, dataChunk->data + record.dataOffset, target, result ) )
                return Refuse( reason, "the data of a track is invalid or the track is repeated" );
        }
    }

    const CAnimationChunkReader::SChunk* chunk = FindChunk( file, "ROOT" );
    if ( GUCEF_NULL != chunk )
    {
        CORE::CBinaryWireReader reader( chunk->data, chunk->size );
        UInt32 flags = 0;
        Float32 rate = 0.0f;
        UInt32 count = 0;
        reader.ReadFixed32( flags );
        reader.ReadFloat32( rate );
        reader.ReadFixed32( count );
        const UInt32 xzCount = 0 != ( flags & CRootMotionTrack::ROOTMOTIONFLAG_EXTRACT_XZ ) ? 2 : 0;
        const UInt32 yCount = 0 != ( flags & CRootMotionTrack::ROOTMOTIONFLAG_EXTRACT_Y ) ? 1 : 0;
        const UInt32 yawCount = 0 != ( flags & CRootMotionTrack::ROOTMOTIONFLAG_EXTRACT_YAW ) ? 1 : 0;
        const UInt32 perSample = ( xzCount + yCount + yawCount ) * 4;
        TFloats xz;
        TFloats y;
        TFloats yaw;
        if ( reader.HasFailed() || 0 == perSample || count > reader.GetRemaining() / perSample ||
             !ReadFloats( reader, count * xzCount, xz ) || !ReadFloats( reader, count * yCount, y ) || !ReadFloats( reader, count * yawCount, yaw ) ||
             !result.GetRootMotion().Set( rate, count, Data( xz ), Data( y ), Data( yaw ), flags ) )
            return Refuse( reason, "the ROOT chunk is invalid" );
    }

    chunk = FindChunk( file, "EVNT" );
    if ( GUCEF_NULL != chunk )
    {
        CORE::CBinaryWireReader reader( chunk->data, chunk->size );
        UInt32 count = 0;
        if ( !reader.ReadFixed32( count ) || count > reader.GetRemaining() / 20 )
            return Refuse( reason, "the EVNT chunk is shorter than its event count" );
        for ( UInt32 i=0; i<count; ++i )
        {
            Float32 time = 0.0f;
            UInt32 name = 0;
            UInt32 intValue = 0;
            Float32 floatValue = 0.0f;
            UInt32 payload = 0;
            reader.ReadFloat32( time );
            reader.ReadFixed32( name );
            reader.ReadFixed32( intValue );
            reader.ReadFloat32( floatValue );
            reader.ReadFixed32( payload );
            CORE::CString nameText;
            CORE::CString payloadText;
            if ( reader.HasFailed() || !strings.Get( name, nameText ) || ( NoString != payload && !strings.Get( payload, payloadText ) ) ||
                 !result.GetEvents().AddEvent( time, nameText, static_cast< Int32 >( intValue ), floatValue, payloadText ) )
                return Refuse( reason, "an event is invalid" );
        }
    }

    chunk = FindChunk( file, "SYNC" );
    if ( GUCEF_NULL != chunk )
    {
        CORE::CBinaryWireReader reader( chunk->data, chunk->size );
        UInt32 count = 0;
        if ( !reader.ReadFixed32( count ) || count > reader.GetRemaining() / 8 )
            return Refuse( reason, "the SYNC chunk is shorter than its marker count" );
        for ( UInt32 i=0; i<count; ++i )
        {
            Float32 time = 0.0f;
            UInt32 name = 0;
            reader.ReadFloat32( time );
            reader.ReadFixed32( name );
            CORE::CString nameText;
            if ( reader.HasFailed() || !strings.Get( name, nameText ) || !result.GetSyncMarkers().AddMarker( time, nameText ) )
                return Refuse( reason, "a sync marker is invalid" );
        }
    }

    chunk = FindChunk( file, "CHAI" );
    if ( GUCEF_NULL != chunk )
    {
        CORE::CBinaryWireReader reader( chunk->data, chunk->size );
        UInt32 count = 0;
        if ( !reader.ReadFixed32( count ) || count > reader.GetRemaining() / 8 )
            return Refuse( reason, "the CHAI chunk is shorter than its chain count" );
        for ( UInt32 i=0; i<count; ++i )
        {
            UInt32 role = 0;
            UInt32 samples = 0;
            reader.ReadFixed32( role );
            reader.ReadFixed32( samples );
            CORE::CString roleText;
            TFloats fractions;
            if ( reader.HasFailed() || !strings.Get( role, roleText ) || samples > reader.GetRemaining() / 4 ||
                 !ReadFloats( reader, samples, fractions ) || !result.AddChain( roleText, Data( fractions ), samples ) )
                return Refuse( reason, "a chain is invalid" );
        }
    }

    chunk = FindChunk( file, "TAGS" );
    if ( GUCEF_NULL != chunk && !ParseTagsChunk( chunk->data, chunk->size, strings, info, reason ) )
        return false;

    chunk = FindChunk( file, "PROV" );
    if ( GUCEF_NULL != chunk && !ParseProvenanceChunk( chunk->data, chunk->size, strings, info ) )
        return Refuse( reason, "the PROV chunk is invalid" );

    chunk = FindChunk( file, "META" );
    if ( GUCEF_NULL != chunk )
    {
        if ( !CAnimationJsonCodec::IsAvailable() )
        {
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "GucAnimBinaryCodec: Clip \"" << info.name << "\" has extras but there is no data store codec \"json\", they are kept unread" );
            result.AddOpaqueChunk( chunk->fourCC, chunk->flags, chunk->data, chunk->size );
        }
        else
        if ( !ReadExtras( chunk->data, chunk->size, result.GetExtras() ) )
            return Refuse( reason, "the META chunk is invalid" );
    }

    CORE::CString invalid;
    if ( !result.Validate( &invalid ) )
        return Refuse( reason, CORE::CString( "the clip is invalid: " ) + invalid );
    clip = result;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGucAnimBinaryCodec::ReadClipInfo( CORE::CIOAccess& in, CAnimationClipInfo& info, UInt32& fileFlags, UInt32& rootMotionFlags, CORE::CString& reason ) const
{GUCEF_TRACE;

    fileFlags = 0;
    rootMotionFlags = 0;
    const UInt64 start = in.Tell();
    const UInt64 total = in.GetSize();
    if ( total < start + CAnimationChunkWriter::HeaderSize )
        return Refuse( reason, "the data ends inside the header" );
    const UInt64 fileSize = total - start;

    CORE::CDynamicBuffer header;
    UInt32 tableEnd = 0;
    if ( !ReadRange( in, start, CAnimationChunkWriter::HeaderSize, header ) )
        return Refuse( reason, "the header cannot be read" );
    if ( !CAnimationChunkReader::ReadTableSize( header.GetConstBufferPtr(), header.GetDataSize(), fileSize, Magic, VersionMajor, tableEnd, reason ) )
        return false;
    // a table of more chunks than the format could ever hold is no reason to allocate for it
    if ( tableEnd > CAnimationChunkWriter::HeaderSize + 4096 * CAnimationChunkWriter::ChunkEntrySize )
        return Refuse( reason, "the chunk table is too large" );
    CORE::CDynamicBuffer table;
    if ( !ReadRange( in, start, tableEnd, table ) )
        return Refuse( reason, "the chunk table cannot be read" );
    CAnimationChunkReader::TEntryVector entries;
    UInt16 versionMinor = 0;
    if ( !CAnimationChunkReader::ReadTable( table.GetConstBufferPtr(), table.GetDataSize(), fileSize, Magic, VersionMajor, entries, versionMinor, fileFlags, reason ) )
        return false;
    for ( size_t i=0; i<entries.size(); ++i )
    {
        if ( !IsKnownChunk( entries[ i ].fourCC ) )
        {
            if ( 0 != ( entries[ i ].flags & CAnimationChunkWriter::CHUNKFLAG_REQUIRED ) )
                return Refuse( reason, "the file has a required chunk that this version does not know" );
            continue;
        }
        for ( size_t k=0; k<i; ++k )
            if ( entries[ k ].fourCC == entries[ i ].fourCC )
                return Refuse( reason, "a chunk occurs twice" );
    }

    CAnimationClipInfo result;
    CORE::CDynamicBuffer chunk;
    bool present = false;
    CStringTable strings;
    if ( !ReadChunk( in, entries, "STRS", start, chunk, present, reason ) )
        return false;
    if ( !present || !strings.Read( chunk.GetConstBufferPtr(), chunk.GetDataSize() ) )
        return Refuse( reason, "the string table is missing or invalid" );
    if ( !ReadChunk( in, entries, "INFO", start, chunk, present, reason ) )
        return false;
    if ( !present || !ParseInfoChunk( chunk.GetConstBufferPtr(), chunk.GetDataSize(), strings, result ) )
        return Refuse( reason, "the INFO chunk is missing or invalid" );
    if ( !( result.duration >= 0.0f ) || !( result.duration <= 3.0e38f ) || !( result.frameRate >= 0.0f ) || !( result.frameRate <= 3.0e38f ) )
        return Refuse( reason, "the INFO chunk is invalid" );
    if ( !ReadChunk( in, entries, "TAGS", start, chunk, present, reason ) )
        return false;
    if ( present && !ParseTagsChunk( chunk.GetConstBufferPtr(), chunk.GetDataSize(), strings, result, reason ) )
        return false;
    if ( !ReadChunk( in, entries, "PROV", start, chunk, present, reason ) )
        return false;
    if ( present && !ParseProvenanceChunk( chunk.GetConstBufferPtr(), chunk.GetDataSize(), strings, result ) )
        return Refuse( reason, "the PROV chunk is invalid" );

    const UInt32 rootCode = CAnimationChunkWriter::MakeFourCC( "ROOT" );
    for ( size_t i=0; i<entries.size(); ++i )
    {
        if ( entries[ i ].fourCC != rootCode )
            continue;
        if ( entries[ i ].size < 4 || !ReadRange( in, start + entries[ i ].offset, 4, chunk ) )
            return Refuse( reason, "the ROOT chunk is invalid" );
        CORE::CBinaryWireReader reader( chunk.GetConstBufferPtr(), 4 );
        reader.ReadFixed32( rootMotionFlags );
    }
    info = result;
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
