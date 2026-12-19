/*
 *  gucefLabLink: links the machines of a home network to its k3s cluster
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

//-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#include "gucefLabLink_Protocol.h"
#include "gucefLabLink_GrantHub.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;

namespace GUCEFLabLink {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

const char* CGrantHub::NoRunnerConfigured = "no runner configuration for this machine";
const char* CGrantHub::NoLlmKnown = "no LLM server known";

static const UInt32 MaxTextSizeInBytes = 64 * 1024;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The content of a text file of at most MaxTextSizeInBytes, empty when it cannot be read */
static CORE::CString
ReadSmallTextFile( const CORE::CString& path )
{GUCEF_TRACE;

    CORE::CDynamicBuffer content;
    if ( path.IsNULLOrEmpty() || !CORE::FileExists( path ) || !content.LoadContentFromFile( path ) )
        return CORE::CString::Empty;
    if ( 0 == content.GetDataSize() || content.GetDataSize() > MaxTextSizeInBytes )
        return CORE::CString::Empty;
    return CORE::CString( static_cast< const char* >( content.GetConstBufferPtr() ), content.GetDataSize() );
}

/*-------------------------------------------------------------------------*/

/** The first line of text, without the spaces and the line end around it */
static CORE::CString
FirstLine( const CORE::CString& text )
{GUCEF_TRACE;

    CORE::CString::StringVector lines = text.ParseElements( '\n', false );
    for ( size_t i=0; i<lines.size(); ++i )
    {
        const CORE::CString line = StripText( lines[ i ] );
        if ( !line.IsNULLOrEmpty() )
            return line;
    }
    return CORE::CString::Empty;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CGrantHub::CGrantHub( const SSettings& settings, CStore& store )
    : m_settings( settings )
    , m_store( store )
    , m_said()
    , m_lock()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CGrantHub::IsRegistrationToken( const CORE::CString& text )
{GUCEF_TRACE;

    const UInt32 size = text.Length();
    if ( size < 8 || size > 512 )
        return false;
    for ( UInt32 i=0; i<size; ++i )
    {
        const unsigned char c = (unsigned char) text[ i ];
        if ( c <= ' ' || c >= 127 )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGrantHub::IsInstanceUrl( const CORE::CString& text )
{GUCEF_TRACE;

    const CORE::CString lower = text.Lowercase();
    if ( !lower.StartsWith( "http://" ) && !lower.StartsWith( "https://" ) )
        return false;
    const UInt32 size = text.Length();
    if ( size < 10 || size > 512 )
        return false;
    for ( UInt32 i=0; i<size; ++i )
    {
        const unsigned char c = (unsigned char) text[ i ];
        if ( c <= ' ' || c >= 127 || '"' == c || '\\' == c || '\'' == c || '`' == c || '$' == c || ';' == c || '|' == c || '&' == c || '<' == c || '>' == c )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGrantHub::IsRunnerLabel( const CORE::CString& text )
{GUCEF_TRACE;

    const UInt32 size = text.Length();
    if ( 0 == size || size > 128 )
        return false;
    for ( UInt32 i=0; i<size; ++i )
    {
        const char c = text[ i ];
        const bool plain = ( c >= 'a' && c <= 'z' ) || ( c >= 'A' && c <= 'Z' ) || ( c >= '0' && c <= '9' ) ||
                           '_' == c || '.' == c || ':' == c || '/' == c || '-' == c;
        if ( !plain )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGrantHub::IsRunnerName( const CORE::CString& text )
{GUCEF_TRACE;

    const UInt32 size = text.Length();
    if ( 0 == size || size > 32 )
        return false;
    for ( UInt32 i=0; i<size; ++i )
    {
        const char c = text[ i ];
        const bool plain = ( c >= 'a' && c <= 'z' ) || ( c >= 'A' && c <= 'Z' ) || ( c >= '0' && c <= '9' ) || '_' == c || '-' == c;
        if ( !plain )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGrantHub::RunnerAllowed( const SRunnerSettings& runner, const CORE::CString& machineId, const CORE::CString& name )
{GUCEF_TRACE;

    const CORE::CString::StringSet& allowed = runner.machines;
    if ( allowed.empty() || allowed.find( "*" ) != allowed.end() || allowed.find( machineId ) != allowed.end() )
        return true;
    const CORE::CString lowerName = name.Lowercase();
    for ( CORE::CString::StringSet::const_iterator i = allowed.begin(); i != allowed.end(); ++i )
    {
        if ( (*i).Lowercase() == lowerName )
            return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

static bool
InSetIgnoringCase( const CORE::CString::StringSet& items, const CORE::CString& value )
{GUCEF_TRACE;

    const CORE::CString lower = value.Lowercase();
    for ( CORE::CString::StringSet::const_iterator i = items.begin(); i != items.end(); ++i )
    {
        if ( (*i).Lowercase() == lower )
            return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

/** Lower case, anything but letters, digits, _ . : and - becomes - */
static CORE::CString
LabelPart( const CORE::CString& text )
{GUCEF_TRACE;

    const CORE::CString lower = text.Lowercase();
    CORE::CString result;
    for ( UInt32 i=0; i<lower.Length(); ++i )
    {
        const char c = lower[ i ];
        const bool plain = ( c >= 'a' && c <= 'z' ) || ( c >= '0' && c <= '9' ) || '_' == c || '.' == c || ':' == c || '-' == c;
        result.Append( plain ? &c : "-", 1 );
    }
    return result;
}

/*-------------------------------------------------------------------------*/

bool
CGrantHub::RunnerPlatformAllowed( const SRunnerSettings& runner, const CORE::CString& os, const CORE::CString& arch )
{GUCEF_TRACE;

    if ( !runner.operatingSystems.empty() && ( os.IsNULLOrEmpty() || !InSetIgnoringCase( runner.operatingSystems, os ) ) )
        return false;
    if ( !runner.architectures.empty() && ( arch.IsNULLOrEmpty() || !InSetIgnoringCase( runner.architectures, arch ) ) )
        return false;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGrantHub::RunnerNeedsPlatform( const SRunnerSettings& runner )
{GUCEF_TRACE;

    if ( !runner.operatingSystems.empty() || !runner.architectures.empty() )
        return true;
    for ( size_t i=0; i<runner.labels.size(); ++i )
    {
        if ( runner.labels[ i ].HasSubstr( "{os}" ) >= 0 || runner.labels[ i ].HasSubstr( "{arch}" ) >= 0 )
            return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CGrantHub::ExpandRunnerLabel( const CORE::CString& label, const CORE::CString& os, const CORE::CString& arch )
{GUCEF_TRACE;

    return label.ReplaceSubstr( "{os}", LabelPart( os ) ).ReplaceSubstr( "{arch}", LabelPart( arch ) );
}

/*-------------------------------------------------------------------------*/

void
CGrantHub::Start( void )
{GUCEF_TRACE;

    if ( m_settings.runners.empty() )
        GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "gucefLabLink: No runner configuration is handed out (no --runner)" );
    for ( size_t r=0; r<m_settings.runners.size(); ++r )
    {
        const SRunnerSettings& runner = m_settings.runners[ r ];
        CORE::CString machines;
        for ( CORE::CString::StringSet::const_iterator i = runner.machines.begin(); i != runner.machines.end(); ++i )
        {
            if ( !machines.IsNULLOrEmpty() )
                machines += ", ";
            machines += (*i);
        }
        CORE::CString limits;
        for ( CORE::CString::StringSet::const_iterator i = runner.operatingSystems.begin(); i != runner.operatingSystems.end(); ++i )
            limits += ( limits.IsNULLOrEmpty() ? "os " : ", os " ) + (*i);
        for ( CORE::CString::StringSet::const_iterator i = runner.architectures.begin(); i != runner.architectures.end(); ++i )
            limits += ( limits.IsNULLOrEmpty() ? "arch " : ", arch " ) + (*i);
        GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "gucefLabLink: The runner configuration of " << runner.name << " (" << runner.url <<
                          ") is handed to " << ( machines.IsNULLOrEmpty() || runner.machines.find( "*" ) != runner.machines.end() ? CORE::CString( "every approved machine" ) : "these approved machines: " + machines ) <<
                          ( limits.IsNULLOrEmpty() ? CORE::CString::Empty : " of " + limits ) );
    }
    const CORE::CString endpoints = ReadSmallTextFile( CORE::CombinePath( m_settings.mcpDir, "endpoints" ) );
    GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "gucefLabLink: The LLM servers of the lab are " <<
                      ( endpoints.IsNULLOrEmpty() ? CORE::CString( "not known yet (no endpoints file in the MCP directory)" ) : CORE::CString( "handed to approved machines" ) ) );
}

/*-------------------------------------------------------------------------*/

void
CGrantHub::SaidOnce( const CORE::CString& key, const CORE::CString& text )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    if ( m_said.insert( key ).second )
        GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, text );
}

/*-------------------------------------------------------------------------*/

COMCORE::CRpcStatus
CGrantHub::Authorize( const char* what, const CORE::CString& subject, const CORE::CString::StringSet& roles,
                      const CORE::CString& peerAddress, CORE::CString& machineId, CORE::CString& name )
{GUCEF_TRACE;

    const CORE::CString address = peerAddress.IsNULLOrEmpty() ? CORE::CString( "an unknown address" ) : peerAddress;
    const bool approvedToken = roles.find( RoleApproved ) != roles.end() && roles.find( RoleLab ) == roles.end();
    machineId = subject.StartsWith( "drn:" ) ? subject.CutChars( 4, true ) : CORE::CString::Empty;
    if ( !approvedToken || machineId.IsNULLOrEmpty() )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "gucefLabLink: " << what << " refused to " << subject << " at " << address <<
                           ": only an approved machine gets it, not a token of the lab secret" );
        return COMCORE::CRpcStatus( COMCORE::RPC_STATUS_PERMISSION_DENIED, "this is for approved machines only" );
    }
    CORE::CString problem;
    GUCEF::vector< SApproval > approvals;
    if ( !m_store.LoadApprovals( approvals, problem ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "gucefLabLink: " << problem );
        return COMCORE::CRpcStatus( COMCORE::RPC_STATUS_UNAVAILABLE, "the cluster cannot read its approvals" );
    }
    bool approved = false;
    for ( size_t i=0; i<approvals.size(); ++i )
    {
        if ( approvals[ i ].machineId == machineId )
        {
            approved = approvals[ i ].state == AccessApproved;
            name = approvals[ i ].name;
        }
    }
    if ( !approved )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "gucefLabLink: " << what << " refused to " << subject << " at " << address << ": the machine is not approved" );
        return COMCORE::CRpcStatus( COMCORE::RPC_STATUS_PERMISSION_DENIED, "this is for approved machines only" );
    }
    return COMCORE::CRpcStatus( COMCORE::RPC_STATUS_OK );
}

/*-------------------------------------------------------------------------*/

COMCORE::CRpcStatus
CGrantHub::AnswerRunner( const CORE::CString& subject, const CORE::CString::StringSet& roles, const CORE::CString& peerAddress,
                         const CORE::CString& os, const CORE::CString& arch, SRunnerConfigAnswer& answer )
{GUCEF_TRACE;

    answer = SRunnerConfigAnswer();
    CORE::CString machineId, name;
    const COMCORE::CRpcStatus authorized = Authorize( "RunnerConfig", subject, roles, peerAddress, machineId, name );
    if ( !authorized.IsOk() )
        return authorized;

    bool platformMissing = false;
    for ( size_t r=0; r<m_settings.runners.size(); ++r )
    {
        const SRunnerSettings& runner = m_settings.runners[ r ];
        if ( !RunnerAllowed( runner, machineId, name ) )
        {
            SaidOnce( "runner-not-allowed:" + runner.name + ":" + machineId, "gucefLabLink: No " + runner.name + " runner configuration for " + name + " (" + machineId + "): it is not in the machines of this runner" );
            continue;
        }
        if ( RunnerNeedsPlatform( runner ) && ( os.IsNULLOrEmpty() || arch.IsNULLOrEmpty() ) )
        {
            platformMissing = true;
            SaidOnce( "runner-platform-unknown:" + runner.name + ":" + machineId, "gucefLabLink: No " + runner.name + " runner configuration for " + name + " (" + machineId + ") yet: it did not say what os and architecture it has" );
            continue;
        }
        if ( !RunnerPlatformAllowed( runner, os, arch ) )
        {
            SaidOnce( "runner-platform:" + runner.name + ":" + machineId + ":" + os + ":" + arch, "gucefLabLink: No " + runner.name + " runner configuration for " + name + " (" + machineId + "): " +
                      os + " " + arch + " is not an os and architecture of this runner" );
            continue;
        }
        // a solution whose settings are not valid is left out, the others are still handed out
        if ( !IsRunnerName( runner.name ) || !IsInstanceUrl( runner.url ) )
        {
            SaidOnce( "runner-config:" + runner.name, "gucefLabLink: The runner " + runner.name + " has no valid name or http:// or https:// address, it is not handed out" );
            continue;
        }
        const CORE::CString token = FirstLine( ReadSmallTextFile( runner.tokenFile ) );
        if ( !IsRegistrationToken( token ) )
        {
            SaidOnce( "runner-token:" + runner.name, "gucefLabLink: The registration token of the runner " + runner.name + " in " + runner.tokenFile + " is missing or not valid, it is not handed out" );
            continue;
        }
        CORE::CString::StringVector labels;
        for ( size_t i=0; i<runner.labels.size(); ++i )
            labels.push_back( ExpandRunnerLabel( runner.labels[ i ], os, arch ) );
        bool labelsOk = !labels.empty();
        for ( size_t i=0; i<labels.size(); ++i )
            labelsOk = labelsOk && IsRunnerLabel( labels[ i ] );
        if ( !labelsOk )
        {
            SaidOnce( "runner-label:" + runner.name, "gucefLabLink: The labels of the runner " + runner.name + " are missing or not valid (letters, digits and _ . : / - only), it is not handed out" );
            continue;
        }
        SRunnerEntry entry;
        entry.name = runner.name;
        entry.url = runner.url;
        entry.registrationToken = token;
        entry.labels = labels;
        if ( runner.url.Lowercase().StartsWith( "https://" ) )
            entry.caCertificate = ReadSmallTextFile( CORE::CombinePath( m_settings.mcpDir, "tls/ca.crt" ) );
        answer.runners.push_back( entry );
        SaidOnce( "runner-given:" + runner.name + ":" + machineId, "gucefLabLink: The runner configuration of " + runner.name + " is handed to " + name + " (" + machineId + ")" );
    }
    if ( answer.runners.empty() && platformMissing )
        return COMCORE::CRpcStatus( COMCORE::RPC_STATUS_UNAVAILABLE, "the cluster needs the os and architecture of this machine" );
    if ( answer.runners.empty() )
        return COMCORE::CRpcStatus( COMCORE::RPC_STATUS_NOT_FOUND, NoRunnerConfigured );
    return COMCORE::CRpcStatus( COMCORE::RPC_STATUS_OK );
}

/*-------------------------------------------------------------------------*/

COMCORE::CRpcStatus
CGrantHub::AnswerLlm( const CORE::CString& subject, const CORE::CString::StringSet& roles, const CORE::CString& peerAddress, SLlmConfigAnswer& answer )
{GUCEF_TRACE;

    answer = SLlmConfigAnswer();
    CORE::CString machineId, name;
    const COMCORE::CRpcStatus authorized = Authorize( "LlmConfig", subject, roles, peerAddress, machineId, name );
    if ( !authorized.IsOk() )
        return authorized;

    const CORE::CString endpoints = ReadSmallTextFile( CORE::CombinePath( m_settings.mcpDir, "endpoints" ) );
    bool any = false;
    CORE::CString::StringVector lines = endpoints.ParseElements( '\n', false );
    for ( size_t i=0; i<lines.size(); ++i )
    {
        const CORE::CString line = StripText( lines[ i ] );
        if ( !line.IsNULLOrEmpty() && '#' != line[ 0 ] )
            any = true;
    }
    if ( !any )
        return COMCORE::CRpcStatus( COMCORE::RPC_STATUS_NOT_FOUND, NoLlmKnown );
    answer.endpoints = endpoints;
    const CORE::CString key = FirstLine( ReadSmallTextFile( CORE::CombinePath( m_settings.mcpDir, "llm-api-key" ) ) );
    if ( IsRegistrationToken( key ) )
        answer.apiKey = key;
    return COMCORE::CRpcStatus( COMCORE::RPC_STATUS_OK );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUCEFLabLink */

/*-------------------------------------------------------------------------*/
