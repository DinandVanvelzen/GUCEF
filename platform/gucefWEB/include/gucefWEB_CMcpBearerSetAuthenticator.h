/*
 *  gucefWEB: GUCEF module providing Web application functionality
 *  for standardized protocols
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

#ifndef GUCEF_WEB_CMCPBEARERSETAUTHENTICATOR_H
#define GUCEF_WEB_CMCPBEARERSETAUTHENTICATOR_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CTFACTORY_H
#include "CTFactory.h"
#define GUCEF_CORE_CTFACTORY_H
#endif /* GUCEF_CORE_CTFACTORY_H ? */

#ifndef GUCEF_CORE_CIMONOTONICCLOCK_H
#include "gucefCORE_CIMonotonicClock.h"
#define GUCEF_CORE_CIMONOTONICCLOCK_H
#endif /* GUCEF_CORE_CIMONOTONICCLOCK_H ? */

#ifndef GUCEF_WEB_CIMCPHTTPAUTHENTICATOR_H
#include "gucefWEB_CIMcpHttpAuthenticator.h"
#define GUCEF_WEB_CIMCPHTTPAUTHENTICATOR_H
#endif /* GUCEF_WEB_CIMCPHTTPAUTHENTICATOR_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace WEB {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  "bearer-set": several secret tokens that a client sends as Authorization: Bearer <token> on every request, each
 *  with its own label and scopes. The principal of an accepted request is subject "bearer:<label>", authenticated,
 *  with the scopes of the entry whose token it presented.
 *
 *  Entries come from two sources:
 *  - the list of AddEntry() or of the "tokens" list of the configuration: { label, tokenFile, scopes }
 *  - a directory (SetTokenSetDir(), "tokenSetDir"): every file <dir>/<name>/caller-token is an entry with label
 *    "profile/<name>" and the scope "agent-profile:<name>". A <name> holds letters, digits, '.', '_' and '-' and
 *    does not start with a '.'. The directory is listed again when a request presents a token that no known entry
 *    has, at most once per refresh interval, so a new profile works at its first request or within that interval.
 *
 *  Token files are read as CORE::ReadOwnerOnlyFile() does, as the file of CMcpStaticBearerAuthenticator. They are
 *  read again when they change: before an authentication, at most once per refresh interval, the modification time
 *  and the size of each file are compared with those of its last reading, which takes no thread and no timer. A file
 *  whose modification time lies within two seconds of its reading is read again at the next check, as a change inside
 *  the resolution of the modification time does not show. A token file that is missing, empty, refused or that holds
 *  characters a bearer token cannot have makes its entry authenticate nobody.
 *
 *  The refresh interval (SetRefreshIntervalInMs(), default 1000 ms) bounds the file work a stream of requests can
 *  cause, wrong tokens included: at most one check of the files and one listing of the directory per interval. A
 *  changed or new token file is honoured within that interval. 0 checks at every request.
 *
 *  A presented token is hashed with SHA-256 and the digest is compared with the digest of every entry in constant
 *  time, so the length of a token and the entry it matches (or nearly matches) do not show in the time taken. Tokens
 *  are never logged, not even a prefix of one: the log lines name labels and file paths.
 *
 *  Authenticate() is called on one thread, that of the transport.
 *
 *  Configuration: tokens (a list of entries with label, tokenFile and scopes), tokenSetDir.
 */
class GUCEF_WEB_PUBLIC_CPP CMcpBearerSetAuthenticator : public CIMcpHttpAuthenticator
{
    public:

    static const CORE::CString DirectoryTokenFileName;          /**< "caller-token" */
    static const CORE::CString DirectoryLabelPrefix;            /**< "profile/" */
    static const CORE::CString DirectoryScopePrefix;            /**< "agent-profile:" */

    CMcpBearerSetAuthenticator( void );

    virtual ~CMcpBearerSetAuthenticator() GUCEF_VIRTUAL_OVERRIDE;

