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

#ifndef GUCEF_GUI_CGUIINPUTPREFERENCES_H
#define GUCEF_GUI_CGUIINPUTPREFERENCES_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_INPUT_CINPUTPLAYERSETTINGS_H
#include "gucefINPUT_CInputPlayerSettings.h"
#define GUCEF_INPUT_CINPUTPLAYERSETTINGS_H
#endif /* GUCEF_INPUT_CINPUTPLAYERSETTINGS_H ? */

#ifndef GUCEF_GUI_TYPES_H
#include "gucefGUI_Types.h"
#define GUCEF_GUI_TYPES_H
#endif /* GUCEF_GUI_TYPES_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUI {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  What the widgets need to know of the input settings of the person: how long a hold takes, whether two presses
 *  replace a hold, whether haptic feedback is wanted and whether motion is reduced. Filled from the settings of the
 *  player (FromPlayerSettings()).
 */
class GUCEF_GUI_PUBLIC_CPP CGuiInputPreferences
{
    public:

    CGuiInputPreferences( void );

    /** The hold seconds, press twice and haptics of the settings of a player; reduced motion is kept */
    void FromPlayerSettings( const INPUT::CInputPlayerSettings& settings );

    /** Seconds a hold takes, 0.3 to 1.5 */
    void SetHoldSeconds( Float32 seconds );
    Float32 GetHoldSeconds( void ) const;

    /** Two presses confirm instead of a hold */
    void SetPressTwiceInsteadOfHold( bool pressTwice );
    bool GetPressTwiceInsteadOfHold( void ) const;

    void SetHapticsEnabled( bool enabled );
    bool GetHapticsEnabled( void ) const;

    void SetReducedMotion( bool reducedMotion );
    bool GetReducedMotion( void ) const;

    bool operator==( const CGuiInputPreferences& other ) const;
    bool operator!=( const CGuiInputPreferences& other ) const;

    private:

    Float32 m_holdSeconds;
    bool m_pressTwiceInsteadOfHold;
    bool m_hapticsEnabled;
    bool m_reducedMotion;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUI_CGUIINPUTPREFERENCES_H ? */
