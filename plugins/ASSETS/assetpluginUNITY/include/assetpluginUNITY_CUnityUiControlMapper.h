/*
 *  assetpluginUNITY: the controls of the UI as widgets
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

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYUICONTROLMAPPER_H
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYUICONTROLMAPPER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYUICOMPONENT_H
#include "assetpluginUNITY_CUnityUiComponent.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYUICOMPONENT_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYUICOMPONENT_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYUINODEINFO_H
#include "assetpluginUNITY_CUnityUiNodeInfo.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYUINODEINFO_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYUINODEINFO_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYUIBUILDCONTEXT_H
#include "assetpluginUNITY_CUnityUiBuildContext.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYUIBUILDCONTEXT_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYUIBUILDCONTEXT_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_MACROS_H
#include "assetpluginUNITY_macros.h"
#define GUCEF_ASSETPLUGIN_UNITY_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNITY {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The controls of the UI (Button, Toggle, Slider, Scrollbar, InputField, TMP_InputField, Dropdown, TMP_Dropdown, ScrollRect) as
 *  widgets of the layout: Button, Checkbox, Slider, Scrollbar, Editbox, SecretInput, Textbox, Combobox and ScrollPanel with the value,
 *  the look of their parts and their events. The parts of a control (the fill and handle of a slider, the text and placeholder of an
 *  input field, the template of a drop down, the scroll bars of a scroll view) are nodes of the scene that the widget draws itself:
 *  they are consumed, their look is taken over as far as the widget has properties for it, and what it has none for is kept as facts
 *  and reported.
 */
class GUCEF_ASSETPLUGIN_UNITY_EXPORT_CPP CUnityUiControlMapper
{
    public:

    /**
     *  The type of the widget a node with a control is: "Button", "Checkbox", "Slider", "Scrollbar", "Editbox", "SecretInput", "Textbox"
     *  or "Combobox"; NULL for a node with no control (a ScrollRect is not one: see ApplyScrollRect()).
     */
    static const char* GetWidgetType( CUnityUiBuildContext& context, UInt32 node );

    /** Sets the properties of the control of the node on the widget of the type GetWidgetType() gave, takes the events and consumes the parts */
    static void Apply( CUnityUiBuildContext& context, UInt32 node, const char* widgetType, CORE::CDataNode& widget );

    /** The node of the viewport of the ScrollRect of the node: the node itself when the ScrollRect names none */
    static UInt32 GetViewport( CUnityUiBuildContext& context, UInt32 node, const CUnityUiComponent& scrollRect );

    /**
     *  Sets the properties of the ScrollRect of the node on the ScrollPanel that stands for its viewport, takes the events and consumes
     *  its scroll bars.
     */
    static void ApplyScrollRect( CUnityUiBuildContext& context, UInt32 node, const CUnityUiComponent& scrollRect, CORE::CDataNode& scrollPanel );

    /** Consumes the scroll bars of the ScrollRect (their nodes are drawn by the scroll panel); ApplyScrollRect() takes their look */
    static void ConsumeScrollbars( CUnityUiBuildContext& context, UInt32 node, const CUnityUiComponent& scrollRect );

    /** The enabled state, the events that every Selectable has: Interactable as Enabled, the navigation and the transition of the look */
    static void ApplySelectable( CUnityUiBuildContext& context, UInt32 node, const CUnityUiComponent& selectable, CORE::CDataNode& widget );

    private:

    CUnityUiControlMapper( void );  /**< not implemented */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNITY */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYUICONTROLMAPPER_H ? */
