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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#include "gucefLabLink_Protocol.h"
#include "gucefLabLink_CiFiles.h"
#include "gucefLabLink_GrantFiles.h"

using namespace GUCEF;

namespace GUCEFLabLink {

CGrantFiles::CGrantFiles( const CORE::CString& mcpDir, const CORE::CString& owner )
    : m_runnerDirectory( CORE::CombinePath( mcpDir, "runner" ) )
    , m_llmDirectory( CORE::CombinePath( mcpDir, "lab" ) )
    , m_owner( owner )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const CORE::CString& CGrantFiles::GetRunnerDirectory( void ) const { return m_runnerDirectory; }
const CORE::CString& CGrantFiles::GetLlmDirectory( void ) const { return m_llmDirectory; }

/*-------------------------------------------------------------------------*/

bool
CGrantFiles::MakeDirectory( const CORE::CString& directory, CORE::CString& problem )
{GUCEF_TRACE;

    if ( !CORE::DirExists( directory ) )
    {
        if ( !CORE::CreateDirs( directory ) )
        {
            problem = "the directory " + directory + " cannot be made";
            return false;
        }
    }
    CORE::SetOwnerOnlyAccess( directory );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGrantFiles::WriteFile( const CORE::CString& directory, const char* name, const CORE::CString& content, bool& changed, CORE::CString& problem )
{GUCEF_TRACE;

    changed = false;
    if ( !MakeDirectory( directory, problem ) )
        return false;
    CORE::CString ownerProblem;
    if ( !CCiFiles::WriteOwnerOnlyFile( CORE::CombinePath( directory, name ), content, m_owner, changed, ownerProblem, problem ) )
        return false;
    if ( !ownerProblem.IsNULLOrEmpty() )
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "gucefLabLink: " << CORE::CombinePath( directory, name ) << " stays with the user of the lab link: " << ownerProblem );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGrantFiles::RemoveFile( const CORE::CString& directory, const char* name, bool& removed, CORE::CString& problem )
{GUCEF_TRACE;

    const CORE::CString path = CORE::CombinePath( directory, name );
    if ( !CORE::FileExists( path ) )
        return true;
    if ( !CORE::DeleteFile( path ) )
    {
        problem = path + " cannot be removed";
        return false;
    }
    removed = true;
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString::StringVector
CGrantFiles::KnownRunners( void )
{GUCEF_TRACE;

    CORE::CString::StringVector names;
    CORE::CDynamicBuffer content;
    const CORE::CString path = CORE::CombinePath( m_runnerDirectory, "solutions" );
    if ( !CORE::FileExists( path ) || !content.LoadContentFromFile( path ) || 0 == content.GetDataSize() )
        return names;
    CORE::CString::StringVector lines = CORE::CString( static_cast< const char* >( content.GetConstBufferPtr() ), content.GetDataSize() ).ParseElements( '\n', false );
    for ( size_t i=0; i<lines.size(); ++i )
    {
        const CORE::CString name = StripText( lines[ i ] );
        // only what the hub could have named: the name is a directory below the runner directory
        if ( CGrantHub::IsRunnerName( name ) )
            names.push_back( name );
    }
    return names;
}

/*-------------------------------------------------------------------------*/

bool
CGrantFiles::WriteRunner( const SRunnerEntry& runner, bool& changed, CORE::CString& problem )
{GUCEF_TRACE;

    changed = false;
    const CORE::CString directory = CORE::CombinePath( m_runnerDirectory, runner.name );
    CORE::CString labelText;
    for ( size_t i=0; i<runner.labels.size(); ++i )
        labelText += runner.labels[ i ] + "\n";
    bool one = false;
    if ( !WriteFile( directory, "url", runner.url + "\n", one, problem ) )
        return false;
    changed = changed || one;
    if ( !WriteFile( directory, "registration-token", runner.registrationToken + "\n", one, problem ) )
        return false;
    changed = changed || one;
    if ( !WriteFile( directory, "labels", labelText, one, problem ) )
        return false;
    changed = changed || one;
    if ( !runner.caCertificate.IsNULLOrEmpty() )
    {
        if ( !WriteFile( directory, "ca.crt", runner.caCertificate, one, problem ) )
            return false;
    }
    else if ( !RemoveFile( directory, "ca.crt", one, problem ) )
        return false;
    changed = changed || one;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGrantFiles::RemoveRunner( const CORE::CString& name, bool& removed, CORE::CString& problem )
{GUCEF_TRACE;

    const CORE::CString directory = CORE::CombinePath( m_runnerDirectory, name );
    const char* names[] = { "url", "registration-token", "labels", "ca.crt" };
    for ( int i=0; i<4; ++i )
    {
        if ( !RemoveFile( directory, names[ i ], removed, problem ) )
            return false;
    }
    if ( CORE::DirExists( directory ) )
        CORE::DeleteDir( directory, false );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGrantFiles::WriteRunners( const GUCEF::vector< SRunnerEntry >& runners, bool& changed, CORE::CString& problem )
{GUCEF_TRACE;

    changed = false;
    CORE::CString names;
    for ( size_t r=0; r<runners.size(); ++r )
    {
        bool one = false;
        if ( !WriteRunner( runners[ r ], one, problem ) )
            return false;
        changed = changed || one;
        names += runners[ r ].name + "\n";
    }
    // the solutions of an earlier write that the lab no longer gives this machine
    CORE::CString::StringVector known = KnownRunners();
    for ( size_t k=0; k<known.size(); ++k )
    {
        bool stillThere = false;
        for ( size_t r=0; r<runners.size(); ++r )
            stillThere = stillThere || runners[ r ].name == known[ k ];
        if ( !stillThere )
        {
            bool removed = false;
            if ( !RemoveRunner( known[ k ], removed, problem ) )
                return false;
            changed = changed || removed;
        }
    }
    bool one = false;
    if ( !WriteFile( m_runnerDirectory, "solutions", names, one, problem ) )
        return false;
    changed = changed || one;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGrantFiles::RemoveRunners( bool& removed, CORE::CString& problem )
{GUCEF_TRACE;

    removed = false;
    CORE::CString::StringVector known = KnownRunners();
    for ( size_t k=0; k<known.size(); ++k )
    {
        if ( !RemoveRunner( known[ k ], removed, problem ) )
            return false;
    }
    return RemoveFile( m_runnerDirectory, "solutions", removed, problem );
}

/*-------------------------------------------------------------------------*/

bool
CGrantFiles::WriteLlm( const CORE::CString& endpoints, const CORE::CString& apiKey, bool& changed, CORE::CString& problem )
{GUCEF_TRACE;

    changed = false;
    bool one = false;
    if ( !WriteFile( m_llmDirectory, "endpoints", endpoints, one, problem ) )
        return false;
    changed = changed || one;
    if ( !apiKey.IsNULLOrEmpty() )
    {
        if ( !WriteFile( m_llmDirectory, "llm-api-key", apiKey + "\n", one, problem ) )
            return false;
    }
    else if ( !RemoveFile( m_llmDirectory, "llm-api-key", one, problem ) )
        return false;
    changed = changed || one;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGrantFiles::RemoveLlm( bool& removed, CORE::CString& problem )
{GUCEF_TRACE;

    removed = false;
    return RemoveFile( m_llmDirectory, "endpoints", removed, problem ) && RemoveFile( m_llmDirectory, "llm-api-key", removed, problem );
}

/*-------------------------------------------------------------------------*/

}; /* namespace GUCEFLabLink */
