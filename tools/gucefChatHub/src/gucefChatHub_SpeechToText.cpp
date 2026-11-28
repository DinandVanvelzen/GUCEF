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

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CDSTORECODECREGISTRY_H
#include "CDStoreCodecRegistry.h"
#define GUCEF_CORE_CDSTORECODECREGISTRY_H
#endif /* GUCEF_CORE_CDSTORECODECREGISTRY_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#include "gucefChatHub_HttpJson.h"
#include "gucefChatHub_TextUtils.h"
#include "gucefChatHub_SpeechToText.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEFChatHub {

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

SSttSettings::SSttSettings( void )
    : baseUrl()
    , model()
    , apiKey()
    , language()
    , timeoutInMs( 120000 )
    , maxAudioBytes( 25 * 1024 * 1024 )
    , echoTranscript( true )
{
}

/*-------------------------------------------------------------------------*/

bool
SSttSettings::IsEnabled( void ) const
{
    return !baseUrl.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

SSttResult::SSttResult( void )
    : text()
    , language()
    , error()
{
}

/*-------------------------------------------------------------------------*/

/** A quoted header value: no quotes, no line breaks */
static std::string
HeaderSafe( const std::string& text )
{
    std::string result;
    for ( size_t i=0; i<text.size(); ++i )
    {
        const char c = text[ i ];
        if ( '"' != c && '\r' != c && '\n' != c )
            result += c;
    }
    return result;
}

/*-------------------------------------------------------------------------*/

void
BuildMultipartBody( const CORE::CString::StringMap& fields ,
                    const CORE::CString& fileField         ,
                    const CORE::CString& fileName          ,
                    const CORE::CString& fileMimeType      ,
                    const CORE::CDynamicBuffer& fileBytes  ,
                    const CORE::CString& boundary          ,
                    CORE::CDynamicBuffer& body             )
{GUCEF_TRACE;

    body.Clear( false );
    std::string head;
    CORE::CString::StringMap::const_iterator f = fields.begin();
    while ( f != fields.end() )
    {
        head += "--" + boundary.STL_String() + "\r\n";
        head += "Content-Disposition: form-data; name=\"" + HeaderSafe( (*f).first.STL_String() ) + "\"\r\n\r\n";
        head += (*f).second.STL_String() + "\r\n";
        ++f;
    }
    head += "--" + boundary.STL_String() + "\r\n";
    head += "Content-Disposition: form-data; name=\"" + HeaderSafe( fileField.STL_String() ) + "\"; filename=\"" +
            HeaderSafe( fileName.STL_String() ) + "\"\r\n";
    head += "Content-Type: " + ( fileMimeType.IsNULLOrEmpty() ? std::string( "application/octet-stream" ) : HeaderSafe( fileMimeType.STL_String() ) ) + "\r\n\r\n";
    body.Append( head.data(), (UInt32) head.size() );
    body.Append( fileBytes );
    const std::string tail = "\r\n--" + boundary.STL_String() + "--\r\n";
    body.Append( tail.data(), (UInt32) tail.size() );
}

/*-------------------------------------------------------------------------*/

bool
Transcribe( const SSttSettings& settings                  ,
            const CORE::CDynamicBuffer& audio             ,
            const CORE::CString& fileName                 ,
            const CORE::CString& mimeType                 ,
            SSttResult& result                            )
{GUCEF_TRACE;

    if ( !settings.IsEnabled() )
    {
        result.error = "there is no speech to text service";
        return false;
    }
    if ( 0 == audio.GetDataSize() )
    {
        result.error = "the recording is empty";
        return false;
    }
    if ( audio.GetDataSize() > settings.maxAudioBytes )
    {
        result.error = "the recording is too large (" + CORE::UInt32ToString( audio.GetDataSize() / 1024 ) + " KB)";
        return false;
    }

    CORE::CString::StringMap fields;
    fields[ "response_format" ] = "json";
    if ( !settings.model.IsNULLOrEmpty() )
        fields[ "model" ] = settings.model;
    if ( !settings.language.IsNULLOrEmpty() )
        fields[ "language" ] = settings.language;

    const CORE::CString boundary = "----gucefChatHub" + CORE::UInt32ToString( (UInt32) MT::PrecisionTickCount() ) + CORE::UInt32ToString( audio.GetDataSize() );
    CORE::CDynamicBuffer body;
    BuildMultipartBody( fields, "file", fileName.IsNULLOrEmpty() ? CORE::CString( "audio.ogg" ) : fileName, mimeType, audio, boundary, body );

    CORE::CString::StringMap headers;
    if ( !settings.apiKey.IsNULLOrEmpty() )
        headers[ "Authorization" ] = "Bearer " + settings.apiKey;

    SHttpReply reply;
    if ( !HttpExchange( "POST", settings.baseUrl + "/audio/transcriptions", headers, &body,
                        "multipart/form-data; boundary=" + boundary, settings.timeoutInMs, reply ) )
    {
        result.error = reply.error;
        return false;
    }
    if ( reply.statusCode < 200 || reply.statusCode > 299 )
    {
        result.error = "HTTP status " + CORE::Int32ToString( reply.statusCode );
        const CORE::CString text = BufferAsText( reply.body, 300 );
        if ( !text.IsNULLOrEmpty() )
            result.error += ": " + text;
        return false;
    }

    CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
    CORE::CDataNode root;
    CORE::CDynamicBufferAccess access( reply.body );
    if ( !CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry().TryLookup( "json", codec, false ) )
    {
        result.error = "the JSON codec is not available";
        return false;
    }
    if ( !codec->BuildDataTree( &root, &access ) )
    {
        result.error = "the response is not JSON";
        return false;
    }
    result.text = CORE::CString( TrimWhitespace( root.GetAttributeValue( "text" ).AsString().STL_String() ) );
    result.language = root.GetAttributeValue( "language" ).AsString();
    return true;
}

/*-------------------------------------------------------------------------*/

}; /* namespace GUCEFChatHub */

/*-------------------------------------------------------------------------*/
