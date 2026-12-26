/*
 *  AssetWorkbenchLib: the rig mapping of a skeleton: the roles of its bones with their confidence, as a form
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

#ifndef ASSETWORKBENCHLIB_CRIGMAPPINGFORM_H
#define ASSETWORKBENCHLIB_CRIGMAPPINGFORM_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GUI_CFORMEX_H
#include "gucefGUI_CFormEx.h"
#define GUCEF_GUI_CFORMEX_H
#endif /* GUCEF_GUI_CFORMEX_H ? */

#ifndef GUCEF_ANIMATION_CRIGMAPPINGPROPOSAL_H
#include "gucefANIMATION_CRigMappingProposal.h"
#define GUCEF_ANIMATION_CRIGMAPPINGPROPOSAL_H
#endif /* GUCEF_ANIMATION_CRIGMAPPINGPROPOSAL_H ? */

#ifndef GUCEF_ANIMATION_CSKELETONDEFINITION_H
#include "gucefANIMATION_CSkeletonDefinition.h"
#define GUCEF_ANIMATION_CSKELETONDEFINITION_H
#endif /* GUCEF_ANIMATION_CSKELETONDEFINITION_H ? */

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
 *  The mapping form: the roles of the rig profiles the mapping
 *  binds, one row each with its bone (a chain: its first and last bone and their number), the confidence the auto mapper gave it
 *  and why, the required roles that have no bone. The user selects a role and gives it a bone (a chain role: its last bone; the
 *  chain runs from its first bone down to it), clears it, or adds the binding of another profile (a serpent tail on a
 *  humanoid). Save asks to write the mapping as <stem>.rigmap.json, where the converter reads it.
 *  The rows are grouped by profile: a header row per binding (the profile, partial, where it attaches), then its roles without
 *  the profile prefix; a header row has no role (Set and Clear ask for a role).
 *  MappingChangedEvent follows every edit (GetMapping()); SaveRequestedEvent, RevertRequestedEvent and CloseRequestedEvent the
 *  buttons. The setters raise no event.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CRigMappingForm : public GUI::CFormEx
{
    public:

    static const CORE::CEvent MappingChangedEvent;
    static const CORE::CEvent SaveRequestedEvent;
    static const CORE::CEvent RevertRequestedEvent;
    static const CORE::CEvent CloseRequestedEvent;
    static void RegisterEvents( void );

    CRigMappingForm( void );
    explicit CRigMappingForm( GUI::CIGUIContext* context );
    virtual ~CRigMappingForm() GUCEF_VIRTUAL_OVERRIDE;

    /** Makes the form in the place of 'placeholder', which it fills */
    bool Build( GUI::CWidget* placeholder );

    /** What the form shows: the skeleton, what the auto mapper proposed (the confidences) and the mapping to edit */
    void SetData( const ANIMATION::CSkeletonDefinition& skeleton, const ANIMATION::CRigMappingProposal& proposal, const ANIMATION::CRigMapping& mapping );

    const ANIMATION::CRigMapping& GetMapping( void ) const;

    /** Where Save writes, for the user */
    void SetDocument( const CORE::CString& location );

    void SetStatus( const CORE::CString& status );
    CORE::CString GetStatus( void ) const;

    /**
     *  Gives a role a bone as the user does, with MappingChangedEvent: "profile.Role" or "Role" (the first binding of a profile that
     *  has it); for a chain role the bone is its last bone, or "first..last". An empty bone clears the role. False with the reason
     */
    bool SetRoleBone( const CORE::CString& role, const CORE::CString& bone, CORE::CString& problem );

    /** Adds the binding of a profile, below a role of an earlier binding (may be empty); with MappingChangedEvent */
    bool AddProfile( const CORE::CString& profileId, const CORE::CString& attach, CORE::CString& problem );

    /** The rows: "profile.Role\tbones\tconfidence\treasons" */
    void GetRows( CORE::CString::StringVector& rows ) const;

    /** Selects the row of a role ("profile.Role"); false when there is none */
    bool SelectRole( const CORE::CString& role );

    /** Presses a button as a click does: "Set", "Clear", "AddProfile", "Save", "Revert" or "Close" (tests, scripts) */
    bool Press( const CORE::CString& button );

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    protected:

    virtual void OnPostLayoutLoad( void ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    typedef CORE::CTEventHandlerFunctor< CRigMappingForm > TEventCallback;

    class SRow
    {
        public:

        CORE::CString profileId;
        CORE::CString role;
        bool chain;
        bool required;
    
        SRow( void ) : profileId(), role(), chain( false ), required( false ) {}
    };
    typedef GUCEF::vector< SRow > TRowVector;

    void OnButtonActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnRowSelected( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );

    void ShowRows( void );
    void ShowSelectedBone( void );
    CORE::CString DescribeBones( const SRow& row ) const;
    bool FindRow( const CORE::CString& role, Int32& index ) const;
    bool ChainTo( const CORE::CString& first, const CORE::CString& last, CORE::CString::StringVector& chain ) const;

    CRigMappingForm( const CRigMappingForm& src );
    CRigMappingForm& operator=( const CRigMappingForm& src );

    private:

    ANIMATION::CSkeletonDefinition m_skeleton;
    ANIMATION::CRigMappingProposal m_proposal;
    ANIMATION::CRigMapping m_mapping;
    TRowVector m_rows;
    Int32 m_selected;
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

#endif /* ASSETWORKBENCHLIB_CRIGMAPPINGFORM_H ? */
