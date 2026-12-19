/*
 *  assetpluginMAYA: CMayaCommandExecutor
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

#ifndef GUCEF_ASSETPLUGIN_MAYA_CMAYASTATEMENT_H
#include "assetpluginMAYA_CMayaStatement.h"
#define GUCEF_ASSETPLUGIN_MAYA_CMAYASTATEMENT_H
#endif /* GUCEF_ASSETPLUGIN_MAYA_CMAYASTATEMENT_H ? */

#ifndef GUCEF_ASSETPLUGIN_MAYA_CMAYAPLUG_H
#include "assetpluginMAYA_CMayaPlug.h"
#define GUCEF_ASSETPLUGIN_MAYA_CMAYAPLUG_H
#endif /* GUCEF_ASSETPLUGIN_MAYA_CMAYAPLUG_H ? */

#ifndef GUCEF_ASSETPLUGIN_MAYA_CMAYASTATEMENTREADER_H
#include "assetpluginMAYA_CMayaStatementReader.h"
#define GUCEF_ASSETPLUGIN_MAYA_CMAYASTATEMENTREADER_H
#endif /* GUCEF_ASSETPLUGIN_MAYA_CMAYASTATEMENTREADER_H ? */

#include <stdlib.h>
#include <string.h>

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "assetpluginMAYA_CMayaCommandExecutor.h"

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

static bool
ParseNumber( const CORE::CString& text, bool quoted, Float64& value )
{GUCEF_TRACE;

    if ( quoted || text.IsNULLOrEmpty() )
        return false;
    const char* chars = text.C_String();
    if ( 0 == strcmp( chars, "yes" ) || 0 == strcmp( chars, "on" ) || 0 == strcmp( chars, "true" ) )
    {
        value = 1.0;
        return true;
    }
    if ( 0 == strcmp( chars, "no" ) || 0 == strcmp( chars, "off" ) || 0 == strcmp( chars, "false" ) )
    {
        value = 0.0;
        return true;
    }
    char* end = GUCEF_NULL;
    value = strtod( chars, &end );
    return GUCEF_NULL != end && end != chars && '\0' == *end;
}

static bool
IsCountedType( const CORE::CString& type, UInt32& components )
{GUCEF_TRACE;

    components = 1;
    if ( type == "vectorArray" )
        components = 3;
    else if ( type == "pointArray" )
        components = 4;
    return type == "doubleArray" || type == "Int32Array" || type == "int32Array" || type == "floatArray" || type == "vectorArray" ||
           type == "pointArray" || type == "stringArray" || type == "componentList";
}

static bool
IsTokenType( const CORE::CString& type )
{GUCEF_TRACE;

    return type == "polyFaces" || type == "nurbsCurve" || type == "nurbsSurface" || type == "lattice" || type == "attributeAlias" ||
           type == "mesh" || type == "reflectanceRGB" || type == "spectrumRGB" || type == "cone" || type == "sphere" || type == "dataPolyComponent" ||
           type == "dataPolyComponentMesh" || type == "nurbsTrimface";
}

static const char* const IgnoredCommands[] =
{
    "lockNode", "dataStructure", "setToolTo", "fileInfo", "createRenderLayer", "createDisplayLayer", "playbackOptions", "setDefaultShadingGroup",
    "defaultNavigation", "setNodeLayer", "select", "currentUnit", "requires", "connectAttr", "setAttr", "createNode", "rename", "parent", "file",
    "namespace", "workspace", "evalDeferred", "autoKeyframe", "colorManagementPrefs", "scriptNode"
};

}

/*-------------------------------------------------------------------------*/

CMayaCommandExecutor::CMayaCommandExecutor( CMayaScene& scene, ASSETCONVERTER::CConversionReport& report, const CORE::CString& sourcePath )
    : m_scene( scene )
    , m_report( report )
    , m_sourcePath( sourcePath )
    , m_current( -1 )
    , m_executed( 0 )
    , m_unknownTargets( 0 )
    , m_nameCounter( 0 )
    , m_nextAvailable()
    , m_unknownCommands()
    , m_plugins()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CMayaCommandExecutor::~CMayaCommandExecutor()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

UInt32 CMayaCommandExecutor::GetExecutedCount( void ) const {GUCEF_TRACE; return m_executed; }

/*-------------------------------------------------------------------------*/

