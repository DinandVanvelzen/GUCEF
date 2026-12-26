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

#ifndef GUCEF_GUI_CGUIAUTOPILOTSETTINGS_H
#define GUCEF_GUI_CGUIAUTOPILOTSETTINGS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_INPUT_KEYBOARD_H
#include "gucefINPUT_keyboard.h"
#define GUCEF_INPUT_KEYBOARD_H
#endif /* GUCEF_INPUT_KEYBOARD_H ? */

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
 *  Configuration controlling CGuiAutopilot timing, motion model, and input arbitration.
 */
class GUCEF_GUI_PUBLIC_CPP CGuiAutopilotSettings
{
    public:

    enum EMotionModelKind
    {
        MOTIONMODEL_FITTS_BEZIER = 0,
        MOTIONMODEL_LINEAR
    };
    typedef enum EMotionModelKind TMotionModelKind;

    typedef GUCEF::vector< INPUT::KeyCode > TKeyCodeVector;
    typedef GUCEF::vector< CRect > TRectVector;

    Float32 m_speedMultiplier;
    UInt32 m_minStepDurationMs;
    UInt32 m_maxStepDurationMs;
    bool m_skipPresentation;
    UInt32 m_defaultWaitTimeoutMs;
    TMotionModelKind m_motionModelKind;
    TKeyCodeVector m_allowedKeys;
    TKeyCodeVector m_pauseKeys;
    TRectVector m_passthroughRects;

    CGuiAutopilotSettings( void );

    CGuiAutopilotSettings( const CGuiAutopilotSettings& src );

    virtual ~CGuiAutopilotSettings();

    CGuiAutopilotSettings& operator=( const CGuiAutopilotSettings& src );

    void AddAllowedKey( INPUT::KeyCode keyCode );

    bool IsKeyAllowed( INPUT::KeyCode keyCode ) const;

    void AddPauseKey( INPUT::KeyCode keyCode );

    bool IsPauseKey( INPUT::KeyCode keyCode ) const;

    void AddPassthroughRect( const CRect& rect );

    bool IsPointInPassthroughRect( Int32 x, Int32 y ) const;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUI_CGUIAUTOPILOTSETTINGS_H ? */
