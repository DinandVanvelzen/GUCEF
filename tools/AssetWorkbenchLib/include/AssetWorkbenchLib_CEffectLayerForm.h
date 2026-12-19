/*
 *  AssetWorkbenchLib: the layers of an effect definition (.gupvfx) as a form: a list of layers and the property inspector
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

#ifndef ASSETWORKBENCHLIB_CEFFECTLAYERFORM_H
#define ASSETWORKBENCHLIB_CEFFECTLAYERFORM_H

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

#ifndef ASSETWORKBENCHLIB_CISTAGEEFFECTPREVIEW_H
#include "AssetWorkbenchLib_CIStageEffectPreview.h"
#define ASSETWORKBENCHLIB_CISTAGEEFFECTPREVIEW_H
#endif /* ASSETWORKBENCHLIB_CISTAGEEFFECTPREVIEW_H ? */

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
 *  The editor of the effect that the effect preview has selected: a list of its layers (the first row is the effect itself),
 *  buttons to add a layer of a kind, remove, duplicate and move one, and the property inspector (GUI::CPropertyInspectorForm)
 *  with the fields of the effect (no layer selected) or of the selected layer: the members every layer has and the members of
 *  its kind only. Curves are text "t:v, t:v, ..." (at most 8 points), the colour is "r, g, b, a" with channels 0 to 1, the
 *  offset "x, y, z".
 *
 *  The form edits a copy of the definition. Every change is checked with CEffectDefinition::Validate(): a definition that is
 *  not valid is not applied (the problem is the status, the inspector shows the value it had), a valid one goes to the
 *  library of the preview with CIStageEffectPreview::ApplyDefinition() and plays again at once. The property paths are those of
 *  CPropertyInspectorForm: the effect fields are "@id", "@duration" ..., the layer fields "@name", "@size" ... and the fields
 *  of the kind of the layer "<kind>@<member>" ("beam@beamSegments").
 *
 *  The form follows the selected effect of the preview: Sync() takes it again when another definition is selected (an effect
 *  that was clicked, opened or read again), which drops the changes that were not saved. A new effect (New) has one particle
 *  layer and is not in a file until Save: the path field names the VFS path it is written to.
 *
 *  EffectListChangedEvent follows every change of the effects the library holds (a new effect, a saved one, an id that
 *  changed), for the list of the workspace.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CEffectLayerForm : public GUI::CFormEx
{
    public:

    static const CORE::CEvent EffectListChangedEvent;
    static void RegisterEvents( void );

    explicit CEffectLayerForm( CWorkbenchShell& shell );

    virtual ~CEffectLayerForm() GUCEF_VIRTUAL_OVERRIDE;

    /** Makes the form in the place of 'placeholder', which it fills */
    bool Build( GUI::CWidget* placeholder );

    /** Takes the selected effect of the preview again when it is not the one the form edits; true when it did */
    bool Sync( void );

    /** Takes the selected effect of the preview (or nothing) and drops the changes that were not saved */
    void TakeSelectedEffect( void );

    bool HasEffect( void ) const;

    /** The definition that is edited (what the preview plays, unless a change was refused) */
    const PLUGINGLUE::OGRE::CEffectDefinition& GetDefinition( void ) const;

    /** Whether the definition has changes that are not in its file */
    bool IsModified( void ) const;

    /** The rows: "(effect)" first, then "<name> (<kind>)" per layer */
    UInt32 GetLayerCount( void ) const;

    /** The layer the inspector shows; -1: the effect itself */
    Int32 GetSelectedLayer( void ) const;

    bool SelectLayer( Int32 index );

    /** Adds a layer of a kind (with the members its kind needs) below the selected one, and selects it; false with the reason */
    bool AddLayer( PLUGINGLUE::OGRE::TEffectLayerKind kind, CORE::CString& problem );

    bool RemoveLayer( UInt32 index, CORE::CString& problem );

    bool DuplicateLayer( UInt32 index, CORE::CString& problem );

    /** Moves a layer by one place, up (-1) or down (+1) */
    bool MoveLayer( UInt32 index, Int32 delta, CORE::CString& problem );

    /**
     *  Changes a field as an edit of the inspector does: "@size" of the selected layer, "@duration" of the effect when no layer
     *  is selected, "beam@beamJitter" for the member of a kind. False with the reason, the definition unchanged, for a value that
     *  is not valid or a path that is not a field of what is selected
     */
    bool ApplyProperty( const CORE::CString& path, const CORE::CString& value, CORE::CString& problem );

    /** A new effect with one particle layer, selected and playing; its id is "new_effect" (a number is added while that id is taken) */
    bool NewEffect( CORE::CString& problem );

    /** Writes the definition to the VFS path (CIStageEffectPreview::SaveDefinition()), also the path of the next Save; false with the reason */
    bool Save( const CORE::CString& vfsPath, CORE::CString& problem );

    /** The VFS path of the path field: where Save writes */
    CORE::CString GetPath( void ) const;
    void SetPath( const CORE::CString& vfsPath );

    CORE::CString GetStatus( void ) const;

    /** Presses a button as a click does: "Add", "Remove", "Duplicate", "Up", "Down", "New", "Save" or "SaveAs" (tests, scripts) */
    bool Press( const CORE::CString& button );

    GUI::CPropertyInspectorForm* GetInspector( void ) const;

    /** The kinds the Add button offers are those of PLUGINGLUE::OGRE::CEffectDefinition::LayerKindToString(); selects one of them */
    bool SelectKind( PLUGINGLUE::OGRE::TEffectLayerKind kind );

    /** "t:v, t:v" of a curve ("" for an empty one) */
    static CORE::CString FormatCurve( const PLUGINGLUE::OGRE::TEffectCurve& curve );

    /** Reads "t:v, t:v"; false with the reason (a point that is not a pair of numbers, more points than the curve holds) */
    static bool ParseCurve( const CORE::CString& text, PLUGINGLUE::OGRE::TEffectCurve& curve, CORE::CString& problem );

    /** "r, g, b, a" */
    static CORE::CString FormatColour( const MATH::TFloat32LinearColour& colour );

    /** "x, y, z" */
    static CORE::CString FormatVector( const MATH::TFloat32Vector3D& vector );

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    protected:

    virtual void OnPostLayoutLoad( void ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    typedef CORE::CTEventHandlerFunctor< CEffectLayerForm > TEventCallback;

    void OnButtonActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnLayerSelected( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnPropertyChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );

    /** Checks the edited definition, and plays it: false (and the definition as it was) when it is not valid */
    bool Commit( const PLUGINGLUE::OGRE::CEffectDefinition& edited, CORE::CString& problem );
    void ShowLayers( void );
    void ShowProperties( void );
    void ShowHeader( void );
    void SetStatus( const CORE::CString& status );
    void SuggestPath( void );

    CEffectLayerForm( const CEffectLayerForm& src );
    CEffectLayerForm& operator=( const CEffectLayerForm& src );

    private:

    CWorkbenchShell& m_shell;
    CIStageEffectPreview& m_preview;
    GUI::CPropertyInspectorForm* m_inspector;
    PLUGINGLUE::OGRE::CEffectDefinition m_edit;
    PLUGINGLUE::OGRE::TEffectDefinitionPtr m_basis;     /**< what the preview had when the form last took or applied it */
    Int32 m_selected;
    bool m_hasEffect;
    bool m_modified;
    bool m_updating;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CEFFECTLAYERFORM_H ? */