void
CMayaCommandExecutor::Finish( void )
{GUCEF_TRACE;

    if ( m_unknownTargets > 0 )
        m_report.AddWarning( "maya", m_sourcePath, CORE::UInt32ToString( m_unknownTargets ) + " attribute values or connections name a node that the file does not create: they are left out" );
    for ( GUCEF::map< CORE::CString, UInt32 >::const_iterator i = m_unknownCommands.begin(); i != m_unknownCommands.end(); ++i )
        m_report.AddSkipped( "maya", m_sourcePath, CORE::UInt32ToString( (*i).second ) + " commands \"" + (*i).first + "\" are not executed: only the commands that build a scene are" );
    if ( !m_plugins.empty() )
    {
        CORE::CString names;
        for ( size_t p=0; p<m_plugins.size(); ++p )
            names += ( 0 == p ? "" : ", " ) + m_plugins[ p ];
        m_report.AddInfo( "maya", m_sourcePath, "the file requires the plug-ins " + names + ": the nodes of these plug-ins are read as nodes of an unknown type" );
    }
}

/*-------------------------------------------------------------------------*/

void
CMayaCommandExecutor::Execute( const CMayaStatement& statement )
{GUCEF_TRACE;

    const CORE::CString& command = statement.GetText( 0 );
    if ( command == "createNode" )
        ExecuteCreateNode( statement );
    else if ( command == "setAttr" )
        ExecuteSetAttr( statement );
    else if ( command == "connectAttr" )
        ExecuteConnectAttr( statement );
    else if ( command == "select" )
        ExecuteSelect( statement );
    else if ( command == "rename" )
        ExecuteRename( statement );
    else if ( command == "parent" )
        ExecuteParent( statement );
    else if ( command == "currentUnit" )
        ExecuteCurrentUnit( statement );
    else if ( command == "requires" )
        ExecuteRequires( statement );
    else if ( command == "file" )
        ExecuteFile( statement );
    else if ( command == "fileInfo" )
    {
        if ( statement.GetCount() >= 3 )
        {
            m_scene.AddFileInfo( statement.GetText( 1 ), statement.GetText( 2 ) );
            ++m_executed;
        }
    }
    else
    {
        bool known = false;
        for ( UInt32 c=0; c<sizeof( IgnoredCommands ) / sizeof( IgnoredCommands[ 0 ] ); ++c )
            if ( command == IgnoredCommands[ c ] )
                known = true;
        if ( !known )
            ++m_unknownCommands[ command ];
    }
}

/*-------------------------------------------------------------------------*/

void
CMayaCommandExecutor::ExecuteCreateNode( const CMayaStatement& statement )
{GUCEF_TRACE;

    CORE::CString type;
    CORE::CString name;
    CORE::CString parent;
    bool shared = false;
    for ( UInt32 t=1; t<statement.GetCount(); ++t )
    {
        if ( statement.IsFlag( t ) )
        {
            const char* chars = statement.GetText( t ).C_String() + 1;
            if ( ( 0 == strcmp( chars, "n" ) || 0 == strcmp( chars, "name" ) ) && t + 1 < statement.GetCount() )
                name = statement.GetText( ++t );
            else if ( ( 0 == strcmp( chars, "p" ) || 0 == strcmp( chars, "parent" ) ) && t + 1 < statement.GetCount() )
                parent = statement.GetText( ++t );
            else if ( 0 == strcmp( chars, "s" ) || 0 == strcmp( chars, "shared" ) )
                shared = true;
        }
        else if ( type.IsNULLOrEmpty() )
        {
            type = statement.GetText( t );
        }
    }
    if ( type.IsNULLOrEmpty() )
        return;
    if ( name.IsNULLOrEmpty() )
        name = type + CORE::UInt32ToString( ++m_nameCounter );
    const UInt32 index = m_scene.AddNode( type, name, parent );
    m_scene.GetNode( index ).SetShared( shared );
    m_current = (Int32) index;
    ++m_executed;
}

/*-------------------------------------------------------------------------*/

