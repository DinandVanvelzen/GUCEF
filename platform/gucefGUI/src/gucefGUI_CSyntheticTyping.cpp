/*
 *  gucefGUI: GUCEF module providing a uniform interface towards GUI backends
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

#ifndef GUCEF_GUI_UTILS_H
#include "gucefGUI_Utils.h"
#define GUCEF_GUI_UTILS_H
#endif /* GUCEF_GUI_UTILS_H ? */

#include "gucefGUI_CSyntheticTyping.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUI {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

class CTypingXorShift32
{
    public:

    explicit CTypingXorShift32( UInt32 seed )
        : m_state( 0 != seed ? seed : 0xA511E9B3u )
    {
    }

    UInt32 NextUInt32( void )
    {
        UInt32 x = m_state;
        x ^= x << 13;
        x ^= x >> 17;
        x ^= x << 5;
        m_state = x;
        return x;
    }

    /** Returns a float in [-1, 1] */
    Float32 NextSignedFloat( void )
    {
        return ( (Float32) ( NextUInt32() & 0x00FFFFFFu ) / (Float32) 0x007FFFFFu ) - 1.0f;
    }

    private:

    UInt32 m_state;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CSyntheticTyping::CSyntheticTyping( void )
    : m_charsPerSecond( 18.0f )
    , m_jitterFraction( 0.2f )
    , m_samples()
    , m_nextSampleIndex( 0 )
    , m_plannedSpeed( 1.0f )
    , m_elapsedMs( 0.0 )
    , m_replaceExisting( false )
    , m_active( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSyntheticTyping::~CSyntheticTyping()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CSyntheticTyping::SetCharsPerSecond( Float32 charsPerSecond )
{GUCEF_TRACE;

    m_charsPerSecond = charsPerSecond > 0.0f ? charsPerSecond : 18.0f;
}

/*-------------------------------------------------------------------------*/

Float32
CSyntheticTyping::GetCharsPerSecond( void ) const
{GUCEF_TRACE;

    return m_charsPerSecond;
}

/*-------------------------------------------------------------------------*/

void
CSyntheticTyping::SetJitterFraction( Float32 jitterFraction )
{GUCEF_TRACE;

    if ( jitterFraction < 0.0f )
        m_jitterFraction = 0.0f;
    else if ( jitterFraction > 0.5f )
        m_jitterFraction = 0.5f;
    else
        m_jitterFraction = jitterFraction;
}

/*-------------------------------------------------------------------------*/

Float32
CSyntheticTyping::GetJitterFraction( void ) const
{GUCEF_TRACE;

    return m_jitterFraction;
}

/*-------------------------------------------------------------------------*/

void
CSyntheticTyping::PlanTyping( const CString& text             ,
                              UInt32 seed                     ,
                              Float32 speedMultiplier         ,
                              bool skipPresentation           ,
                              bool replaceExisting            ,
                              TTypingSampleVector& samplesOut ) const
{GUCEF_TRACE;

    (void) replaceExisting;

    samplesOut.clear();
    if ( text.IsNULLOrEmpty() )
        return;

    if ( skipPresentation )
    {
        samplesOut.push_back( STypingSample( text, 0 ) );
        return;
    }

    TCodePointVector codePoints;
    DecodeUtf8( text, codePoints );
    if ( codePoints.empty() )
        return;

    const Float64 speed = speedMultiplier > 0.0f ? (Float64) speedMultiplier : 1.0;
    const Float64 baseDelayMs = ( 1000.0 / (Float64) m_charsPerSecond ) / speed;
    CTypingXorShift32 rng( seed );

    Float64 cumulativeMs = 0.0;
    samplesOut.reserve( codePoints.size() );
    for ( UInt32 i = 0; i < (UInt32) codePoints.size(); ++i )
    {
        const Float64 jitter = 1.0 + (Float64) rng.NextSignedFloat() * (Float64) m_jitterFraction;
        Float64 charDelay = baseDelayMs * jitter;
        if ( charDelay < 1.0 )
            charDelay = 1.0;
        cumulativeMs += charDelay;

        CString ch;
        ch.Append( codePoints[ i ] );
        samplesOut.push_back( STypingSample( ch, (UInt32) ( cumulativeMs + 0.5 ) ) );
    }
}

/*-------------------------------------------------------------------------*/

void
CSyntheticTyping::Begin( const CString& text     ,
                         UInt32 seed             ,
                         Float32 speedMultiplier ,
                         bool skipPresentation   ,
                         bool replaceExisting    )
{GUCEF_TRACE;

    m_plannedSpeed = speedMultiplier > 0.0f ? speedMultiplier : 1.0f;
    m_elapsedMs = 0.0;
    m_nextSampleIndex = 0;
    m_replaceExisting = replaceExisting;
    m_samples.clear();

    PlanTyping( text, seed, m_plannedSpeed, skipPresentation, replaceExisting, m_samples );
    m_active = !m_samples.empty();
}

/*-------------------------------------------------------------------------*/

bool
CSyntheticTyping::Advance( UInt32 deltaMs                 ,
                           Float32 currentSpeedMultiplier ,
                           bool skipPresentation          ,
                           CString& textOut               )
{GUCEF_TRACE;

    textOut.Clear();
    if ( !m_active || m_samples.empty() )
        return false;

    if ( skipPresentation )
    {
        while ( m_nextSampleIndex < (UInt32) m_samples.size() )
        {
            textOut += m_samples[ m_nextSampleIndex ].text;
            ++m_nextSampleIndex;
        }
        m_active = false;
        return !textOut.IsNULLOrEmpty();
    }

    const Float32 effectiveSpeed = currentSpeedMultiplier > 0.0f ? currentSpeedMultiplier : 1.0f;
    const Float64 speedRatio = (Float64) effectiveSpeed / (Float64) m_plannedSpeed;
    m_elapsedMs += (Float64) deltaMs * speedRatio;

    while ( m_nextSampleIndex < (UInt32) m_samples.size() &&
            (Float64) m_samples[ m_nextSampleIndex ].timeMs <= m_elapsedMs )
    {
        textOut += m_samples[ m_nextSampleIndex ].text;
        ++m_nextSampleIndex;
    }

    if ( m_nextSampleIndex >= (UInt32) m_samples.size() )
        m_active = false;

    return !textOut.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

bool
CSyntheticTyping::IsActive( void ) const
{GUCEF_TRACE;

    return m_active;
}

/*-------------------------------------------------------------------------*/

bool
CSyntheticTyping::ShouldReplaceExisting( void ) const
{GUCEF_TRACE;

    return m_replaceExisting;
}

/*-------------------------------------------------------------------------*/

void
CSyntheticTyping::Cancel( void )
{GUCEF_TRACE;

    m_samples.clear();
    m_nextSampleIndex = 0;
    m_elapsedMs = 0.0;
    m_replaceExisting = false;
    m_active = false;
}

/*-------------------------------------------------------------------------*/

const CSyntheticTyping::TTypingSampleVector&
CSyntheticTyping::GetPlannedSamples( void ) const
{GUCEF_TRACE;

    return m_samples;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