    /** Adds an entry of the list; the file is read at Prepare() and when it changes */
    void AddEntry( const CORE::CString& label                   ,
                   const CORE::CString& tokenFile               ,
                   const CORE::CString::StringVector& scopes    );

    /** Removes the entries of the list and the entries that came from the directory */
    void ClearEntries( void );

    void SetTokenSetDir( const CORE::CString& tokenSetDir );

    const CORE::CString& GetTokenSetDir( void ) const;

    /** The number of entries, of the list and of the directory, whether their file holds a token or not */
    UInt32 GetEntryCount( void ) const;

    /** The number of entries that hold a token now, as of the last check of their files */
    UInt32 GetActiveEntryCount( void ) const;

    /** The number of digest comparisons Authenticate() made since the object exists: one for every entry for every presented token */
    UInt64 GetDigestComparisonCount( void ) const;

    /** The least time between two checks of the token files, and between two listings of the directory, by Authenticate() */
    void SetRefreshIntervalInMs( UInt32 intervalInMs );

    UInt32 GetRefreshIntervalInMs( void ) const;

    /** The clock of the refresh interval; GUCEF_NULL: the clock of the system. Not owned; it has to outlive this object */
    void SetClock( const CORE::CIMonotonicClock* clock );

    /** The number of checks of the token files Authenticate() made since the object exists */
    UInt64 GetFileCheckCount( void ) const;

    /** The number of listings of the token set directory Authenticate() made since the object exists */
    UInt64 GetDirectoryScanCount( void ) const;

    virtual const CORE::CString& GetAuthenticatorName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Prepare( CORE::CString& problem ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Authenticate( const CHttpRequestData& request ,
                               COM::CMcpPrincipal& principal   ,
                               CHttpResponseData& challenge    ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool SaveConfig( CORE::CDataNode& cfg ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool LoadConfig( const CORE::CDataNode& cfg ) GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** Whether a directory name is usable as the name of a profile */
    static bool IsValidProfileName( const CORE::CString& name );

    private:

    enum ETokenState
    {
        TOKENSTATE_UNREAD = 0 ,
        TOKENSTATE_LOADED     ,
        TOKENSTATE_MISSING    ,
        TOKENSTATE_EMPTY      ,
        TOKENSTATE_INVALID    ,
        TOKENSTATE_REFUSED
    };

    struct STokenSource
    {
        CORE::CString label;
        CORE::CString tokenFile;
        CORE::CString::StringVector scopes;
        bool fromDirectory;
        ETokenState state;
        bool statKnown;
        UInt64 modifiedInMs;
        UInt64 sizeInBytes;
        bool readInsideTimeResolution;
        bool hasToken;
        UInt8 digest[ 32 ];

        STokenSource( void );
    };

    typedef GUCEF::vector< STokenSource > TTokenSourceVector;

    void RefreshSource( STokenSource& source );

    void RefreshAll( void );

    bool RescanDirectory( void );

    Int32 FindMatch( const UInt8* givenDigest );

    bool IsDue( bool hasLast, UInt64 lastInMs, UInt64 nowInMs ) const;

    CORE::CString m_tokenSetDir;
    TTokenSourceVector m_sources;
    UInt64 m_digestComparisons;
    UInt32 m_refreshIntervalInMs;
    const CORE::CIMonotonicClock* m_clock;
    bool m_hasFileCheck;
    UInt64 m_lastFileCheckInMs;
    bool m_hasDirectoryScan;
    UInt64 m_lastDirectoryScanInMs;
    UInt64 m_fileChecks;
    UInt64 m_directoryScans;
};

typedef CORE::CTFactory< CIMcpHttpAuthenticator, CMcpBearerSetAuthenticator, MT::CMutex > TMcpBearerSetAuthenticatorFactory;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace WEB */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_WEB_CMCPBEARERSETAUTHENTICATOR_H ? */
