/*
 *  gucefINPUT: GUCEF module providing input device interaction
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

#ifndef GUCEF_INPUT_CINPUTACTIONEVALUATOR_H
#include "gucefINPUT_CInputActionEvaluator.h"
#define GUCEF_INPUT_CINPUTACTIONEVALUATOR_H
#endif /* GUCEF_INPUT_CINPUTACTIONEVALUATOR_H ? */

#include "gucefINPUT_CInputAxisSampleBuilder.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace INPUT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The dead zones of the first stick response or dead zone modifier in the list */
bool
FindDeadZones( const CInputActionDefinition::TModifierVector& modifiers, Float32& inner, Float32& outer )
{GUCEF_TRACE;

    for ( size_t i=0; i<modifiers.size(); ++i )
    {
        if ( INPUTMODIFIER_STICK_RESPONSE == modifiers[ i ].type || INPUTMODIFIER_DEADZONE == modifiers[ i ].type )
        {
            inner = modifiers[ i ].lowerThreshold;
            outer = modifiers[ i ].upperThreshold;
            return true;
        }
    }
    return false;
}

} /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const Float32 CInputAxisSampleBuilder::DefaultNoiseFloor = 0.02f;
const Float32 CInputAxisSampleBuilder::DefaultReleaseSpeed = 6.0f;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CInputAxisSampleBuilder::CInputAxisSampleBuilder( void )
    : m_noiseFloor( DefaultNoiseFloor )
    , m_releaseSpeed( DefaultReleaseSpeed )
    , m_lastRawMagnitude( 0.0f )
    , m_lastTime( 0 )
    , m_hasLast( false )
    , m_wasAtRest( true )
    , m_isReleasing( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CInputAxisSampleBuilder::Build( const CInputActionEvaluator& evaluator     ,
                                const CString& actionName                  ,
                                const CInputControlPath& controlPath       ,
                                const UInt64 timeInMicroseconds            ,
                                const UInt64 frameSerial                   ,
                                CInputAxisSample& sample                   )
{GUCEF_TRACE;

    const CInputValue raw = evaluator.GetControlValue( controlPath );
    const CInputValue processed = evaluator.GetActionValue( actionName );

    Float32 inner = 0.0f;
    Float32 outer = 1.0f;
    const CInputActionDefinition* action = evaluator.GetActionDefinition( actionName );
    if ( GUCEF_NULL == action || !FindDeadZones( action->modifiers, inner, outer ) )
    {
        const CInputMapping* mapping = evaluator.FindMapping( actionName, controlPath );
        if ( GUCEF_NULL != mapping )
            FindDeadZones( mapping->modifiers, inner, outer );
    }

    // the release: the raw magnitude falls faster than the release speed, and keeps falling
    const Float32 rawMagnitude = sqrtf( raw.GetX() * raw.GetX() + raw.GetY() * raw.GetY() );
    if ( m_hasLast && timeInMicroseconds > m_lastTime )
    {
        const Float32 seconds = (Float32) ( timeInMicroseconds - m_lastTime ) / 1000000.0f;
        const Float32 fallSpeed = ( m_lastRawMagnitude - rawMagnitude ) / seconds;
        if ( fallSpeed > m_releaseSpeed && rawMagnitude < m_lastRawMagnitude * 0.75f )
            m_isReleasing = true;
        else
        if ( m_isReleasing && ( rawMagnitude >= m_lastRawMagnitude || rawMagnitude <= inner ) )
            m_isReleasing = false;
    }
    else
    if ( !m_hasLast )
        m_isReleasing = false;

    sample.SetRaw( raw.GetX(), -raw.GetY() );
    sample.SetProcessed( processed.GetX(), -processed.GetY() );
    sample.SetDeadZones( inner, outer );
    sample.SetReleasing( m_isReleasing );
    sample.SetTimestampInMicroseconds( timeInMicroseconds );
    sample.SetFrameSerial( frameSerial );

    m_lastRawMagnitude = rawMagnitude;
    m_lastTime = timeInMicroseconds;
    m_hasLast = true;

    const bool isAtRest = rawMagnitude <= m_noiseFloor;
    const bool deliver = !isAtRest || !m_wasAtRest;
    m_wasAtRest = isAtRest;
    return deliver;
}

/*-------------------------------------------------------------------------*/

void
CInputAxisSampleBuilder::SetNoiseFloor( const Float32 noiseFloor )
{GUCEF_TRACE;

    m_noiseFloor = noiseFloor < 0.0f ? 0.0f : noiseFloor;
}

/*-------------------------------------------------------------------------*/

Float32
CInputAxisSampleBuilder::GetNoiseFloor( void ) const
{GUCEF_TRACE;

    return m_noiseFloor;
}

/*-------------------------------------------------------------------------*/

void
CInputAxisSampleBuilder::SetReleaseSpeed( const Float32 throwsPerSecond )
{GUCEF_TRACE;

    m_releaseSpeed = throwsPerSecond < 0.0f ? 0.0f : throwsPerSecond;
}

/*-------------------------------------------------------------------------*/

Float32
CInputAxisSampleBuilder::GetReleaseSpeed( void ) const
{GUCEF_TRACE;

    return m_releaseSpeed;
}

/*-------------------------------------------------------------------------*/

void
CInputAxisSampleBuilder::Reset( void )
{GUCEF_TRACE;

    m_lastRawMagnitude = 0.0f;
    m_lastTime = 0;
    m_hasLast = false;
    m_wasAtRest = true;
    m_isReleasing = false;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace INPUT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
