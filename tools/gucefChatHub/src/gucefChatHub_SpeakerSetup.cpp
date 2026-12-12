/*
 *  gucefChatHub: chat hub with LLM bots for the family chat servers (IRC, Matrix)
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

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <string>
#include <vector>

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CPLUGINCONTROL_H
#include "CPluginControl.h"
#define GUCEF_CORE_CPLUGINCONTROL_H
#endif /* GUCEF_CORE_CPLUGINCONTROL_H ? */

#ifndef GUCEF_CORE_CDSTORECODECREGISTRY_H
#include "CDStoreCodecRegistry.h"
#define GUCEF_CORE_CDSTORECODECREGISTRY_H
#endif /* GUCEF_CORE_CDSTORECODECREGISTRY_H ? */

#ifndef GUCEF_CORE_CDATETIME_H
#include "gucefCORE_CDateTime.h"
#define GUCEF_CORE_CDATETIME_H
#endif /* GUCEF_CORE_CDATETIME_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_WEB_CWEBGLOBAL_H
#include "gucefWEB_CWebGlobal.h"
#define GUCEF_WEB_CWEBGLOBAL_H
#endif /* GUCEF_WEB_CWEBGLOBAL_H ? */

#ifndef GUCEF_SPEECH_CSPEECHGLOBAL_H
#include "gucefSPEECH_CSpeechGlobal.h"
#define GUCEF_SPEECH_CSPEECHGLOBAL_H
#endif /* GUCEF_SPEECH_CSPEECHGLOBAL_H ? */

#include "gucefChatHub_CVoiceprintStore.h"
#include "gucefChatHub_SpeakerSetup.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEFChatHub {

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static void
LoadPluginFromModuleDir( const CORE::CString& pluginName )
{
    #ifdef GUCEF_DEBUG_MODE
    CORE::CString firstPluginPath = "$MODULEDIR$/" + pluginName + "_d";
    CORE::CString secondPluginPath = "$MODULEDIR$/" + pluginName;
    #else
    CORE::CString firstPluginPath = "$MODULEDIR$/" + pluginName;
    CORE::CString secondPluginPath = "$MODULEDIR$/" + pluginName + "_d";
    #endif
    CORE::CPluginControl& pluginControl = CORE::CCoreGlobal::Instance()->GetPluginControl();
    if ( !pluginControl.AddPluginFromDir( firstPluginPath, "gucefChatHub", true ) )
        pluginControl.AddPluginFromDir( secondPluginPath, "gucefChatHub", true );
}

/*-------------------------------------------------------------------------*/

static CORE::CString
Attr( const CORE::CDataNode& node, const char* name, const CORE::CString& defaultValue = CORE::CString::Empty )
{
    const CORE::CVariant& value = node.GetAttributeValue( name );
    return value.IsInitialized() ? value.AsString( defaultValue ) : defaultValue;
}

/*-------------------------------------------------------------------------*/

/** The first line of a file that holds a secret, read through the trust check of the mode */
static bool
ReadSecretLine( const CORE::CString& path, bool mountedSecret, CORE::CString& secret, CORE::CString& problem )
{
    CORE::CDynamicBuffer content;
    const bool ok = mountedSecret ? CORE::ReadMountedSecretFile( path, content, problem ) : CORE::ReadOwnerOnlyFile( path, content, problem );
    if ( !ok )
        return false;
    std::string text( (const char*) content.GetConstBufferPtr(), content.GetDataSize() );
    const size_t end = text.find_first_of( "\r\n" );
    if ( std::string::npos != end )
        text.resize( end );
    while ( !text.empty() && ( ' ' == text[ text.size() - 1 ] || '\t' == text[ text.size() - 1 ] ) )
        text.resize( text.size() - 1 );
    secret = text.c_str();
    return true;
}

/*-------------------------------------------------------------------------*/

