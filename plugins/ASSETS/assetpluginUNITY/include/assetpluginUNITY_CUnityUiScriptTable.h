/*
 *  assetpluginUNITY: the components of the Unity UI (uGUI and TextMeshPro) by script GUID and class name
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

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYUISCRIPTTABLE_H
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYUISCRIPTTABLE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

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
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The UI components the canvas converter knows */
enum EUnityUiKind
{
    UNITYUI_UNKNOWN = 0 ,
    UNITYUI_CANVAS      ,   /**< native class 223 */
    UNITYUI_CANVASGROUP ,   /**< native class 225 */
    UNITYUI_CANVASRENDERER, /**< native class 222 */
    UNITYUI_CANVASSCALER,
    UNITYUI_GRAPHICRAYCASTER,
    UNITYUI_EVENTSYSTEM,
    UNITYUI_STANDALONEINPUTMODULE,
    UNITYUI_INPUTSYSTEMUIINPUTMODULE,
    UNITYUI_IMAGE       ,
    UNITYUI_RAWIMAGE    ,
    UNITYUI_TEXT        ,
    UNITYUI_TMPTEXT     ,   /**< TextMeshProUGUI */
    UNITYUI_TMPTEXT3D   ,   /**< TextMeshPro, the text of a mesh renderer (not UI) */
    UNITYUI_BUTTON      ,
    UNITYUI_TOGGLE      ,
    UNITYUI_SLIDER      ,
    UNITYUI_SCROLLBAR   ,
    UNITYUI_SCROLLRECT  ,
    UNITYUI_INPUTFIELD  ,
    UNITYUI_TMPINPUTFIELD,
    UNITYUI_DROPDOWN    ,
    UNITYUI_TMPDROPDOWN ,
    UNITYUI_MASK        ,
    UNITYUI_RECTMASK2D  ,
    UNITYUI_HORIZONTALLAYOUTGROUP,
    UNITYUI_VERTICALLAYOUTGROUP,
    UNITYUI_GRIDLAYOUTGROUP,
    UNITYUI_CONTENTSIZEFITTER,
    UNITYUI_LAYOUTELEMENT,
    UNITYUI_ASPECTRATIOFITTER,
    UNITYUI_OUTLINE     ,
    UNITYUI_SHADOW      ,
    UNITYUI_TOGGLEGROUP ,
    UNITYUI_COUNT
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Which UI component a component of a Unity file is. uGUI and TextMeshPro components are MonoBehaviours, told by the GUID of their
 *  script (the scripts are in the packages of the editor, not in the packs); the native components (Canvas, CanvasGroup,
 *  CanvasRenderer) are told by their class name. A script GUID the table does not have is told by the class name of its
 *  m_EditorClassIdentifier ("UnityEngine.UI::UnityEngine.UI.Image"), where the file has it.
 */
class GUCEF_ASSETPLUGIN_UNITY_EXPORT_CPP CUnityUiScriptTable
{
    public:

    /** The component of a script GUID (any case); UNITYUI_UNKNOWN for another script */
    static EUnityUiKind FromScriptGuid( const CORE::CString& guid );

    /** The component of a class name without or with namespace and assembly ("Image", "UnityEngine.UI.Image", "TMPro.TextMeshProUGUI, Unity.TextMeshPro") */
    static EUnityUiKind FromClassName( const CORE::CString& className );

    /** The component of an m_EditorClassIdentifier ("UnityEngine.UI::UnityEngine.UI.Image") */
    static EUnityUiKind FromEditorClassIdentifier( const CORE::CString& identifier );

    /** The name of the component for the reports */
    static const char* GetName( EUnityUiKind kind );

    /** Whether the component belongs to the UI (everything but UNITYUI_UNKNOWN and the text of a mesh renderer) */
    static bool IsUiKind( EUnityUiKind kind );

    /** Whether the component draws something of its own: Image, RawImage, Text, TextMeshProUGUI */
    static bool IsGraphic( EUnityUiKind kind );

    /** Whether the component is a layout group */
    static bool IsLayoutGroup( EUnityUiKind kind );

    private:

    CUnityUiScriptTable( void );    /**< not implemented */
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

#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYUISCRIPTTABLE_H ? */
