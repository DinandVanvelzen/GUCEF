/*
 *  AssetWorkbenchLib: the test strip of the rig, as a form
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

#ifndef ASSETWORKBENCHLIB_CRIGTESTSTRIPFORM_H
#define ASSETWORKBENCHLIB_CRIGTESTSTRIPFORM_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GUI_CFORMEX_H
#include "gucefGUI_CFormEx.h"
#define GUCEF_GUI_CFORMEX_H
#endif /* GUCEF_GUI_CFORMEX_H ? */

#ifndef ASSETWORKBENCHLIB_CRIGPOSETESTER_H
#include "AssetWorkbenchLib_CRigPoseTester.h"
#define ASSETWORKBENCHLIB_CRIGPOSETESTER_H
#endif /* ASSETWORKBENCHLIB_CRIGPOSETESTER_H ? */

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
 *  The "Test" strip: bend, twist and stretch sliders for the selected joint or its chain,
 *  and Reset pose. It knows nothing of the model: SettingsChangedEvent tells that the user moved something (GetSettings()),
 *  ResetRequestedEvent the button. SetSettings() raises no event.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CRigTestStripForm : public GUI::CFormEx
{
    public:

    static const CORE::CEvent SettingsChangedEvent;
    static const CORE::CEvent ResetRequestedEvent;
    static void RegisterEvents( void );

    CRigTestStripForm( void );
    explicit CRigTestStripForm( GUI::CIGUIContext* context );
    virtual ~CRigTestStripForm() GUCEF_VIRTUAL_OVERRIDE;

    /** Makes the form in the place of 'placeholder', which it fills */
    bool Build( GUI::CWidget* placeholder );

    void SetSettings( const CRigPoseTester::SSettings& settings );
    const CRigPoseTester::SSettings& GetSettings( void ) const;

    /** Presses Reset pose as a click does (tests) */
    void PressReset( void );

    /** Changes a setting as the user does: "bend", "twist" (degrees), "stretch" (factor), "chain" (on or off) */
    bool SetOptionValue( const CORE::CString& option, const CORE::CString& value );

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    protected:

    virtual void OnPostLayoutLoad( void ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    typedef CORE::CTEventHandlerFunctor< CRigTestStripForm > TEventCallback;

    void OnValueChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnButtonActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void ShowSettings( void );

    CRigTestStripForm( const CRigTestStripForm& src );
    CRigTestStripForm& operator=( const CRigTestStripForm& src );

    private:

    CRigPoseTester::SSettings m_settings;
    bool m_showing;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CRIGTESTSTRIPFORM_H ? */
