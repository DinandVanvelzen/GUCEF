/*
 *  gucefPATCHER: GUCEF module providing a release distribution and update engine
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

#ifndef GUCEF_CORE_CDATETIME_H
#include "gucefCORE_CDateTime.h"
#define GUCEF_CORE_CDATETIME_H
#endif /* GUCEF_CORE_CDATETIME_H ? */

#ifndef GUCEF_PATCHER_CREPOSITORYLAYOUT_H
#include "gucefPATCHER_CRepositoryLayout.h"
#define GUCEF_PATCHER_CREPOSITORYLAYOUT_H
#endif /* GUCEF_PATCHER_CREPOSITORYLAYOUT_H ? */

#include "gucefPATCHER_CKeyStatementResolver.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PATCHER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const UInt32 CKeyStatementResolver::MaxRounds;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CKeyStatementResolver::SOutcome::SOutcome( void )
    : path()
    , verdict( CTrustedKeySet::STATEMENT_ALREADY_KNOWN )
    , detail()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CKeyStatementResolver::SReport::SReport( void )
    : outcomes()
    , statementsFound( 0 )
    , statementsApplied( 0 )
    , statementsRefused( 0 )
    , fetchFailures( 0 )
    , keysAdded( 0 )
    , keysRevoked( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CKeyStatementResolver::SReport::Clear( void )
{GUCEF_TRACE;

    *this = SReport();
}

/*-------------------------------------------------------------------------*/

bool
CKeyStatementResolver::SReport::IsRefused( const CORE::CString& path ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<outcomes.size(); ++i )
    {
        if ( outcomes[ i ].path == path )
            return CTrustedKeySet::STATEMENT_APPLIED != outcomes[ i ].verdict && CTrustedKeySet::STATEMENT_ALREADY_KNOWN != outcomes[ i ].verdict;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CKeyStatementResolver::Resolve( IKeyStatementSource& source          ,
                                CTrustedKeySet& keys                 ,
                                UInt64 atUtc                         ,
                                SReport& report                      ,
                                const CORE::CString& documentCodec   )
{GUCEF_TRACE;

    report.Clear();
    if ( 0 == atUtc )
        atUtc = CORE::CDateTime::NowUTCDateTime().ToUnixEpochBasedTicksInMillisecs();

    typedef GUCEF::map< CORE::CString, CSignedDocument > TDocumentMap;
    typedef GUCEF::map< CORE::CString, SOutcome > TOutcomeMap;
    TDocumentMap documents;                     // fetched, applied or not
    CORE::CString::StringSet absent;            // asked for and not there, or not readable: not asked for twice
    CORE::CString::StringSet finished;          // applied or already known
    TOutcomeMap outcomes;
    static const char* const actions[ 2 ] = { "rotate", "revoke" };

    const UInt32 keysAtStart = keys.GetKeyCount();
    bool changed = true;
    for ( UInt32 round=0; changed && round<MaxRounds; ++round )
    {
        changed = false;
        CORE::CString::StringVector keyIds;
        keys.GetKeyIds( keyIds );
        for ( size_t k=0; k<keyIds.size(); ++k )
        {
            for ( size_t a=0; a<2; ++a )
            {
                CORE::CString path;
                if ( !CRepositoryLayout::GetKeyStatementPath( keyIds[ k ], actions[ a ], path ) || finished.find( path ) != finished.end() || absent.find( path ) != absent.end() )
                    continue;

                TDocumentMap::iterator document = documents.find( path );
                if ( document == documents.end() )
                {
                    CSignedDocument fetched;
                    CORE::CString error;
                    const IKeyStatementSource::TFetchResult result = source.FetchStatement( path, fetched, error );
                    if ( IKeyStatementSource::FETCH_NOT_FOUND == result )
                    {
                        absent.insert( path );
                        continue;
                    }
                    if ( IKeyStatementSource::FETCH_FAILED == result )
                    {
                        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "KeyStatementResolver: " << path << " cannot be read: " << error );
                        ++report.fetchFailures;
                        absent.insert( path );
                        continue;
                    }
                    ++report.statementsFound;
                    document = documents.insert( TDocumentMap::value_type( path, fetched ) ).first;
                }

                SOutcome outcome;
                outcome.path = path;
                outcome.verdict = keys.ApplyStatement( (*document).second, atUtc, outcome.detail, documentCodec );
                outcomes[ path ] = outcome;
                if ( CTrustedKeySet::STATEMENT_APPLIED == outcome.verdict )
                {
                    changed = true;
                    finished.insert( path );
                    ++report.statementsApplied;
                    if ( 1 == a )
                        ++report.keysRevoked;
                    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "KeyStatementResolver: applied " << path << " (" << outcome.detail << ")" );
                }
                else
                if ( CTrustedKeySet::STATEMENT_ALREADY_KNOWN == outcome.verdict )
                {
                    finished.insert( path );
                }
            }
        }
    }

    TOutcomeMap::const_iterator o = outcomes.begin();
    while ( o != outcomes.end() )
    {
        report.outcomes.push_back( (*o).second );
        if ( CTrustedKeySet::STATEMENT_APPLIED != (*o).second.verdict && CTrustedKeySet::STATEMENT_ALREADY_KNOWN != (*o).second.verdict )
        {
            ++report.statementsRefused;
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "KeyStatementResolver: " << (*o).first << " is refused: " <<
                CTrustedKeySet::StatementVerdictToString( (*o).second.verdict ) << ": " << (*o).second.detail );
        }
        ++o;
    }
    report.keysAdded = keys.GetKeyCount() - keysAtStart;
    return 0 == report.statementsRefused && 0 == report.fetchFailures;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PATCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
