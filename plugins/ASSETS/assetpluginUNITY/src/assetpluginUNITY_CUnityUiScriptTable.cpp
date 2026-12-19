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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <string.h>

#include "assetpluginUNITY_CUnityUiScriptTable.h"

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
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

class SScriptEntry
{
    public:

    const char* guid;       /**< lower case, 32 hexadecimal digits */
    EUnityUiKind kind;
};

/** The scripts of com.unity.ugui and TextMeshPro by the GUID of their .cs.meta */
const SScriptEntry ScriptEntries[] =
{
    { "fe87c0e1cc204ed48ad3b37840f39efc", UNITYUI_IMAGE },
    { "5f7201a12d95ffc409449d95f23cf332", UNITYUI_TEXT },
    { "1344c3c82d62a2a41a3576d8abb8e3ea", UNITYUI_RAWIMAGE },
    { "4e29b1a8efbd4b44bb3f3716e73f07ff", UNITYUI_BUTTON },
    { "9085046f02f69544eb97fd06b6048fe2", UNITYUI_TOGGLE },
    { "2fafe2cfe61f6974895a912c3755e8f1", UNITYUI_TOGGLEGROUP },
    { "67db9e8f0e2ae9c40bc1e2b64352a6b4", UNITYUI_SLIDER },
    { "2a4db7a114972834c8e4117be1d82ba3", UNITYUI_SCROLLBAR },
    { "1aa08ab6e0800fa44ae55d278d1423e3", UNITYUI_SCROLLRECT },
    { "d199490a83bb2b844b9695cbf13b01ef", UNITYUI_INPUTFIELD },
    { "0d0b652f32a2cc243917e4028fa0aeb2", UNITYUI_DROPDOWN },
    { "31a19414c41e5ae4aae2af33fee712f6", UNITYUI_MASK },
    { "3312d7739989d2b4e91e6319e9a96d76", UNITYUI_RECTMASK2D },
    { "30649d3a9faa99c48a7b1166b86bf2a0", UNITYUI_HORIZONTALLAYOUTGROUP },
    { "59f8146938fff824cb5fd77236b75775", UNITYUI_VERTICALLAYOUTGROUP },
    { "8a8695521f0d02e499659fee002a26c2", UNITYUI_GRIDLAYOUTGROUP },
    { "3245ec927659c4140ac4f8d17403cc18", UNITYUI_CONTENTSIZEFITTER },
    { "306cc8c2b49d7114eaa3623786fc2126", UNITYUI_LAYOUTELEMENT },
    { "86710e43de46f6f4bac7c8e50813a599", UNITYUI_ASPECTRATIOFITTER },
    { "e19747de3f5aca642ab2be37e372fb86", UNITYUI_OUTLINE },
    { "cfabb0440166ab443bba8876756fdfa9", UNITYUI_SHADOW },
    { "0cd44c1031e13a943bb63640046fad76", UNITYUI_CANVASSCALER },
    { "dc42784cf147c0c48a680349fa168899", UNITYUI_GRAPHICRAYCASTER },
    { "76c392e42b5098c458856cdf6ecaaaa1", UNITYUI_EVENTSYSTEM },
    { "4f231c4fb786f3946a6b90b886c48677", UNITYUI_STANDALONEINPUTMODULE },
    { "01614664b831546d2ae94a42149d80ac", UNITYUI_INPUTSYSTEMUIINPUTMODULE },
    { "f4688fdb7df04437aeb418b961361dc5", UNITYUI_TMPTEXT },
    { "9541d86e2fd84c1d9990edf0852d74ab", UNITYUI_TMPTEXT3D },
    { "2da0c512f12947e489f739169773d7ca", UNITYUI_TMPINPUTFIELD },
    { "7b743370ac3e4ec2a1668f5455a8ef8a", UNITYUI_TMPDROPDOWN }
};

class SNameEntry
{
    public:

    const char* name;
    EUnityUiKind kind;
};

