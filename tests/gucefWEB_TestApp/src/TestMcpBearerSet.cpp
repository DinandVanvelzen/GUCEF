/*
 *  gucefWEB_TestApp: GUCEF test application for the WEB module
 *  Copyright (C) 2002 - 2026.  Dinand Vanvelzen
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

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_COM_H
#include "gucefCOM.h"
#define GUCEF_COM_H
#endif /* GUCEF_COM_H ? */

#ifndef GUCEF_COM_CIMCPTRANSPORT_H
#include "gucefCOM_CIMcpTransport.h"
#define GUCEF_COM_CIMCPTRANSPORT_H
#endif /* GUCEF_COM_CIMCPTRANSPORT_H ? */

#ifndef GUCEF_WEB_H
#include "gucefWEB.h"
#define GUCEF_WEB_H
#endif /* GUCEF_WEB_H ? */

#ifndef GUCEF_WEB_CWEBGLOBAL_H
#include "gucefWEB_CWebGlobal.h"
#define GUCEF_WEB_CWEBGLOBAL_H
#endif /* GUCEF_WEB_CWEBGLOBAL_H ? */

#ifndef GUCEF_WEB_CMCPBEARERSETAUTHENTICATOR_H
#include "gucefWEB_CMcpBearerSetAuthenticator.h"
#define GUCEF_WEB_CMCPBEARERSETAUTHENTICATOR_H
#endif /* GUCEF_WEB_CMCPBEARERSETAUTHENTICATOR_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_TEST_LOG_CAPTURE_H
#include "gucef_test_log_capture.h"
#define GUCEF_TEST_LOG_CAPTURE_H
#endif /* GUCEF_TEST_LOG_CAPTURE_H ? */

#include "TestMcpBearerSet.h"

#if ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) )
  #include <sys/stat.h>
  #include <sys/time.h>
  #include <unistd.h>
#endif

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;

static const char* AlphaToken = "Zq7Kx9AlphaTokenValue0123456789";
static const char* BetaToken = "Yw3Lm8BetaTokenValue9876543210";
static const char* GammaToken = "Vh5Np2GammaTokenValueABCDEFGHIJ";

/*-------------------------------------------------------------------------*/

static CORE::CString
FreshDir( const char* name )
{
    CORE::CString dir = CORE::CombinePath( CORE::TempDir(), name );
    CORE::DeleteDir( dir, true );
    CORE::CreateDirs( dir );
    return dir;
}

/*-------------------------------------------------------------------------*/

/** Writes a token file that only its owner can access, replacing what is there */
static bool
WriteTokenFile( const CORE::CString& path, const CORE::CString& content )
{
    CORE::DeleteFile( path );
    CORE::CString problem;
    return CORE::CreateOwnerOnlyFile( path, content.C_String(), ( content.ByteSize() > 0 ? content.ByteSize() - 1 : 0 ), problem );
}

/*-------------------------------------------------------------------------*/

static bool
WriteProfile( const CORE::CString& dir, const CORE::CString& name, const CORE::CString& token )
{
    const CORE::CString profileDir = CORE::CombinePath( dir, name );
    if ( !CORE::DirExists( profileDir ) && !CORE::CreateDirs( profileDir ) )
        return false;
    return WriteTokenFile( CORE::CombinePath( profileDir, "caller-token" ), token );
}

/*-------------------------------------------------------------------------*/

static bool
SetModificationAge( const CORE::CString& path, int secondsAgo )
{
    #if ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) )
    struct timeval times[ 2 ];
    ::gettimeofday( &times[ 0 ], GUCEF_NULL );
    times[ 0 ].tv_sec -= secondsAgo;
    times[ 1 ] = times[ 0 ];
    return 0 == ::utimes( path.C_String(), times );
    #else
    return false;
    #endif
}

/*-------------------------------------------------------------------------*/

/** A clock the test moves by hand */
class CTestClock : public CORE::CIMonotonicClock
{
    public:

    CTestClock( void ) : m_nowInMs( 1000000 ) {}

    virtual UInt64 GetMonotonicTimeInMs( void ) const GUCEF_VIRTUAL_OVERRIDE { return m_nowInMs; }

    void Advance( UInt64 ms ) { m_nowInMs += ms; }

    private:

    UInt64 m_nowInMs;
};

/*-------------------------------------------------------------------------*/

/** Presents a token the way a client does; empty 'token' sends no Authorization field */
static bool
Present( WEB::CMcpBearerSetAuthenticator& authenticator, const CORE::CString& token, COM::CMcpPrincipal& principal, WEB::CHttpResponseData& challenge )
{
    WEB::CHttpRequestData request;
    if ( !token.IsNULLOrEmpty() )
        request.otherHeaders[ "authorization" ] = "Bearer " + token;
    principal = COM::CMcpPrincipal( COM::CIMcpTransport::StreamableHttpTransportName, "anonymous", false );
    challenge = WEB::CHttpResponseData();
    return authenticator.Authenticate( request, principal, challenge );
}

