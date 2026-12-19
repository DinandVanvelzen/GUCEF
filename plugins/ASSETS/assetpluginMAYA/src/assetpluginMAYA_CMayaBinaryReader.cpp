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

// the strings of a chunk, each ended by a zero byte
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
IsKnownStructureTag( const CORE::CString& tag )
{
    return tag == "ICON" || tag == "UVER" || tag == "MADE" || tag == "CHNG" || tag == "INFO" || tag == "OBJN";
}

}

/*-------------------------------------------------------------------------*/

CMayaBinaryReader::CMayaBinaryReader( CMayaScene& scene, ASSETCONVERTER::CConversionReport& report, const CORE::CString& sourcePath )
    : m_scene( scene )
    , m_report( report )
    , m_sourcePath( sourcePath )
    , m_undecodedTags()
    , m_undecodedTypes()
    , m_damaged( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CMayaBinaryReader::~CMayaBinaryReader()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CMayaBinaryReader::DecodeAttribute( const UInt8* data, UInt64 size, CMayaCommandExecutor& executor )
{GUCEF_TRACE;

    // the plug and the data type as strings, then the values
    CORE::CString names[ 2 ];
    UInt64 position = 0;
    for ( UInt32 n=0; n<2; ++n )
    {
        if ( position >= size )
            return false;
        UInt64 stop = position;
        while ( stop < size && 0 != data[ stop ] )
            ++stop;
        names[ n ] = CORE::CString( (const char*) data + position, (UInt32) ( stop - position ) );
        position = stop + 1 < size ? stop + 1 : size;
    }
    const CORE::CString plug = names[ 0 ];
    CORE::CString type = names[ 1 ];
    const UInt8* values = data + position;
    const UInt64 remaining = size - position;
    if ( type.IsNULLOrEmpty() )
        type = "double";

    GUCEF::vector< Float64 > numbers;
    CORE::CString::StringVector strings;
    CORE::CString::StringVector tokens;

    if ( type == "string" )
    {
        CORE::CString::StringVector all;
        ReadAllStrings( values, remaining, all );
        strings.push_back( all.empty() ? CORE::CString::Empty : all[ 0 ] );
    }
    else if ( type == "stringArray" || type == "componentList" )
    {
        if ( remaining < 4 )
            return false;
        const UInt32 count = CMayaIffFile::ReadUInt32( values );
        CORE::CString::StringVector all;
        ReadAllStrings( values + 4, remaining - 4, all );
        for ( size_t s=0; s<all.size() && s<count; ++s )
            strings.push_back( all[ s ] );
    }
    else
    {
        // the width in bytes of one number, whether it is a float, and for the array types the number of numbers per element
        UInt32 width = 0;
        bool isFloat = false;
        bool isArray = false;
        UInt32 perElement = 1;
        if ( type == "doubleArray" ) { width = 8; isFloat = true; isArray = true; }
        else if ( type == "vectorArray" ) { width = 8; isFloat = true; isArray = true; perElement = 3; }
        else if ( type == "pointArray" ) { width = 8; isFloat = true; isArray = true; perElement = 4; }
        else if ( type == "floatArray" ) { width = 4; isFloat = true; isArray = true; }
        else if ( type == "Int32Array" || type == "int32Array" ) { width = 4; isArray = true; }
        else if ( type == "matrix" ) { width = 8; isFloat = true; }
        else if ( type == "double" || type == "double2" || type == "double3" || type == "double4" ) { width = 8; isFloat = true; }
        else if ( type == "float" || type == "float2" || type == "float3" ) { width = 4; isFloat = true; }
        else if ( type == "long" || type == "long2" || type == "long3" || type == "int" || type == "enum" ) { width = 4; }
        else if ( type == "short" || type == "short2" || type == "short3" ) { width = 2; }
        else if ( type == "bool" || type == "byte" ) { width = 1; }
        if ( 0 == width )
        {
            ++m_undecodedTypes[ type ];
            return true;
        }
        const UInt8* cursor = values;
        UInt64 left = remaining;
        UInt64 count = left / width;
        if ( isArray )
        {
            if ( left < 4 )
                return false;
            const UInt64 declared = (UInt64) CMayaIffFile::ReadUInt32( cursor ) * perElement;
            cursor += 4;
            left -= 4;
            count = declared < left / width ? declared : left / width;
            if ( declared > left / width )
                ++m_damaged;
        }
        numbers.reserve( (size_t) count );
        for ( UInt64 n=0; n<count; ++n )
        {
            const UInt8* at = cursor + n * width;
            if ( isFloat )
                numbers.push_back( 8 == width ? CMayaIffFile::ReadFloat64( at ) : (Float64) CMayaIffFile::ReadFloat32( at ) );
            else if ( 4 == width )
                numbers.push_back( (Float64) (Int32) CMayaIffFile::ReadUInt32( at ) );
            else if ( 2 == width )
                numbers.push_back( (Float64) (Int16) CMayaIffFile::ReadUInt16( at ) );
            else
                numbers.push_back( (Float64) at[ 0 ] );
        }
    }
    executor.SetAttribute( plug, type, -1, numbers, strings, tokens );
    return true;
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
    for ( UInt32 c=0; c<file.GetChunkCount(); ++c )
    {
        const CMayaIffChunk& chunk = file.GetChunk( c );
        if ( chunk.IsForm() )
            continue;
        const UInt8* chunkData = file.GetChunkData( c );
        const UInt64 chunkSize = chunk.GetDataSize();
        const CORE::CString& tag = chunk.GetTag();
        CORE::CString::StringVector strings;
        ReadAllStrings( chunkData, chunkSize, strings );
        CMayaStatement statement;
        if ( tag == "VERS" )
        {
            if ( !strings.empty() )
                m_scene.SetVersion( strings[ 0 ] );
        }
        else if ( tag == "LUNI" || tag == "AUNI" || tag == "TUNI" )
        {
            if ( !strings.empty() )
            {
                statement.Add( "currentUnit", false );
                statement.Add( tag == "LUNI" ? "-l" : ( tag == "AUNI" ? "-a" : "-t" ), false );
                statement.Add( strings[ 0 ], false );
                executor.Execute( statement );
            }
        }
        else if ( tag == "FINF" )
        {
            if ( strings.size() >= 2 )
            {
                statement.Add( "fileInfo", false );
                statement.Add( strings[ 0 ], true );
                statement.Add( strings[ 1 ], true );
                executor.Execute( statement );
            }
        }
        else if ( tag == "PLUG" )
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
        else if ( tag == "CREA" )
        {
            if ( strings.size() >= 2 )
            {
                statement.Add( "createNode", false );
                statement.Add( strings[ 0 ], true );
                statement.Add( "-n", false );
                statement.Add( strings[ 1 ], true );
                if ( strings.size() >= 3 && !strings[ 2 ].IsNULLOrEmpty() )
                {
                    statement.Add( "-p", false );
                    statement.Add( strings[ 2 ], true );
                }
                executor.Execute( statement );
            }
            else
                ++m_damaged;
        }
        else if ( tag == "SLCT" )
        {
            if ( !strings.empty() )
            {
                statement.Add( "select", false );
                statement.Add( "-ne", false );
                statement.Add( strings[ 0 ], true );
                executor.Execute( statement );
            }
        }
        else if ( tag == "CONN" )
        {
            if ( strings.size() >= 2 )
            {
                statement.Add( "connectAttr", false );
                statement.Add( strings[ 0 ], true );
                statement.Add( strings[ 1 ], true );
                executor.Execute( statement );
            }
            else
                ++m_damaged;
        }
        else if ( tag == "ATTR" )
        {
            if ( !DecodeAttribute( chunkData, chunkSize, executor ) )
                ++m_damaged;
        }
        else if ( !IsKnownStructureTag( tag ) )
        {
            ++m_undecodedTags[ tag ];
        }
    }
    if ( m_damaged > 0 )
        m_report.AddWarning( "maya", m_sourcePath, CORE::UInt32ToString( m_damaged ) + " chunks are too short for what they declare: they are left out or cut" );
    for ( GUCEF::map< CORE::CString, UInt32 >::const_iterator t = m_undecodedTags.begin(); t != m_undecodedTags.end(); ++t )
        m_report.AddSkipped( "maya", m_sourcePath, CORE::UInt32ToString( (*t).second ) + " chunks with the tag \"" + (*t).first + "\" are not decoded" );
    for ( GUCEF::map< CORE::CString, UInt32 >::const_iterator t = m_undecodedTypes.begin(); t != m_undecodedTypes.end(); ++t )
        m_report.AddSkipped( "maya", m_sourcePath, CORE::UInt32ToString( (*t).second ) + " attribute values of the data type \"" + (*t).first + "\" are not decoded: the topology of the polygon meshes of a binary file is not converted" );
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