void
CMayaCommandExecutor::ExecuteSetAttr( const CMayaStatement& statement )
{GUCEF_TRACE;

    CORE::CString type;
    CORE::CString plugText;
    Int32 size = -1;
    GUCEF::vector< UInt32 > values;
    for ( UInt32 t=1; t<statement.GetCount(); ++t )
    {
        Float64 ignored = 0.0;
        // a minus sign and a letter start a flag, unless the text is one of the numbers that start so
        if ( statement.IsFlag( t ) && !( !plugText.IsNULLOrEmpty() && ( statement.GetText( t ) == "-inf" || statement.GetText( t ) == "-nan" ) ) )
        {
            const char* chars = statement.GetText( t ).C_String() + 1;
            if ( ( 0 == strcmp( chars, "type" ) || 0 == strcmp( chars, "typ" ) ) && t + 1 < statement.GetCount() )
                type = statement.GetText( ++t );
            else if ( ( 0 == strcmp( chars, "size" ) || 0 == strcmp( chars, "s" ) ) && t + 1 < statement.GetCount() )
            {
                Float64 count = 0.0;
                if ( ParseNumber( statement.GetText( t + 1 ), statement.IsQuoted( t + 1 ), count ) )
                    size = (Int32) count;
                ++t;
            }
            else if ( ( 0 == strcmp( chars, "keyable" ) || 0 == strcmp( chars, "k" ) || 0 == strcmp( chars, "lock" ) || 0 == strcmp( chars, "l" ) ||
                        0 == strcmp( chars, "channelBox" ) || 0 == strcmp( chars, "cb" ) || 0 == strcmp( chars, "caching" ) || 0 == strcmp( chars, "ch" ) ||
                        0 == strcmp( chars, "capacity" ) || 0 == strcmp( chars, "ca" ) ) && t + 1 < statement.GetCount() &&
                      ParseNumber( statement.GetText( t + 1 ), statement.IsQuoted( t + 1 ), ignored ) )
                ++t;
            continue;
        }
        if ( plugText.IsNULLOrEmpty() )
            plugText = statement.GetText( t );
        else
            values.push_back( t );
    }
    if ( plugText.IsNULLOrEmpty() || values.empty() )
        return;

    // a later range of an attribute of a token type is written without the type
    if ( type.IsNULLOrEmpty() )
    {
        CMayaPlug existing;
        if ( existing.Parse( plugText, false ) && existing.HasIndex() && !existing.GetKey().IsNULLOrEmpty() )
        {
            const Int32 existingNode = existing.GetNodeName().IsNULLOrEmpty() ? m_current : m_scene.FindNode( existing.GetNodeName() );
            if ( existingNode >= 0 )
            {
                const CMayaAttribute* previous = m_scene.GetNode( (UInt32) existingNode ).FindAttribute( existing.GetKey() );
                if ( GUCEF_NULL != previous && IsTokenType( previous->GetType() ) )
                    type = previous->GetType();
            }
        }
    }

    UInt32 components = 1;
    const bool counted = IsCountedType( type, components );
    const size_t start = counted ? 1 : 0;
    GUCEF::vector< Float64 > numbers;
    CORE::CString::StringVector strings;
    CORE::CString::StringVector tokens;
    Float64 probe = 0.0;
    if ( IsTokenType( type ) || ( type == "matrix" && !ParseNumber( statement.GetText( values[ 0 ] ), statement.IsQuoted( values[ 0 ] ), probe ) ) )
    {
        for ( size_t v=0; v<values.size(); ++v )
            tokens.push_back( statement.GetText( values[ v ] ) );
    }
    else
    {
        numbers.reserve( values.size() );
        for ( size_t v=start; v<values.size(); ++v )
        {
            Float64 number = 0.0;
            if ( type != "string" && ParseNumber( statement.GetText( values[ v ] ), statement.IsQuoted( values[ v ] ), number ) )
                numbers.push_back( number );
            else
                strings.push_back( statement.GetText( values[ v ] ) );
        }
    }
    SetAttribute( plugText, type, size, numbers, strings, tokens );
}

/*-------------------------------------------------------------------------*/

