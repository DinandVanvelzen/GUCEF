/*
 *  AssetWorkbenchLib: the assets that were saved for later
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

#ifndef ASSETWORKBENCHLIB_CPACKSAVEDTRAYFORM_H
#define ASSETWORKBENCHLIB_CPACKSAVEDTRAYFORM_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETWORKBENCHLIB_CPACKPAGEFORM_H
#include "AssetWorkbenchLib_CPackPageForm.h"
#define ASSETWORKBENCHLIB_CPACKPAGEFORM_H
#endif /* ASSETWORKBENCHLIB_CPACKPAGEFORM_H ? */

#ifndef ASSETWORKBENCHLIB_CIPACKVALUEEDITOR_H
#include "AssetWorkbenchLib_CIPackValueEditor.h"
#define ASSETWORKBENCHLIB_CIPACKVALUEEDITOR_H
#endif /* ASSETWORKBENCHLIB_CIPACKVALUEEDITOR_H ? */

#ifndef GUCEF_GUI_CITABLEVIEWMODEL_H
#include "gucefGUI_CITableViewModel.h"
#define GUCEF_GUI_CITABLEVIEWMODEL_H
#endif /* GUCEF_GUI_CITABLEVIEWMODEL_H ? */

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
namespace GUI { class CGridView; }
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CPackValueTableModel;
/*-------------------------------------------------------------------------*/

/**
 *  The tray of the open project, or that of the user when none is open: the assets that were saved for later with their notes.
 *  An entry can be linked to the item that is shown, become a new item, be removed, and the tray of the user be moved into the project.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CPackSavedTrayForm : public CPackPageForm
{
    public:

    CPackSavedTrayForm( GUI::CIGUIContext* context, CPackProjectSession& session );
    virtual ~CPackSavedTrayForm() GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Build( GUI::CWidget* placeholder ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void Refresh( void ) GUCEF_VIRTUAL_OVERRIDE;

    /** The id of the selected entry; empty for none */
    CORE::CString GetSelected( void ) const;
    bool Select( const CORE::CString& savedId );

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    typedef CORE::CTEventHandlerFunctor< CPackSavedTrayForm > TEventCallback;

    CPackSavedTrayForm( const CPackSavedTrayForm& src );              /**< not implemented */
    CPackSavedTrayForm& operator=( const CPackSavedTrayForm& src );   /**< not implemented */

    void OnCursorChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );

    GUI::CGridView* m_grid;
    GUI::CWidget* m_hint;
    CPackValueTableModel* m_model;      /**< the grid has it */
    GUI::TTableViewModelPtr m_modelPtr;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CPACKSAVEDTRAYFORM_H ? */
