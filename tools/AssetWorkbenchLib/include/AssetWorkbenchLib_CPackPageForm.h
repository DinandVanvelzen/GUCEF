/*
 *  AssetWorkbenchLib: the base of the pages, bars and panels of the pack designer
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

#ifndef ASSETWORKBENCHLIB_CPACKPAGEFORM_H
#define ASSETWORKBENCHLIB_CPACKPAGEFORM_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GUI_CFORMEX_H
#include "gucefGUI_CFormEx.h"
#define GUCEF_GUI_CFORMEX_H
#endif /* GUCEF_GUI_CFORMEX_H ? */

#ifndef ASSETWORKBENCHLIB_CPACKPROJECTSESSION_H
#include "AssetWorkbenchLib_CPackProjectSession.h"
#define ASSETWORKBENCHLIB_CPACKPROJECTSESSION_H
#endif /* ASSETWORKBENCHLIB_CPACKPROJECTSESSION_H ? */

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
namespace GUI { class CGUIContext; class CWidget; }
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CIPackPageHost;
/*-------------------------------------------------------------------------*/

/**
 *  Base of the pages, bars and panels of the pack designer: a form that makes its widgets below a panel of its parent, shows a
 *  CPackProjectSession and leaves actions to a CIPackPageHost. A button of MakeActionButton() runs its action and is disabled
 *  while the host does not have it.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CPackPageForm : public GUI::CFormEx
{
    public:

    CPackPageForm( GUI::CIGUIContext* context, CPackProjectSession& session );
    virtual ~CPackPageForm() GUCEF_VIRTUAL_OVERRIDE;

    /** Has to outlive the form; before Build() */
    void SetHost( CIPackPageHost* host );
    CIPackPageHost* GetHost( void ) const;

    /** Makes the widgets below the panel; false when one cannot be made */
    virtual bool Build( GUI::CWidget* placeholder ) = 0;

    /** Shows the project as it is */
    virtual void Refresh( void ) = 0;

    /** Enables and disables the buttons */
    void UpdateButtons( void );

    /** The widgets that were made have the name "<prefix>.<name>" */
    GUI::CWidget* FindPart( const CORE::CString& name ) const;

    protected:

    class CActionButton
    {
        public:

        GUI::CWidget* GetWidget( void ) const { return m_widget; }
        void SetWidget( GUI::CWidget* value ) { m_widget = value; }

        const CORE::CString& GetActionId( void ) const { return m_actionId; }
        void SetActionId( const CORE::CString& value ) { m_actionId = value; }

        private:

        GUI::CWidget* m_widget;
        CORE::CString m_actionId;
    };
    typedef GUCEF::vector< CActionButton > TActionButtonVector;

    /** The context of the panel; false without one */
    bool Begin( GUI::CWidget* placeholder );

    GUI::CWidget* MakeActionButton( const CORE::CString& name, GUI::CWidget* parent, const CORE::CString& position, const CORE::CString& size,
                                    const CORE::CString& text, const CORE::CString& tooltip, const CORE::CString& actionId );

    /** The argument of the action of a button; empty when it is not overridden */
    virtual CORE::CString GetActionArgument( const CORE::CString& actionId ) const;

    CPackProjectSession* m_session;
    CIPackPageHost* m_host;
    GUI::CGUIContext* m_gui;
    GUI::CWidget* m_place;

    private:

    typedef CORE::CTEventHandlerFunctor< CPackPageForm > TPageCallback;

    CPackPageForm( const CPackPageForm& src );              /**< not implemented */
    CPackPageForm& operator=( const CPackPageForm& src );   /**< not implemented */

    void OnActionButton( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );

    TActionButtonVector m_buttons;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CPACKPAGEFORM_H ? */