void
CMayaCommandExecutor::SetAttribute( const CORE::CString& plugText, const CORE::CString& type, Int32 size, const GUCEF::vector< Float64 >& numbers, const CORE::CString::StringVector& strings, const CORE::CString::StringVector& tokens )
{GUCEF_TRACE;

    CMayaPlug plug;
    if ( !plug.Parse( plugText, false ) || plug.GetKey().IsNULLOrEmpty() )
        return;
    Int32 nodeIndex = m_current;
    if ( !plug.GetNodeName().IsNULLOrEmpty() )
        nodeIndex = m_scene.FindNode( plug.GetNodeName() );
    if ( nodeIndex < 0 )
    {
        ++m_unknownTargets;
        return;
    }
    CMayaAttribute& attribute = m_scene.GetNode( (UInt32) nodeIndex ).GetOrAddAttribute( plug.GetKey() );
    attribute.SetType( type );
    ++m_executed;

    const UInt32 first = plug.HasIndex() ? plug.GetFirstIndex() : 0;
    if ( !tokens.empty() )
    {
        // a second statement for a later range of the same attribute continues the tokens
        CORE::CString::StringVector all;
        if ( plug.HasIndex() && first > 0 )
            all = attribute.GetTokens();
        all.insert( all.end(), tokens.begin(), tokens.end() );
        attribute.SetTokens( all );
        return;
    }
    if ( !strings.empty() )
        attribute.SetStrings( strings );
    if ( numbers.empty() )
        return;

    UInt32 components = 1;
    UInt32 elements = 1;
    if ( IsCountedType( type, components ) )
        elements = (UInt32) ( numbers.size() / components );
    else if ( type == "matrix" )
        components = 16;
    else
    {
        if ( plug.HasIndex() )
            elements = plug.GetElementCount();
        else if ( size > 0 )
            elements = (UInt32) size;
        components = numbers.size() >= elements ? (UInt32) ( numbers.size() / elements ) : 1;
    }
    if ( 0 == components )
        components = 1;
    elements = (UInt32) ( numbers.size() / components );
    if ( elements > 0 )
        attribute.SetNumbers( first, elements, components, numbers );
}

/*-------------------------------------------------------------------------*/

void
CMayaCommandExecutor::ExecuteConnectAttr( const CMayaStatement& statement )
{GUCEF_TRACE;

    CORE::CString source;
    CORE::CString destination;
    bool nextAvailable = false;
    for ( UInt32 t=1; t<statement.GetCount(); ++t )
    {
        if ( statement.IsFlag( t ) )
        {
            const char* chars = statement.GetText( t ).C_String() + 1;
            if ( 0 == strcmp( chars, "na" ) || 0 == strcmp( chars, "nextAvailable" ) )
                nextAvailable = true;
        }
        else if ( source.IsNULLOrEmpty() )
            source = statement.GetText( t );
        else if ( destination.IsNULLOrEmpty() )
            destination = statement.GetText( t );
    }
    if ( source.IsNULLOrEmpty() || destination.IsNULLOrEmpty() )
        return;
    if ( nextAvailable )
    {
        CMayaPlug plug;
        if ( plug.Parse( destination, true ) && !plug.HasIndex() )
            destination += "[" + CORE::UInt32ToString( m_nextAvailable[ destination ]++ ) + "]";
    }
    m_scene.AddConnection( source, destination );
    ++m_executed;
}

/*-------------------------------------------------------------------------*/

void
CMayaCommandExecutor::ExecuteSelect( const CMayaStatement& statement )
{GUCEF_TRACE;

    for ( UInt32 t=1; t<statement.GetCount(); ++t )
    {
        if ( statement.IsFlag( t ) )
            continue;
        const CORE::CString& name = statement.GetText( t );
        Int32 index = m_scene.FindNode( name );
        if ( index < 0 )
        {
            // a node that every scene has and the file only modifies: the type follows from its name
            CORE::CString type;
            if ( name == ":initialShadingGroup" || name == ":initialParticleSE" )
                type = "shadingEngine";
            else if ( name == ":lambert1" )
                type = "lambert";
            else if ( name == ":particleCloud1" )
                type = "particleCloud";
            index = (Int32) m_scene.AddNode( type, name, CORE::CString::Empty );
            m_scene.GetNode( (UInt32) index ).SetShared( true );
        }
        m_current = index;
        return;
    }
}

/*-------------------------------------------------------------------------*/

void
CMayaCommandExecutor::ExecuteRename( const CMayaStatement& statement )
{GUCEF_TRACE;

    CORE::CString names[ 2 ];
    UInt32 found = 0;
    for ( UInt32 t=1; t<statement.GetCount() && found < 2; ++t )
    {
        if ( statement.IsFlag( t ) )
        {
            // "-uid" has the new unique identifier as its argument
            if ( 0 == strcmp( statement.GetText( t ).C_String(), "-uid" ) )
                return;
            continue;
        }
        names[ found++ ] = statement.GetText( t );
    }
    if ( found < 2 )
        return;
    const Int32 index = m_scene.FindNode( names[ 0 ] );
    if ( index >= 0 )
    {
        m_scene.RenameNode( (UInt32) index, names[ 1 ] );
        ++m_executed;
    }
}

