/*
 *  AssetWorkbenchLib: the settings of weight painting, as a form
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

#ifndef ASSETWORKBENCHLIB_CWEIGHTPAINTSETTINGSFORM_H
#define ASSETWORKBENCHLIB_CWEIGHTPAINTSETTINGSFORM_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GUI_CFORMEX_H
#include "gucefGUI_CFormEx.h"
#define GUCEF_GUI_CFORMEX_H
#endif /* GUCEF_GUI_CFORMEX_H ? */

#ifndef ASSETWORKBENCHLIB_SWEIGHTBRUSHSETTINGS_H
#include "AssetWorkbenchLib_SWeightBrushSettings.h"
#define ASSETWORKBENCHLIB_SWEIGHTBRUSHSETTINGS_H
#endif /* ASSETWORKBENCHLIB_SWEIGHTBRUSHSETTINGS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The panel of weight painting: the joint that is painted, the mode, the radius,
 *  strength, value and falloff of the brush, whether the distance is measured along the surface, what to do next, undo and redo,
 *  save, apply and cook, export a rigged glTF, merging the weight operations on save, and Done. A place below the brush takes
 *  another form (the test strip). It knows nothing of the tool: SettingsChangedEvent (GetSettings()), BoneChosenEvent
 *  (GetBone()), CompactChangedEvent (GetCompact()) and ActionRequestedEvent (a TCloneableString: "undo", "redo", "save",
 *  "cook", "export" or "done") tell what the user did. The setters raise no event.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CWeightPaintSettingsForm : public GUI::CFormEx
{
    public:

    static const CORE::CEvent SettingsChangedEvent;
    static const CORE::CEvent BoneChosenEvent;
    static const CORE::CEvent CompactChangedEvent;
    static const CORE::CEvent ActionRequestedEvent;
    static void RegisterEvents( void );

    /** The height of the place for the test strip */
    enum { ExtensionHeight = 178 };

    CWeightPaintSettingsForm( void );
    explicit CWeightPaintSettingsForm( GUI::CIGUIContext* context );
    virtual ~CWeightPaintSettingsForm() GUCEF_VIRTUAL_OVERRIDE;

    /** Makes the form in the place of 'placeholder', which it fills */
    bool Build( GUI::CWidget* placeholder );

    /** The place below the brush settings, for the test strip */
    GUI::CWidget* GetExtensionPlace( void );

    /** Shows the settings; the radius slider runs from the smallest to the largest radius */
    void SetSettings( const SWeightBrushSettings& settings, Float32 minimumRadius, Float32 maximumRadius );
    const SWeightBrushSettings& GetSettings( void ) const;

    /** The joints to choose from, and the one that is painted (empty: none) */
    void SetBones( const CORE::CString::StringVector& names );
    void SetBone( const CORE::CString& name );
    const CORE::CString& GetBone( void ) const;
    const CORE::CString::StringVector& GetBones( void ) const;

    void SetStatus( const CORE::CString& status );
    CORE::CString GetStatus( void ) const;

    /** Which of the actions can be pressed */
    void SetActionsEnabled( bool undo, bool redo, bool save, bool cook, bool exportModel );

    void SetCompact( bool compact );
    bool GetCompact( void ) const;

    /** Presses a button as a click does: "Undo", "Redo", "Save", "Cook", "Export" or "Done" (tests) */
    bool Press( const CORE::CString& button );

    /** Changes a setting as the user does: "mode", "falloff", "radius", "strength" (percent), "value" (percent), "surface" (on or off), "bone" */
    bool SetOptionValue( const CORE::CString& option, const CORE::CString& value );

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    protected:

    virtual void OnPostLayoutLoad( void ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    typedef CORE::CTEventHandlerFunctor< CWeightPaintSettingsForm > TEventCallback;

    void OnValueChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnButtonActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );

    void ShowSettings( void );
    void ShowTexts( void );
    Float32 RadiusOfSlider( Float32 position ) const;
    Float32 SliderOfRadius( Float32 radius ) const;

    CWeightPaintSettingsForm( const CWeightPaintSettingsForm& src );
    CWeightPaintSettingsForm& operator=( const CWeightPaintSettingsForm& src );

    private:

    SWeightBrushSettings m_settings;
    Float32 m_minimumRadius;
    Float32 m_maximumRadius;
    CORE::CString::StringVector m_bones;
    CORE::CString m_bone;
    bool m_compact;
    bool m_showing;     /**< the widgets are being set: their events are not choices of the user */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CWEIGHTPAINTSETTINGSFORM_H ? */
