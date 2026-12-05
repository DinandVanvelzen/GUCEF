/*
 *  AssetWorkbenchLib: the dialog that asks the person to allow a change of an agent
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

#ifndef ASSETWORKBENCHLIB_CWORKBENCHAGENTCONFIRMFORM_H
#define ASSETWORKBENCHLIB_CWORKBENCHAGENTCONFIRMFORM_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GUI_CFORMEX_H
#include "gucefGUI_CFormEx.h"
#define GUCEF_GUI_CFORMEX_H
#endif /* GUCEF_GUI_CFORMEX_H ? */

#ifndef GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#include "gucefCORE_CTEventHandlerFunctor.h"
#define GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#endif /* GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H ? */

#ifndef ASSETWORKBENCHLIB_MACROS_H
#include "AssetWorkbenchLib_macros.h"
#define ASSETWORKBENCHLIB_MACROS_H
#endif /* ASSETWORKBENCHLIB_MACROS_H ? */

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
 *  A modal dialog with what an agent asks to change: the client, the target and the change, and Allow and Deny. Deny has
 *  the focus and Escape denies, so nothing is allowed by a key that was meant for something else.
 *
 *  Events: AnsweredEvent (CORE::TCloneableBool: true for Allow).
 *
 *  Widgets (by name): AgentConfirmForm (the window), Heading, Change, Hint, Allow, Deny.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CWorkbenchAgentConfirmForm : public GUI::CFormEx
{
    public:

    typedef CORE::CTEventHandlerFunctor< CWorkbenchAgentConfirmForm > TEventCallback;

    static const CORE::CEvent AnsweredEvent;

    static void RegisterEvents( void );

    explicit CWorkbenchAgentConfirmForm( GUI::CIGUIContext* context );

    virtual ~CWorkbenchAgentConfirmForm() GUCEF_VIRTUAL_OVERRIDE;

    /** Makes the window, hidden */
    bool Build( void );

    /** Shows the question, modal on top of what is shown */
    bool Open( const CORE::CString& heading, const CORE::CString& change, const CORE::CString& hint );

    /** Hides the window without an answer (the call went away) */
    void Close( void );

    /** Does what the button does; false while no question is shown */
    bool Answer( bool allow );

    bool IsOpen( void ) const;

    CORE::CString GetHeading( void ) const;

    CORE::CString GetChange( void ) const;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    protected:

    virtual void OnPostLayoutLoad( void ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    void OnButtonActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnNavigation( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );

    CWorkbenchAgentConfirmForm( const CWorkbenchAgentConfirmForm& src );
    CWorkbenchAgentConfirmForm& operator=( const CWorkbenchAgentConfirmForm& src );

    bool m_open;
    CORE::CString m_heading;
    CORE::CString m_change;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CWORKBENCHAGENTCONFIRMFORM_H ? */
