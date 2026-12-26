/*
 *  AssetWorkbenchLib: the page with the configuration of a pack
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

#ifndef ASSETWORKBENCHLIB_CPACKCONFIGURATIONFORM_H
#define ASSETWORKBENCHLIB_CPACKCONFIGURATIONFORM_H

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
namespace GUI { class CGridView; class CWidget; }
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CPackValueTableModel;
/*-------------------------------------------------------------------------*/

/**
 *  The configuration of the shown pack: its name and variants, the preset it starts from, the sizes, the compression with its rules, the
 *  protection with its keys, and the pack it lies over. A value of the pack itself is marked; an emptied one is again that of the preset
 *  or the profile. Keys are named here and are kept in the credential store of the user.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CPackConfigurationForm : public CPackPageForm, public CIPackValueEditor
{
    public:

    CPackConfigurationForm( GUI::CIGUIContext* context, CPackProjectSession& session );
    virtual ~CPackConfigurationForm() GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Build( GUI::CWidget* placeholder ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void Refresh( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool OnValueEdited( CPackValueTableModel& model, const CORE::CString& key, const CORE::CString& value, CORE::CString& message ) GUCEF_VIRTUAL_OVERRIDE;

    /** The values as they are shown */
    CPackValueTableModel* GetModel( void ) const;

    /** A key for the pack in the credential store; one under the name is refused */
    bool CreateKey( bool isSigningKey );

    bool SetValue( const CORE::CString& key, const CORE::CString& value, CORE::CString& message );

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    typedef CORE::CTEventHandlerFunctor< CPackConfigurationForm > TEventCallback;

    CPackConfigurationForm( const CPackConfigurationForm& src );              /**< not implemented */
    CPackConfigurationForm& operator=( const CPackConfigurationForm& src );   /**< not implemented */

    void AddValue( const CORE::CString& key, const CORE::CString& name, const CORE::CString& value, const GUCEF::vector< CORE::CString >* choices );
    void OnButton( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );

    GUI::CGridView* m_grid;
    GUI::CWidget* m_title;
    GUI::CWidget* m_signingKey;
    GUI::CWidget* m_contentKey;
    GUI::CWidget* m_reset;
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

#endif /* ASSETWORKBENCHLIB_CPACKCONFIGURATIONFORM_H ? */
