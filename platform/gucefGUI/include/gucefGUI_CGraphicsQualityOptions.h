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

#ifndef GUCEF_GUI_CGRAPHICSQUALITYOPTIONS_H
#define GUCEF_GUI_CGRAPHICSQUALITYOPTIONS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GUI_CVIDEOSETTINGS_H
#include "gucefGUI_CVideoSettings.h"
#define GUCEF_GUI_CVIDEOSETTINGS_H
#endif /* GUCEF_GUI_CVIDEOSETTINGS_H ? */

#ifndef GUCEF_GUI_CGRAPHICSQUALITYOPTION_H
#include "gucefGUI_CGraphicsQualityOption.h"
#define GUCEF_GUI_CGRAPHICSQUALITYOPTION_H
#endif /* GUCEF_GUI_CGRAPHICSQUALITYOPTION_H ? */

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
 *  The graphics quality options an application offers, next to the graphics quality preset and values in CVideoSettings: the
 *  same "Low .. Ultra, or Custom" slider in the video settings of every game (CVideoSettingsForm::SetGraphicsQualityOptions()).
 *  A preset sets all options. Picking an option so that no preset has all the values makes the graphics quality Custom.
 *
 *  What the settings are at is asked here, not in the settings: GetValue() and its friends give the value of an
 *  option for the settings, whether they hold a preset (the value of that preset), Custom (the value picked) or
 *  nothing yet (the value of the default preset, which an application sets per platform).
 */
class GUCEF_GUI_PUBLIC_CPP CGraphicsQualityOptions
{
    public:

    typedef GUCEF::vector< CString > TStringVector;
    typedef GUCEF::map< CString, CString > TValueMap;

    CGraphicsQualityOptions( void );

    /** The preset of settings that have none: Medium on Android and the web, else High */
    static TGraphicsQualityPreset GetPlatformDefaultPreset( void );

    /** The text of a preset for the player: "Low", "Medium", "High", "Ultra" or "Custom" */
    static CString GetPresetLabel( TGraphicsQualityPreset preset );

    void SetDefaultPreset( TGraphicsQualityPreset preset );

    TGraphicsQualityPreset GetDefaultPreset( void ) const;

    /** Adds an option; false (and logged) when it has no name, one that is in already, no choices or a preset value that is not a choice */
    bool Add( const CGraphicsQualityOption& option );

    /** As Add(); 'choices' are separated by new lines */
    bool Add( const CString& name, const CString& label, const CString& choices,
              const CString& low, const CString& medium, const CString& high, const CString& ultra );

    UInt32 GetCount( void ) const;

    const CGraphicsQualityOption& Get( UInt32 index ) const;

    /** The option of that name; NULL when there is none */
    const CGraphicsQualityOption* Find( const CString& name ) const;

    /** The preset the settings are at: the one they hold, else the default preset */
    TGraphicsQualityPreset GetPreset( const CVideoSettings& settings ) const;

    /** The value of the option for the settings; empty for an option that is not here */
    CString GetValue( const CVideoSettings& settings, const CString& name ) const;

    /** The value of the option as a number; 'defaultValue' when it is not one */
    UInt32 GetNumberValue( const CVideoSettings& settings, const CString& name, UInt32 defaultValue ) const;

    /** Whether the value of the option is "On" (any case) */
    bool GetToggleValue( const CVideoSettings& settings, const CString& name ) const;

    /** Makes the settings hold the preset; all options of a preset other than Custom get its values, Custom keeps the values as they are */
    void ApplyPreset( TGraphicsQualityPreset preset, CVideoSettings& settings ) const;

    /**
     *  The preset that has all the values of the map (an option by name): 'preferred' when it has, else the first one in the order
     *  Low to Ultra, else Custom. An option the map lacks does not match
     */
    TGraphicsQualityPreset DetectPreset( const TValueMap& values, TGraphicsQualityPreset preferred = GRAPHICSQUALITYPRESET_CUSTOM ) const;

    /** Puts the values in the settings with the preset they add up to (DetectPreset() with 'preferred') */
    void SetValues( const TValueMap& values, CVideoSettings& settings, TGraphicsQualityPreset preferred = GRAPHICSQUALITYPRESET_CUSTOM ) const;

    private:

    /** The value of the option of a preset */
    const CString& GetPresetValue( const CGraphicsQualityOption& option, TGraphicsQualityPreset preset ) const;

    TStringVector::size_type FindChoice( const CGraphicsQualityOption& option, const CString& value ) const;

    GUCEF::vector< CGraphicsQualityOption > m_options;
    TGraphicsQualityPreset m_defaultPreset;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUI_CGRAPHICSQUALITYOPTIONS_H ? */
