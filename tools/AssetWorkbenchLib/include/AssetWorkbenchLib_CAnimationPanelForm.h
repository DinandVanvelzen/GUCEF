/*
 *  AssetWorkbenchLib: the animation panel: what plays, its parameters, root motion and layer clip, as a form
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

#ifndef ASSETWORKBENCHLIB_CANIMATIONPANELFORM_H
#define ASSETWORKBENCHLIB_CANIMATIONPANELFORM_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GUI_CFORMEX_H
#include "gucefGUI_CFormEx.h"
#define GUCEF_GUI_CFORMEX_H
#endif /* GUCEF_GUI_CFORMEX_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONPARAMETERBLOCK_H
#include "gucefANIMATION_CAnimationParameterBlock.h"
#define GUCEF_ANIMATION_CANIMATIONPARAMETERBLOCK_H
#endif /* GUCEF_ANIMATION_CANIMATIONPARAMETERBLOCK_H ? */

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
 *  The animation panel of the 3D view: the name and description of what plays, a
 *  row per parameter of an animation graph made from its description (a slider for a number with a range, a field for one
 *  without, a check box for a bool, a button for a trigger, a field "x y z" for a vector), the root motion mode (in place,
 *  extract, apply), the clip of the layers of a graph, what happened (events, root motion) and the buttons Map rig...,
 *  Clip library... and Morph weights.... It knows nothing of the animator: the events say what the user did, the setters raise none.
 *  The rows follow the line height of the font.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CAnimationPanelForm : public GUI::CFormEx
{
    public:

    static const CORE::CEvent ParameterChangedEvent;    /**< TCloneableString "name=value" */
    static const CORE::CEvent TriggerPressedEvent;      /**< TCloneableString with the name of the trigger */
    static const CORE::CEvent RootMotionChangedEvent;   /**< TCloneableInt32 with the mode (ANIMATION::TRootMotionMode) */
    static const CORE::CEvent LayerClipChangedEvent;    /**< TCloneableString with the motion, empty for the clips of the graph */
    static const CORE::CEvent ActionRequestedEvent;     /**< TCloneableString: "map", "library" or "morph" */
    static void RegisterEvents( void );

    CAnimationPanelForm( void );
    explicit CAnimationPanelForm( GUI::CIGUIContext* context );
    virtual ~CAnimationPanelForm() GUCEF_VIRTUAL_OVERRIDE;

    /** Makes the form in the place of 'placeholder', which it fills */
    bool Build( GUI::CWidget* placeholder );

    /** What plays: its name and what it does */
    void SetSource( const CORE::CString& title, const CORE::CString& description );

    /** The rows of the parameters, made again; NULL for none (a clip). The values are shown as they are in the block */
    void SetParameters( const ANIMATION::CAnimationParameterBlock* parameters );

    /** Shows the values of the block in the rows made for it, without events */
    void ShowValues( const ANIMATION::CAnimationParameterBlock& parameters );

    void SetRootMotionMode( Int32 mode );

    /** The choices of the layer clip ("" first: the clips of the graph) and the one chosen; disabled without a layer clip */
    void SetLayerClips( const CORE::CString::StringVector& motions, const CORE::CString& current, bool enabled );

    /** Whether the Morph weights... button can be pressed: the model has morph targets */
    void SetMorphWeightsAvailable( bool available );

    void SetStatus( const CORE::CString& status );
    CORE::CString GetStatus( void ) const;

    /** The number of parameter rows */
    UInt32 GetParameterRowCount( void ) const;

    /** Changes a parameter as the user does, with its event: a number, on/off, "x y z"; a trigger is pressed. False for an unknown name */
    bool SetParameterValue( const CORE::CString& name, const CORE::CString& value );

    /** Presses a button as a click does: "MapRig", "Library" or "MorphWeights" (tests, scripts) */
    bool Press( const CORE::CString& button );

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    protected:

    virtual void OnPostLayoutLoad( void ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    typedef CORE::CTEventHandlerFunctor< CAnimationPanelForm > TEventCallback;

    class SRow
    {
        public:

        CORE::CString name;
        ANIMATION::TAnimationParameterType type;
        GUI::CWidget* panel;
        GUI::CWidget* label;
        GUI::CWidget* value;            /**< slider, field, check box or button */
        bool slider;
        Float32 minimum;
        Float32 maximum;
        SRow( void );
    };
    typedef GUCEF::vector< SRow > TRowVector;

    void OnRowValueChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnRowActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnChoiceChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnButtonActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );

    void ClearRows( void );
    Int32 GetRowHeight( void );
    CORE::CString RowText( const SRow& row, const CORE::CString& value ) const;
    void NotifyParameter( const SRow& row, const CORE::CString& value );

    CAnimationPanelForm( const CAnimationPanelForm& src );
    CAnimationPanelForm& operator=( const CAnimationPanelForm& src );

    private:

    TRowVector m_rows;
    CORE::CString::StringVector m_layerClips;
    UInt32 m_generation;
    bool m_showing;     /**< the widgets are being set: their events are not choices of the user */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CANIMATIONPANELFORM_H ? */
