/*
 *  pluginglueOGRE: The arrays of the baked lighting of a scene: light probe fields and per instance lightmap biases, the
 *  data of a ".gupprobes" file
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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#ifndef GUCEF_CORE_CBINARYWIREWRITER_H
#include "gucefCORE_CBinaryWireWriter.h"
#define GUCEF_CORE_CBINARYWIREWRITER_H
#endif /* GUCEF_CORE_CBINARYWIREWRITER_H ? */

#ifndef GUCEF_CORE_CBINARYWIREREADER_H
#include "gucefCORE_CBinaryWireReader.h"
#define GUCEF_CORE_CBINARYWIREREADER_H
#endif /* GUCEF_CORE_CBINARYWIREREADER_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#include "pluginglueOGRE_CBakedLightingData.h"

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

const UInt32 CBakedLightingData::FormatVersion;
const char* const CBakedLightingData::FileExtension = "gupprobes";

namespace {

const char Magic[ 4 ] = { 'G', 'U', 'P', 'P' };
const UInt32 HeaderSize = 8;            /**< magic and version */
const UInt32 BlockHeaderSize = 8;       /**< kind and payload length */

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

UInt64
Product( const Int32 dims[ 3 ] )
{
    if ( dims[ 0 ] <= 0 || dims[ 1 ] <= 0 || dims[ 2 ] <= 0 )
        return 0;
    return (UInt64) dims[ 0 ] * (UInt64) dims[ 1 ] * (UInt64) dims[ 2 ];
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
WriteFloats( CORE::CBinaryWireWriter& writer, const CBakedLightingData::TFloatVector& values )
{GUCEF_TRACE;

    for ( size_t i=0; i<values.size(); ++i )
        writer.WriteFloat32( values[ i ] );
}

/*-------------------------------------------------------------------------*/

void
WriteInts( CORE::CBinaryWireWriter& writer, const Int32* values, size_t count )
{GUCEF_TRACE;

    for ( size_t i=0; i<count; ++i )
        writer.WriteFixed32( (UInt32) values[ i ] );
}

/*-------------------------------------------------------------------------*/

/** Reads 'count' floats after checking that they fit in what is left */
bool
ReadFloats( CORE::CBinaryWireReader& reader, UInt64 count, CBakedLightingData::TFloatVector& values )
{GUCEF_TRACE;

    if ( count * 4 > reader.GetRemaining() )
        return reader.Fail();
    values.resize( (size_t) count );
    for ( size_t i=0; i<values.size(); ++i )
        if ( !reader.ReadFloat32( values[ i ] ) )
            return false;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
ReadFloats( CORE::CBinaryWireReader& reader, Float32* values, UInt32 count )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<count; ++i )
        if ( !reader.ReadFloat32( values[ i ] ) )
            return false;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
ReadInts( CORE::CBinaryWireReader& reader, Int32* values, UInt32 count )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<count; ++i )
    {
        UInt32 value = 0;
        if ( !reader.ReadFixed32( value ) )
            return false;
        values[ i ] = (Int32) value;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** Writes the payload of a field block */
void
WriteFieldPayload( CORE::CBinaryWireWriter& writer, const CBakedLightingData::CProbeField& field )
{GUCEF_TRACE;

    writer.WriteFixed32( (UInt32) field.shEncoding );
    WriteFloats( writer, field.basis, 9 );
    switch ( field.kind )
    {
        case CBakedLightingData::BLOCKKIND_TETRAHEDRA:
        {
            writer.WriteFixed32( field.GetProbeCount() );
            WriteFloats( writer, field.positions );
            WriteFloats( writer, field.sh );
            writer.WriteFixed32( (UInt32) ( field.cells.size() / 8 ) );
            for ( size_t i=0; i<field.cells.size(); ++i )
                writer.WriteFixed32( (UInt32) field.cells[ i ] );
            writer.WriteFixed32( (UInt32) ( field.hullRays.size() / 3 ) );
            WriteFloats( writer, field.hullRays );
            break;
        }
        case CBakedLightingData::BLOCKKIND_SAMPLES:
        {
            writer.WriteFixed32( field.GetProbeCount() );
            WriteFloats( writer, field.positions );
            WriteFloats( writer, field.sh );
            WriteFloats( writer, field.radii );
            break;
        }
        case CBakedLightingData::BLOCKKIND_GRID:
        {
            WriteInts( writer, field.gridDims, 3 );
            WriteFloats( writer, field.boundsMin, 3 );
            WriteFloats( writer, field.boundsMax, 3 );
            WriteFloats( writer, field.sh );
            break;
        }
        case CBakedLightingData::BLOCKKIND_BRICKS:
        {
            WriteInts( writer, field.indirectionDims, 3 );
            writer.WriteFixed32( (UInt32) field.brickSize );
            WriteInts( writer, field.brickDataDims, 3 );
            WriteFloats( writer, field.boundsMin, 3 );
            WriteFloats( writer, field.boundsMax, 3 );
            UInt32 layerCount = 0;
            for ( UInt32 l=0; l<CBakedLightingData::VOLUMELAYER_COUNT; ++l )
                if ( field.layers[ l ].GetDataSize() > 0 )
                    ++layerCount;
            writer.WriteFixed32( layerCount );
            for ( UInt32 l=0; l<CBakedLightingData::VOLUMELAYER_COUNT; ++l )
                if ( field.layers[ l ].GetDataSize() > 0 )
                {
                    writer.WriteFixed32( l );
                    writer.WriteFixed32( field.layers[ l ].GetDataSize() );
                    writer.WriteBytes( field.layers[ l ].GetConstBufferPtr(), field.layers[ l ].GetDataSize() );
                }
            break;
        }
        default:
            break;
    }
}

/*-------------------------------------------------------------------------*/

/** Reads the payload of a field block of 'kind'; the reader holds exactly the payload */
bool
ReadFieldPayload( CORE::CBinaryWireReader& reader, CBakedLightingData::EBlockKind kind, CBakedLightingData::CProbeField& field, CORE::CString& problem )
{GUCEF_TRACE;

    field.kind = kind;
    UInt32 encoding = 0;
    if ( !reader.ReadFixed32( encoding ) || encoding >= CBakedLightingData::SHENCODING_COUNT || !ReadFloats( reader, field.basis, 9 ) )
    {
        problem = "a probe field has an unknown coefficient encoding or ends early";
        return false;
    }
    field.shEncoding = (CBakedLightingData::EShEncoding) encoding;
    UInt32 count = 0;
    switch ( kind )
    {
        case CBakedLightingData::BLOCKKIND_TETRAHEDRA:
        {
            UInt32 cellCount = 0;
            UInt32 rayCount = 0;
            if ( !reader.ReadFixed32( count ) || !ReadFloats( reader, (UInt64) count * 3, field.positions ) ||
                 !ReadFloats( reader, (UInt64) count * 27, field.sh ) || !reader.ReadFixed32( cellCount ) ||
                 (UInt64) cellCount * 32 > reader.GetRemaining() )
            {
                problem = "a tetrahedra field holds more probes or cells than fit in its block";
                return false;
            }
            field.cells.resize( (size_t) cellCount * 8 );
            if ( !ReadInts( reader, field.cells.empty() ? GUCEF_NULL : &field.cells[ 0 ], cellCount * 8 ) ||
                 !reader.ReadFixed32( rayCount ) || !ReadFloats( reader, (UInt64) rayCount * 3, field.hullRays ) )
            {
                problem = "a tetrahedra field holds more hull rays than fit in its block";
                return false;
            }
            break;
        }
        case CBakedLightingData::BLOCKKIND_SAMPLES:
        {
            if ( !reader.ReadFixed32( count ) || !ReadFloats( reader, (UInt64) count * 3, field.positions ) ||
                 !ReadFloats( reader, (UInt64) count * 27, field.sh ) || !ReadFloats( reader, count, field.radii ) )
            {
                problem = "a sample field holds more samples than fit in its block";
                return false;
            }
            break;
        }
        case CBakedLightingData::BLOCKKIND_GRID:
        {
            if ( !ReadInts( reader, field.gridDims, 3 ) || !ReadFloats( reader, field.boundsMin, 3 ) || !ReadFloats( reader, field.boundsMax, 3 ) ||
                 0 == Product( field.gridDims ) || !ReadFloats( reader, Product( field.gridDims ) * 27, field.sh ) )
            {
                problem = "a grid field has no size or more probes than fit in its block";
                return false;
            }
            break;
        }
        case CBakedLightingData::BLOCKKIND_BRICKS:
        {
            UInt32 brickSize = 0;
            UInt32 layerCount = 0;
            if ( !ReadInts( reader, field.indirectionDims, 3 ) || !reader.ReadFixed32( brickSize ) || !ReadInts( reader, field.brickDataDims, 3 ) ||
                 !ReadFloats( reader, field.boundsMin, 3 ) || !ReadFloats( reader, field.boundsMax, 3 ) || !reader.ReadFixed32( layerCount ) )
            {
                problem = "a brick field ends early";
                return false;
            }
            field.brickSize = (Int32) brickSize;
            for ( UInt32 l=0; l<layerCount; ++l )
            {
                UInt32 id = 0;
                UInt32 length = 0;
                if ( !reader.ReadFixed32( id ) || !reader.ReadFixed32( length ) || length > reader.GetRemaining() )
                {
                    problem = "a layer of a brick field is longer than its block";
                    return false;
                }
                if ( id < CBakedLightingData::VOLUMELAYER_COUNT )
                {
                    field.layers[ id ].SetDataSize( length );
                    if ( length > 0 && !reader.ReadBytes( field.layers[ id ].GetBufferPtr(), length ) )
                        return false;
                }
                else
                if ( !reader.SkipBytes( length ) )
                    return false;
            }
            break;
        }
        default:
            break;
    }
    return field.Validate( problem );
}

/*-------------------------------------------------------------------------*/

/** The payload of a field, written to measure it */
UInt32
GetFieldPayloadLength( const CBakedLightingData::CProbeField& field )
{GUCEF_TRACE;

    CORE::CDynamicBuffer buffer;
    CORE::CBinaryWireWriter writer( buffer );
    WriteFieldPayload( writer, field );
    return buffer.GetDataSize();
}

}  /* namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CBakedLightingData::CProbeField::CProbeField( void )
    : kind( BLOCKKIND_TETRAHEDRA )
    , shEncoding( SHENCODING_RADIANCE )
    , positions()
    , sh()
    , cells()
    , hullRays()
    , radii()
    , brickSize( 0 )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<9; ++i )
        basis[ i ] = 0 == i % 4 ? 1.0f : 0.0f;
    for ( UInt32 i=0; i<3; ++i )
    {
        gridDims[ i ] = 0;
        boundsMin[ i ] = 0.0f;
        boundsMax[ i ] = 0.0f;
        indirectionDims[ i ] = 0;
        brickDataDims[ i ] = 0;
    }
}

/*-------------------------------------------------------------------------*/

UInt32
CBakedLightingData::CProbeField::GetProbeCount( void ) const
{GUCEF_TRACE;

    switch ( kind )
    {
        case BLOCKKIND_GRID: return (UInt32) Product( gridDims );
        case BLOCKKIND_BRICKS: return (UInt32) Product( brickDataDims );
        default: return (UInt32) ( positions.size() / 3 );
    }
}

/*-------------------------------------------------------------------------*/

UInt32
CBakedLightingData::CProbeField::GetExpectedLayerLength( EVolumeLayer layer ) const
{GUCEF_TRACE;

    if ( VOLUMELAYER_INDIRECTION == layer )
        return (UInt32) ( Product( indirectionDims ) * 4 );
    if ( VOLUMELAYER_DIRECTIONAL_SHADOWING == layer )
        return (UInt32) Product( brickDataDims );
    return (UInt32) ( Product( brickDataDims ) * 4 );
}

/*-------------------------------------------------------------------------*/

bool
CBakedLightingData::CProbeField::Validate( CORE::CString& problem ) const
{GUCEF_TRACE;

    switch ( kind )
    {
        case BLOCKKIND_TETRAHEDRA:
        case BLOCKKIND_SAMPLES:
        {
            const size_t n = positions.size() / 3;
            if ( 0 == n || positions.size() != n * 3 || sh.size() != n * 27 )
            {
                problem = "a probe field has no probes or positions and coefficients of different counts";
                return false;
            }
            if ( BLOCKKIND_SAMPLES == kind && radii.size() != n )
            {
                problem = "a sample field has not one radius per sample";
                return false;
            }
            if ( BLOCKKIND_TETRAHEDRA == kind )
            {
                if ( cells.empty() || 0 != cells.size() % 8 || ( !hullRays.empty() && hullRays.size() != n * 3 ) )
                {
                    problem = "a tetrahedra field has no cells, a partial cell or not one hull ray per probe";
                    return false;
                }
                const Int32 cellCount = (Int32) ( cells.size() / 8 );
                for ( size_t c=0; c<cells.size(); c+=8 )
                {
                    for ( UInt32 v=0; v<4; ++v )
                        if ( cells[ c + v ] >= (Int32) n || ( cells[ c + v ] < 0 && ( 3 != v || hullRays.empty() ) ) )
                        {
                            problem = "a cell of a tetrahedra field names a probe that does not exist, or an outer cell has no hull rays";
                            return false;
                        }
                    for ( UInt32 v=4; v<8; ++v )
                        if ( cells[ c + v ] < -1 || cells[ c + v ] >= cellCount )
                        {
                            problem = "a cell of a tetrahedra field names a neighbour that does not exist";
                            return false;
                        }
                }
            }
            return true;
        }
        case BLOCKKIND_GRID:
        {
            if ( 0 == Product( gridDims ) || sh.size() != Product( gridDims ) * 27 )
            {
                problem = "a grid field has no size or not 27 coefficients per probe";
                return false;
            }
            return true;
        }
        case BLOCKKIND_BRICKS:
        {
            if ( 0 == Product( indirectionDims ) || 0 == Product( brickDataDims ) || brickSize <= 0 )
            {
                problem = "a brick field has no indirection or atlas size or no brick size";
                return false;
            }
            for ( UInt32 l=0; l<VOLUMELAYER_COUNT; ++l )
            {
                const bool isOptional = VOLUMELAYER_SKY_BENT_NORMAL == l || VOLUMELAYER_DIRECTIONAL_SHADOWING == l;
                const UInt32 length = layers[ l ].GetDataSize();
                if ( ( 0 == length && !isOptional ) || ( 0 != length && length != GetExpectedLayerLength( (EVolumeLayer) l ) ) )
                {
                    problem = "layer " + CORE::ToString( l ) + " of a brick field is missing or has not the size of its texture";
                    return false;
                }
            }
            return true;
        }
        default:
        {
            problem = "a probe field has an unknown kind";
            return false;
        }
    }
}

/*-------------------------------------------------------------------------*/

CBakedLightingData::CBlockLocation::CBlockLocation( void )
    : offset( 0 )
    , length( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CBakedLightingData::CBakedLightingData( void )
    : fields()
    , instanceBiases()
    , m_fieldBlocks()
    , m_biasBlocks()
    , m_isLoaded( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CBakedLightingData::GetBlockLocations( TBlockLocationVector& fieldBlocks, TBlockLocationVector& biasBlocks ) const
{GUCEF_TRACE;

    fieldBlocks.clear();
    biasBlocks.clear();
    UInt32 offset = HeaderSize;
    for ( size_t f=0; f<fields.size(); ++f )
    {
        CBlockLocation location;
        location.offset = offset;
        location.length = BlockHeaderSize + GetFieldPayloadLength( fields[ f ] );
        offset += location.length;
        fieldBlocks.push_back( location );
    }
    for ( size_t b=0; b<instanceBiases.size(); ++b )
    {
        CBlockLocation location;
        location.offset = offset;
        location.length = BlockHeaderSize + 4 + (UInt32) instanceBiases[ b ].size() * 4;
        offset += location.length;
        biasBlocks.push_back( location );
    }
}

/*-------------------------------------------------------------------------*/

Int32
CBakedLightingData::FindFieldAt( UInt32 offset ) const
{GUCEF_TRACE;

    TBlockLocationVector fieldBlocks;
    TBlockLocationVector biasBlocks;
    if ( m_isLoaded )
    {
        fieldBlocks = m_fieldBlocks;
        biasBlocks = m_biasBlocks;
    }
    else
        GetBlockLocations( fieldBlocks, biasBlocks );
    for ( size_t i=0; i<fieldBlocks.size(); ++i )
        if ( fieldBlocks[ i ].offset == offset )
            return (Int32) i;
    return -1;
}

/*-------------------------------------------------------------------------*/

Int32
CBakedLightingData::FindInstanceBiasesAt( UInt32 offset ) const
{GUCEF_TRACE;

    TBlockLocationVector fieldBlocks;
    TBlockLocationVector biasBlocks;
    if ( m_isLoaded )
    {
        fieldBlocks = m_fieldBlocks;
        biasBlocks = m_biasBlocks;
    }
    else
        GetBlockLocations( fieldBlocks, biasBlocks );
    for ( size_t i=0; i<biasBlocks.size(); ++i )
        if ( biasBlocks[ i ].offset == offset )
            return (Int32) i;
    return -1;
}

/*-------------------------------------------------------------------------*/

bool
CBakedLightingData::Save( CORE::CIOAccess& out, CORE::CString& problem ) const
{GUCEF_TRACE;

    for ( size_t f=0; f<fields.size(); ++f )
        if ( !fields[ f ].Validate( problem ) )
        {
            problem = "field " + CORE::ToString( (UInt32) f ) + ": " + problem;
            return false;
        }
    for ( size_t b=0; b<instanceBiases.size(); ++b )
        if ( 0 != instanceBiases[ b ].size() % 4 )
        {
            problem = "instance biases " + CORE::ToString( (UInt32) b ) + " are no multiple of 4 floats";
            return false;
        }

    CORE::CDynamicBuffer buffer;
    CORE::CBinaryWireWriter writer( buffer );
    writer.WriteBytes( Magic, 4 );
    writer.WriteFixed32( FormatVersion );
    bool isWritten = true;
    for ( size_t f=0; f<fields.size(); ++f )
    {
        CORE::CDynamicBuffer payload;
        CORE::CBinaryWireWriter payloadWriter( payload );
        WriteFieldPayload( payloadWriter, fields[ f ] );
        isWritten = isWritten && !payloadWriter.HasFailed();
        writer.WriteFixed32( (UInt32) fields[ f ].kind );
        writer.WriteFixed32( payload.GetDataSize() );
        writer.WriteBytes( payload.GetConstBufferPtr(), payload.GetDataSize() );
    }
    for ( size_t b=0; b<instanceBiases.size(); ++b )
    {
        writer.WriteFixed32( (UInt32) BLOCKKIND_INSTANCEBIASES );
        writer.WriteFixed32( 4 + (UInt32) instanceBiases[ b ].size() * 4 );
        writer.WriteFixed32( (UInt32) instanceBiases[ b ].size() );
        WriteFloats( writer, instanceBiases[ b ] );
    }
    if ( !isWritten || writer.HasFailed() || 1 != out.Write( buffer.GetConstBufferPtr(), buffer.GetDataSize(), 1 ) )
    {
        problem = "the probes file cannot be written";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CBakedLightingData::Load( CORE::CIOAccess& in, CORE::CString& problem )
{GUCEF_TRACE;

    // the stream is read as a whole: the counts are checked against what is there
    const UInt64 size = in.GetSize() - in.Tell();
    if ( size < HeaderSize || size > 0xFFFFFFFFull )
    {
        problem = "the data is too short or too long to be a probes file";
        return false;
    }
    CORE::CDynamicBuffer buffer( (UInt32) size, true );
    if ( in.Read( buffer.GetBufferPtr(), (UInt32) size, 1 ) != 1 )
    {
        problem = "the data cannot be read";
        return false;
    }
    buffer.SetDataSize( (UInt32) size );
    CORE::CBinaryWireReader reader( buffer.GetConstBufferPtr(), (UInt32) size );

    char magic[ 4 ];
    UInt32 version = 0;
    if ( !reader.ReadBytes( magic, 4 ) || 0 != memcmp( magic, Magic, 4 ) )
    {
        problem = "the data does not start with GUPP: it is no probes file";
        return false;
    }
    if ( !reader.ReadFixed32( version ) || version < 1 || version > FormatVersion )
    {
        problem = "the probes file has version " + CORE::ToString( version ) + ", this build reads up to " + CORE::ToString( FormatVersion );
        return false;
    }

    TProbeFieldVector parsedFields;
    TFloatVectorVector parsedBiases;
    TBlockLocationVector fieldBlocks;
    TBlockLocationVector biasBlocks;
    while ( !reader.IsAtEnd() )
    {
        CBlockLocation location;
        location.offset = reader.GetPosition();
        UInt32 kind = 0;
        UInt32 length = 0;
        if ( !reader.ReadFixed32( kind ) || !reader.ReadFixed32( length ) || length > reader.GetRemaining() )
        {
            problem = "a block at offset " + CORE::ToString( location.offset ) + " is longer than the file";
            return false;
        }
        location.length = BlockHeaderSize + length;
        CORE::CBinaryWireReader payload( reader.GetCurrentPtr(), length );
        reader.SkipBytes( length );
        if ( BLOCKKIND_TETRAHEDRA == kind || BLOCKKIND_SAMPLES == kind || BLOCKKIND_GRID == kind || BLOCKKIND_BRICKS == kind )
        {
            CProbeField field;
            if ( !ReadFieldPayload( payload, (EBlockKind) kind, field, problem ) || !payload.IsAtEnd() )
            {
                problem = "the block at offset " + CORE::ToString( location.offset ) + ": " + ( problem.IsNULLOrEmpty() ? CORE::CString( "the payload does not match its length" ) : problem );
                return false;
            }
            parsedFields.push_back( field );
            fieldBlocks.push_back( location );
        }
        else
        if ( BLOCKKIND_INSTANCEBIASES == kind )
        {
            UInt32 count = 0;
            TFloatVector biases;
            if ( !payload.ReadFixed32( count ) || 0 != count % 4 || !ReadFloats( payload, count, biases ) || !payload.IsAtEnd() )
            {
                problem = "the instance biases at offset " + CORE::ToString( location.offset ) + " are no multiple of 4 floats or do not fit their block";
                return false;
            }
            parsedBiases.push_back( biases );
            biasBlocks.push_back( location );
        }
    }
    fields = parsedFields;
    instanceBiases = parsedBiases;
    m_fieldBlocks = fieldBlocks;
    m_biasBlocks = biasBlocks;
    m_isLoaded = true;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CBakedLightingData::SaveFile( const CORE::CString& vfsPath, CORE::CString& problem ) const
{GUCEF_TRACE;

    CORE::CDynamicBuffer buffer;
    CORE::CDynamicBufferAccess access( buffer );
    if ( !Save( access, problem ) )
        return false;
    if ( !VFS::CVfsGlobal::Instance()->GetVfs().StoreAsFile( vfsPath, buffer, 0, true ) )
    {
        problem = "the file " + vfsPath + " cannot be written";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CBakedLightingData::LoadFile( const CORE::CString& vfsPath, CORE::CString& problem )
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
