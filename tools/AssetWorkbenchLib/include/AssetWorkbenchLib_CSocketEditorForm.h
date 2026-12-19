/*
 *  AssetWorkbenchLib: the sockets of a model (.sockets.json) as a form, with gizmos on the stage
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

#ifndef ASSETWORKBENCHLIB_CSOCKETEDITORFORM_H
#define ASSETWORKBENCHLIB_CSOCKETEDITORFORM_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#include "gucefCORE_CTEventHandlerFunctor.h"
#define GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#endif /* GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H ? */

#ifndef GUCEF_GUI_CFORMEX_H
#include "gucefGUI_CFormEx.h"
#define GUCEF_GUI_CFORMEX_H
#endif /* GUCEF_GUI_CFORMEX_H ? */

#ifndef GUCEF_GUI_CPROPERTYINSPECTORFORM_H
#include "gucefGUI_CPropertyInspectorForm.h"
#define GUCEF_GUI_CPROPERTYINSPECTORFORM_H
#endif /* GUCEF_GUI_CPROPERTYINSPECTORFORM_H ? */

#ifndef GUCEF_ANIMATION_CSOCKETSET_H
#include "gucefANIMATION_CSocketSet.h"
#define GUCEF_ANIMATION_CSOCKETSET_H
#endif /* GUCEF_ANIMATION_CSOCKETSET_H ? */

#ifndef GUCEF_GEOMETRY_CDEBUGDRAWLIST_H
#include "gucefGEOMETRY_CDebugDrawList.h"
#define GUCEF_GEOMETRY_CDEBUGDRAWLIST_H
#endif /* GUCEF_GEOMETRY_CDEBUGDRAWLIST_H ? */

#ifndef ASSETWORKBENCHLIB_CSTAGEDEBUGOVERLAYHOLDER_H
#include "AssetWorkbenchLib_CStageDebugOverlayHolder.h"
#define ASSETWORKBENCHLIB_CSTAGEDEBUGOVERLAYHOLDER_H
#endif /* ASSETWORKBENCHLIB_CSTAGEDEBUGOVERLAYHOLDER_H ? */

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

