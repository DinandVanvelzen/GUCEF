/*
 *  gucefGUI: GUCEF module providing a uniform interface towards GUI backends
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
#ifndef GUCEF_GUI_CLIGHTRIGFORM_H
#define GUCEF_GUI_CLIGHTRIGFORM_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#include "gucefCORE_CTEventHandlerFunctor.h"
#define GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#endif /* GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_GUI_CFORMEX_H
#include "gucefGUI_CFormEx.h"
#define GUCEF_GUI_CFORMEX_H
#endif /* GUCEF_GUI_CFORMEX_H ? */

#ifndef GUCEF_GUI_CCOLOURFIELDFORM_H
#include "gucefGUI_CColourFieldForm.h"
#define GUCEF_GUI_CCOLOURFIELDFORM_H
#endif /* GUCEF_GUI_CCOLOURFIELDFORM_H ? */

#ifndef GUCEF_GUI_CPROPERTYINSPECTORFORM_H
#include "gucefGUI_CPropertyInspectorForm.h"
#define GUCEF_GUI_CPROPERTYINSPECTORFORM_H
#endif /* GUCEF_GUI_CPROPERTYINSPECTORFORM_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUI {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  An editor of a light rig: the rig picker with buttons for the rigs (Save as..., Rename, Delete, Reset to built-in), the
 *  ambient colour and the shadows of the rig, the list of its lights with Add, Duplicate and Remove, and the values of the
 *  selected light in a CPropertyInspectorForm. A light of the list is switched on and off with the box in front of it (a
 *  click on the box, or Space). The form takes the place of a widget of another form (Build( placeholder ) fills that
 *  widget) and scrolls when that is not high enough.
 *
 *  Data, the "LightRig" schema. The form edits a CORE::CDataNode and knows nothing of the application:
 *
 *      LightRig    name, ambient ("r,g,b" with channels of 0 to 1; "#rrggbb" is read too), shadows, shadowMapSize
 *                  (1024, 2048 or 4096)
 *          Lights
 *              Light   name, type ("directional", "point", "spot"), space ("camera", "world"), enabled,
 *                      azimuthDegrees (-180 to 180), elevationDegrees (-90 to 90), distance (0.1 to 100), colour (as
 *                      ambient), intensity (0 to 10), specularFactor (0 to 2), range (0 to 1000), spotInnerDegrees and
 *                      spotOuterDegrees (1 to 179, the inner at most the outer), castShadows
 *
 *  "Light" nodes directly below the rig are read too; the form writes the list. Values may be attributes or child nodes.
 *  What is not there gets its default and a value out of range is put into it; what the schema does not name stays as it
 *  is, and a value the user does not change keeps its text, so that no precision is lost. The names are the public
 *  constants of the form.
 *
 *  The application owns the rigs: the form never writes settings. It gives the names (SetRigNames()), shows one
 *  (SetRig(), which notifies nothing) and is told what the user wants. The data of every event is the name of the rig
 *  (CORE::TCloneableString): RigEditedEvent for every change of the rig (live; GetRig() gives the rig),
 *  RigSelectedEvent when another rig is picked (the name of that one; the application calls SetRig()),
 *  RigSaveRequestedEvent, RigRenameRequestedEvent, RigDeleteRequestedEvent and RigResetRequestedEvent.
 */
class GUCEF_GUI_PUBLIC_CPP CLightRigForm : public CFormEx
{
    public:

    static const CORE::CEvent RigEditedEvent;
    static const CORE::CEvent RigSelectedEvent;
    static const CORE::CEvent RigSaveRequestedEvent;
    static const CORE::CEvent RigRenameRequestedEvent;
    static const CORE::CEvent RigDeleteRequestedEvent;
    static const CORE::CEvent RigResetRequestedEvent;

    static void RegisterEvents( void );

    /*
     *  The names of the schema
     */

    static const CString RigNodeName;                   /**< "LightRig" */
    static const CString LightListNodeName;             /**< "Lights" */
    static const CString LightNodeName;                 /**< "Light" */
    static const CString NameAttribute;                 /**< "name", of a rig and of a light */
    static const CString AmbientAttribute;              /**< "ambient" */
    static const CString ShadowsAttribute;              /**< "shadows" */
    static const CString ShadowMapSizeAttribute;        /**< "shadowMapSize" */
    static const CString TypeAttribute;                 /**< "type" */
    static const CString SpaceAttribute;                /**< "space" */
    static const CString EnabledAttribute;              /**< "enabled" */
    static const CString AzimuthAttribute;              /**< "azimuthDegrees" */
    static const CString ElevationAttribute;            /**< "elevationDegrees" */
    static const CString DistanceAttribute;             /**< "distance" */
    static const CString ColourAttribute;               /**< "colour" */
    static const CString IntensityAttribute;            /**< "intensity" */
    static const CString SpecularFactorAttribute;       /**< "specularFactor" */
    static const CString RangeAttribute;                /**< "range" */
    static const CString SpotInnerAttribute;            /**< "spotInnerDegrees" */
    static const CString SpotOuterAttribute;            /**< "spotOuterDegrees" */
    static const CString CastShadowsAttribute;          /**< "castShadows" */
    static const CString TypeDirectional;               /**< "directional" */
    static const CString TypePoint;                     /**< "point" */
    static const CString TypeSpot;                      /**< "spot" */
    static const CString SpaceCamera;                   /**< "camera" */
    static const CString SpaceWorld;                    /**< "world" */

