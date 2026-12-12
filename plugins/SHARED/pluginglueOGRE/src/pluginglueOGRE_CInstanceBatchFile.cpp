/*
 *  pluginglueOGRE: The instance batches of a scene: many copies of one mesh as flat transform lists, the data of a ".gupinst" file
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

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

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

#include "pluginglueOGRE_CInstanceBatchFile.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const UInt32 CInstanceBatchFile::FormatVersion;
const UInt32 CInstanceBatchFile::FloatsPerInstance;
const char* const CInstanceBatchFile::FileExtension = "gupinst";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const char Magic[ 4 ] = { 'G', 'U', 'P', 'I' };

/** The bytes of the smallest batch: three empty strings, the material count, three floats, the flag, the type, the origin, the bounds and the count */
const UInt64 MinimumBatchBytes = 3 * 4 + 4 + 3 * 4 + 1 + 4 + 3 * 8 + 6 * 4 + 4;

/** Writes numbers as little endian bytes whatever the byte order of the machine */
class CLittleEndianWriter
{
    public:

    explicit CLittleEndianWriter( CORE::CIOAccess& out ) : m_out( out ), m_ok( true ) {}

    bool IsOk( void ) const { return m_ok; }

    void Bytes( const void* data, UInt32 size ) { if ( m_ok && size > 0 ) m_ok = 1 == m_out.Write( data, size, 1 ); }

    void U8( UInt8 value ) { Bytes( &value, 1 ); }

    void U32( UInt32 value )
    {
        const UInt8 bytes[ 4 ] = { (UInt8) ( value & 0xFF ), (UInt8) ( ( value >> 8 ) & 0xFF ), (UInt8) ( ( value >> 16 ) & 0xFF ), (UInt8) ( ( value >> 24 ) & 0xFF ) };
        Bytes( bytes, 4 );
    }

    void I32( Int32 value ) { U32( (UInt32) value ); }

    void F32( Float32 value )
    {
        UInt32 bits = 0;
        memcpy( &bits, &value, sizeof( bits ) );
        U32( bits );
    }

    void F64( Float64 value )
    {
        UInt64 bits = 0;
        memcpy( &bits, &value, sizeof( bits ) );
        U32( (UInt32) ( bits & 0xFFFFFFFFu ) );
        U32( (UInt32) ( bits >> 32 ) );
    }

    void String( const CORE::CString& text )
    {
        U32( text.Length() );
        Bytes( text.C_String(), text.Length() );
    }

    private:

    CORE::CIOAccess& m_out;
    bool m_ok;
};

/** Reads little endian numbers from bytes in memory; a read past the end sets the failure and gives zeros */
class CLittleEndianReader
{
    public:

    CLittleEndianReader( const UInt8* data, UInt64 size ) : m_data( data ), m_size( size ), m_position( 0 ), m_ok( true ) {}

    bool IsOk( void ) const { return m_ok; }

    UInt64 GetLeft( void ) const { return m_size - m_position; }

    bool Take( UInt64 size )
    {
        if ( !m_ok || size > GetLeft() )
        {
            m_ok = false;
            return false;
        }
        return true;
    }

    UInt8 U8( void ) { if ( !Take( 1 ) ) return 0; return m_data[ m_position++ ]; }

    UInt32 U32( void )
    {
        if ( !Take( 4 ) )
            return 0;
        const UInt8* p = m_data + m_position;
        m_position += 4;
        return (UInt32) p[ 0 ] | ( (UInt32) p[ 1 ] << 8 ) | ( (UInt32) p[ 2 ] << 16 ) | ( (UInt32) p[ 3 ] << 24 );
    }

    Int32 I32( void ) { return (Int32) U32(); }

    Float32 F32( void )
    {
        const UInt32 bits = U32();
        Float32 value = 0.0f;
        memcpy( &value, &bits, sizeof( value ) );
        return value;
    }

    Float64 F64( void )
    {
        const UInt64 low = U32();
        const UInt64 high = U32();
        const UInt64 bits = low | ( high << 32 );
        Float64 value = 0.0;
        memcpy( &value, &bits, sizeof( value ) );
        return value;
    }

    bool String( CORE::CString& text )
    {
        const UInt32 length = U32();
        if ( !Take( length ) )
            return false;
        text.Set( reinterpret_cast< const char* >( m_data + m_position ), length );
        m_position += length;
        return true;
    }

    private:

    const UInt8* m_data;
    UInt64 m_size;
    UInt64 m_position;
    bool m_ok;
};

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CInstanceBatchFile::SBatch::SBatch( void )
    : name()
    , mesh()
    , source()
    , materials()
    , visibleFrom( 0.0f )
    , visibleTo( 0.0f )
    , windDisableDistance( 0.0f )
    , castShadows( true )
    , foliageType( -1 )
    , transforms()
{GUCEF_TRACE;

    for ( UInt32 a=0; a<3; ++a )
    {
        origin[ a ] = 0.0;
        boundsMin[ a ] = 0.0f;
        boundsMax[ a ] = 0.0f;
    }
}

