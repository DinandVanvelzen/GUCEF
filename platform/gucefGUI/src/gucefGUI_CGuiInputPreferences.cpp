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

#include "gucefGUI_CGuiInputPreferences.h"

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

CGuiInputPreferences::CGuiInputPreferences( void )
    : m_holdSeconds( INPUT::CInputPlayerSettings::DefaultHoldSeconds )
    , m_pressTwiceInsteadOfHold( false )
    , m_hapticsEnabled( true )
    , m_reducedMotion( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CGuiInputPreferences::FromPlayerSettings( const INPUT::CInputPlayerSettings& settings )
{GUCEF_TRACE;

    m_holdSeconds = settings.GetHoldSeconds();
    m_pressTwiceInsteadOfHold = settings.GetPressTwiceInsteadOfHold();
    m_hapticsEnabled = settings.GetHapticsEnabled();
}

/*-------------------------------------------------------------------------*/

void
CGuiInputPreferences::SetHoldSeconds( Float32 seconds )
{GUCEF_TRACE;

    m_holdSeconds = seconds < INPUT::CInputPlayerSettings::MinimumHoldSeconds ? INPUT::CInputPlayerSettings::MinimumHoldSeconds :
                    ( seconds > INPUT::CInputPlayerSettings::MaximumHoldSeconds ? INPUT::CInputPlayerSettings::MaximumHoldSeconds : seconds );
}

/*-------------------------------------------------------------------------*/

Float32
CGuiInputPreferences::GetHoldSeconds( void ) const
{GUCEF_TRACE;

    return m_holdSeconds;
}

/*-------------------------------------------------------------------------*/

void
CGuiInputPreferences::SetPressTwiceInsteadOfHold( bool pressTwice )
{GUCEF_TRACE;

    m_pressTwiceInsteadOfHold = pressTwice;
}

/*-------------------------------------------------------------------------*/

bool
CGuiInputPreferences::GetPressTwiceInsteadOfHold( void ) const
{GUCEF_TRACE;

    return m_pressTwiceInsteadOfHold;
}

/*-------------------------------------------------------------------------*/

void
CGuiInputPreferences::SetHapticsEnabled( bool enabled )
{GUCEF_TRACE;

    m_hapticsEnabled = enabled;
}

/*-------------------------------------------------------------------------*/

bool
CGuiInputPreferences::GetHapticsEnabled( void ) const
{GUCEF_TRACE;

    return m_hapticsEnabled;
}

/*-------------------------------------------------------------------------*/

void
CGuiInputPreferences::SetReducedMotion( bool reducedMotion )
{GUCEF_TRACE;

    m_reducedMotion = reducedMotion;
}

/*-------------------------------------------------------------------------*/

bool
CGuiInputPreferences::GetReducedMotion( void ) const
{GUCEF_TRACE;

    return m_reducedMotion;
}

/*-------------------------------------------------------------------------*/

bool
CGuiInputPreferences::operator==( const CGuiInputPreferences& other ) const
{GUCEF_TRACE;

    return m_holdSeconds == other.m_holdSeconds && m_pressTwiceInsteadOfHold == other.m_pressTwiceInsteadOfHold &&
           m_hapticsEnabled == other.m_hapticsEnabled && m_reducedMotion == other.m_reducedMotion;
}

/*-------------------------------------------------------------------------*/

bool
CGuiInputPreferences::operator!=( const CGuiInputPreferences& other ) const
{GUCEF_TRACE;

    return !( *this == other );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