/*-------------------------------------------------------------------------*/

void
CMayaCommandExecutor::ExecuteParent( const CMayaStatement& statement )
{GUCEF_TRACE;

    CORE::CString names[ 2 ];
    UInt32 found = 0;
    bool toWorld = false;
    for ( UInt32 t=1; t<statement.GetCount(); ++t )
    {
        if ( statement.IsFlag( t ) )
        {
            const char* chars = statement.GetText( t ).C_String() + 1;
            if ( 0 == strcmp( chars, "w" ) || 0 == strcmp( chars, "world" ) )
                toWorld = true;
        }
        else if ( found < 2 )
            names[ found++ ] = statement.GetText( t );
    }
    if ( 0 == found || ( 1 == found && !toWorld ) )
        return;
    const Int32 index = m_scene.FindNode( names[ 0 ] );
    if ( index < 0 )
        return;
    m_scene.SetParent( (UInt32) index, toWorld ? CORE::CString::Empty : names[ 1 ] );
    ++m_executed;
}

/*-------------------------------------------------------------------------*/

void
CMayaCommandExecutor::ExecuteCurrentUnit( const CMayaStatement& statement )
{GUCEF_TRACE;

    CORE::CString linear = m_scene.GetLinearUnit();
    CORE::CString angular = m_scene.GetAngularUnit();
    CORE::CString time = m_scene.GetTimeUnit();
    for ( UInt32 t=1; t+1<statement.GetCount(); ++t )
    {
        if ( !statement.IsFlag( t ) )
            continue;
        const char* chars = statement.GetText( t ).C_String() + 1;
        if ( 0 == strcmp( chars, "l" ) || 0 == strcmp( chars, "linear" ) )
            linear = statement.GetText( ++t );
        else if ( 0 == strcmp( chars, "a" ) || 0 == strcmp( chars, "angle" ) )
            angular = statement.GetText( ++t );
        else if ( 0 == strcmp( chars, "t" ) || 0 == strcmp( chars, "time" ) )
            time = statement.GetText( ++t );
    }
    m_scene.SetUnits( linear, angular, time );
    ++m_executed;
}

/*-------------------------------------------------------------------------*/

void
CMayaCommandExecutor::ExecuteRequires( const CMayaStatement& statement )
{GUCEF_TRACE;

    CORE::CString::StringVector words;
    for ( UInt32 t=1; t<statement.GetCount(); ++t )
    {
        if ( statement.IsFlag( t ) )
        {
            // "-nodeType" and "-dataType" have the name of a type as argument
            if ( t + 1 < statement.GetCount() && ( 0 == strcmp( statement.GetText( t ).C_String(), "-nodeType" ) || 0 == strcmp( statement.GetText( t ).C_String(), "-dataType" ) ) )
                ++t;
            continue;
        }
        words.push_back( statement.GetText( t ) );
    }
    if ( words.empty() )
        return;
    if ( words[ 0 ] == "maya" )
    {
        if ( words.size() > 1 && m_scene.GetVersion().IsNULLOrEmpty() )
            m_scene.SetVersion( words[ 1 ] );
    }
    else
    {
        bool known = false;
        for ( size_t p=0; p<m_plugins.size(); ++p )
            known = known || m_plugins[ p ] == words[ 0 ];
        if ( !known )
            m_plugins.push_back( words[ 0 ] );
    }
    ++m_executed;
}

/*-------------------------------------------------------------------------*/

void
CMayaCommandExecutor::ExecuteFile( const CMayaStatement& statement )
{GUCEF_TRACE;

    // "file -r ... "path"" is a reference to another scene file, "file -rdi" the same for a nested one: the file itself is not read
    CORE::CString path;
    bool isReference = false;
    for ( UInt32 t=1; t<statement.GetCount(); ++t )
    {
        if ( statement.IsFlag( t ) )
        {
            const char* chars = statement.GetText( t ).C_String() + 1;
            if ( 0 == strcmp( chars, "r" ) || 0 == strcmp( chars, "reference" ) || 0 == strcmp( chars, "rdi" ) || 0 == strcmp( chars, "referenceDepth" ) )
                isReference = true;
        }
        else
            path = statement.GetText( t );
    }
    if ( isReference )
        m_report.AddSkipped( "maya", m_sourcePath, "the scene references the file " + path + ": the contents of referenced files are not part of the conversion" );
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
