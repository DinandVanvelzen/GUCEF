/*
 *  gucefSPEECH: GUCEF module providing speech recognition and speech synthesis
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

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

#include "gucefSPEECH_SpeechTypes.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace SPEECH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CSpeechCancelToken::CSpeechCancelToken( void )
    : m_cancelled( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSpeechCancelToken::~CSpeechCancelToken()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CSpeechCancelToken::Cancel( void )
{GUCEF_TRACE;

    m_cancelled.Store( true );
}

/*-------------------------------------------------------------------------*/

bool
CSpeechCancelToken::IsCancelled( void ) const
{GUCEF_TRACE;

    return m_cancelled.Load();
}

/*-------------------------------------------------------------------------*/

TSpeechCancelTokenPtr
MakeSpeechCancelToken( void )
{GUCEF_TRACE;

    return TSpeechCancelTokenPtr( GUCEF_NEW CSpeechCancelToken() );
}

/*-------------------------------------------------------------------------*/

bool
IsSpeechCancelled( const TSpeechCancelTokenPtr& token )
{GUCEF_TRACE;

    return !token.IsNULL() && token->IsCancelled();
}

/*-------------------------------------------------------------------------*/

CSpeechEngineSettings::CSpeechEngineSettings( void )
    : CORE::CIConfigurable()
    , backend()
    , baseUrl()
    , apiKeyEnv()
    , apiKey()
    , model()
    , connectTimeoutInMs( 5000 )
    , timeoutInMs( 120000 )
    , maxAudioBytes( 25 * 1024 * 1024 )
    , extra()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSpeechEngineSettings::CSpeechEngineSettings( const CSpeechEngineSettings& src )
    : CORE::CIConfigurable( src )
    , backend( src.backend )
    , baseUrl( src.baseUrl )
    , apiKeyEnv( src.apiKeyEnv )
    , apiKey( src.apiKey )
    , model( src.model )
    , connectTimeoutInMs( src.connectTimeoutInMs )
    , timeoutInMs( src.timeoutInMs )
    , maxAudioBytes( src.maxAudioBytes )
    , extra( src.extra )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSpeechEngineSettings&