static UInt64
NowUnixSecs( void )
{
    return (UInt64) CORE::CDateTime::NowUTCDateTime().ToWallClockSecondsSinceUnixEpoch();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
LoadSpeakerGate( const CORE::CDataNode& root, TSpeakerGatePtr& gate, CORE::CString& problem )
{GUCEF_TRACE;

    gate = TSpeakerGatePtr();
    const CORE::CDataNode* speaker = root.FindChild( "speaker" );
    if ( GUCEF_NULL == speaker )
        return true;

    SPEECH::CSpeechEngineSettings engine;
    engine.backend = "voiceprint";
    engine.timeoutInMs = 10000;
    engine.connectTimeoutInMs = 3000;
    engine.LoadConfig( *speaker );
    const CORE::CString tokenFile = Attr( *speaker, "tokenFile" );
    if ( !tokenFile.IsNULLOrEmpty() )
    {
        CORE::CString secret;
        if ( !ReadSecretLine( tokenFile, "owner-only" != Attr( *speaker, "tokenFileMode", "mounted-secret" ), secret, problem ) )
        {
            problem = "the token of the voiceprint service cannot be read: " + problem;
            return false;
        }
        engine.apiKey = secret;
    }
    const CORE::CString storeDir = Attr( *speaker, "storeDir" );
    if ( engine.baseUrl.IsNULLOrEmpty() || storeDir.IsNULLOrEmpty() )
    {
        problem = "the speaker section needs baseUrl and storeDir";
        return false;
    }

    SPEECH::CSpeakerVerifierSettings verifier;
    verifier.LoadConfig( *speaker );
    if ( !verifier.Validate( problem ) )
        return false;

    LoadPluginFromModuleDir( "codecspluginMONOCYPHER" );
    if ( !SPEECH::CSpeechGlobal::Instance()->GetSpeakerEmbedderBackendFactory().IsConstructible( engine.backend ) )
        LoadPluginFromModuleDir( "speechpluginVOICEPRINT" );
    WEB::CWebGlobal::Instance();
    SPEECH::CISpeakerEmbedderBackendPtr embedder;
    if ( !SPEECH::CSpeechGlobal::Instance()->CreateSpeakerEmbedder( engine, embedder, problem ) )
        return false;

    CSealedVoiceprintStore* store = GUCEF_NEW CSealedVoiceprintStore( storeDir, Attr( *speaker, "keyFile" ), "owner-only" != Attr( *speaker, "keyFileMode", "mounted-secret" ) );
    const SPEECH::TVoiceprintStorePtr voiceprints( store );
    TEnrolmentWindowsPtr windows( GUCEF_NEW CSealedVoiceprintStore( storeDir, Attr( *speaker, "keyFile" ), "owner-only" != Attr( *speaker, "keyFileMode", "mounted-secret" ) ) );
    gate = TSpeakerGatePtr( GUCEF_NEW CSpeakerGate( embedder, verifier, voiceprints, windows, speaker->GetAttributeValue( "enrolSamples" ).AsUInt32( CSpeakerGate::DefaultEnrolSamples ) ) );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
IsSpeakerAdminRequest( int argc, char** argv )
{GUCEF_TRACE;

    for ( int i=1; i<argc; ++i )
        if ( 0 == strcmp( argv[ i ], "--admin" ) )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

static int
Usage( void )
{
    fprintf( stderr, "usage: gucefChatHub [--config PATH] --admin COMMAND [ARGS]\n"
                     "  voice-enrol-open ACCOUNT [--minutes N]   lets ACCOUNT enrol in a call with the bot (default 10 minutes, at most 60)\n"
                     "  voice-enrol-close ACCOUNT                closes the window\n"
                     "  voice-enrol-wav ACCOUNT FILE.wav...      enrols from recordings of the person, at least the enrolment sample count\n"
                     "  voice-forget ACCOUNT                     removes the voiceprint\n"
                     "  voice-list                               the accounts that have a voiceprint\n"
                     "  voice-status ACCOUNT                     whether it has a voiceprint, and whether a window is open\n"
                     "  voice-score ACCOUNT FILE.wav...          the check of each recording against the voiceprint, for calibration\n" );
    return 2;
}

/*-------------------------------------------------------------------------*/

static bool
ReadFile( const char* path, CORE::CDynamicBuffer& content )
{
    FILE* file = fopen( path, "rb" );
    if ( GUCEF_NULL == file )
        return false;
    std::vector< char > bytes;
    char block[ 65536 ];
    size_t got = 0;
    while ( ( got = fread( block, 1, sizeof( block ), file ) ) > 0 && bytes.size() < 64 * 1024 * 1024 )
        bytes.insert( bytes.end(), block, block + got );
    fclose( file );
    if ( bytes.empty() )
        return false;
    content.CopyFrom( (UInt32) bytes.size(), &bytes[ 0 ] );
    return true;
}

/*-------------------------------------------------------------------------*/

static bool
EmbedFile( CSpeakerGate& gate, const char* path, SPEECH::CSpeakerEmbeddingResult& result )
{
    SPEECH::CSpeakerEmbeddingRequest request;
    if ( !ReadFile( path, request.audio ) )
    {
        result.Fail( SPEECH::SPEECHERROR_REFUSED, CORE::CString( "cannot read " ) + path );
        return false;
    }
    request.fileName = "recording.wav";
    request.mimeType = "audio/wav";
    SPEECH::CISpeakerEmbedderBackendPtr embedder = gate.GetEmbedder();
    return embedder->Embed( request, SPEECH::TSpeechCancelTokenPtr(), result );
}

/*-------------------------------------------------------------------------*/

int
RunSpeakerAdmin( int argc, char** argv, const CORE::CString& configPath )
{GUCEF_TRACE;

    std::vector< std::string > args;
    bool seen = false;
    for ( int i=1; i<argc; ++i )
    {
        if ( !seen )
        {
            if ( 0 == strcmp( argv[ i ], "--admin" ) )
                seen = true;
            else
            if ( 0 == strcmp( argv[ i ], "--config" ) )
                ++i;
            continue;
        }
        args.push_back( argv[ i ] );
    }
    if ( args.empty() )
        return Usage();

    CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
    if ( !CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry().TryLookup( "json", codec, false ) )
        LoadPluginFromModuleDir( "dstorepluginJSONPARSER" );
    CORE::CDataNode root;
    if ( !CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry().TryLookup( "json", codec, false ) || !codec->BuildDataTree( &root, configPath ) )
    {
        fprintf( stderr, "error: the configuration %s cannot be read\n", configPath.C_String() );
        return 3;
    }
    TSpeakerGatePtr gate;
    CORE::CString problem;
    if ( !LoadSpeakerGate( root, gate, problem ) || gate.IsNULL() )
    {
        fprintf( stderr, "error: the speaker verification is not set up: %s\n", gate.IsNULL() && problem.IsNULLOrEmpty() ? "there is no speaker section in the configuration" : problem.C_String() );
        return 3;
    }
    const std::string& command = args[ 0 ];

    if ( "voice-list" == command )
    {
        CORE::CString::StringVector ids;
        if ( !gate->GetStore().List( ids ) )
        {
            fprintf( stderr, "error: the voiceprint store cannot be read\n" );
            return 1;
        }
        for ( size_t i=0; i<ids.size(); ++i )
            printf( "%s\n", ids[ i ].C_String() );
        return 0;
    }
    if ( args.size() < 2 )
        return Usage();
    const CORE::CString account = args[ 1 ].c_str();

    if ( "voice-status" == command )
    {
        SPEECH::CVoiceprint voiceprint;
        const bool has = gate->GetStore().Load( account, voiceprint );
        printf( "voiceprint: %s\n", has ? "yes" : "no" );
        if ( has )
            printf( "  model %s, %u samples, %u ms of speech, enrolled at unix time %llu\n", voiceprint.modelId.C_String(), (unsigned) voiceprint.enrolmentCount,
                    (unsigned) voiceprint.totalSpeechMs, (unsigned long long) voiceprint.createdAtUnixSecs );
        printf( "enrolment window: %s\n", gate->IsEnrolmentOpen( account ) ? "open" : "closed" );
        return 0;
    }
    if ( "voice-forget" == command )
    {
        if ( !gate->GetStore().Remove( account ) )
        {
            fprintf( stderr, "error: the voiceprint could not be removed\n" );
            return 1;
        }
        printf( "the voiceprint of %s is removed\n", account.C_String() );
        return 0;
    }
    if ( "voice-enrol-close" == command )
    {
        gate->GetWindows().Close( account );
        printf( "the enrolment window of %s is closed\n", account.C_String() );
        return 0;
    }
    if ( "voice-enrol-open" == command )
    {
        UInt32 minutes = 10;
        if ( 4 == args.size() && "--minutes" == args[ 2 ] )
            minutes = (UInt32) strtoul( args[ 3 ].c_str(), GUCEF_NULL, 10 );
        else
        if ( args.size() != 2 )
            return Usage();
        if ( 0 == minutes || minutes > 60 )
        {
            fprintf( stderr, "error: --minutes is 1 to 60\n" );
            return 2;
        }
        if ( !gate->GetWindows().Open( account, NowUnixSecs() + (UInt64) minutes * 60 ) )
        {
            fprintf( stderr, "error: the window could not be opened: is the key of the store right, and the AEAD codec plugin there?\n" );
            return 1;
        }
        printf( "%s can enrol for %u minutes: they call the bot, say anything, and then read the sentences the bot asks for\n", account.C_String(), (unsigned) minutes );
        return 0;
    }
    if ( "voice-enrol-wav" == command || "voice-score" == command )
    {
        if ( args.size() < 3 )
            return Usage();
        std::vector< SPEECH::CSpeakerEmbeddingResult > embeddings;
        for ( size_t i=2; i<args.size(); ++i )
        {
            SPEECH::CSpeakerEmbeddingResult embedding;
            if ( !EmbedFile( *gate, args[ i ].c_str(), embedding ) )
            {
                fprintf( stderr, "error: %s: %s\n", args[ i ].c_str(), embedding.error.C_String() );
                return 1;
            }
            embeddings.push_back( embedding );
        }
        if ( "voice-score" == command )
        {
            SPEECH::CVoiceprint voiceprint;
            if ( !gate->GetStore().Load( account, voiceprint ) )
            {
                fprintf( stderr, "error: %s has no voiceprint\n", account.C_String() );
                return 1;
            }
            const SPEECH::CSpeakerVerifier verifier( gate->GetVerifierSettings() );
            for ( size_t i=0; i<embeddings.size(); ++i )
            {
                const SPEECH::CSpeakerCheck check = verifier.Verify( &voiceprint, embeddings[ i ], 0 );
                printf( "%s: score %.3f, speech %u ms, %s%s%s\n", args[ i + 2 ].c_str(), (double) check.score, (unsigned) embeddings[ i ].speechMs,
                        SPEECH::SPEAKERDECISION_PASS == check.decision ? "pass" : ( SPEECH::SPEAKERDECISION_FAIL == check.decision ? "fail" : "inconclusive" ),
                        SPEECH::SPEAKERREASON_NONE == check.reason ? "" : " (", SPEECH::SPEAKERREASON_NONE == check.reason ? "" : SPEECH::SpeakerReasonName( check.reason ) );
            }
            return 0;
        }
        const SPEECH::CSpeakerVerifier verifier( gate->GetVerifierSettings() );
        SPEECH::CVoiceprint voiceprint;
        CORE::CString reason;
        if ( !verifier.Enrol( account, embeddings, NowUnixSecs(), voiceprint, reason ) )
        {
            fprintf( stderr, "error: no voiceprint was made: %s\n", reason.C_String() );
            return 1;
        }
        if ( !gate->GetStore().Store( voiceprint ) )
        {
            fprintf( stderr, "error: the voiceprint could not be stored: is the key of the store right, and the AEAD codec plugin there?\n" );
            return 1;
        }
        printf( "the voiceprint of %s is stored (%u samples, %u ms of speech)\n", account.C_String(), (unsigned) voiceprint.enrolmentCount, (unsigned) voiceprint.totalSpeechMs );
        return 0;
    }
    return Usage();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUCEFChatHub */

/*-------------------------------------------------------------------------*/