/*-------------------------------------------------------------------------*/

UInt32
CInstanceBatchFile::SBatch::GetInstanceCount( void ) const
{GUCEF_TRACE;

    return (UInt32) ( transforms.size() / FloatsPerInstance );
}

/*-------------------------------------------------------------------------*/

void
CInstanceBatchFile::SBatch::AddInstance( const Float32 position[ 3 ], const Float32 rotation[ 4 ], const Float32 scale[ 3 ] )
{GUCEF_TRACE;

    for ( UInt32 c=0; c<3; ++c )
        transforms.push_back( position[ c ] );
    for ( UInt32 c=0; c<4; ++c )
        transforms.push_back( rotation[ c ] );
    for ( UInt32 c=0; c<3; ++c )
        transforms.push_back( scale[ c ] );
}

/*-------------------------------------------------------------------------*/

CInstanceBatchFile::CInstanceBatchFile( void )
    : batches()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CInstanceBatchFile::ComputeOriginAndBounds( SBatch& batch )
{GUCEF_TRACE;

    const UInt32 count = batch.GetInstanceCount();
    if ( 0 == count )
    {
        for ( UInt32 a=0; a<3; ++a )
        {
            batch.origin[ a ] = 0.0;
            batch.boundsMin[ a ] = batch.boundsMax[ a ] = 0.0f;
        }
        return;
    }

    // the world positions: the stored ones plus the origin they are relative to
    Float64 low[ 3 ];
    Float64 high[ 3 ];
    for ( UInt32 a=0; a<3; ++a )
        low[ a ] = high[ a ] = batch.origin[ a ] + batch.transforms[ a ];
    for ( UInt32 i=1; i<count; ++i )
        for ( UInt32 a=0; a<3; ++a )
        {
            const Float64 value = batch.origin[ a ] + batch.transforms[ i * FloatsPerInstance + a ];
            if ( value < low[ a ] ) low[ a ] = value;
            if ( value > high[ a ] ) high[ a ] = value;
        }

    Float64 origin[ 3 ];
    for ( UInt32 a=0; a<3; ++a )
        origin[ a ] = floor( ( low[ a ] + high[ a ] ) * 0.5 + 0.5 );

    // the move is applied to the positions as doubles so that a batch far from the origin does not lose its digits
    for ( UInt32 i=0; i<count; ++i )
        for ( UInt32 a=0; a<3; ++a )
        {
            Float32& position = batch.transforms[ i * FloatsPerInstance + a ];
            position = (Float32) ( batch.origin[ a ] + position - origin[ a ] );
        }
    for ( UInt32 a=0; a<3; ++a )
    {
        batch.origin[ a ] = origin[ a ];
        batch.boundsMin[ a ] = (Float32) ( low[ a ] - origin[ a ] );
        batch.boundsMax[ a ] = (Float32) ( high[ a ] - origin[ a ] );
    }
}

/*-------------------------------------------------------------------------*/

bool
CInstanceBatchFile::Save( CORE::CIOAccess& out ) const
{GUCEF_TRACE;

    CLittleEndianWriter writer( out );
    writer.Bytes( Magic, 4 );
    writer.U32( FormatVersion );
    writer.U32( (UInt32) batches.size() );
    for ( size_t b=0; b<batches.size(); ++b )
    {
        const SBatch& batch = batches[ b ];
        writer.String( batch.name );
        writer.String( batch.mesh );
        writer.String( batch.source );
        writer.U32( (UInt32) batch.materials.size() );
        for ( size_t m=0; m<batch.materials.size(); ++m )
            writer.String( batch.materials[ m ] );
        writer.F32( batch.visibleFrom );
        writer.F32( batch.visibleTo );
        writer.F32( batch.windDisableDistance );
        writer.U8( batch.castShadows ? 1 : 0 );
        writer.I32( batch.foliageType );
        for ( UInt32 a=0; a<3; ++a )
            writer.F64( batch.origin[ a ] );
        for ( UInt32 a=0; a<3; ++a )
            writer.F32( batch.boundsMin[ a ] );
        for ( UInt32 a=0; a<3; ++a )
            writer.F32( batch.boundsMax[ a ] );
        const UInt32 count = batch.GetInstanceCount();
        writer.U32( count );
        for ( size_t f=0; f<(size_t) count * FloatsPerInstance; ++f )
            writer.F32( batch.transforms[ f ] );
    }
    return writer.IsOk();
}

/*-------------------------------------------------------------------------*/

