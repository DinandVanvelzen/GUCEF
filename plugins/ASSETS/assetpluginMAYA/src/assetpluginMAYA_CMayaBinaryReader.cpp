/*
 *  assetpluginMAYA: CMayaBinaryReader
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

#ifndef GUCEF_ASSETPLUGIN_MAYA_CMAYACOMMANDEXECUTOR_H
#include "assetpluginMAYA_CMayaCommandExecutor.h"
#define GUCEF_ASSETPLUGIN_MAYA_CMAYACOMMANDEXECUTOR_H
#endif /* GUCEF_ASSETPLUGIN_MAYA_CMAYACOMMANDEXECUTOR_H ? */

#ifndef GUCEF_ASSETPLUGIN_MAYA_CMAYAIFFFILE_H
#include "assetpluginMAYA_CMayaIffFile.h"
#define GUCEF_ASSETPLUGIN_MAYA_CMAYAIFFFILE_H
#endif /* GUCEF_ASSETPLUGIN_MAYA_CMAYAIFFFILE_H ? */

#ifndef GUCEF_ASSETPLUGIN_MAYA_CMAYASTATEMENT_H
#include "assetpluginMAYA_CMayaStatement.h"
#define GUCEF_ASSETPLUGIN_MAYA_CMAYASTATEMENT_H
#endif /* GUCEF_ASSETPLUGIN_MAYA_CMAYASTATEMENT_H ? */

#ifndef GUCEF_ASSETPLUGIN_MAYA_CMAYAPLUG_H
#include "assetpluginMAYA_CMayaPlug.h"
#define GUCEF_ASSETPLUGIN_MAYA_CMAYAPLUG_H
#endif /* GUCEF_ASSETPLUGIN_MAYA_CMAYAPLUG_H ? */

#ifndef GUCEF_ASSETPLUGIN_MAYA_CMAYAIFFCHUNK_H
#include "assetpluginMAYA_CMayaIffChunk.h"
#define GUCEF_ASSETPLUGIN_MAYA_CMAYAIFFCHUNK_H
#endif /* GUCEF_ASSETPLUGIN_MAYA_CMAYAIFFCHUNK_H ? */

#include <string.h>

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "assetpluginMAYA_CMayaBinaryReader.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace MAYA {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The code of a node type form and the name of the node type that it stands for */
struct SNodeType
{
    const char* code;
    const char* name;
};

static const SNodeType NodeTypes[] =
{
    { "XFRM", "transform" }, { "JOIN", "joint" }, { "DMSH", "mesh" }, { "DCAM", "camera" }, { "SHAD", "shadingEngine" },
    { "DMTI", "materialInfo" }, { "RTFT", "file" }, { "RPL2", "place2dTexture" }, { "RBLN", "blinn" }, { "RLAM", "lambert" },
    { "RPHO", "phong" }, { "RSSH", "surfaceShader" }, { "RBUM", "bump2d" }, { "FSCL", "skinCluster" }, { "FMPT", "tweak" },
    { "OBST", "objectSet" }, { "GRPP", "groupParts" }, { "GPID", "groupId" }, { "FPOS", "dagPose" },
    { "DPLM", "displayLayerManager" }, { "DSPL", "displayLayer" }, { "RNLM", "renderLayerManager" }, { "RNDL", "renderLayer" },
    { "RLLK", "lightLinker" }, { "SCRP", "script" }, { "NGEI", "nodeGraphEditorInfo" }, { "PCTL", "animCurveTL" },
    { "PCTA", "animCurveTA" }, { "PCTU", "animCurveTU" }, { "PCUB", "polyCube" }, { "PEXF", "polyExtrudeFace" },
    { "PCHI", "polyChipOff" }, { "PSEP", "polySeparate" }, { "TGEO", "transformGeometry" }, { "RMDI", "multiplyDivide" },
    { "RCON", "contrast" }, { "RRNG", "setRange" }, { "RSIN", "samplerInfo" }, { "RSLU", "surfaceLuminance" },
    { "RTRA", "ramp" }, { "RVEC", "vectorProduct" }, { "RBL2", "blendColors" }, { "RDSH", "displacementShader" }
};

