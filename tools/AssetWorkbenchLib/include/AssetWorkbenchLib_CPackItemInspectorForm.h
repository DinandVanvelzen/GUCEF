/*
 *  AssetWorkbenchLib: the item or the step that is selected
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

#ifndef ASSETWORKBENCHLIB_CPACKITEMINSPECTORFORM_H
#define ASSETWORKBENCHLIB_CPACKITEMINSPECTORFORM_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETWORKBENCHLIB_CPACKPAGEFORM_H
#include "AssetWorkbenchLib_CPackPageForm.h"
#define ASSETWORKBENCHLIB_CPACKPAGEFORM_H
#endif /* ASSETWORKBENCHLIB_CPACKPAGEFORM_H ? */

#ifndef ASSETWORKBENCHLIB_CSURFACETRANSFERREPORT_H
#include "AssetWorkbenchLib_CSurfaceTransferReport.h"
#define ASSETWORKBENCHLIB_CSURFACETRANSFERREPORT_H
#endif /* ASSETWORKBENCHLIB_CSURFACETRANSFERREPORT_H ? */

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
namespace ASSETCONVERTER { class CPackProjectItem; }
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CPackValueTableModel;
/*-------------------------------------------------------------------------*/

/**
 *  What the selected item is, where it goes in the pack and where it comes from, for the pack and the variant that are shown, and the
 *  settings that apply to it with the layer each comes from. While a step of the workflow is selected: what it does, its settings,
 *  its files, and why it is to run.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CPackItemInspectorForm : public CPackPageForm, public CIPackValueEditor
{
    public:

    CPackItemInspectorForm( GUI::CIGUIContext* context, CPackProjectSession& session );
    virtual ~CPackItemInspectorForm() GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Build( GUI::CWidget* placeholder ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void Refresh( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool OnValueEdited( CPackValueTableModel& model, const CORE::CString& key, const CORE::CString& value, CORE::CString& message ) GUCEF_VIRTUAL_OVERRIDE;

    /** The values as they are shown */
    CPackValueTableModel* GetModel( void ) const;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    typedef CORE::CTEventHandlerFunctor< CPackItemInspectorForm > TEventCallback;

    CPackItemInspectorForm( const CPackItemInspectorForm& src );              /**< not implemented */
    CPackItemInspectorForm& operator=( const CPackItemInspectorForm& src );   /**< not implemented */

    void AddItemRows( void );
    /** How many triangles stay of the model, what its textures become, and what the last conversion says about them */
    void AddBakeRows( const ASSETCONVERTER::CPackProjectItem& item, const CORE::CString& variant );
    /** The parts of the model whose importance the item sets */
    void AddPartRows( const ASSETCONVERTER::CPackProjectItem& item );
    void AddStepRows( const CORE::CString& stepId );

    GUI::CGridView* m_grid;
    GUI::CWidget* m_title;
    CPackValueTableModel* m_model;      /**< the grid has it */
    GUI::TTableViewModelPtr m_modelPtr;
    CSurfaceTransferReport m_transferReport;    /**< of the conversion that is shown last */
    CORE::CString m_transferKey;                /**< which conversion that is */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CPACKITEMINSPECTORFORM_H ? */