/*-------------------------------------------------------------------------*/

static bool
Accepts( WEB::CMcpBearerSetAuthenticator& authenticator, const CORE::CString& token, const CORE::CString& subject )
{
    COM::CMcpPrincipal principal;
    WEB::CHttpResponseData challenge;
    return Present( authenticator, token, principal, challenge ) && principal.isAuthenticated && principal.subject == subject;
}

/*-------------------------------------------------------------------------*/

static bool
Refuses( WEB::CMcpBearerSetAuthenticator& authenticator, const CORE::CString& token )
{
    COM::CMcpPrincipal principal;
    WEB::CHttpResponseData challenge;
    return !Present( authenticator, token, principal, challenge ) && 401 == challenge.statusCode && !principal.isAuthenticated;
}

/*-------------------------------------------------------------------------*/

static CORE::CString::StringVector
Scopes( const char* first, const char* second = GUCEF_NULL )
{
    CORE::CString::StringVector scopes;
    scopes.push_back( first );
    if ( GUCEF_NULL != second )
        scopes.push_back( second );
    return scopes;
}

/*-------------------------------------------------------------------------*/

static bool
HasScope( const COM::CMcpPrincipal& principal, const char* scope )
{
    for ( size_t i=0; i<principal.scopes.size(); ++i )
        if ( principal.scopes[ i ] == scope )
            return true;
    return false;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformMcpBearerSetTests( void )
{GUCEF_TRACE;

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "COMMENCING MCP bearer-set authenticator TESTS" );

    GUCEF_TESTFW_SUITE_SCOPE( "McpBearerSet" );

    GUCEF_TESTFW_TESTCASE( "Test: The factory of CWebGlobal makes the \"bearer-set\" authenticator by its name" )
        try
        {
            ASSERT_TRUE( WEB::CIMcpHttpAuthenticator::BearerSetAuthenticatorName == "bearer-set" );
            WEB::CIMcpHttpAuthenticatorPtr authenticator = WEB::CWebGlobal::Instance()->GetMcpHttpAuthenticatorFactory().Create( WEB::CIMcpHttpAuthenticator::BearerSetAuthenticatorName );
            ASSERT_FALSE( authenticator.IsNULL() );
            ASSERT_TRUE( authenticator->GetAuthenticatorName() == "bearer-set" );
            ASSERT_TRUE( GUCEF_NULL != dynamic_cast< WEB::CMcpBearerSetAuthenticator* >( authenticator.GetPointerAlways() ) );
            ASSERT_FALSE( WEB::CWebGlobal::Instance()->GetMcpHttpAuthenticatorFactory().Create( WEB::CIMcpHttpAuthenticator::StaticBearerAuthenticatorName ).IsNULL() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: Two tokens give two principals with their own scopes, and every entry is compared for every token" )
        try
        {
            const CORE::CString dir = FreshDir( "gucefWEB_TestApp_McpBearerSetTwo" );
            const CORE::CString alphaFile = CORE::CombinePath( dir, "alpha.token" );
            const CORE::CString betaFile = CORE::CombinePath( dir, "beta.token" );
            ASSERT_TRUE( WriteTokenFile( alphaFile, AlphaToken ) );
            ASSERT_TRUE( WriteTokenFile( betaFile, CORE::CString( BetaToken ) + "\r\n" ) );

            WEB::CMcpBearerSetAuthenticator authenticator;
            authenticator.AddEntry( "alpha", alphaFile, Scopes( "read", "write" ) );
            authenticator.AddEntry( "beta", betaFile, Scopes( "read" ) );
            CORE::CString problem;
            ASSERT_TRUE( authenticator.Prepare( problem ) );
            ASSERT_TRUE( 2 == authenticator.GetEntryCount() );
            ASSERT_TRUE( 2 == authenticator.GetActiveEntryCount() );

            COM::CMcpPrincipal principal;
            WEB::CHttpResponseData challenge;
            ASSERT_TRUE( Present( authenticator, AlphaToken, principal, challenge ) );
            ASSERT_TRUE( principal.isAuthenticated && "bearer:alpha" == principal.subject );
            ASSERT_TRUE( 2 == principal.scopes.size() && HasScope( principal, "read" ) && HasScope( principal, "write" ) );
            ASSERT_TRUE( COM::CIMcpTransport::StreamableHttpTransportName == principal.transport );

            ASSERT_TRUE( Present( authenticator, BetaToken, principal, challenge ) );
            ASSERT_TRUE( principal.isAuthenticated && "bearer:beta" == principal.subject );
            ASSERT_TRUE( 1 == principal.scopes.size() && HasScope( principal, "read" ) );

            // the scheme without regard to case, and the same token that is a prefix or an extension of a token is not that token
            ASSERT_TRUE( Refuses( authenticator, CORE::CString( AlphaToken ) + "x" ) );
            ASSERT_TRUE( Refuses( authenticator, CORE::CString( AlphaToken ).SubstrFromRange( 0, 10 ) ) );
            ASSERT_TRUE( Refuses( authenticator, GammaToken ) );
            ASSERT_TRUE( Refuses( authenticator, CORE::CString::Empty ) );
            {
                WEB::CHttpRequestData request;
                request.otherHeaders[ "authorization" ] = "bearer   " + CORE::CString( BetaToken );
                COM::CMcpPrincipal other( COM::CIMcpTransport::StreamableHttpTransportName, "anonymous", false );
                WEB::CHttpResponseData otherChallenge;
                ASSERT_TRUE( authenticator.Authenticate( request, other, otherChallenge ) && "bearer:beta" == other.subject );
                request.otherHeaders[ "authorization" ] = "Basic " + CORE::CString( BetaToken );
                ASSERT_FALSE( authenticator.Authenticate( request, other, otherChallenge ) );
                ASSERT_TRUE( 401 == otherChallenge.statusCode );
                request.otherHeaders[ "authorization" ] = "Bearer " + CORE::CString( AlphaToken ) + ", Bearer " + CORE::CString( BetaToken );
                ASSERT_FALSE( authenticator.Authenticate( request, other, otherChallenge ) );
                request.otherHeaders[ "authorization" ] = "Bearer " + CORE::CString( AlphaToken );
                request.requestUriParams = "access_token=" + CORE::CString( AlphaToken );
                ASSERT_FALSE( authenticator.Authenticate( request, other, otherChallenge ) );
                ASSERT_TRUE( 400 == otherChallenge.statusCode );
            }

            // missing credentials: the challenge has no error code
            WEB::CHttpRequestData bare;
            ASSERT_FALSE( authenticator.Authenticate( bare, principal, challenge ) );
            ASSERT_TRUE( 401 == challenge.statusCode );
            ASSERT_TRUE( "Bearer" == challenge.otherHeaders[ "WWW-Authenticate" ] );

            // whichever entry matches or none, every entry is compared once per presented token
            const UInt64 before = authenticator.GetDigestComparisonCount();
            ASSERT_TRUE( Accepts( authenticator, AlphaToken, "bearer:alpha" ) );
            ASSERT_TRUE( before + 2 == authenticator.GetDigestComparisonCount() );
            ASSERT_TRUE( Accepts( authenticator, BetaToken, "bearer:beta" ) );
            ASSERT_TRUE( before + 4 == authenticator.GetDigestComparisonCount() );
            ASSERT_TRUE( Refuses( authenticator, GammaToken ) );
            ASSERT_TRUE( before + 6 == authenticator.GetDigestComparisonCount() );

            CORE::DeleteDir( dir, true );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: Every comparison is made, also for an entry without a token" )
        try
        {
            const CORE::CString dir = FreshDir( "gucefWEB_TestApp_McpBearerSetCompare" );
            const CORE::CString alphaFile = CORE::CombinePath( dir, "alpha.token" );
            ASSERT_TRUE( WriteTokenFile( alphaFile, AlphaToken ) );

            WEB::CMcpBearerSetAuthenticator authenticator;
            authenticator.AddEntry( "alpha", alphaFile, Scopes( "read" ) );
            authenticator.AddEntry( "absent", CORE::CombinePath( dir, "absent.token" ), Scopes( "read" ) );
            CORE::CString problem;
            ASSERT_TRUE( authenticator.Prepare( problem ) );
            ASSERT_TRUE( 2 == authenticator.GetEntryCount() && 1 == authenticator.GetActiveEntryCount() );
            const UInt64 before = authenticator.GetDigestComparisonCount();
            ASSERT_TRUE( Accepts( authenticator, AlphaToken, "bearer:alpha" ) );
            ASSERT_TRUE( Refuses( authenticator, BetaToken ) );
            ASSERT_TRUE( before + 4 == authenticator.GetDigestComparisonCount() );

            CORE::DeleteDir( dir, true );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: The token set directory makes an entry of every profile, and finds profiles that come and go" )
        try
        {
            const CORE::CString dir = FreshDir( "gucefWEB_TestApp_McpBearerSetDir" );
            const CORE::CString labToken = CORE::CombinePath( dir, "lab.token" );
            ASSERT_TRUE( WriteTokenFile( labToken, GammaToken ) );
            const CORE::CString profiles = CORE::CombinePath( dir, "profiles" );
            ASSERT_TRUE( CORE::CreateDirs( profiles ) );
            ASSERT_TRUE( WriteProfile( profiles, "p1", AlphaToken ) );
            ASSERT_TRUE( WriteProfile( profiles, "p2.x_y-z", BetaToken ) );
            // not profiles: a name that is not allowed, a profile without a token file, a plain file
            ASSERT_TRUE( WriteProfile( profiles, ".hidden", "Hidden0Token0Value0123456789" ) );
            ASSERT_TRUE( WriteProfile( profiles, "with space", "Space0Token0Value0123456789" ) );
            ASSERT_TRUE( CORE::CreateDirs( CORE::CombinePath( profiles, "empty" ) ) );
            ASSERT_TRUE( WriteTokenFile( CORE::CombinePath( profiles, "plainfile" ), "Plain0Token0Value0123456789" ) );

            WEB::CMcpBearerSetAuthenticator authenticator;
            authenticator.SetRefreshIntervalInMs( 0 );      // every request checks: the changes below follow each other at once
            authenticator.AddEntry( "lab", labToken, Scopes( "admin" ) );
            authenticator.SetTokenSetDir( profiles );
            CORE::CString problem;
            ASSERT_TRUE( authenticator.Prepare( problem ) );
            ASSERT_TRUE( 3 == authenticator.GetEntryCount() );
            ASSERT_TRUE( 3 == authenticator.GetActiveEntryCount() );

            COM::CMcpPrincipal principal;
            WEB::CHttpResponseData challenge;
            ASSERT_TRUE( Present( authenticator, AlphaToken, principal, challenge ) );
            ASSERT_TRUE( "bearer:profile/p1" == principal.subject && principal.isAuthenticated );
            ASSERT_TRUE( 1 == principal.scopes.size() && "agent-profile:p1" == principal.scopes[ 0 ] );
            ASSERT_TRUE( Present( authenticator, BetaToken, principal, challenge ) );
            ASSERT_TRUE( "bearer:profile/p2.x_y-z" == principal.subject );
            ASSERT_TRUE( 1 == principal.scopes.size() && "agent-profile:p2.x_y-z" == principal.scopes[ 0 ] );
            ASSERT_TRUE( Present( authenticator, GammaToken, principal, challenge ) );
            ASSERT_TRUE( "bearer:lab" == principal.subject && 1 == principal.scopes.size() && "admin" == principal.scopes[ 0 ] );
            ASSERT_TRUE( Refuses( authenticator, "Hidden0Token0Value0123456789" ) );
            ASSERT_TRUE( Refuses( authenticator, "Space0Token0Value0123456789" ) );
            ASSERT_TRUE( Refuses( authenticator, "Plain0Token0Value0123456789" ) );

            // a profile that is made after the start works at its first request
            const CORE::CString newToken = "Nw4Qr6NewProfileToken0123456789";
            ASSERT_TRUE( WriteProfile( profiles, "p3", newToken ) );
            ASSERT_TRUE( Accepts( authenticator, newToken, "bearer:profile/p3" ) );
            ASSERT_TRUE( 4 == authenticator.GetEntryCount() );

            // a profile that is removed stops working at its next request and leaves the entries at the next listing
            ASSERT_TRUE( CORE::DeleteDir( CORE::CombinePath( profiles, "p1" ), true ) );
            ASSERT_TRUE( Refuses( authenticator, AlphaToken ) );
            ASSERT_TRUE( 3 == authenticator.GetEntryCount() );
            ASSERT_TRUE( Accepts( authenticator, BetaToken, "bearer:profile/p2.x_y-z" ) );

            // a token file that is removed but whose directory stays
            ASSERT_TRUE( CORE::DeleteFile( CORE::CombinePath( CORE::CombinePath( profiles, "p3" ), "caller-token" ) ) );
            ASSERT_TRUE( Refuses( authenticator, newToken ) );

            // the profile directory of a name an entry of the list has is not taken over
            WEB::CMcpBearerSetAuthenticator reserved;
            reserved.AddEntry( "profile/p2", labToken, Scopes( "admin" ) );
            reserved.SetTokenSetDir( profiles );
            ASSERT_FALSE( reserved.Prepare( problem ) );

            // a token set directory that does not exist yet is allowed: the profiles come later
            WEB::CMcpBearerSetAuthenticator later;
            later.SetRefreshIntervalInMs( 0 );
            later.SetTokenSetDir( CORE::CombinePath( dir, "later" ) );
            ASSERT_TRUE( later.Prepare( problem ) );
            ASSERT_TRUE( 0 == later.GetEntryCount() );
            ASSERT_TRUE( Refuses( later, AlphaToken ) );
            ASSERT_TRUE( WriteProfile( CORE::CombinePath( dir, "later" ), "q", AlphaToken ) );
            ASSERT_TRUE( Accepts( later, AlphaToken, "bearer:profile/q" ) );

            CORE::DeleteDir( dir, true );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A token file that changes is read again, one that goes or is empty makes its entry authenticate nobody" )
        try
        {
            const CORE::CString dir = FreshDir( "gucefWEB_TestApp_McpBearerSetChange" );
            const CORE::CString alphaFile = CORE::CombinePath( dir, "alpha.token" );
            const CORE::CString betaFile = CORE::CombinePath( dir, "beta.token" );
            ASSERT_TRUE( WriteTokenFile( alphaFile, AlphaToken ) );
            ASSERT_TRUE( WriteTokenFile( betaFile, BetaToken ) );

            WEB::CMcpBearerSetAuthenticator authenticator;
            authenticator.SetRefreshIntervalInMs( 0 );
            authenticator.AddEntry( "alpha", alphaFile, Scopes( "read" ) );
            authenticator.AddEntry( "beta", betaFile, Scopes( "read" ) );
            CORE::CString problem;
            ASSERT_TRUE( authenticator.Prepare( problem ) );
            ASSERT_TRUE( Accepts( authenticator, AlphaToken, "bearer:alpha" ) );

            // another size
            const CORE::CString rotated = "Rt1Uv2RotatedAlphaToken0123456789ABC";
            ASSERT_TRUE( WriteTokenFile( alphaFile, rotated ) );
            ASSERT_TRUE( Refuses( authenticator, AlphaToken ) );
            ASSERT_TRUE( Accepts( authenticator, rotated, "bearer:alpha" ) );
            ASSERT_TRUE( Accepts( authenticator, BetaToken, "bearer:beta" ) );

            // the same size, in the same second as the reading
            const CORE::CString sameSize = "Sm9Xy8SameSizeAlphaToken0123456789AB";
            ASSERT_TRUE( sameSize.ByteSize() == rotated.ByteSize() );
            ASSERT_TRUE( WriteTokenFile( alphaFile, sameSize ) );
            ASSERT_TRUE( Refuses( authenticator, rotated ) );
            ASSERT_TRUE( Accepts( authenticator, sameSize, "bearer:alpha" ) );

            // the same size, a modification time that is long ago: only the modification time differs
            ASSERT_TRUE( WriteTokenFile( betaFile, BetaToken ) );
            if ( SetModificationAge( betaFile, 7200 ) )
            {
                WEB::CMcpBearerSetAuthenticator old;
                old.SetRefreshIntervalInMs( 0 );
                old.AddEntry( "beta", betaFile, Scopes( "read" ) );
                ASSERT_TRUE( old.Prepare( problem ) );
                ASSERT_TRUE( Accepts( old, BetaToken, "bearer:beta" ) );
                const CORE::CString sameLength = "Zz0Aa1ReplacedBetaTkn987654321";
                ASSERT_TRUE( CORE::CString( BetaToken ).ByteSize() == sameLength.ByteSize() );
                ASSERT_TRUE( WriteTokenFile( betaFile, sameLength ) );
                ASSERT_TRUE( SetModificationAge( betaFile, 3600 ) );
                ASSERT_TRUE( Refuses( old, BetaToken ) );
                ASSERT_TRUE( Accepts( old, sameLength, "bearer:beta" ) );
            }

            // an empty file, a file that is gone, a file that comes back
            ASSERT_TRUE( WriteTokenFile( alphaFile, "" ) );
            ASSERT_TRUE( Refuses( authenticator, sameSize ) );
            ASSERT_TRUE( 1 == authenticator.GetActiveEntryCount() || 2 == authenticator.GetActiveEntryCount() );
            ASSERT_TRUE( CORE::DeleteFile( alphaFile ) );
            ASSERT_TRUE( Refuses( authenticator, sameSize ) );
            ASSERT_TRUE( WriteTokenFile( alphaFile, AlphaToken ) );
            ASSERT_TRUE( Accepts( authenticator, AlphaToken, "bearer:alpha" ) );

            // white space only
            ASSERT_TRUE( WriteTokenFile( alphaFile, " \r\n\t\n" ) );
            ASSERT_TRUE( Refuses( authenticator, AlphaToken ) );

            // characters that no bearer token has
            ASSERT_TRUE( WriteTokenFile( alphaFile, "has a space inside" ) );
            ASSERT_TRUE( Refuses( authenticator, "has" ) );
            ASSERT_TRUE( Refuses( authenticator, "a" ) );

            CORE::DeleteDir( dir, true );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A token file that others can read, or that is a link, authenticates nobody; two entries with a token in common" )
        try
        {
            #if ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) )
            const CORE::CString dir = FreshDir( "gucefWEB_TestApp_McpBearerSetSafety" );
            const CORE::CString openFile = CORE::CombinePath( dir, "open.token" );
            ASSERT_TRUE( WriteTokenFile( openFile, AlphaToken ) );
            ASSERT_TRUE( 0 == ::chmod( openFile.C_String(), 0644 ) );
            const CORE::CString target = CORE::CombinePath( dir, "target.token" );
            ASSERT_TRUE( WriteTokenFile( target, BetaToken ) );
            const CORE::CString linked = CORE::CombinePath( dir, "linked.token" );
            ASSERT_TRUE( 0 == ::symlink( target.C_String(), linked.C_String() ) );
            const CORE::CString good = CORE::CombinePath( dir, "good.token" );
            ASSERT_TRUE( WriteTokenFile( good, GammaToken ) );

            WEB::CMcpBearerSetAuthenticator authenticator;
            authenticator.AddEntry( "open", openFile, Scopes( "read" ) );
            authenticator.AddEntry( "linked", linked, Scopes( "read" ) );
            authenticator.AddEntry( "good", good, Scopes( "read" ) );
            CORE::CString problem;
            ASSERT_TRUE( authenticator.Prepare( problem ) );
            ASSERT_TRUE( 3 == authenticator.GetEntryCount() && 1 == authenticator.GetActiveEntryCount() );
            ASSERT_TRUE( Refuses( authenticator, AlphaToken ) );
            ASSERT_TRUE( Refuses( authenticator, BetaToken ) );
            ASSERT_TRUE( Accepts( authenticator, GammaToken, "bearer:good" ) );

            // the same token in two entries: the first one takes it, and it is said in the log
            const CORE::CString twin = CORE::CombinePath( dir, "twin.token" );
            ASSERT_TRUE( WriteTokenFile( twin, GammaToken ) );
            TESTFW::CLogTextCapture capture;
            WEB::CMcpBearerSetAuthenticator twins;
            twins.AddEntry( "first", good, Scopes( "read" ) );
            twins.AddEntry( "second", twin, Scopes( "write" ) );
            ASSERT_TRUE( twins.Prepare( problem ) );
            ASSERT_TRUE( Accepts( twins, GammaToken, "bearer:first" ) );
            ASSERT_TRUE( capture.Contains( "have the same token" ) );
            ASSERT_FALSE( capture.Contains( GammaToken ) );

            CORE::DeleteDir( dir, true );
            #endif
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: No token, nor a part of one, reaches the log" )
        try
        {
            const CORE::CString dir = FreshDir( "gucefWEB_TestApp_McpBearerSetLog" );
            const CORE::CString profiles = CORE::CombinePath( dir, "profiles" );
            ASSERT_TRUE( CORE::CreateDirs( profiles ) );
            const CORE::CString alphaFile = CORE::CombinePath( dir, "alpha.token" );
            ASSERT_TRUE( WriteTokenFile( alphaFile, AlphaToken ) );
            ASSERT_TRUE( WriteProfile( profiles, "p1", BetaToken ) );
            ASSERT_TRUE( WriteTokenFile( CORE::CombinePath( dir, "invalid.token" ), "Inv4lidToken has space0123456789" ) );

            TESTFW::CLogTextCapture capture;
            WEB::CMcpBearerSetAuthenticator authenticator;
            authenticator.SetRefreshIntervalInMs( 0 );
            authenticator.AddEntry( "alpha", alphaFile, Scopes( "read" ) );
            authenticator.AddEntry( "invalid", CORE::CombinePath( dir, "invalid.token" ), Scopes( "read" ) );
            authenticator.AddEntry( "absent", CORE::CombinePath( dir, "absent.token" ), Scopes( "read" ) );
            authenticator.SetTokenSetDir( profiles );
            CORE::CString problem;
            ASSERT_TRUE( authenticator.Prepare( problem ) );

            const CORE::CString rotated = "Rt1Uv2RotatedAlphaToken0123456789ABC";
            ASSERT_TRUE( Accepts( authenticator, AlphaToken, "bearer:alpha" ) );
            ASSERT_TRUE( Accepts( authenticator, BetaToken, "bearer:profile/p1" ) );
            ASSERT_TRUE( Refuses( authenticator, GammaToken ) );
            ASSERT_TRUE( WriteTokenFile( alphaFile, rotated ) );
            ASSERT_TRUE( Accepts( authenticator, rotated, "bearer:alpha" ) );
            ASSERT_TRUE( Refuses( authenticator, AlphaToken ) );
            ASSERT_TRUE( WriteTokenFile( alphaFile, "" ) );
            ASSERT_TRUE( Refuses( authenticator, rotated ) );
            ASSERT_TRUE( WriteProfile( profiles, "p2", GammaToken ) );
            ASSERT_TRUE( Accepts( authenticator, GammaToken, "bearer:profile/p2" ) );

            const CORE::CString logged = capture.GetText();
            ASSERT_TRUE( logged.Length() > 0 );
            ASSERT_TRUE( capture.Contains( "alpha" ) );
            const char* secrets[] = { AlphaToken, BetaToken, GammaToken, "Rt1Uv2RotatedAlphaToken0123456789ABC", "Inv4lidToken", "Zq7Kx9", "Yw3Lm8", "Vh5Np2", "Rt1Uv2", "Inv4l" };
            for ( size_t i=0; i<sizeof( secrets ) / sizeof( secrets[ 0 ] ); ++i )
                ASSERT_FALSE( capture.Contains( secrets[ i ] ) );

            CORE::DeleteDir( dir, true );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: The file work of a stream of requests is bounded per refresh interval, and a change is honoured within it" )
        try
        {
            const CORE::CString dir = FreshDir( "gucefWEB_TestApp_McpBearerSetInterval" );
            const CORE::CString alphaFile = CORE::CombinePath( dir, "alpha.token" );
            ASSERT_TRUE( WriteTokenFile( alphaFile, AlphaToken ) );
            const CORE::CString profiles = CORE::CombinePath( dir, "profiles" );
            ASSERT_TRUE( WriteProfile( profiles, "p1", BetaToken ) );

            CTestClock clock;
            WEB::CMcpBearerSetAuthenticator authenticator;
            ASSERT_TRUE( 1000 == authenticator.GetRefreshIntervalInMs() );
            authenticator.SetClock( &clock );
            authenticator.AddEntry( "alpha", alphaFile, Scopes( "read" ) );
            authenticator.SetTokenSetDir( profiles );
            CORE::CString problem;
            ASSERT_TRUE( authenticator.Prepare( problem ) );

            // a flood of wrong tokens: one check of the files and one listing of the directory in the interval
            for ( int i=0; i<200; ++i )
                ASSERT_TRUE( Refuses( authenticator, GammaToken ) );
            ASSERT_TRUE( 1 == authenticator.GetFileCheckCount() );
            ASSERT_TRUE( 1 == authenticator.GetDirectoryScanCount() );
            ASSERT_TRUE( Accepts( authenticator, AlphaToken, "bearer:alpha" ) );
            ASSERT_TRUE( Accepts( authenticator, BetaToken, "bearer:profile/p1" ) );
            ASSERT_TRUE( 1 == authenticator.GetFileCheckCount() && 1 == authenticator.GetDirectoryScanCount() );

            // a rotated token file and a new profile inside the interval: not yet, the old token still works
            const CORE::CString rotated = "Rt1Uv2RotatedAlphaToken0123456789ABC";
            const CORE::CString newToken = "Nw4Qr6NewProfileToken0123456789";
            ASSERT_TRUE( WriteTokenFile( alphaFile, rotated ) );
            ASSERT_TRUE( WriteProfile( profiles, "p2", newToken ) );
            clock.Advance( 999 );
            ASSERT_TRUE( Refuses( authenticator, rotated ) );
            ASSERT_TRUE( Refuses( authenticator, newToken ) );
            ASSERT_TRUE( 1 == authenticator.GetFileCheckCount() && 1 == authenticator.GetDirectoryScanCount() );

            // once the interval is over both are honoured, and the old token is refused
            clock.Advance( 1 );
            ASSERT_TRUE( Accepts( authenticator, rotated, "bearer:alpha" ) );
            ASSERT_TRUE( 2 == authenticator.GetFileCheckCount() );
            ASSERT_TRUE( Accepts( authenticator, newToken, "bearer:profile/p2" ) );
            ASSERT_TRUE( 2 == authenticator.GetDirectoryScanCount() );
            ASSERT_TRUE( Refuses( authenticator, AlphaToken ) );

            // the next flood again costs one of each per interval
            for ( int round=0; round<3; ++round )
            {
                clock.Advance( 1000 );
                for ( int i=0; i<50; ++i )
                    ASSERT_TRUE( Refuses( authenticator, GammaToken ) );
            }
            ASSERT_TRUE( 5 == authenticator.GetFileCheckCount() );
            ASSERT_TRUE( 5 == authenticator.GetDirectoryScanCount() );

            // a token that matches lists no directory
            clock.Advance( 1000 );
            ASSERT_TRUE( Accepts( authenticator, rotated, "bearer:alpha" ) );
            ASSERT_TRUE( 6 == authenticator.GetFileCheckCount() && 5 == authenticator.GetDirectoryScanCount() );

            // interval 0: every request checks, as the tests of the changes above rely on
            authenticator.SetRefreshIntervalInMs( 0 );
            ASSERT_TRUE( Refuses( authenticator, GammaToken ) );
            ASSERT_TRUE( Refuses( authenticator, GammaToken ) );
            ASSERT_TRUE( 8 == authenticator.GetFileCheckCount() && 7 == authenticator.GetDirectoryScanCount() );

            authenticator.SetClock( GUCEF_NULL );
            CORE::DeleteDir( dir, true );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: The configuration holds the entries and the token set directory, and an unusable set is refused at the start" )
        try
        {
            const CORE::CString dir = FreshDir( "gucefWEB_TestApp_McpBearerSetConfig" );
            const CORE::CString alphaFile = CORE::CombinePath( dir, "alpha.token" );
            const CORE::CString betaFile = CORE::CombinePath( dir, "beta.token" );
            ASSERT_TRUE( WriteTokenFile( alphaFile, AlphaToken ) );
            ASSERT_TRUE( WriteTokenFile( betaFile, BetaToken ) );
            const CORE::CString profiles = CORE::CombinePath( dir, "profiles" );
            ASSERT_TRUE( WriteProfile( profiles, "p1", GammaToken ) );

            WEB::CMcpBearerSetAuthenticator source;
            source.AddEntry( "alpha", alphaFile, Scopes( "read", "write" ) );
            source.AddEntry( "beta", betaFile, Scopes( "read" ) );
            source.SetTokenSetDir( profiles );
            CORE::CString problem;
            ASSERT_TRUE( source.Prepare( problem ) );
            ASSERT_TRUE( 3 == source.GetEntryCount() );

            CORE::CDataNode cfg;
            ASSERT_TRUE( source.SaveConfig( cfg ) );
            ASSERT_TRUE( cfg.GetAttributeValueOrChildValueByName( "authenticator" ).AsString( "", true ) == "bearer-set" );

            // the entries that came from the directory are not written: the directory is
            WEB::CMcpBearerSetAuthenticator loaded;
            ASSERT_TRUE( loaded.LoadConfig( cfg ) );
            ASSERT_TRUE( loaded.GetTokenSetDir() == profiles );
            ASSERT_TRUE( 2 == loaded.GetEntryCount() );
            ASSERT_TRUE( loaded.Prepare( problem ) );
            ASSERT_TRUE( 3 == loaded.GetEntryCount() );
            COM::CMcpPrincipal principal;
            WEB::CHttpResponseData challenge;
            ASSERT_TRUE( Present( loaded, AlphaToken, principal, challenge ) );
            ASSERT_TRUE( "bearer:alpha" == principal.subject && 2 == principal.scopes.size() && HasScope( principal, "write" ) );
            ASSERT_TRUE( Accepts( loaded, GammaToken, "bearer:profile/p1" ) );

            // written by hand, as a configuration file has it
            CORE::CDataNode handWritten;
            handWritten.SetAttribute( "tokenSetDir", CORE::CVariant( profiles ) );
            CORE::CDataNode* tokens = handWritten.AddChild( "tokens", GUCEF_DATATYPE_ARRAY );
            CORE::CDataNode* entry = tokens->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
            entry->SetAttribute( "label", CORE::CVariant( "lab" ) );
            entry->SetAttribute( "tokenFile", CORE::CVariant( betaFile ) );
            entry->SetAttribute( "scopes", CORE::CVariant( "a,b" ) );
            WEB::CMcpBearerSetAuthenticator fromFile;
            ASSERT_TRUE( fromFile.LoadConfig( handWritten ) );
            ASSERT_TRUE( fromFile.Prepare( problem ) );
            ASSERT_TRUE( Present( fromFile, BetaToken, principal, challenge ) );
            ASSERT_TRUE( "bearer:lab" == principal.subject && 2 == principal.scopes.size() && HasScope( principal, "a" ) && HasScope( principal, "b" ) );

            // unusable sets
            WEB::CMcpBearerSetAuthenticator empty;
            ASSERT_FALSE( empty.Prepare( problem ) );
            ASSERT_FALSE( problem.IsNULLOrEmpty() );
            WEB::CMcpBearerSetAuthenticator noLabel;
            noLabel.AddEntry( "", alphaFile, Scopes( "read" ) );
            ASSERT_FALSE( noLabel.Prepare( problem ) );
            WEB::CMcpBearerSetAuthenticator noFile;
            noFile.AddEntry( "alpha", "", Scopes( "read" ) );
            ASSERT_FALSE( noFile.Prepare( problem ) );
            WEB::CMcpBearerSetAuthenticator twice;
            twice.AddEntry( "alpha", alphaFile, Scopes( "read" ) );
            twice.AddEntry( "alpha", betaFile, Scopes( "read" ) );
            ASSERT_FALSE( twice.Prepare( problem ) );

            // an entry whose file is missing is allowed: it authenticates nobody
            WEB::CMcpBearerSetAuthenticator missing;
            missing.AddEntry( "alpha", CORE::CombinePath( dir, "nowhere.token" ), Scopes( "read" ) );
            ASSERT_TRUE( missing.Prepare( problem ) );
            ASSERT_TRUE( 0 == missing.GetActiveEntryCount() );
            ASSERT_TRUE( Refuses( missing, AlphaToken ) );

            ASSERT_TRUE( WEB::CMcpBearerSetAuthenticator::IsValidProfileName( "agent-1.b_c" ) );
            ASSERT_FALSE( WEB::CMcpBearerSetAuthenticator::IsValidProfileName( "" ) );
            ASSERT_FALSE( WEB::CMcpBearerSetAuthenticator::IsValidProfileName( "." ) );
            ASSERT_FALSE( WEB::CMcpBearerSetAuthenticator::IsValidProfileName( ".." ) );
            ASSERT_FALSE( WEB::CMcpBearerSetAuthenticator::IsValidProfileName( "a/b" ) );
            ASSERT_FALSE( WEB::CMcpBearerSetAuthenticator::IsValidProfileName( "a b" ) );
            CORE::CString longName;
            for ( int i=0; i<129; ++i )
                longName += 'a';
            ASSERT_FALSE( WEB::CMcpBearerSetAuthenticator::IsValidProfileName( longName ) );
            ASSERT_TRUE( WEB::CMcpBearerSetAuthenticator::IsValidProfileName( longName.SubstrFromRange( 0, 128 ) ) );

            CORE::DeleteDir( dir, true );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}
