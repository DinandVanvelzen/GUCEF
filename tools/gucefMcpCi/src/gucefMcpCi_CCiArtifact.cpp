/*
 *  gucefMcpCi: MCP server that hands the build matrix of a repository to the lab CI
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "gucefMcpCi_CCiUtils.h"
#include "gucefMcpCi_CCiArtifact.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEFMcpCi {

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static const UInt32 MaxArtifacts = 1000;
static const UInt32 MaxNameChars = 128;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static CORE::CString
Text( const CORE::CDataNode& node, const char* name )
{
    return CCiUtils::Trimmed( node.GetAttributeValue( name ).AsString() );
}

/*-------------------------------------------------------------------------*/

static bool
ConsistsOf( const CORE::CString& text, bool allowUpperCase )
{
    if ( text.IsNULLOrEmpty() || text.Length() > MaxNameChars )
        return false;
    const char* c = text.C_String();
    for ( UInt32 i=0; i<text.Length(); ++i )
    {
        const bool letterOrDigit = ( c[ i ] >= 'a' && c[ i ] <= 'z' ) || ( c[ i ] >= '0' && c[ i ] <= '9' ) ||
                                   ( allowUpperCase && c[ i ] >= 'A' && c[ i ] <= 'Z' );
        if ( letterOrDigit )
            continue;
        if ( 0 == i || !( '.' == c[ i ] || '+' == c[ i ] || '~' == c[ i ] || '-' == c[ i ] ) )
            return false;
    }
    // two dots in a row never occur in a name
    return text.ReplaceSubstr( "..", "" ) == text;
}

/*-------------------------------------------------------------------------*/

static void
SaveStringArray( CORE::CDataNode& node, const char* name, const CORE::CString::StringVector& values )
{
    CORE::CDataNode* list = node.AddChild( name, GUCEF_DATATYPE_ARRAY );
    for ( size_t i=0; i<values.size(); ++i )
        list->AddValueAsChild( CORE::CVariant( values[ i ] ) );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CCiArtifact::CCiArtifact( void )
    : name()
    , kind( "deb" )
    , version()
    , arch()
    , fileName()
    , sizeInBytes( 0 )
    , sha256()
    , status()
    , blockedBy()
    , isProgram( false )
    , needs()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CCiArtifact::IsAvailable( void ) const
{GUCEF_TRACE;

    return ( status == "published" || status == "unchanged" ) && sizeInBytes > 0 && 64 == sha256.Length();
}

/*-------------------------------------------------------------------------*/

bool
CCiArtifact::IsValidName( const CORE::CString& text )
{GUCEF_TRACE;

    return ConsistsOf( text, false );
}

/*-------------------------------------------------------------------------*/

bool
CCiArtifact::IsValidVersion( const CORE::CString& text )
{GUCEF_TRACE;

    return ConsistsOf( text, true );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CCiArtifact::MakeDebFileName( const CORE::CString& name    ,
                              const CORE::CString& version ,
                              const CORE::CString& arch    )
{GUCEF_TRACE;

    if ( !IsValidName( name ) || !IsValidVersion( version ) || !IsValidName( arch ) )
        return CORE::CString::Empty;
    return name + "_" + version + "_" + arch + ".deb";
}

/*-------------------------------------------------------------------------*/

bool
CCiArtifact::LoadFromJson( const CORE::CDataNode& node )
{GUCEF_TRACE;

    *this = CCiArtifact();
    if ( GUCEF_DATATYPE_OBJECT != node.GetNodeType() )
        return false;
    name = Text( node, "name" );
    kind = Text( node, "kind" );
    version = Text( node, "version" );
    arch = Text( node, "arch" );
    // the file name is made here from checked parts: what the sender calls the file is never used as a path
    fileName = MakeDebFileName( name, version, arch );
    sizeInBytes = node.GetAttributeValue( "size" ).AsUInt64( 0 );
    sha256 = Text( node, "sha256" ).Lowercase();
    if ( !CCiUtils::IsHex( sha256, 64 ) || 64 != sha256.Length() )
        sha256 = CORE::CString::Empty;
    status = Text( node, "status" ).Lowercase();
    blockedBy = CCiUtils::GetStringArray( node, "blockedBy" );
    isProgram = node.GetAttributeValue( "program" ).AsBool( false );
    needs = CCiUtils::GetStringArray( node, "needs" );
    return IsValidName( name );
}

/*-------------------------------------------------------------------------*/

void
CCiArtifact::SaveToJson( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    node.SetAttribute( "name", name );
    node.SetAttribute( "kind", kind );
    node.SetAttribute( "version", version );
    node.SetAttribute( "arch", arch );
    node.SetAttribute( "size", sizeInBytes );
    node.SetAttribute( "sha256", sha256 );
    node.SetAttribute( "status", status );
    SaveStringArray( node, "blockedBy", blockedBy );
    node.SetAttribute( "program", isProgram );
    SaveStringArray( node, "needs", needs );
}

/*-------------------------------------------------------------------------*/

CCiArtifactList::CCiArtifactList( void )
    : runId()
    , commit()
    , ref()
    , scratch( true )
    , platform()
    , artifacts()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CCiArtifactList::LoadFromJson( const CORE::CDataNode& node, CORE::CString& problem )
{GUCEF_TRACE;

    *this = CCiArtifactList();
    const CORE::CDataNode* list = GUCEF_DATATYPE_OBJECT == node.GetNodeType() ? node.FindChild( "artifacts" ) : GUCEF_NULL;
    if ( GUCEF_NULL == list )
    {
        problem = "the answer has no artifacts list";
        return false;
    }
    runId = Text( node, "runId" );
    commit = Text( node, "commit" );
    ref = Text( node, "ref" );
    scratch = node.GetAttributeValue( "scratch" ).AsBool( true );
    platform = Text( node, "platform" );
    for ( CORE::CDataNode::const_iterator i = list->ConstBegin(); i != list->ConstEnd() && artifacts.size() < MaxArtifacts; ++i )
    {
        CCiArtifact artifact;
        if ( artifact.LoadFromJson( *(*i) ) )
            artifacts.push_back( artifact );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CCiArtifactList::SaveToJson( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    node.SetAttribute( "runId", runId );
    node.SetAttribute( "commit", commit );
    node.SetAttribute( "ref", ref );
    node.SetAttribute( "scratch", scratch );
    node.SetAttribute( "platform", platform );
    CORE::CDataNode* list = node.AddChild( "artifacts", GUCEF_DATATYPE_ARRAY );
    for ( size_t i=0; i<artifacts.size(); ++i )
        artifacts[ i ].SaveToJson( *list->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT ) );
}

/*-------------------------------------------------------------------------*/

const CCiArtifact*
CCiArtifactList::Find( const CORE::CString& name ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<artifacts.size(); ++i )
        if ( artifacts[ i ].name == name )
            return &artifacts[ i ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

}; /* namespace GUCEFMcpCi */

/*-------------------------------------------------------------------------*/
