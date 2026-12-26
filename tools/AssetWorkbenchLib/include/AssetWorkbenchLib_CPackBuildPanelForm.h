/*
 *  AssetWorkbenchLib: what a build would do, its problems and the build that runs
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

#ifndef ASSETWORKBENCHLIB_CPACKBUILDPANELFORM_H
#define ASSETWORKBENCHLIB_CPACKBUILDPANELFORM_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETWORKBENCHLIB_CPACKPAGEFORM_H
#include "AssetWorkbenchLib_CPackPageForm.h"
#define ASSETWORKBENCHLIB_CPACKPAGEFORM_H
#endif /* ASSETWORKBENCHLIB_CPACKPAGEFORM_H ? */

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
namespace GUI { class CGridView; class CCombobox; }
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CPackValueTableModel;
/*-------------------------------------------------------------------------*/

/**
 *  The panel below the items: the plan in a sentence, how much of it is to be built and how, the problems, each leading to its
 *  item, and the progress and the outcome of the build.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CPackBuildPanelForm : public CPackPageForm
{
    public:

    CPackBuildPanelForm( GUI::CIGUIContext* context, CPackProjectSession& session );
    virtual ~CPackBuildPanelForm() GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Build( GUI::CWidget* placeholder ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void Refresh( void ) GUCEF_VIRTUAL_OVERRIDE;

    enum EScope
    {
        SCOPE_ALL = 0   ,   /**< every pack for every variant */
        SCOPE_PACK      ,   /**< the shown pack for every variant */
        SCOPE_SHOWN     ,   /**< the shown pack and variant */
        SCOPE_COUNT
    };
    enum EKind
    {
        KIND_DEVELOPMENT = 0    ,
        KIND_RELEASE            ,
        KIND_LOCKED             ,   /**< only what the records have */
        KIND_COUNT
    };

    void SetScope( EScope scope );
    void SetKind( EKind kind );

    /** The packs and variants of the choice of what is built: the arguments of a publication */
    void GetScopeArguments( CORE::CDataNode& arguments ) const;

    /** The arguments of "packproject_build" for the choices */
    void GetBuildArguments( CORE::CDataNode& arguments ) const;

    /** "3 outputs. 188 steps to run: ..." */
    CORE::CString GetPlanText( void ) const;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    typedef CORE::CTEventHandlerFunctor< CPackBuildPanelForm > TEventCallback;

    CPackBuildPanelForm( const CPackBuildPanelForm& src );              /**< not implemented */
    CPackBuildPanelForm& operator=( const CPackBuildPanelForm& src );   /**< not implemented */

    void ShowProblems( void );
    CORE::CString GetBuildText( void ) const;
    void OnProblemSelected( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnChoiceChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );

    GUI::CWidget* m_plan;
    GUI::CWidget* m_progress;
    GUI::CCombobox* m_scopeBox;
    GUI::CCombobox* m_kindBox;
    GUI::CGridView* m_problems;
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

#endif /* ASSETWORKBENCHLIB_CPACKBUILDPANELFORM_H ? */