    CLightRigForm( void );

    explicit CLightRigForm( CIGUIContext* context );

    virtual ~CLightRigForm();

    /** Makes the form in the place of 'placeholder', which it fills */
    bool Build( CWidget* placeholder );

    /*
     *  The rig
     */

    /** Shows a copy of the rig node, or of the one 'rig' holds; no events. False without a rig node: the form keeps its rig */
    bool SetRig( const CORE::CDataNode& rig );

    /** Writes the rig as it is now into 'rig', which gets the name "LightRig" */
    bool GetRig( CORE::CDataNode& rig ) const;

    CString GetRigName( void ) const;

    /** The ambient colour or another value of the rig as it is in the data */
    CString GetRigValue( const CString& attribute ) const;

    /** The rigs the picker offers */
    void SetRigNames( const CString::StringVector& names );

    CString::StringVector GetRigNames( void ) const;

    /** Whether the rig shown has a built-in original: Reset to built-in is offered for it */
    void SetRigHasBuiltInOrigin( bool hasBuiltInOrigin );

    bool HasRigBuiltInOrigin( void ) const;

    /*
     *  The lights
     */

    /** The most lights a rig takes through this form, 0 (the default) for no limit */
    void SetMaxLights( UInt32 maxLights );

    UInt32 GetMaxLights( void ) const;

    UInt32 GetLightCount( void ) const;

    /** The light whose values are shown, -1 for none */
    Int32 GetSelectedLight( void ) const;

    bool SelectLight( Int32 index );

    /** Adds a light with the default values, as the Add button does; false at the limit */
    bool AddLight( void );

    /** Adds a copy of the selected light after it; false without a selection or at the limit */
    bool DuplicateLight( void );

    /** Removes the selected light; false without a selection */
    bool RemoveLight( void );

    bool CanAddLight( void ) const;

    /** Switches a light on or off, as its box in the list does */
    bool SetLightEnabled( UInt32 index, bool enabled );

    bool IsLightEnabled( UInt32 index ) const;

    /** A value of a light as it is in the data, empty when there is none */
    CString GetLightValue( UInt32 index, const CString& attribute ) const;

    /**
     *  Changes a value of the selected light as an edit in the inspector does, so colours as "r,g,b" with channels of 0 to
     *  255 or "#rrggbb". False with the reason in 'problem' (may be NULL) for a value that does not fit
     */
    bool SetLightValue( const CString& attribute, const CString& text, CString* problem = GUCEF_NULL );

    /*
     *  The parts
     */

    /** The field of the ambient colour; NULL before the form is built */
    CColourFieldForm* GetAmbientField( void );

    /** The values of the selected light; NULL before the form is built */
    CPropertyInspectorForm* GetInspector( void );

    virtual const CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    protected:

    virtual void OnPreLayoutLoad( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void OnPostLayoutLoad( void ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    typedef CORE::CTEventHandlerFunctor< CLightRigForm > TEventCallback;
    typedef GUCEF::vector< CORE::CDataNode > TNodeVector;

    void OnRigPicked( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnRigButtonActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnLightButtonActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnShadowsChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnShadowMapSizeChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnAmbientChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnLightPicked( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnLightClicked( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnLightKeyDown( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnLightPropertyChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnFrameStarted( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );

    static void MakeDefaultLight( CORE::CDataNode& light );
    static void NormalizeLight( CORE::CDataNode& light );
    CString MakeLightName( const CString& base ) const;

    void ShowRig( void );
    void ShowRigPicker( void );
    void ShowRigButtons( void );
    void ShowLightList( void );
    void ShowLightButtons( void );
    void ShowLight( void );
    void UpdateMetrics( void );
    void UpdateValueColumns( void );
    void NotifyRig( const CORE::CEvent& eventId, const CString& rigName );
    void NotifyRigEdited( void );

    CLightRigForm( const CLightRigForm& src );
    CLightRigForm& operator=( const CLightRigForm& src );

    private:

    CORE::CDataNode m_rig;                      /**< the rig without its lights */
    TNodeVector m_lights;
    CString::StringVector m_rigNames;
    CColourFieldForm* m_ambientField;           /**< made when the layout is loaded, as is the inspector */
    CPropertyInspectorForm* m_inspector;
    UInt32 m_maxLights;
    Int32 m_selectedLight;
    Int32 m_fontLineHeight;
    bool m_hasBuiltInOrigin;
    bool m_inspectorStale;                      /**< the values or their ranges have to be given to the inspector again */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUI_CLIGHTRIGFORM_H ? */
