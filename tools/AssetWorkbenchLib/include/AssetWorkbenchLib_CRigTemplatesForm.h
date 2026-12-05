/*
 *  AssetWorkbenchLib: the rig templates and clip candidates of the clip harvest, as a form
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

#ifndef ASSETWORKBENCHLIB_CRIGTEMPLATESFORM_H
#define ASSETWORKBENCHLIB_CRIGTEMPLATESFORM_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GUI_CFORMEX_H
#include "gucefGUI_CFormEx.h"
#define GUCEF_GUI_CFORMEX_H
#endif /* GUCEF_GUI_CFORMEX_H ? */

#ifndef ASSETWORKBENCHLIB_CRIGTEMPLATEHARVEST_H
#include "AssetWorkbenchLib_CRigTemplateHarvest.h"
#define ASSETWORKBENCHLIB_CRIGTEMPLATEHARVEST_H
#endif /* ASSETWORKBENCHLIB_CRIGTEMPLATEHARVEST_H ? */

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
 *  The templates and candidates view of the clip harvest in the clip library side of the Animator mode: the rig templates
 *  (profile, models, candidates, accepted), the candidates of the selected template (clip, length, state, tag), the sources of
 *  the selected candidate with their licences, the tags to give, and the actions Preview (on the representative model),
 *  Accept, Reject, Tag, Reset and Refresh. The form shows what a CRigTemplateHarvest holds (Show()) and tells what the user
 *  chose through events; it decides nothing itself.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CRigTemplatesForm : public GUI::CFormEx
{
    public:

    static const CORE::CEvent TemplateSelectedEvent;    /**< TCloneableString: the index of the template */
    static const CORE::CEvent CandidateSelectedEvent;   /**< TCloneableString: the index of the candidate */
    static const CORE::CEvent ActionRequestedEvent;     /**< TCloneableString: refresh, preview, accept, reject, tag, reset */

    static void RegisterEvents( void );

    CRigTemplatesForm( void );
    explicit CRigTemplatesForm( GUI::CIGUIContext* context );
    virtual ~CRigTemplatesForm() GUCEF_VIRTUAL_OVERRIDE;

    /** Makes the form in the place of 'placeholder', which it fills */
    bool Build( GUI::CWidget* placeholder );

    /** Shows the lists, the selection and the status of the harvest */
    void Show( const CRigTemplateHarvest& harvest );

    /** The tag paths in the field of the tags, separated by commas */
    CORE::CString::StringVector GetTags( void ) const;
    void SetTagsText( const CORE::CString& text );

    void SetStatus( const CORE::CString& status );
    CORE::CString GetStatus( void ) const;

    /** Presses a button as a click does: "Refresh", "Preview", "Accept", "Reject", "Tag" or "Reset" (tests, scripts) */
    bool Press( const CORE::CString& button );

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    protected:

    virtual void OnPostLayoutLoad( void ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    typedef CORE::CTEventHandlerFunctor< CRigTemplatesForm > TEventCallback;

    void OnButtonActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnTemplateSelected( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnCandidateSelected( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );

    CRigTemplatesForm( const CRigTemplatesForm& src );              /**< not implemented */
    CRigTemplatesForm& operator=( const CRigTemplatesForm& src );   /**< not implemented */

    bool m_showing;
    CORE::CString m_shownCandidate;     /**< the id of the candidate whose tags the field shows */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CRIGTEMPLATESFORM_H ? */
