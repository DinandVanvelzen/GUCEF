/*
 *  AssetWorkbenchLib: the page with the targets, their variants and their profiles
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

#ifndef ASSETWORKBENCHLIB_CPACKTARGETSFORM_H
#define ASSETWORKBENCHLIB_CPACKTARGETSFORM_H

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

#ifndef ASSETCONVERTERLIB_CPACKPROJECTVARIANT_H
#include "AssetConverterLib_CPackProjectVariant.h"
#define ASSETCONVERTERLIB_CPACKPROJECTVARIANT_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTVARIANT_H ? */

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
namespace GUI { class CGridView; class CListbox; class CCombobox; class CWidget; }
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CPackValueTableModel;
/*-------------------------------------------------------------------------*/

/**
 *  The variants of the project, each a platform profile with what the project overrides. Every value stands with the layer it
 *  comes from; an edited one belongs to the variant and an emptied one is again that of the profile. A second profile can be shown
 *  beside it, and a profile of a newer device of the same class and tier be taken.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CPackTargetsForm : public CPackPageForm, public CIPackValueEditor
{
    public:

    CPackTargetsForm( GUI::CIGUIContext* context, CPackProjectSession& session );
    virtual ~CPackTargetsForm() GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Build( GUI::CWidget* placeholder ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void Refresh( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool OnValueEdited( CPackValueTableModel& model, const CORE::CString& key, const CORE::CString& value, CORE::CString& message ) GUCEF_VIRTUAL_OVERRIDE;

    /** The values as they are shown */
    CPackValueTableModel* GetModel( void ) const;

    const CORE::CString& GetVariant( void ) const;
    void SelectVariant( const CORE::CString& variant );

    bool SetProfile( const CORE::CString& profileId );
    void CompareWith( const CORE::CString& profileId );

    /** A profile of the same device class and tier of a later year; empty when there is none */
    CORE::CString GetNewerProfile( void ) const;

    /** Removes every override, or that of the selected value */
    bool ResetOverrides( bool all );

    /** A variant with the profile; the target is made when it is not there */
    bool AddVariant( const CORE::CString& target, const CORE::CString& variant, const CORE::CString& profileId );
    bool RemoveVariant( void );

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    typedef CORE::CTEventHandlerFunctor< CPackTargetsForm > TEventCallback;

    CPackTargetsForm( const CPackTargetsForm& src );              /**< not implemented */
    CPackTargetsForm& operator=( const CPackTargetsForm& src );   /**< not implemented */

    const ASSETCONVERTER::CPackProjectVariant* FindVariant( CORE::CString& target ) const;
    bool SetVariantValue( const CORE::CDataNode& value, CORE::CString& message );
    void ShowValues( void );
    void OnButton( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnVariantClicked( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnChoiceChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );

    GUI::CGridView* m_grid;
    GUI::CListbox* m_variants;
    GUI::CCombobox* m_profileBox;
    GUI::CCombobox* m_compareBox;
    GUI::CCombobox* m_newProfileBox;
    GUI::CWidget* m_newTarget;
    GUI::CWidget* m_newVariant;
    GUI::CWidget* m_newer;
    GUI::CWidget* m_reset;
    GUI::CWidget* m_resetAll;
    GUI::CWidget* m_add;
    GUI::CWidget* m_remove;
    GUI::CWidget* m_note;
    CORE::CString m_variant;
    CORE::CString m_compareWith;
    CORE::CString::StringVector m_variantNames;
    CORE::CString::StringVector m_profileIds;
    bool m_isShowing;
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

#endif /* ASSETWORKBENCHLIB_CPACKTARGETSFORM_H ? */