/** The class names, as Unity writes them without namespace */
const SNameEntry NameEntries[] =
{
    { "Canvas", UNITYUI_CANVAS },
    { "CanvasGroup", UNITYUI_CANVASGROUP },
    { "CanvasRenderer", UNITYUI_CANVASRENDERER },
    { "CanvasScaler", UNITYUI_CANVASSCALER },
    { "GraphicRaycaster", UNITYUI_GRAPHICRAYCASTER },
    { "EventSystem", UNITYUI_EVENTSYSTEM },
    { "StandaloneInputModule", UNITYUI_STANDALONEINPUTMODULE },
    { "InputSystemUIInputModule", UNITYUI_INPUTSYSTEMUIINPUTMODULE },
    { "Image", UNITYUI_IMAGE },
    { "RawImage", UNITYUI_RAWIMAGE },
    { "Text", UNITYUI_TEXT },
    { "TextMeshProUGUI", UNITYUI_TMPTEXT },
    { "TextMeshPro", UNITYUI_TMPTEXT3D },
    { "Button", UNITYUI_BUTTON },
    { "Toggle", UNITYUI_TOGGLE },
    { "ToggleGroup", UNITYUI_TOGGLEGROUP },
    { "Slider", UNITYUI_SLIDER },
    { "Scrollbar", UNITYUI_SCROLLBAR },
    { "ScrollRect", UNITYUI_SCROLLRECT },
    { "InputField", UNITYUI_INPUTFIELD },
    { "TMP_InputField", UNITYUI_TMPINPUTFIELD },
    { "Dropdown", UNITYUI_DROPDOWN },
    { "TMP_Dropdown", UNITYUI_TMPDROPDOWN },
    { "Mask", UNITYUI_MASK },
    { "RectMask2D", UNITYUI_RECTMASK2D },
    { "HorizontalLayoutGroup", UNITYUI_HORIZONTALLAYOUTGROUP },
    { "VerticalLayoutGroup", UNITYUI_VERTICALLAYOUTGROUP },
    { "GridLayoutGroup", UNITYUI_GRIDLAYOUTGROUP },
    { "ContentSizeFitter", UNITYUI_CONTENTSIZEFITTER },
    { "LayoutElement", UNITYUI_LAYOUTELEMENT },
    { "AspectRatioFitter", UNITYUI_ASPECTRATIOFITTER },
    { "Outline", UNITYUI_OUTLINE },
    { "Shadow", UNITYUI_SHADOW }
};

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

EUnityUiKind
CUnityUiScriptTable::FromScriptGuid( const CORE::CString& guid )
{GUCEF_TRACE;

    const CORE::CString lower = guid.Lowercase();
    for ( size_t e=0; e<sizeof( ScriptEntries ) / sizeof( ScriptEntries[ 0 ] ); ++e )
        if ( lower == ScriptEntries[ e ].guid )
            return ScriptEntries[ e ].kind;
    return UNITYUI_UNKNOWN;
}

/*-------------------------------------------------------------------------*/

EUnityUiKind
CUnityUiScriptTable::FromClassName( const CORE::CString& className )
{GUCEF_TRACE;

    // "TMPro.TextMeshProUGUI, Unity.TextMeshPro": the assembly after the comma and the namespace before the last point go
    CORE::CString name = className;
    const Int32 comma = name.HasChar( ',', true );
    if ( comma >= 0 )
        name = name.SubstrFromRange( 0, (UInt32) comma );
    name = name.Trim( true ).Trim( false );
    const Int32 point = name.HasChar( '.', false );
    if ( point >= 0 )
        name = name.SubstrFromRange( (UInt32) point + 1, name.Length() );
    for ( size_t e=0; e<sizeof( NameEntries ) / sizeof( NameEntries[ 0 ] ); ++e )
        if ( name == NameEntries[ e ].name )
            return NameEntries[ e ].kind;
    return UNITYUI_UNKNOWN;
}

/*-------------------------------------------------------------------------*/

EUnityUiKind
CUnityUiScriptTable::FromEditorClassIdentifier( const CORE::CString& identifier )
{GUCEF_TRACE;

    // "UnityEngine.UI::UnityEngine.UI.Image": the class is after the "::"
    const Int32 separator = identifier.HasSubstr( "::", true );
    return FromClassName( separator >= 0 ? identifier.SubstrFromRange( (UInt32) separator + 2, identifier.Length() ) : identifier );
}

/*-------------------------------------------------------------------------*/

const char*
CUnityUiScriptTable::GetName( EUnityUiKind kind )
{GUCEF_TRACE;

    for ( size_t e=0; e<sizeof( NameEntries ) / sizeof( NameEntries[ 0 ] ); ++e )
        if ( kind == NameEntries[ e ].kind )
            return NameEntries[ e ].name;
    return "unknown";
}

/*-------------------------------------------------------------------------*/

bool
CUnityUiScriptTable::IsUiKind( EUnityUiKind kind )
{GUCEF_TRACE;

    return UNITYUI_UNKNOWN != kind && UNITYUI_TMPTEXT3D != kind && kind < UNITYUI_COUNT;
}

/*-------------------------------------------------------------------------*/

bool
CUnityUiScriptTable::IsGraphic( EUnityUiKind kind )
{GUCEF_TRACE;

    return UNITYUI_IMAGE == kind || UNITYUI_RAWIMAGE == kind || UNITYUI_TEXT == kind || UNITYUI_TMPTEXT == kind;
}

/*-------------------------------------------------------------------------*/

bool
CUnityUiScriptTable::IsLayoutGroup( EUnityUiKind kind )
{GUCEF_TRACE;

    return UNITYUI_HORIZONTALLAYOUTGROUP == kind || UNITYUI_VERTICALLAYOUTGROUP == kind || UNITYUI_GRIDLAYOUTGROUP == kind;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNITY */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