static const char* const HexDigits = "0123456789abcdef";

/** The name of the node type of a form code; empty when the code is not known */
static CORE::CString
FindNodeTypeName( UInt32 code )
{
    for ( size_t t=0; t<sizeof( NodeTypes ) / sizeof( NodeTypes[ 0 ] ); ++t )
    {
        if ( CMayaIffChunk::MakeCode( NodeTypes[ t ].code ) == code )
            return NodeTypes[ t ].name;
    }
    return CORE::CString::Empty;
}

/** How a code is shown in the report: its four characters when they are letters and digits, else the number */
static CORE::CString
DescribeCode( UInt32 code )
{
    bool text = true;
    for ( UInt32 b=0; b<4; ++b )
    {
        const UInt8 c = (UInt8) ( code >> ( 8 * ( 3 - b ) ) );
        if ( !( ( c >= 'A' && c <= 'Z' ) || ( c >= 'a' && c <= 'z' ) || ( c >= '0' && c <= '9' ) ) )
            text = false;
    }
    if ( text )
        return CMayaIffChunk::CodeToString( code );
    char hex[ 11 ] = { '0', 'x', 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    for ( UInt32 n=0; n<8; ++n )
        hex[ 2 + n ] = HexDigits[ ( code >> ( 28 - 4 * n ) ) & 0xF ];
    return CORE::CString( hex, 10 );
}

/** The strings of a chunk, each ended by a zero byte; a last string without the zero byte is kept */
static void
ReadAllStrings( const UInt8* data, UInt64 size, CORE::CString::StringVector& strings )
{
    strings.clear();
    UInt64 position = 0;
    while ( position < size )
    {
        UInt64 stop = position;
        while ( stop < size && 0 != data[ stop ] )
            ++stop;
        strings.push_back( CORE::CString( (const char*) data + position, (UInt32) ( stop - position ) ) );
        position = stop + 1;
    }
}

static bool
IsPrintable( const UInt8* data, UInt64 size )
{
    for ( UInt64 b=0; b<size; ++b )
    {
        if ( data[ b ] < 0x20 || 0x7F == data[ b ] )
            return false;
    }
    return true;
}

/** The number of numbers of 'width' bytes that fit in 'available' bytes */
static UInt64
FittingCount( UInt64 available, UInt32 width )
{
    return available / width;
}

/** The name of an attribute without its element indices */
static CORE::CString
BaseName( const CORE::CString& plugName )
{
    const char* chars = plugName.C_String();
    UInt32 length = 0;
    while ( '\0' != chars[ length ] && '[' != chars[ length ] )
        ++length;
    return CORE::CString( chars, length );
}

static const UInt32 HeaderTag = 0x48454144;      // HEAD
static const UInt32 ConnectionTag = 0x434F4E4E;  // CONN
static const UInt32 SelectionTag = 0x534C4354;   // SLCT
static const UInt32 ConnectionsTag = 0x434F4E53; // CONS
static const UInt32 RootTag = 0x4D617961;        // Maya

static const UInt32 FlagHasSize = 0x08;
static const UInt32 FlagNoParent = 0x80;
static const UInt32 FlagShared = 0x01;
static const Float64 TicksPerSecond = 6000.0;

}

/*-------------------------------------------------------------------------*/

