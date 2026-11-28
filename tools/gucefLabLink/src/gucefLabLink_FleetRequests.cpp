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

/*-------------------------------------------------------------------------//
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

#ifndef GUCEF_CORE_CDATETIME_H
#include "gucefCORE_CDateTime.h"
#define GUCEF_CORE_CDATETIME_H
#endif /* GUCEF_CORE_CDATETIME_H ? */

#ifndef GUCEF_CORE_CRANDOM_H
#include "gucefCORE_CRandom.h"
#define GUCEF_CORE_CRANDOM_H
#endif /* GUCEF_CORE_CRANDOM_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_PATCHER_CVFSDOCUMENTFILE_H
#include "gucefPATCHER_CVfsDocumentFile.h"
#define GUCEF_PATCHER_CVFSDOCUMENTFILE_H
#endif /* GUCEF_PATCHER_CVFSDOCUMENTFILE_H ? */

#include "gucefLabLink_FleetRequests.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;

namespace GUCEFLabLink {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const char* CFleetRequests::RequestDir = "fleet/requests";

static const char* RequestSuffix = ".request";
static const char* AnswerSuffix = ".response";
static const char* PartSuffix = ".part";

/** A request file is a command document, small */
static const UInt32 MaxRequestBytes = 1024 * 1024;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static CORE::CString
FileOf( const CORE::CString& id, const char* suffix )
{GUCEF_TRACE;

    return CORE::CString( CFleetRequests::RequestDir ) + "/" + id + suffix;
}

/*-------------------------------------------------------------------------*/

static CORE::CString
NewId( void )
{GUCEF_TRACE;

    UInt8 bytes[ 16 ];
    if ( !CORE::CRandom::GetRandomBytes( bytes, sizeof( bytes ) ) )
        return CORE::CString::Empty;
    static const char* hexDigits = "0123456789abcdef";
    char text[ 33 ];
    for ( UInt32 i=0; i<sizeof( bytes ); ++i )
    {
        text[ 2*i ] = hexDigits[ bytes[ i ] >> 4 ];
        text[ 2*i+1 ] = hexDigits[ bytes[ i ] & 0xF ];
    }
    text[ 32 ] = '\0';
    return CORE::CString( text );
}

/*-------------------------------------------------------------------------*/

/** Writes the document beside its file and renames it, so a reader sees it whole */
static bool
WriteWhole( const CStore& store, const CORE::CString& relativePath, const CORE::CDataNode& document, CORE::CString& problem )
{GUCEF_TRACE;

    CORE::CString json;
    if ( !CFleetRequests::ToJson( document, json ) )
    {
        problem = "the document cannot be written as JSON (is dstorepluginJSONPARSER there?)";
        return false;
    }
    const CORE::CString part = relativePath + PartSuffix;
    if ( !store.WriteStateFile( part, json, problem ) )
        return false;
    if ( !store.MoveStateFile( part, relativePath ) )
    {
        store.RemoveStateFile( part );
        problem = "cannot rename " + store.GetPath( part.C_String() );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
CFleetRequests::ToJson( const CORE::CDataNode& document, CORE::CString& json )
{GUCEF_TRACE;

    CORE::CDynamicBuffer bytes;
    if ( !PATCHER::CVfsDocumentFile::NodeToBytes( document, "json", bytes ) )
        return false;
    json = 0 == bytes.GetDataSize() ? CORE::CString::Empty : CORE::CString( static_cast< const char* >( bytes.GetConstBufferPtr() ), bytes.GetDataSize() );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CFleetRequests::FromJson( const CORE::CString& json, CORE::CDataNode& document )
{GUCEF_TRACE;

    const UInt32 size = json.ByteSize() > 0 ? json.ByteSize() - 1 : 0;
    if ( 0 == size )
        return false;
    CORE::CDynamicBuffer bytes;
    bytes.CopyFrom( size, json.C_String() );
    document.Clear();
    return PATCHER::CVfsDocumentFile::BytesToNode( bytes, "json", document );
}

/*-------------------------------------------------------------------------*/

bool
CFleetRequests::IsRequestId( const CORE::CString& id )
{GUCEF_TRACE;

    if ( 33 != id.ByteSize() )
        return false;
    const char* text = id.C_String();
    for ( UInt32 i=0; i<32; ++i )
        if ( !( ( text[ i ] >= '0' && text[ i ] <= '9' ) || ( text[ i ] >= 'a' && text[ i ] <= 'f' ) ) )
            return false;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CFleetRequests::Submit( const CStore& store, const CORE::CDataNode& request, CORE::CString& id, CORE::CString& problem )
{GUCEF_TRACE;

    id = NewId();
    if ( id.IsNULLOrEmpty() )
    {
        problem = "no random id can be made";
        return false;
    }
    return WriteWhole( store, FileOf( id, RequestSuffix ), request, problem );
}

/*-------------------------------------------------------------------------*/

bool
CFleetRequests::Collect( const CStore& store, const CORE::CString& id, CORE::CDataNode& answer, bool& ready, CORE::CString& problem )
{GUCEF_TRACE;

    ready = false;
    const CORE::CString file = FileOf( id, AnswerSuffix );
    CORE::CString json;
    bool missing = false;
    if ( !store.ReadStateFile( file, json, missing, problem ) )
        return missing;
    ready = true;
    store.RemoveStateFile( file );
    if ( !FromJson( json, answer ) )
    {
        problem = "the answer of the hub is not a JSON document";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CFleetRequests::Withdraw( const CStore& store, const CORE::CString& id )
{GUCEF_TRACE;

    store.RemoveStateFile( FileOf( id, RequestSuffix ) );
    store.RemoveStateFile( FileOf( id, AnswerSuffix ) );
}

/*-------------------------------------------------------------------------*/

void
CFleetRequests::Take( const CStore& store, UInt32 maxCount, TRequestVector& requests )
{GUCEF_TRACE;

    requests.clear();
    CORE::CString::StringVector names;
    store.ListStateFiles( RequestDir, RequestSuffix, names );
    for ( size_t i=0; i<names.size() && requests.size() < maxCount; ++i )
    {
        const CORE::CString id = names[ i ].CutChars( 8, false );       // ".request", ASCII
        const CORE::CString file = FileOf( id, RequestSuffix );
        if ( !IsRequestId( id ) )
        {
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "gucefLabLink: A file in " << store.GetPath( RequestDir ) << " that is no request is removed: " << names[ i ] );
            store.RemoveStateFile( file );
            continue;
        }
        CORE::CString json;
        bool missing = false;
        CORE::CString problem;
        SRequest request;
        request.id = id;
        if ( !store.ReadStateFile( file, json, missing, problem ) )
        {
            if ( missing )
                continue;   // withdrawn meanwhile
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "gucefLabLink: The request " << id << " cannot be read: " << problem );
        }
        else
        if ( json.ByteSize() - 1 <= MaxRequestBytes )
        {
            request.readable = FromJson( json, request.document );
        }
        store.RemoveStateFile( file );
        requests.push_back( request );
    }
}

/*-------------------------------------------------------------------------*/

bool
CFleetRequests::Answer( const CStore& store, const CORE::CString& id, const CORE::CDataNode& answer, CORE::CString& problem )
{GUCEF_TRACE;

    if ( !IsRequestId( id ) )
    {
        problem = "not the id of a request";
        return false;
    }
    return WriteWhole( store, FileOf( id, AnswerSuffix ), answer, problem );
}

/*-------------------------------------------------------------------------*/

void
CFleetRequests::Sweep( const CStore& store, UInt32 maxAgeInSecs )
{GUCEF_TRACE;

    const CORE::CDateTime now = CORE::CDateTime::NowUTCDateTime();
    const char* suffixes[ 2 ] = { AnswerSuffix, PartSuffix };
    for ( UInt32 s=0; s<2; ++s )
    {
        CORE::CString::StringVector names;
        store.ListStateFiles( RequestDir, suffixes[ s ], names );
        for ( size_t i=0; i<names.size(); ++i )
        {
            const CORE::CString file = CORE::CString( RequestDir ) + "/" + names[ i ];
            const CORE::CDateTime modified = CORE::GetFileModificationTime( store.GetPath( file.C_String() ) );
            const Int64 ageInMs = now.GetTimeDifferenceInMillisecondsTowards( modified );
            if ( ageInMs < 0 ? (UInt64) -ageInMs > (UInt64) maxAgeInSecs * 1000 : (UInt64) ageInMs > (UInt64) maxAgeInSecs * 1000 )
                store.RemoveStateFile( file );
        }
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUCEFLabLink */

/*-------------------------------------------------------------------------*/
