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

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string>

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#include "gucefSPEECH_CVoiceprint.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace SPEECH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static const char* const VoiceprintMagic = "gucef-voiceprint-1";
static const UInt32 MaxDimension = 4096;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static bool
IsUnitLength( const TSpeakerEmbedding& v )
{
    double sum = 0.0;
    for ( size_t i=0; i<v.size(); ++i )
    {
        const double x = v[ i ];
        if ( !( x == x ) || x > 1e6 || x < -1e6 )
            return false;
        sum += x * x;
    }
    return sum > 0.98 && sum < 1.02;
}

/*-------------------------------------------------------------------------*/

static bool
NoLineBreak( const CString& text )
{
    const std::string& s = text.STL_String();
    return std::string::npos == s.find_first_of( "\r\n" );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CVoiceprint::CVoiceprint( void )
    : speakerId()
    , modelId()
    , mean()
    , enrolmentCount( 0 )
    , totalSpeechMs( 0 )
    , consistency( 0.0f )
    , createdAtUnixSecs( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

UInt32
CVoiceprint::GetDimension( void ) const
{GUCEF_TRACE;

    return (UInt32) mean.size();
}

/*-------------------------------------------------------------------------*/

bool
CVoiceprint::IsValid( void ) const
{GUCEF_TRACE;

    return !speakerId.IsNULLOrEmpty() && !modelId.IsNULLOrEmpty() &&
           NoLineBreak( speakerId ) && NoLineBreak( modelId ) &&
           mean.size() > 0 && mean.size() <= MaxDimension && IsUnitLength( mean );
}

/*-------------------------------------------------------------------------*/

CString
CVoiceprint::Serialize( void ) const
{GUCEF_TRACE;

    std::string text = VoiceprintMagic;
    text += "\nspeaker=" + speakerId.STL_String();
    text += "\nmodel=" + modelId.STL_String();
    char number[ 256 ];
    snprintf( number, sizeof( number ), "\ncount=%u\nspeechMs=%u\nconsistency=%.6f\ncreated=%llu\ndim=%u\nmean=",
              (unsigned) enrolmentCount, (unsigned) totalSpeechMs, (double) consistency, (unsigned long long) createdAtUnixSecs, (unsigned) mean.size() );
    text += number;
    for ( size_t i=0; i<mean.size(); ++i )
    {
        snprintf( number, sizeof( number ), i > 0 ? ",%.9g" : "%.9g", (double) mean[ i ] );
        text += number;
    }
    text += "\n";
    return CString( text.c_str() );
}

/*-------------------------------------------------------------------------*/

bool
CVoiceprint::Parse( const CString& text, CVoiceprint& voiceprint )
{GUCEF_TRACE;

    voiceprint = CVoiceprint();
    const std::string& all = text.STL_String();
    size_t pos = all.find( '\n' );
    if ( std::string::npos == pos || all.substr( 0, pos ) != VoiceprintMagic )
        return false;

    CVoiceprint made;
    std::string meanText;
    UInt32 dimension = 0;
    bool hasDimension = false;
    while ( pos < all.size() )
    {
        ++pos;
        const size_t end = all.find( '\n', pos );
        const std::string line = all.substr( pos, std::string::npos == end ? std::string::npos : end - pos );
        pos = std::string::npos == end ? all.size() : end;
        const size_t eq = line.find( '=' );
        if ( std::string::npos == eq )
            continue;
        const std::string key = line.substr( 0, eq );
        const std::string value = line.substr( eq + 1 );
        if ( "speaker" == key )
            made.speakerId = value.c_str();
        else
        if ( "model" == key )
            made.modelId = value.c_str();
        else
        if ( "count" == key )
            made.enrolmentCount = (UInt32) strtoul( value.c_str(), GUCEF_NULL, 10 );
        else
        if ( "speechMs" == key )
            made.totalSpeechMs = (UInt32) strtoul( value.c_str(), GUCEF_NULL, 10 );
        else
        if ( "consistency" == key )
            made.consistency = (Float32) strtod( value.c_str(), GUCEF_NULL );
        else
        if ( "created" == key )
            made.createdAtUnixSecs = (UInt64) strtoull( value.c_str(), GUCEF_NULL, 10 );
        else
        if ( "dim" == key )
        {
            dimension = (UInt32) strtoul( value.c_str(), GUCEF_NULL, 10 );
            hasDimension = true;
        }
        else
        if ( "mean" == key )
            meanText = value;
    }
    if ( !hasDimension || 0 == dimension || dimension > MaxDimension )
        return false;
    size_t at = 0;
    while ( at < meanText.size() && made.mean.size() <= MaxDimension )
    {
        char* endPtr = GUCEF_NULL;
        const double x = strtod( meanText.c_str() + at, &endPtr );
        if ( endPtr == meanText.c_str() + at )
            return false;
        made.mean.push_back( (Float32) x );
        at = (size_t) ( endPtr - meanText.c_str() );
        if ( at < meanText.size() )
        {
            if ( ',' != meanText[ at ] )
                return false;
            ++at;
        }
    }
    if ( made.mean.size() != dimension || !made.IsValid() )
        return false;
    voiceprint = made;
    return true;
}

/*-------------------------------------------------------------------------*/

CIVoiceprintStore::CIVoiceprintStore( void )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CIVoiceprintStore::~CIVoiceprintStore()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CMemoryVoiceprintStore::CMemoryVoiceprintStore( void )
    : CIVoiceprintStore()
    , m_lock()
    , m_voiceprints()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CMemoryVoiceprintStore::~CMemoryVoiceprintStore()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CMemoryVoiceprintStore::Load( const CString& speakerId, CVoiceprint& voiceprint )
{GUCEF_TRACE;

    MT::CScopeMutex scope( m_lock );
    std::map< CString, CVoiceprint >::const_iterator i = m_voiceprints.find( speakerId );
    if ( i == m_voiceprints.end() )
        return false;
    voiceprint = (*i).second;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMemoryVoiceprintStore::Store( const CVoiceprint& voiceprint )
{GUCEF_TRACE;

    if ( !voiceprint.IsValid() )
        return false;
    MT::CScopeMutex scope( m_lock );
    m_voiceprints[ voiceprint.speakerId ] = voiceprint;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMemoryVoiceprintStore::Remove( const CString& speakerId )
{GUCEF_TRACE;

    MT::CScopeMutex scope( m_lock );
    m_voiceprints.erase( speakerId );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMemoryVoiceprintStore::List( CORE::CString::StringVector& speakerIds )
{GUCEF_TRACE;

    MT::CScopeMutex scope( m_lock );
    speakerIds.clear();
    std::map< CString, CVoiceprint >::const_iterator i = m_voiceprints.begin();
    while ( i != m_voiceprints.end() )
    {
        speakerIds.push_back( (*i).first );
        ++i;
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace SPEECH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
