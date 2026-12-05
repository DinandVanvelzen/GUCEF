/*
 *  AssetWorkbenchLib: the options of a bone chain that is added, as a form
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

#ifndef ASSETWORKBENCHLIB_CCHAINOPTIONSFORM_H
#define ASSETWORKBENCHLIB_CCHAINOPTIONSFORM_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GUI_CFORMEX_H
#include "gucefGUI_CFormEx.h"
#define GUCEF_GUI_CFORMEX_H
#endif /* GUCEF_GUI_CFORMEX_H ? */

#ifndef ASSETWORKBENCHLIB_SCHAINOPTIONS_H
#include "AssetWorkbenchLib_SChainOptions.h"
#define ASSETWORKBENCHLIB_SCHAINOPTIONS_H
#endif /* ASSETWORKBENCHLIB_SCHAINOPTIONS_H ? */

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
 *  The chain panel of Add chain: the name of the chain, the bone count, even or tapered
 *  spacing, "Replace existing descendants" with the joints it removes listed, "Auto weights after creating", what the tool says
 *  about the fit, and Create and Cancel. It knows nothing of the tool: OptionsChangedEvent tells that the user changed an option
 *  (GetOptions()), CreateRequestedEvent and CancelRequestedEvent the buttons. SetOptions() and the other setters raise no event.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CChainOptionsForm : public GUI::CFormEx
{
    public:

    static const CORE::CEvent OptionsChangedEvent;
    static const CORE::CEvent CreateRequestedEvent;
    static const CORE::CEvent CancelRequestedEvent;
    static void RegisterEvents( void );

    CChainOptionsForm( void );
    explicit CChainOptionsForm( GUI::CIGUIContext* context );
    virtual ~CChainOptionsForm() GUCEF_VIRTUAL_OVERRIDE;

    /** Makes the form in the place of 'placeholder', which it fills */
    bool Build( GUI::CWidget* placeholder );

    void SetOptions( const SChainOptions& options );
    const SChainOptions& GetOptions( void ) const;

    /** The joint the chain hangs from, for the title */
    void SetAttach( const CORE::CString& attach );

    /** The joints "Replace existing descendants" removes */
    void SetReplacedJoints( const CORE::CString::StringVector& joints );

    /** What the tool says: the fit, or what to do next */
    void SetStatus( const CORE::CString& status );
    CORE::CString GetStatus( void ) const;

    /** Whether Create can be pressed: a chain is fitted */
    void SetCreateEnabled( bool enabled );
    bool IsCreateEnabled( void ) const;

    /** Presses a button as a click does: "Create" or "Cancel" (tests, scripts) */
    bool Press( const CORE::CString& button );

    /** Changes an option as the user does, with OptionsChangedEvent: "name", "bones", "spacing" (even or tapered), "replace" and "weights" (on or off) */
    bool SetOptionValue( const CORE::CString& option, const CORE::CString& value );

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    protected:

    virtual void OnPostLayoutLoad( void ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    typedef CORE::CTEventHandlerFunctor< CChainOptionsForm > TEventCallback;

    void OnValueChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnButtonActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );

    /** The widgets show the options */
    void ShowOptions( void );
    /** The options from the widgets; false when nothing changed */
    bool ReadOptions( void );
    void ShowReplaced( void );

    CChainOptionsForm( const CChainOptionsForm& src );
    CChainOptionsForm& operator=( const CChainOptionsForm& src );

    private:

    SChainOptions m_options;
    CORE::CString m_attach;
    CORE::CString::StringVector m_replaced;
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

#endif /* ASSETWORKBENCHLIB_CCHAINOPTIONSFORM_H ? */
