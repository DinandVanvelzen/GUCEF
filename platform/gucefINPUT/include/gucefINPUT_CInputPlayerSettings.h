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

#ifndef GUCEF_INPUT_CINPUTPLAYERSETTINGS_H
#define GUCEF_INPUT_CINPUTPLAYERSETTINGS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_INPUT_CSTICKRESPONSE_H
#include "gucefINPUT_CStickResponse.h"
#define GUCEF_INPUT_CSTICKRESPONSE_H
#endif /* GUCEF_INPUT_CSTICKRESPONSE_H ? */

#ifndef GUCEF_INPUT_CTRIGGERRESPONSE_H
#include "gucefINPUT_CTriggerResponse.h"
#define GUCEF_INPUT_CTRIGGERRESPONSE_H
#endif /* GUCEF_INPUT_CTRIGGERRESPONSE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF { namespace CORE { class CDataNode; } }

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace INPUT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The input settings of one player that are not bindings: hold time and press-twice, tap and double press times, the
 *  swap of accept and cancel, haptics, the glyph style, the dead zones of the sticks and triggers, the auto-repeat of
 *  stick directions and the pointer values. Values that an application adds are kept as custom values.
 *  Stored as the "Settings" element of a profile.
 */
class GUCEF_INPUT_PUBLIC_CPP CInputPlayerSettings
{
    public:

    static const Float32 DefaultHoldSeconds;
    static const Float32 MinimumHoldSeconds;
    static const Float32 MaximumHoldSeconds;
    static const UInt32 DefaultPressTwiceWindowInMilliseconds;
    static const UInt32 DefaultTapInMilliseconds;
    static const UInt32 DefaultDoublePressInMilliseconds;
    static const Float32 DefaultHapticsStrength;
    static const Float32 AnalogNoiseFloor;

    CInputPlayerSettings( void );

    /** Clamped to 0.3 .. 1.5 s */
    void SetHoldSeconds( Float32 seconds );
    Float32 GetHoldSeconds( void ) const;

    void SetPressTwiceInsteadOfHold( bool pressTwice );
    bool GetPressTwiceInsteadOfHold( void ) const;

    void SetPressTwiceWindowInMilliseconds( UInt32 window );
    UInt32 GetPressTwiceWindowInMilliseconds( void ) const;

    void SetTapInMilliseconds( UInt32 tap );
    UInt32 GetTapInMilliseconds( void ) const;

    void SetDoublePressInMilliseconds( UInt32 doublePress );
    UInt32 GetDoublePressInMilliseconds( void ) const;

    void SetSwapAcceptCancel( bool swap );
    bool GetSwapAcceptCancel( void ) const;

    void SetHapticsEnabled( bool enabled );
    bool GetHapticsEnabled( void ) const;

    void SetHapticsStrength( Float32 strength );
    Float32 GetHapticsStrength( void ) const;

    void SetDeviceHapticsEnabled( bool enabled );
    bool GetDeviceHapticsEnabled( void ) const;

    /** "auto" or the name of a glyph family */
    void SetGlyphStyle( const CString& glyphStyle );
    const CString& GetGlyphStyle( void ) const;

    /** The dead zones of a stick (EGamepadStick); the anti-snapback state lives in the resolver */
    CStickResponse& GetStickResponse( UInt32 stick );
    const CStickResponse& GetStickResponse( UInt32 stick ) const;

    CTriggerResponse& GetTriggerResponse( void );
    const CTriggerResponse& GetTriggerResponse( void ) const;

    /** Auto-repeat of stick directions used as buttons */
    void SetDirectionRepeat( UInt32 delayInMilliseconds, UInt32 intervalInMilliseconds );
    UInt32 GetDirectionRepeatDelayInMilliseconds( void ) const;
    UInt32 GetDirectionRepeatIntervalInMilliseconds( void ) const;

    void SetPointerSpeed( Float32 speed );
    Float32 GetPointerSpeed( void ) const;

    void SetPointerMagnetism( Float32 magnetism );
    Float32 GetPointerMagnetism( void ) const;

    void SetCustomValue( const CString& name, const CString& value );
    CString GetCustomValue( const CString& name, const CString& defaultValue = CString() ) const;

    /** Resets every value to its default */
    void Reset( void );

    /** Writes the values that differ from their defaults as attributes of the node */
    void SaveConfig( CORE::CDataNode& settingsNode ) const;

    /** Reads the attributes of the node; values it does not name keep their defaults */
    bool LoadConfig( const CORE::CDataNode& settingsNode );

    private:

    typedef GUCEF::map< CString, CString > TCustomValueMap;

    Float32 m_holdSeconds;
    bool m_pressTwiceInsteadOfHold;
    UInt32 m_pressTwiceWindow;
    UInt32 m_tap;
    UInt32 m_doublePress;
    bool m_swapAcceptCancel;
    bool m_hapticsEnabled;
    Float32 m_hapticsStrength;
    bool m_deviceHapticsEnabled;
    CString m_glyphStyle;
    CStickResponse m_sticks[ 2 ];
    CTriggerResponse m_triggers;
    UInt32 m_repeatDelay;
    UInt32 m_repeatInterval;
    Float32 m_pointerSpeed;
    Float32 m_pointerMagnetism;
    TCustomValueMap m_customValues;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace INPUT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_INPUT_CINPUTPLAYERSETTINGS_H ? */