bool
CInstanceBatchFile::Load( CORE::CIOAccess& in, CORE::CString& problem )
{GUCEF_TRACE;

    // the stream is read as a whole: the counts are checked against what is there
    const UInt64 size = in.GetSize() - in.Tell();
    if ( size < 12 || size > 0xFFFFFFFFull )
    {
        problem = "the data is too short or too long to be an instance batch file";
        return false;
    }
    CORE::CDynamicBuffer buffer( (UInt32) size, true );
    if ( in.Read( buffer.GetBufferPtr(), (UInt32) size, 1 ) != 1 )
    {
        problem = "the data cannot be read";
        return false;
    }
    CLittleEndianReader reader( static_cast< const UInt8* >( buffer.GetConstBufferPtr() ), size );

    char magic[ 4 ];
    for ( UInt32 c=0; c<4; ++c )
        magic[ c ] = (char) reader.U8();
    if ( 0 != memcmp( magic, Magic, 4 ) )
    {
        problem = "the data does not start with GUPI: it is no instance batch file";
        return false;
    }
    const UInt32 version = reader.U32();
    if ( version < 1 || version > FormatVersion )
    {
        problem = "the instance batch file has version " + CORE::UInt32ToString( version ) + ", this build reads up to version " + CORE::UInt32ToString( FormatVersion );
        return false;
    }
    const UInt32 batchCount = reader.U32();
    if ( (UInt64) batchCount * MinimumBatchBytes > reader.GetLeft() )
    {
        problem = "the file names " + CORE::UInt32ToString( batchCount ) + " batches, which do not fit in its " + CORE::UInt64ToString( size ) + " bytes";
        return false;
    }

    TBatchVector parsed;
    for ( UInt32 b=0; b<batchCount; ++b )
    {
        SBatch batch;
        reader.String( batch.name );
        reader.String( batch.mesh );
        reader.String( batch.source );
        const UInt32 materialCount = reader.U32();
        if ( !reader.IsOk() || (UInt64) materialCount * 4 > reader.GetLeft() )
        {
            problem = "the batch " + CORE::UInt32ToString( b ) + " ends early or names more materials than fit";
            return false;
        }
        for ( UInt32 m=0; m<materialCount; ++m )
        {
            CORE::CString material;
            reader.String( material );
            batch.materials.push_back( material );
        }
        batch.visibleFrom = reader.F32();
        batch.visibleTo = reader.F32();
        batch.windDisableDistance = reader.F32();
        batch.castShadows = 0 != reader.U8();
        batch.foliageType = reader.I32();
        for ( UInt32 a=0; a<3; ++a )
            batch.origin[ a ] = reader.F64();
        for ( UInt32 a=0; a<3; ++a )
            batch.boundsMin[ a ] = reader.F32();
        for ( UInt32 a=0; a<3; ++a )
            batch.boundsMax[ a ] = reader.F32();
        const UInt32 count = reader.U32();
        if ( !reader.IsOk() || (UInt64) count * FloatsPerInstance * 4 > reader.GetLeft() )
        {
            problem = "the batch " + CORE::UInt32ToString( b ) + " ends early or holds " + CORE::UInt32ToString( count ) + " instances, which do not fit in the bytes that are left";
            return false;
        }
        batch.transforms.resize( (size_t) count * FloatsPerInstance );
        for ( size_t f=0; f<batch.transforms.size(); ++f )
            batch.transforms[ f ] = reader.F32();
        if ( !reader.IsOk() )
        {
            problem = "the batch " + CORE::UInt32ToString( b ) + " ends early";
            return false;
        }
        parsed.push_back( batch );
    }
    batches = parsed;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CInstanceBatchFile::SaveFile( const CORE::CString& vfsPath, CORE::CString& problem ) const
{GUCEF_TRACE;

    CORE::CDynamicBuffer buffer;
    CORE::CDynamicBufferAccess access( buffer );
    if ( !Save( access ) )
    {
        problem = "the instance batches cannot be written";
        return false;
    }
    if ( !VFS::CVfsGlobal::Instance()->GetVfs().StoreAsFile( vfsPath, buffer, 0, true ) )
    {
        problem = "the file " + vfsPath + " cannot be written";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CInstanceBatchFile::LoadFile( const CORE::CString& vfsPath, CORE::CString& problem )
{GUCEF_TRACE;

    CORE::CDynamicBuffer buffer;
    if ( !VFS::CVfsGlobal::Instance()->GetVfs().LoadFile( buffer, vfsPath, "rb" ) )
    {
        problem = "the file " + vfsPath + " cannot be read";
        return false;
    }
    CORE::CDynamicBufferAccess access( buffer );
    if ( !Load( access, problem ) )
    {
        problem = "the file " + vfsPath + ": " + problem;
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
