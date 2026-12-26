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

#include "gucefGUI_CGuiAutopilotSettings.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUI {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CGuiAutopilotSettings::CGuiAutopilotSettings( void )
    : m_speedMultiplier( 1.0f )
    , m_minStepDurationMs( 0 )
    , m_maxStepDurationMs( 0 )
    , m_skipPresentation( false )
    , m_defaultWaitTimeoutMs( 2000 )
    , m_motionModelKind( MOTIONMODEL_FITTS_BEZIER )
    , m_allowedKeys()
    , m_pauseKeys()
    , m_passthroughRects()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CGuiAutopilotSettings::CGuiAutopilotSettings( const CGuiAutopilotSettings& src )
    : m_speedMultiplier( src.m_speedMultiplier )
    , m_minStepDurationMs( src.m_minStepDurationMs )
    , m_maxStepDurationMs( src.m_maxStepDurationMs )
    , m_skipPresentation( src.m_skipPresentation )
    , m_defaultWaitTimeoutMs( src.m_defaultWaitTimeoutMs )
    , m_motionModelKind( src.m_motionModelKind )
    , m_allowedKeys( src.m_allowedKeys )
    , m_pauseKeys( src.m_pauseKeys )
    , m_passthroughRects( src.m_passthroughRects )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CGuiAutopilotSettings::~CGuiAutopilotSettings()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CGuiAutopilotSettings&
CGuiAutopilotSettings::operator=( const CGuiAutopilotSettings& src )
{GUCEF_TRACE;

    if ( this != &src )
    {
        m_speedMultiplier = src.m_speedMultiplier;
        m_minStepDurationMs = src.m_minStepDurationMs;
        m_maxStepDurationMs = src.m_maxStepDurationMs;
        m_skipPresentation = src.m_skipPresentation;
        m_defaultWaitTimeoutMs = src.m_defaultWaitTimeoutMs;
        m_motionModelKind = src.m_motionModelKind;
        m_allowedKeys = src.m_allowedKeys;
        m_pauseKeys = src.m_pauseKeys;
        m_passthroughRects = src.m_passthroughRects;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

void
CGuiAutopilotSettings::AddAllowedKey( INPUT::KeyCode keyCode )
{GUCEF_TRACE;

    if ( !IsKeyAllowed( keyCode ) )
        m_allowedKeys.push_back( keyCode );
}

/*-------------------------------------------------------------------------*/

bool
CGuiAutopilotSettings::IsKeyAllowed( INPUT::KeyCode keyCode ) const
{GUCEF_TRACE;

    for ( UInt32 i = 0; i < (UInt32) m_allowedKeys.size(); ++i )
    {
        if ( m_allowedKeys[ i ] == keyCode )
            return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

void
CGuiAutopilotSettings::AddPauseKey( INPUT::KeyCode keyCode )
{GUCEF_TRACE;

    if ( !IsPauseKey( keyCode ) )
        m_pauseKeys.push_back( keyCode );
}

/*-------------------------------------------------------------------------*/

bool
CGuiAutopilotSettings::IsPauseKey( INPUT::KeyCode keyCode ) const
{GUCEF_TRACE;

    for ( UInt32 i = 0; i < (UInt32) m_pauseKeys.size(); ++i )
    {
        if ( m_pauseKeys[ i ] == keyCode )
            return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

void
CGuiAutopilotSettings::AddPassthroughRect( const CRect& rect )
{GUCEF_TRACE;

    m_passthroughRects.push_back( rect );
}

/*-------------------------------------------------------------------------*/

bool
CGuiAutopilotSettings::IsPointInPassthroughRect( Int32 x, Int32 y ) const
{GUCEF_TRACE;

    for ( UInt32 i = 0; i < (UInt32) m_passthroughRects.size(); ++i )
    {
        if ( m_passthroughRects[ i ].Contains( x, y ) )
            return true;
    }
    return false;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