CMayaBinaryReader::CMayaBinaryReader( CMayaScene& scene, ASSETCONVERTER::CConversionReport& report, const CORE::CString& sourcePath )
    : m_scene( scene )
    , m_report( report )
    , m_sourcePath( sourcePath )
    , m_undecoded()
    , m_unknownNodeTypes()
    , m_damaged( 0 )
    , m_meshesUndecoded( 0 )
    , m_meshesDecoded( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CMayaBinaryReader::~CMayaBinaryReader()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CMayaBinaryReader::CountUndecoded( const CORE::CString& what )
{GUCEF_TRACE;

    ++m_undecoded[ what ];
}

/*-------------------------------------------------------------------------*/

void
CMayaBinaryReader::DecodeHeaderChunk( UInt32 tag, const UInt8* data, UInt64 size, CMayaCommandExecutor& executor )
{GUCEF_TRACE;

    CORE::CString::StringVector strings;
    ReadAllStrings( data, size, strings );
    CMayaStatement statement;
    if ( tag == CMayaIffChunk::MakeCode( "VERS" ) )
    {
        if ( !strings.empty() )
            m_scene.SetVersion( strings[ 0 ] );
    }
    else if ( tag == CMayaIffChunk::MakeCode( "FINF" ) )
    {
        if ( strings.size() >= 2 )
        {
            statement.Add( "fileInfo", false );
            statement.Add( strings[ 0 ], true );
            statement.Add( strings[ 1 ], true );
            executor.Execute( statement );
        }
    }
    else if ( tag == CMayaIffChunk::MakeCode( "PLUG" ) )
    {
        if ( !strings.empty() )
        {
            statement.Add( "requires", false );
            statement.Add( strings[ 0 ], true );
            if ( strings.size() > 1 )
                statement.Add( strings[ 1 ], true );
            executor.Execute( statement );
        }
    }
    else if ( tag != CMayaIffChunk::MakeCode( "LUNI" ) && tag != CMayaIffChunk::MakeCode( "AUNI" ) && tag != CMayaIffChunk::MakeCode( "TUNI" ) &&
              tag != CMayaIffChunk::MakeCode( "UVER" ) && tag != CMayaIffChunk::MakeCode( "MADE" ) && tag != CMayaIffChunk::MakeCode( "CHNG" ) &&
              tag != CMayaIffChunk::MakeCode( "ICON" ) && tag != CMayaIffChunk::MakeCode( "INFO" ) && tag != CMayaIffChunk::MakeCode( "OBJN" ) &&
              tag != CMayaIffChunk::MakeCode( "INCL" ) )
    {
        CountUndecoded( "HEAD/" + CMayaIffChunk::CodeToString( tag ) );
    }
}

/*-------------------------------------------------------------------------*/

void
CMayaBinaryReader::DecodeCreate( UInt32 formType, const UInt8* data, UInt64 size, CMayaCommandExecutor& executor )
{GUCEF_TRACE;

    // a flag byte, the name, the name of the parent when there is one, a node id of 16 bytes in newer files
    if ( size < 2 )
    {
        ++m_damaged;
        return;
    }
    const UInt8 flags = data[ 0 ];
    UInt64 stop = 1;
    while ( stop < size && 0 != data[ stop ] )
        ++stop;
    const CORE::CString name( (const char*) data + 1, (UInt32) ( stop - 1 ) );
    UInt64 position = stop < size ? stop + 1 : size;
    CORE::CString parent;
    const UInt64 remaining = size - position;
    if ( 0 == ( flags & FlagNoParent ) && remaining > 1 )
    {
        UInt64 end = position;
        while ( end < size && 0 != data[ end ] )
            ++end;
        const UInt64 after = end < size ? size - ( end + 1 ) : 0;
        if ( end < size && end > position && IsPrintable( data + position, end - position ) && ( 0 == after || 16 == after ) )
            parent = CORE::CString( (const char*) data + position, (UInt32) ( end - position ) );
    }

    CORE::CString type = FindNodeTypeName( formType );
    if ( type.IsNULLOrEmpty() )
    {
        const CORE::CString code = DescribeCode( formType );
        type = "unknownBinaryType" + code;
        ++m_unknownNodeTypes[ code ];
    }
    CMayaStatement statement;
    statement.Add( "createNode", false );
    statement.Add( type, true );
    if ( flags & FlagShared )
        statement.Add( "-s", false );
    statement.Add( "-n", false );
    statement.Add( name, true );
    if ( !parent.IsNULLOrEmpty() )
    {
        statement.Add( "-p", false );
        statement.Add( parent, true );
    }
    executor.Execute( statement );
}

/*-------------------------------------------------------------------------*/

void
CMayaBinaryReader::DecodeConnection( UInt32 tag, const UInt8* data, UInt64 size, CMayaCommandExecutor& executor )
{GUCEF_TRACE;

    if ( tag == CMayaIffChunk::MakeCode( "CWFL" ) )
    {
        // a flag byte (bit 0: the next available element of the destination), the source and the destination
        CORE::CString::StringVector strings;
        if ( size > 1 )
            ReadAllStrings( data + 1, size - 1, strings );
        if ( strings.size() < 2 )
        {
            ++m_damaged;
            return;
        }
        CMayaStatement statement;
        statement.Add( "connectAttr", false );
        statement.Add( strings[ 0 ], true );
        statement.Add( strings[ 1 ], true );
        if ( size > 0 && ( data[ 0 ] & 0x01 ) )
            statement.Add( "-na", false );
        executor.Execute( statement );
    }
    else
        CountUndecoded( "CONN/" + CMayaIffChunk::CodeToString( tag ) );
}

/*-------------------------------------------------------------------------*/

bool
CMayaBinaryReader::DecodeMesh( const UInt8* data, UInt64 size, CMayaCommandExecutor& executor )
{GUCEF_TRACE;

    // vertices (a count of floats, xyz each), edges (a count of numbers, two per edge: start with the hard flag in the top bit,
    // end), face edges (a count, the edge with the reversed flag in bit 31 and the end of the face in bits 30 and 29),
    // normals (a count of floats, a zero count follows when there are some), the number of uv sets, per set the index,
    // the name, a count of floats (uv each) and a count of uv ids (one per face edge); zeros to the end
    UInt64 position = 0;
    const UInt8* cursor = data;
    UInt32 counts[ 4 ] = { 0, 0, 0, 0 };
    UInt64 starts[ 4 ] = { 0, 0, 0, 0 };
    const UInt32 widths[ 4 ] = { 4, 4, 4, 4 };
    for ( UInt32 a=0; a<4; ++a )
    {
        if ( position + 4 > size )
            return false;
        counts[ a ] = CMayaIffFile::ReadUInt32( cursor + position );
        position += 4;
        starts[ a ] = position;
        if ( (UInt64) counts[ a ] * widths[ a ] > size - position )
            return false;
        position += (UInt64) counts[ a ] * widths[ a ];
        if ( 3 == a && counts[ 3 ] > 0 )
        {
            if ( position + 4 > size || 0 != CMayaIffFile::ReadUInt32( cursor + position ) )
                return false;
            position += 4;
        }
    }
    const UInt32 vertexCount = counts[ 0 ] / 3;
    const UInt32 edgeCount = counts[ 1 ] / 2;
    const UInt32 faceEdgeCount = counts[ 2 ];
    if ( 0 != counts[ 0 ] % 3 || 0 != counts[ 1 ] % 2 || 0 != counts[ 3 ] % 3 )
        return false;

    // the uv sets
    if ( position + 4 > size )
        return false;
    const UInt32 uvSetCount = CMayaIffFile::ReadUInt32( cursor + position );
    position += 4;
    CORE::CString uvName;
    UInt32 uvFloats = 0;
    UInt64 uvStart = 0;
    UInt32 uvIdCount = 0;
    UInt64 uvIdStart = 0;
    bool uvDecoded = false;
    if ( 1 == uvSetCount )
    {
        if ( position + 4 > size || 0 != CMayaIffFile::ReadUInt32( cursor + position ) )
            return false;
        position += 4;
        UInt64 stop = position;
        while ( stop < size && 0 != data[ stop ] )
            ++stop;
        if ( stop >= size )
            return false;
        uvName = CORE::CString( (const char*) data + position, (UInt32) ( stop - position ) );
        position = stop + 1;
        if ( position + 4 > size )
            return false;
        uvFloats = CMayaIffFile::ReadUInt32( cursor + position );
        position += 4;
        uvStart = position;
        if ( (UInt64) uvFloats * 4 > size - position )
            return false;
        position += (UInt64) uvFloats * 4;
        if ( position + 4 > size )
            return false;
        uvIdCount = CMayaIffFile::ReadUInt32( cursor + position );
        position += 4;
        uvIdStart = position;
        if ( (UInt64) uvIdCount * 4 > size - position || 0 != uvFloats % 2 || uvIdCount != faceEdgeCount )
            return false;
        position += (UInt64) uvIdCount * 4;
        uvDecoded = true;
    }
    else if ( uvSetCount > 1 )
        CountUndecoded( "MESH uv sets (" + CORE::UInt32ToString( uvSetCount ) + " sets in one mesh)" );
    if ( uvSetCount <= 1 )
    {
        // what follows must be zeros: anything else is data of a kind that is not decoded
        for ( UInt64 b=position; b<size; ++b )
        {
            if ( 0 != data[ b ] )
            {
                CountUndecoded( "MESH extra data (colour sets, creases or holes)" );
                break;
            }
        }
    }

    GUCEF::vector< Float64 > numbers;
    CORE::CString::StringVector strings;
    CORE::CString::StringVector tokens;
    const GUCEF::vector< Float64 > noNumbers;
    const CORE::CString::StringVector noTokens;

    // vt
    if ( vertexCount > 0 )
    {
        numbers.reserve( counts[ 0 ] );
        for ( UInt32 n=0; n<counts[ 0 ]; ++n )
            numbers.push_back( (Float64) CMayaIffFile::ReadFloat32( cursor + starts[ 0 ] + (UInt64) n * 4 ) );
        executor.SetAttribute( ".vt[0:" + CORE::UInt32ToString( vertexCount - 1 ) + "]", "float3", -1, numbers, strings, noTokens );
    }
    // ed: start, end, smooth (the hard flag is the top bit of the start)
    if ( edgeCount > 0 )
    {
        numbers.clear();
        numbers.reserve( (size_t) edgeCount * 3 );
        for ( UInt32 e=0; e<edgeCount; ++e )
        {
            const UInt32 start = CMayaIffFile::ReadUInt32( cursor + starts[ 1 ] + (UInt64) e * 8 );
            const UInt32 end = CMayaIffFile::ReadUInt32( cursor + starts[ 1 ] + (UInt64) e * 8 + 4 );
            numbers.push_back( (Float64) ( start & 0x7FFFFFFF ) );
            numbers.push_back( (Float64) end );
            numbers.push_back( ( start & 0x80000000 ) ? 0.0 : 1.0 );
        }
        executor.SetAttribute( ".ed[0:" + CORE::UInt32ToString( edgeCount - 1 ) + "]", "", -1, numbers, strings, noTokens );
    }
    // fc: the faces as the tokens of the polyFaces type
    if ( faceEdgeCount > 0 )
    {
        const UInt32 faceUnknownBits = 0x20000000 | 0x40000000;
        UInt32 faceStart = 0;
        UInt32 faces = 0;
        for ( UInt32 f=0; f<faceEdgeCount; ++f )
        {
            const UInt32 value = CMayaIffFile::ReadUInt32( cursor + starts[ 2 ] + (UInt64) f * 4 );
            const UInt32 endBits = value & faceUnknownBits;
            if ( 0 != endBits && faceUnknownBits != endBits )
                return false;
            if ( faceUnknownBits == endBits )
            {
                const UInt32 length = f + 1 - faceStart;
                tokens.push_back( "f" );
                tokens.push_back( CORE::UInt32ToString( length ) );
                for ( UInt32 e=faceStart; e<=f; ++e )
                {
                    const UInt32 edge = CMayaIffFile::ReadUInt32( cursor + starts[ 2 ] + (UInt64) e * 4 );
                    const Int32 id = (Int32) ( edge & 0x1FFFFFFF );
                    tokens.push_back( CORE::Int32ToString( ( edge & 0x80000000 ) ? -( id + 1 ) : id ) );
                }
                if ( uvDecoded )
                {
                    tokens.push_back( "mu" );
                    tokens.push_back( "0" );
                    tokens.push_back( CORE::UInt32ToString( length ) );
                    for ( UInt32 e=faceStart; e<=f; ++e )
                        tokens.push_back( CORE::UInt32ToString( CMayaIffFile::ReadUInt32( cursor + uvIdStart + (UInt64) e * 4 ) ) );
                }
                faceStart = f + 1;
                ++faces;
            }
        }
        if ( faceStart != faceEdgeCount )
            return false;
        executor.SetAttribute( ".fc[0:" + CORE::UInt32ToString( faces - 1 ) + "]", "polyFaces", -1, noNumbers, strings, tokens );
    }
    // n: the normals of the corners of the faces; an array with an entry per vertex that holds only the value 1e20 (not set) says
    // that no normal is locked, an array of another size with other values is not decoded
    if ( counts[ 3 ] > 0 )
    {
        if ( counts[ 3 ] / 3 == faceEdgeCount )
        {
            numbers.clear();
            numbers.reserve( counts[ 3 ] );
            for ( UInt32 n=0; n<counts[ 3 ]; ++n )
                numbers.push_back( (Float64) CMayaIffFile::ReadFloat32( cursor + starts[ 3 ] + (UInt64) n * 4 ) );
            executor.SetAttribute( ".n[0:" + CORE::UInt32ToString( counts[ 3 ] / 3 - 1 ) + "]", "float3", -1, numbers, strings, noTokens );
        }
        else
        {
            bool allUnset = true;
            for ( UInt32 n=0; n<counts[ 3 ] && allUnset; ++n )
                allUnset = CMayaIffFile::ReadFloat32( cursor + starts[ 3 ] + (UInt64) n * 4 ) >= 1.0e19f;
            if ( !allUnset )
                CountUndecoded( "MESH normals (an entry count that is not the number of face edges)" );
        }
    }
    // the uv set
    if ( uvDecoded )
    {
        strings.clear();
        strings.push_back( uvName );
        executor.SetAttribute( ".uvst[0].uvsn", "string", -1, noNumbers, strings, noTokens );
        if ( uvFloats > 0 )
        {
            numbers.clear();
            numbers.reserve( uvFloats );
            for ( UInt32 n=0; n<uvFloats; ++n )
                numbers.push_back( (Float64) CMayaIffFile::ReadFloat32( cursor + uvStart + (UInt64) n * 4 ) );
            strings.clear();
            executor.SetAttribute( ".uvst[0].uvsp[0:" + CORE::UInt32ToString( uvFloats / 2 - 1 ) + "]", "float2", -1, numbers, strings, noTokens );
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CMayaBinaryReader::DecodeAttribute( UInt32 tag, const UInt8* data, UInt64 size, CMayaCommandExecutor& executor )
{GUCEF_TRACE;

    // the plug name, a flag byte, an element count when bit 3 of the flags is set, the value
    UInt64 stop = 0;
    while ( stop < size && 0 != data[ stop ] )
        ++stop;
    if ( stop + 1 >= size )
    {
        if ( tag != CMayaIffChunk::MakeCode( "FLGS" ) )
            ++m_damaged;
        return;
    }
    const CORE::CString name( (const char*) data, (UInt32) stop );
    const UInt8 flags = data[ stop + 1 ];
    UInt64 position = stop + 2;
    bool hasSize = false;
    if ( flags & FlagHasSize )
    {
        if ( position + 4 > size )
        {
            ++m_damaged;
            return;
        }
        hasSize = true;
        position += 4;
    }
    const UInt8* values = data + position;
    const UInt64 left = size - position;
    const CORE::CString plug = "." + name;

    GUCEF::vector< Float64 > numbers;
    CORE::CString::StringVector strings;
    CORE::CString::StringVector tokens;
    CORE::CString type;

    if ( tag == CMayaIffChunk::MakeCode( "FLGS" ) )
        return;
    if ( tag == CMayaIffChunk::MakeCode( "DBLE" ) || tag == CMayaIffChunk::MakeCode( "DBL2" ) || tag == CMayaIffChunk::MakeCode( "DBL3" ) )
    {
        if ( tag == CMayaIffChunk::MakeCode( "DBL2" ) ) type = "double2";
        else if ( tag == CMayaIffChunk::MakeCode( "DBL3" ) ) type = "double3";
        if ( 4 == left && tag == CMayaIffChunk::MakeCode( "DBLE" ) )
        {
            // a time: a 32 bit integer of ticks, in seconds for the scene
            numbers.push_back( (Float64) (Int32) CMayaIffFile::ReadUInt32( values ) / TicksPerSecond );
        }
        else
        {
            const UInt64 count = FittingCount( left, 8 );
            numbers.reserve( (size_t) count );
            for ( UInt64 n=0; n<count; ++n )
                numbers.push_back( CMayaIffFile::ReadFloat64( values + n * 8 ) );
            if ( count * 8 != left )
                ++m_damaged;
        }
    }
    else if ( tag == CMayaIffChunk::MakeCode( "FLT2" ) || tag == CMayaIffChunk::MakeCode( "FLT3" ) )
    {
        type = tag == CMayaIffChunk::MakeCode( "FLT2" ) ? "float2" : "float3";
        const UInt64 count = FittingCount( left, 4 );
        numbers.reserve( (size_t) count );
        for ( UInt64 n=0; n<count; ++n )
            numbers.push_back( (Float64) CMayaIffFile::ReadFloat32( values + n * 4 ) );
        if ( count * 4 != left )
            ++m_damaged;
    }
    else if ( tag == CMayaIffChunk::MakeCode( "MATR" ) )
    {
        type = "matrix";
        if ( 128 != left )
        {
            // the transform matrix of a pose has more numbers than the 16 of a matrix
            CountUndecoded( "MATR " + BaseName( name ) + " (not 16 numbers)" );
            return;
        }
        for ( UInt32 n=0; n<16; ++n )
            numbers.push_back( CMayaIffFile::ReadFloat64( values + n * 8 ) );
    }
    else if ( tag == CMayaIffChunk::MakeCode( "I32#" ) )
    {
        type = "Int32Array";
        const UInt64 count = FittingCount( left, 4 );
        for ( UInt64 n=0; n<count; ++n )
            numbers.push_back( (Float64) (Int32) CMayaIffFile::ReadUInt32( values + n * 4 ) );
    }
    else if ( tag == CMayaIffChunk::MakeCode( "STR " ) )
    {
        type = "string";
        CORE::CString::StringVector all;
        ReadAllStrings( values, left, all );
        strings.push_back( all.empty() ? CORE::CString::Empty : all[ 0 ] );
    }
    else if ( tag == CMayaIffChunk::MakeCode( "STR#" ) )
    {
        type = "stringArray";
        if ( left < 4 )
        {
            ++m_damaged;
            return;
        }
        const UInt32 count = CMayaIffFile::ReadUInt32( values );
        CORE::CString::StringVector all;
        ReadAllStrings( values + 4, left - 4, all );
        for ( size_t s=0; s<all.size() && s<count; ++s )
            strings.push_back( all[ s ] );
    }
    else if ( tag == CMayaIffChunk::MakeCode( "CMPD" ) )
    {
        // a compound without values only declares its size; the keys of an animation curve are the one compound that is decoded
        if ( hasSize && 0 == left )
            return;
        const char* nameChars = name.C_String();
        if ( 0 == strncmp( nameChars, "ktv", 3 ) && ( '\0' == nameChars[ 3 ] || '[' == nameChars[ 3 ] ) )
        {
            // per key a time in ticks (32 bit integer) and a value (double)
            const Float64 seconds = 1.0 / TicksPerSecond;
            const UInt64 count = left / 12;
            numbers.reserve( (size_t) count * 2 );
            for ( UInt64 k=0; k<count; ++k )
            {
                numbers.push_back( (Float64) (Int32) CMayaIffFile::ReadUInt32( values + k * 12 ) * seconds );
                numbers.push_back( CMayaIffFile::ReadFloat64( values + k * 12 + 4 ) );
            }
            if ( count * 12 != left )
                ++m_damaged;
        }
        else
        {
            CountUndecoded( "CMPD " + BaseName( name ) );
            return;
        }
    }
    else if ( tag == CMayaIffChunk::MakeCode( "MESH" ) )
    {
        if ( name != "o" )
        {
            CountUndecoded( "MESH " + name );
            return;
        }
        if ( DecodeMesh( values, left, executor ) )
            ++m_meshesDecoded;
        else
        {
            ++m_meshesUndecoded;
            ++m_damaged;
        }
        return;
    }
    else if ( tag == CMayaIffChunk::MakeCode( "ATTR" ) )
    {
        CountUndecoded( "ATTR attribute declarations (addAttr)" );
        return;
    }
    else
    {
        CountUndecoded( CMayaIffChunk::CodeToString( tag ) );
        return;
    }
    executor.SetAttribute( plug, type, -1, numbers, strings, tokens );
}

/*-------------------------------------------------------------------------*/

bool
CMayaBinaryReader::Read( const UInt8* data, UInt64 size )
{GUCEF_TRACE;

    CMayaIffFile file;
    CORE::CString error;
    if ( !file.Parse( data, size, error ) )
    {
        m_report.AddError( "maya", m_sourcePath, error );
        return false;
    }
    if ( file.GetFormType() != "Maya" )
        m_report.AddWarning( "maya", m_sourcePath, "the IFF form of the file has the type \"" + file.GetFormType() + "\" and not \"Maya\": the file is read as a Maya file" );
    if ( file.IsTruncated() )
        m_report.AddWarning( "maya", m_sourcePath, "the file is cut off: the chunks that it has are read" );

    CMayaCommandExecutor executor( m_scene, m_report, m_sourcePath );
    {
        // the numbers of the file are in the internal units of Maya
        CMayaStatement units;
        units.Add( "currentUnit", false );
        units.Add( "-l", false );
        units.Add( "centimeter", false );
        units.Add( "-a", false );
        units.Add( "radian", false );
        units.Add( "-t", false );
        units.Add( "sec", false );
        executor.Execute( units );
    }
    UInt32 attributeChunks = 0;
    for ( UInt32 c=0; c<file.GetChunkCount(); ++c )
    {
        const CMayaIffChunk& chunk = file.GetChunk( c );
        if ( chunk.IsForm() )
            continue;
        const Int32 parentIndex = chunk.GetParent();
        const UInt32 parentType = parentIndex >= 0 ? file.GetChunk( (UInt32) parentIndex ).GetFormTypeCode() : 0;
        const UInt8* chunkData = file.GetChunkData( c );
        const UInt64 chunkSize = chunk.GetDataSize();
        const UInt32 tag = chunk.GetTagCode();
        if ( parentType == HeaderTag )
            DecodeHeaderChunk( tag, chunkData, chunkSize, executor );
        else if ( parentType == ConnectionTag )
            DecodeConnection( tag, chunkData, chunkSize, executor );
        else if ( parentType == RootTag || parentType == ConnectionsTag || 0 == parentType )
            CountUndecoded( "Maya/" + chunk.GetTag() );
        else if ( tag == CMayaIffChunk::MakeCode( "CREA" ) && parentType != SelectionTag )
            DecodeCreate( parentType, chunkData, chunkSize, executor );
        else if ( tag == SelectionTag && parentType == SelectionTag )
        {
            CORE::CString::StringVector strings;
            ReadAllStrings( chunkData, chunkSize, strings );
            if ( !strings.empty() )
            {
                CMayaStatement statement;
                statement.Add( "select", false );
                statement.Add( "-ne", false );
                statement.Add( strings[ 0 ], true );
                executor.Execute( statement );
            }
        }
        else
        {
            ++attributeChunks;
            DecodeAttribute( tag, chunkData, chunkSize, executor );
        }
    }
    if ( m_damaged > 0 )
        m_report.AddWarning( "maya", m_sourcePath, CORE::UInt32ToString( m_damaged ) + " chunks are too short or too long for what they declare, or have an unexpected layout: they are left out or cut" );
    if ( m_meshesUndecoded > 0 )
        m_report.AddSkipped( "maya", m_sourcePath, CORE::UInt32ToString( m_meshesUndecoded ) + " MESH chunks do not have the layout of a polygon mesh that is decoded: the meshes are left out" );
    for ( GUCEF::map< CORE::CString, UInt32 >::const_iterator t = m_unknownNodeTypes.begin(); t != m_unknownNodeTypes.end(); ++t )
        m_report.AddSkipped( "maya", m_sourcePath, CORE::UInt32ToString( (*t).second ) + " nodes of the binary node type " + (*t).first + " are not converted: the node type is not known (plug-in types are numbered, not named)" );
    for ( GUCEF::map< CORE::CString, UInt32 >::const_iterator t = m_undecoded.begin(); t != m_undecoded.end(); ++t )
        m_report.AddSkipped( "maya", m_sourcePath, CORE::UInt32ToString( (*t).second ) + " chunks \"" + (*t).first + "\" are not decoded" );
    executor.Finish();
    return executor.GetExecutedCount() > 0;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace MAYA */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