CSpeechEngineSettings::operator=( const CSpeechEngineSettings& src )
{GUCEF_TRACE;

    if ( this != &src )
    {
        backend = src.backend;
        baseUrl = src.baseUrl;
        apiKeyEnv = src.apiKeyEnv;
        apiKey = src.apiKey;
        model = src.model;
        connectTimeoutInMs = src.connectTimeoutInMs;
        timeoutInMs = src.timeoutInMs;
        maxAudioBytes = src.maxAudioBytes;
        extra = src.extra;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

CSpeechEngineSettings::~CSpeechEngineSettings()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CSpeechEngineSettings::SaveConfig( CORE::CDataNode& config ) const
{GUCEF_TRACE;

    bool success = config.SetAttribute( "backend", backend );
    success = config.SetAttribute( "baseUrl", baseUrl ) && success;
    success = config.SetAttribute( "model", model ) && success;
    success = config.SetAttribute( "apiKeyEnv", apiKeyEnv ) && success;
    success = config.SetAttribute( "connectTimeoutSecs", connectTimeoutInMs / 1000 ) && success;
    success = config.SetAttribute( "timeoutSecs", timeoutInMs / 1000 ) && success;
    success = config.SetAttribute( "maxAudioBytes", maxAudioBytes ) && success;
    CORE::CDataNode* extraNode = config.FindOrAddChild( "extra" );
    if ( GUCEF_NULL == extraNode )
        return false;
    const CORE::CValueList::TStringVector keys = extra.GetKeysWithWildcardKeyMatch( "*" );
    for ( size_t i=0; i<keys.size(); ++i )
        success = extraNode->SetAttribute( keys[ i ], extra.GetValueAlways( keys[ i ] ).AsString() ) && success;
    return success;
}

/*-------------------------------------------------------------------------*/

bool
CSpeechEngineSettings::LoadConfig( const CORE::CDataNode& config )
{GUCEF_TRACE;

    backend = config.GetAttributeValueOrChildValueByName( "backend" ).AsString( backend );
    baseUrl = config.GetAttributeValueOrChildValueByName( "baseUrl" ).AsString( baseUrl );
    apiKeyEnv = config.GetAttributeValueOrChildValueByName( "apiKeyEnv" ).AsString( apiKeyEnv );
    model = config.GetAttributeValueOrChildValueByName( "model" ).AsString( model );
    connectTimeoutInMs = config.GetAttributeValueOrChildValueByName( "connectTimeoutSecs" ).AsUInt32( connectTimeoutInMs / 1000 ) * 1000;
    timeoutInMs = config.GetAttributeValueOrChildValueByName( "timeoutSecs" ).AsUInt32( timeoutInMs / 1000 ) * 1000;
    maxAudioBytes = config.GetAttributeValueOrChildValueByName( "maxAudioBytes" ).AsUInt32( maxAudioBytes );

    const CORE::CDataNode* extraNode = config.FindChild( "extra" );
    if ( GUCEF_NULL != extraNode )
    {
        CORE::CDataNode::TAttributeMap::const_iterator a = extraNode->AttributeBegin();
        while ( a != extraNode->AttributeEnd() )
        {
            extra.Set( (*a).first, (*a).second.AsString() );
            ++a;
        }
        CORE::CDataNode::const_iterator n = extraNode->ConstBegin();
        while ( n != extraNode->ConstEnd() )
        {
            extra.Set( (*n)->GetName(), (*n)->GetValue().AsString() );
            ++n;
        }
    }

    // the key itself is never in a settings file: it is read from the environment the settings name
    apiKey = apiKeyEnv.IsNULLOrEmpty() ? CORE::CString() : CORE::GetEnv( apiKeyEnv );
    return true;
}

/*-------------------------------------------------------------------------*/

const CString&
CSpeechEngineSettings::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CString classTypeName = "GUCEF::SPEECH::CSpeechEngineSettings";
    return classTypeName;
}

/*-------------------------------------------------------------------------*/

CSpeechSegment::CSpeechSegment( void )
    : startInMs( 0 )
    , endInMs( 0 )
    , text()
    , confidence( UnknownSpeechConfidence )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSpeechRecognitionRequest::CSpeechRecognitionRequest( void )
    : audio()
    , fileName()
    , mimeType()
    , language()
    , expectedLanguages()
    , model()
    , prompt()
    , wantSegments( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSpeechRecognitionResult::CSpeechRecognitionResult( void )
    : text()
    , language()
    , durationInMs( 0 )
    , confidence( UnknownSpeechConfidence )
    , segments()
    , errorKind( SPEECHERROR_NONE )
    , error()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CSpeechRecognitionResult::Clear( void )
{GUCEF_TRACE;

    text = CString();
    language = CString();
    durationInMs = 0;
    confidence = UnknownSpeechConfidence;
    segments.clear();
    errorKind = SPEECHERROR_NONE;
    error = CString();
}

/*-------------------------------------------------------------------------*/

bool
CSpeechRecognitionResult::Fail( ESpeechError kind, const CString& reason )
{GUCEF_TRACE;

    errorKind = kind;
    error = reason;
    return false;
}

/*-------------------------------------------------------------------------*/

CSpeechPcmFormat::CSpeechPcmFormat( void )
    : sampleRate( 0 )
    , channels( 0 )
    , sampleType( AUDIO::SAMPLETYPE_UNKNOWN )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CSpeechPcmFormat::IsValid( void ) const
{GUCEF_TRACE;

    return sampleRate > 0 &&
           channels > 0 &&
           sampleType > AUDIO::SAMPLETYPE_UNKNOWN &&
           sampleType <= AUDIO::SAMPLETYPE_FLOAT64;
}

/*-------------------------------------------------------------------------*/

CSpeechSynthesisRequest::CSpeechSynthesisRequest( void )
    : text()
    , voice()
    , language()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSpeechSynthesisResult::CSpeechSynthesisResult( void )
    : format()
    , frames( 0 )
    , voiceUsed()
    , firstBlockInMs( 0 )
    , errorKind( SPEECHERROR_NONE )
    , error()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CSpeechSynthesisResult::Clear( void )
{GUCEF_TRACE;

    format = CSpeechPcmFormat();
    frames = 0;
    voiceUsed = CString();
    firstBlockInMs = 0;
    errorKind = SPEECHERROR_NONE;
    error = CString();
}

/*-------------------------------------------------------------------------*/

bool
CSpeechSynthesisResult::Fail( ESpeechError kind, const CString& reason )
{GUCEF_TRACE;

    errorKind = kind;
    error = reason;
    return false;
}

/*-------------------------------------------------------------------------*/

CSpeechVoiceInfo::CSpeechVoiceInfo( void )
    : name()
    , id()
    , kind()
    , languages()
    , isDefault( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSpeechRecognizerCapabilities::CSpeechRecognizerCapabilities( void )
    : maxAudioBytes( 0 )
    , segments( true )
    , prompt( true )
    , languageDetection( true )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSpeechSynthesizerCapabilities::CSpeechSynthesizerCapabilities( void )
    : streaming( false )
    , clonedVoices( false )
    , maxTextBytes( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSpeechEngineStatus::CSpeechEngineStatus( void )
    : reachable( false )
    , models()
    , detail()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

ISpeechPcmSink::~ISpeechPcmSink()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace SPEECH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