class CWorkbenchShell;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The editor of the sockets of the model that is shown: a list of the sockets of the socket set the model animator uses
 *  and the property inspector with the fields of the selected one: name, bone (a list of the bones of the skeleton) or role
 *  (a list of the roles of the rig profile of the set; a socket has at most one of the two, none: the model origin), the
 *  offset position (x, y, z) and rotation (euler angles in degrees, extrinsic X then Y then Z), and scaleByBounds. The property
 *  paths are "@name", "@bone", "@role", "@position", "@rotation" and "@scaleByBounds".
 *
 *  The set that is edited goes to the animator at once (CModelAnimator::SetSocketSet()), so the effects of the preview that
 *  attach to a socket follow the edit. Edits that make the set not valid (a name twice) are refused. The sockets that cannot
 *  be bound to the skeleton (a role the rig mapping does not give a bone, a bone the skeleton lacks) are named in GetProblems().
 *  Gizmos mark the sockets in the 3D view: three axes and a ball at the world transform of each, the selected one with a larger
 *  yellow ball; they follow the pose of the model.
 *
 *  Sync() reads "<model path without extension>.sockets.json" next to the model that is shown when it exists, and the humanoid
 *  defaults when not (the animator does not load it itself), each time another model is shown. Save() writes that file.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CSocketEditorForm : public GUI::CFormEx
{
    public:

    /** The text of the bone and role lists that stands for "none" */
    static const char* const NoneText;

    explicit CSocketEditorForm( CWorkbenchShell& shell );

    virtual ~CSocketEditorForm() GUCEF_VIRTUAL_OVERRIDE;

    /** Makes the form in the place of 'placeholder', which it fills */
    bool Build( GUI::CWidget* placeholder );

    /** Reads the sockets of the model again when another model is shown than the one the form has the sockets of; true when it did */
    bool Sync( void );

    /** Every pulse: draws the gizmos when they changed, and shows the sockets that cannot be bound */
    void Update( void );

    /** Shows or hides the gizmos in the 3D view (hidden while the mode is not shown); hiding frees the engine objects */
    void SetGizmosVisible( bool visible );

    bool AreGizmosVisible( void ) const;

    /** What the gizmos draw now */
    const GEOMETRY::CDebugDrawList& GetGizmoList( void ) const;

    /** Reads "<model>.sockets.json" of the model that is shown, the humanoid defaults when there is none; false without a model */
    bool LoadForShownModel( void );

    /** Where Save writes: the model path without its extension, then ".sockets.json"; empty without a model */
    CORE::CString GetSocketsPath( void ) const;

    const ANIMATION::CSocketSet& GetSocketSet( void ) const;

    bool IsModified( void ) const;

    UInt32 GetSocketCount( void ) const;

    /** The socket the inspector shows, -1 for none */
    Int32 GetSelected( void ) const;

    bool SelectSocket( Int32 index );

    /** Adds a socket on a bone (empty: on the model origin) and selects it; false with the reason (a name that is taken, a bone the skeleton lacks) */
    bool AddSocket( const CORE::CString& name, const CORE::CString& bone, CORE::CString& problem );

    bool RemoveSocket( UInt32 index, CORE::CString& problem );

    /** Changes a field as an edit of the inspector does; false with the reason, the set unchanged */
    bool ApplyProperty( const CORE::CString& path, const CORE::CString& value, CORE::CString& problem );

    /** Replaces the sockets with the built-in humanoid ones */
    bool UseHumanoidDefaults( void );

    /** Writes the sockets next to the model; false with the reason */
    bool Save( CORE::CString& problem );

    /** The sockets that cannot be bound to the skeleton, one text; empty when all are */
    CORE::CString GetProblems( void ) const;

    CORE::CString GetStatus( void ) const;

    /** Presses a button as a click does: "Add", "Remove", "Humanoid" or "Save" (tests, scripts) */
    bool Press( const CORE::CString& button );

    GUI::CPropertyInspectorForm* GetInspector( void ) const;

    /** The rotation of euler angles in degrees (extrinsic X, then Y, then Z) */
    static MATH::TFloat32Quaternion EulerDegreesToQuaternion( Float32 x, Float32 y, Float32 z );

    /** The euler angles in degrees of a rotation, as EulerDegreesToQuaternion() takes them */
    static void QuaternionToEulerDegrees( const MATH::TFloat32Quaternion& rotation, Float32& x, Float32& y, Float32& z );

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    protected:

    virtual void OnPostLayoutLoad( void ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    typedef CORE::CTEventHandlerFunctor< CSocketEditorForm > TEventCallback;

    void OnButtonActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnSocketSelected( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnPropertyChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );

    /** Checks the edited set and gives it to the animator: false (the set as it was) when it is not valid */
    bool Commit( const ANIMATION::CSocketSet& edited, CORE::CString& problem );
    void Resolve( void );
    void ShowSockets( void );
    void ShowProperties( void );
    void ShowHeader( void );
    void SetStatus( const CORE::CString& status );
    void DrawGizmos( void );
    void ReleaseGizmos( void );
    CORE::CString::StringVector GetBoneNames( void ) const;
    CORE::CString::StringVector GetRoleNames( void ) const;

    CSocketEditorForm( const CSocketEditorForm& src );
    CSocketEditorForm& operator=( const CSocketEditorForm& src );

    private:

    CWorkbenchShell& m_shell;
    GUI::CPropertyInspectorForm* m_inspector;
    ANIMATION::CSocketSet m_set;
    CORE::CString m_modelPath;                  /**< the model the set was read for */
    UInt32 m_modelLoadSerial;                   /**< the load serial of the model view then */
    CORE::CString m_problems;
    GEOMETRY::CDebugDrawList m_list;
    CStageDebugOverlayHolder m_overlay;         /**< draws the gizmos in the world of the stage */
    GUCEF::vector< Float32 > m_signature;       /**< what the gizmos drew last */
    Int32 m_selected;
    bool m_modified;
    bool m_updating;
    bool m_gizmos;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CSOCKETEDITORFORM_H ? */
