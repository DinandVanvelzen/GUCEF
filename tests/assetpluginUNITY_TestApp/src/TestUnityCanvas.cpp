/*
 *  assetpluginUNITY_TestApp: Test application for the Unity plugin of the asset converter (assetpluginUNITY)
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

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "gucefGUI_CFormLayout.h"
#include "gucefGUI_CUiEventBindings.h"
#include "AssetConverterLib_CAssetPackContext.h"
#include "AssetConverterLib_CAssetDataObject.h"
#include "AssetConverterLib_CDataFileCodec.h"
#include "AssetConverterLib_CVfsPaths.h"
#include "assetpluginUNITY_CUnityImporter.h"
#include "assetpluginUNITY_CUnityProject.h"

#include "TestUnitySupport.h"
#include "TestUnityContent.h"
#include "TestUnityCanvas.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETCONVERTER;
using namespace GUCEF::ASSETPLUGIN::UNITY;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

namespace {

typedef CORE::CString TText;

const char* const PackagePath = "canvas/ui.unitypackage";
const char* const YamlHeader = "%YAML 1.1\n%TAG !u! tag:unity3d.com,2011:\n";
const char* const GuidTexture = "c1000000000000000000000000000001";
const char* const GuidScript = "c1000000000000000000000000000002";
const char* const GuidScaled = "c1000000000000000000000000000010";
const char* const GuidWidgets = "c1000000000000000000000000000011";
const char* const GuidConstant = "c1000000000000000000000000000012";
const char* const GuidPlain = "c1000000000000000000000000000013";
const char* const GuidGroups = "c1000000000000000000000000000014";
const char* const GuidFrames = "c1000000000000000000000000000015";
const char* const GuidBuiltinExtra = "0000000000000000f000000000000000";

const char* const ScriptImage = "fe87c0e1cc204ed48ad3b37840f39efc";
const char* const ScriptText = "5f7201a12d95ffc409449d95f23cf332";
const char* const ScriptButton = "4e29b1a8efbd4b44bb3f3716e73f07ff";
const char* const ScriptToggle = "9085046f02f69544eb97fd06b6048fe2";
const char* const ScriptSlider = "67db9e8f0e2ae9c40bc1e2b64352a6b4";
const char* const ScriptScrollbar = "2a4db7a114972834c8e4117be1d82ba3";
const char* const ScriptScrollRect = "1aa08ab6e0800fa44ae55d278d1423e3";
const char* const ScriptInputField = "d199490a83bb2b844b9695cbf13b01ef";
const char* const ScriptDropdown = "0d0b652f32a2cc243917e4028fa0aeb2";
const char* const ScriptRectMask2D = "3312d7739989d2b4e91e6319e9a96d76";
const char* const ScriptHorizontalGroup = "30649d3a9faa99c48a7b1166b86bf2a0";
const char* const ScriptVerticalGroup = "59f8146938fff824cb5fd77236b75775";
const char* const ScriptFitter = "3245ec927659c4140ac4f8d17403cc18";
const char* const ScriptElement = "306cc8c2b49d7114eaa3623786fc2126";
const char* const ScriptScaler = "0cd44c1031e13a943bb63640046fad76";
const char* const ScriptTmpText = "f4688fdb7df04437aeb418b961361dc5";

TText
Num( UInt32 value )
{
    return CORE::UInt32ToString( value );
}

/** The children list of a RectTransform from a comma separated list of file IDs */
TText
Kids( const char* ids )
{
    TText list = ids;
    if ( list.IsNULLOrEmpty() )
        return "  m_Children: []\n";
    TText result = "  m_Children:\n";
    CORE::CString::StringVector parts = list.ParseElements( ',', false );
    for ( size_t p=0; p<parts.size(); ++p )
        result += "  - {fileID: " + parts[ p ] + "}\n";
    return result;
}

/** A GameObject with up to six components */
TText
GameObject( UInt32 id, const char* name, UInt32 a, UInt32 b = 0, UInt32 c = 0, UInt32 d = 0, UInt32 e = 0, UInt32 f = 0 )
{
    TText text = "--- !u!1 &" + Num( id ) + "\nGameObject:\n  m_ObjectHideFlags: 0\n  serializedVersion: 6\n  m_Component:\n";
    const UInt32 ids[ 6 ] = { a, b, c, d, e, f };
    for ( UInt32 i=0; i<6; ++i )
        if ( 0 != ids[ i ] )
            text += "  - component: {fileID: " + Num( ids[ i ] ) + "}\n";
    return text + "  m_Layer: 5\n  m_Name: " + TText( name ) + "\n  m_IsActive: 1\n";
}

/** The geometry of a RectTransform, each as the text of a flow mapping ("x: 0, y: 1") */
class CRectSpec
{
    public:
    TText anchorMin, anchorMax, position, size, pivot;
    CRectSpec( void ) : anchorMin( "x: 0, y: 0" ), anchorMax( "x: 1, y: 1" ), position( "x: 0, y: 0" ), size( "x: 0, y: 0" ), pivot( "x: 0.5, y: 0.5" ) {}
    CRectSpec( const char* min, const char* max, const char* pos, const char* sz, const char* pv ) : anchorMin( min ), anchorMax( max ), position( pos ), size( sz ), pivot( pv ) {}
};

TText
RectTransform( UInt32 id, UInt32 gameObject, UInt32 father, const char* children, const CRectSpec& rect )
{
    return "--- !u!224 &" + Num( id ) + "\nRectTransform:\n  m_ObjectHideFlags: 0\n  m_GameObject: {fileID: " + Num( gameObject ) + "}\n"
           "  m_LocalRotation: {x: 0, y: 0, z: 0, w: 1}\n  m_LocalPosition: {x: 0, y: 0, z: 0}\n  m_LocalScale: {x: 1, y: 1, z: 1}\n" + Kids( children ) +
           "  m_Father: {fileID: " + Num( father ) + "}\n  m_AnchorMin: {" + rect.anchorMin + "}\n  m_AnchorMax: {" + rect.anchorMax + "}\n"
           "  m_AnchoredPosition: {" + rect.position + "}\n  m_SizeDelta: {" + rect.size + "}\n  m_Pivot: {" + rect.pivot + "}\n";
}

TText
Mono( UInt32 id, UInt32 gameObject, const char* scriptGuid, const char* members )
{
    return "--- !u!114 &" + Num( id ) + "\nMonoBehaviour:\n  m_ObjectHideFlags: 0\n  m_GameObject: {fileID: " + Num( gameObject ) + "}\n  m_Enabled: 1\n  m_EditorHideFlags: 0\n"
           "  m_Script: {fileID: 11500000, guid: " + TText( scriptGuid ) + ", type: 3}\n  m_Name: \n  m_EditorClassIdentifier: \n" + TText( members );
}

TText
Canvas( UInt32 id, UInt32 gameObject )
{
    return "--- !u!223 &" + Num( id ) + "\nCanvas:\n  m_ObjectHideFlags: 0\n  m_GameObject: {fileID: " + Num( gameObject ) + "}\n  m_Enabled: 1\n  serializedVersion: 3\n"
           "  m_RenderMode: 0\n  m_SortingOrder: 3\n  m_PlaneDistance: 100\n";
}

/** The sprite reference of an Image: a built-in sprite of the editor, the picture of the package, or none */
TText
BuiltinSprite( UInt32 fileId )
{
    return "  m_Sprite: {fileID: " + Num( fileId ) + ", guid: " + TText( GuidBuiltinExtra ) + ", type: 0}\n";
}

TText
ImageMembers( const TText& sprite, const char* colour, UInt32 type, bool fillCenter = true, const char* extra = "" )
{
    return "  m_Material: {fileID: 0}\n  m_Color: {" + TText( colour ) + "}\n  m_RaycastTarget: 1\n" + sprite + "  m_Type: " + Num( type ) + "\n  m_PreserveAspect: 0\n  m_FillCenter: " +
           ( fillCenter ? "1" : "0" ) + "\n" + extra;
}

TText
LegacyText( const char* text, UInt32 alignment )
{
    return "  m_Material: {fileID: 0}\n  m_Color: {r: 1, g: 1, b: 1, a: 1}\n  m_RaycastTarget: 1\n  m_FontData:\n    m_Font: {fileID: 0}\n    m_FontSize: 16\n    m_FontStyle: 0\n"
           "    m_BestFit: 0\n    m_MinSize: 10\n    m_MaxSize: 40\n    m_Alignment: " + Num( alignment ) + "\n    m_AlignByGeometry: 0\n    m_RichText: 1\n    m_HorizontalOverflow: 0\n"
           "    m_VerticalOverflow: 0\n    m_LineSpacing: 1\n  m_Text: " + TText( text ) + "\n";
}

const char* const SelectableMembers = "  m_Interactable: 1\n  m_Transition: 1\n  m_Colors:\n    m_NormalColor: {r: 1, g: 1, b: 1, a: 1}\n    m_HighlightedColor: {r: 1, g: 1, b: 1, a: 1}\n"
                                      "    m_PressedColor: {r: 1, g: 1, b: 1, a: 1}\n    m_DisabledColor: {r: 1, g: 1, b: 1, a: 1}\n    m_ColorMultiplier: 1\n    m_FadeDuration: 0.1\n"
                                      "  m_Navigation:\n    m_Mode: 3\n";

/** A canvas with a scaler and the nodes of the prefab */
TText
MakePrefab( const TText& nodes )
{
    return TText( YamlHeader ) + nodes;
}

/** The prefab with four rectangles that cover the anchor and pivot cases */
TText
MakeScaledPrefab( void )
{
    TText text = GameObject( 100, "Scaled", 110, 111, 112 );
    text += RectTransform( 110, 100, 0, "210,310,410,510", CRectSpec( "x: 0, y: 0", "x: 0, y: 0", "x: 0, y: 0", "x: 1920, y: 1080", "x: 0.5, y: 0.5" ) );
    text += Canvas( 111, 100 );
    text += Mono( 112, 100, ScriptScaler, "  m_UiScaleMode: 1\n  m_ReferencePixelsPerUnit: 100\n  m_ScaleFactor: 1\n  m_ReferenceResolution: {x: 1920, y: 1080}\n  m_ScreenMatchMode: 0\n"
                                          "  m_MatchWidthOrHeight: 0.25\n  m_PhysicalUnit: 3\n  m_FallbackScreenDPI: 96\n  m_DefaultSpriteDPI: 96\n  m_DynamicPixelsPerUnit: 1\n" );
    // the top left, a centre, a stretch with margins and a stretch along the bottom
    text += GameObject( 200, "TopLeft", 210 );
    text += RectTransform( 210, 200, 110, "", CRectSpec( "x: 0, y: 1", "x: 0, y: 1", "x: 10, y: -20", "x: 100, y: 50", "x: 0, y: 1" ) );
    text += GameObject( 300, "Centre", 310 );
    text += RectTransform( 310, 300, 110, "", CRectSpec( "x: 0.5, y: 0.5", "x: 0.5, y: 0.5", "x: 0, y: 0", "x: 200, y: 100", "x: 0.5, y: 0.5" ) );
    text += GameObject( 400, "Margins", 410 );
    text += RectTransform( 410, 400, 110, "", CRectSpec( "x: 0, y: 0", "x: 1, y: 1", "x: 0, y: 5", "x: -20, y: -50", "x: 0.5, y: 0.5" ) );
    text += GameObject( 500, "BottomBar", 510 );
    text += RectTransform( 510, 500, 110, "", CRectSpec( "x: 0, y: 0", "x: 1, y: 0", "x: 0, y: 40", "x: -40, y: 60", "x: 0.5, y: 0" ) );
    return MakePrefab( text );
}

/** The prefab with a constant scale and a canvas group */
TText
MakeConstantPrefab( void )
{
    TText text = GameObject( 100, "Menu", 110, 111, 112 );
    text += RectTransform( 110, 100, 0, "210", CRectSpec() );
    text += Canvas( 111, 100 );
    text += Mono( 112, 100, ScriptScaler, "  m_UiScaleMode: 0\n  m_ReferencePixelsPerUnit: 100\n  m_ScaleFactor: 2\n  m_ReferenceResolution: {x: 800, y: 600}\n" );
    text += GameObject( 200, "Faded", 210, 211 );
    text += RectTransform( 210, 200, 110, "", CRectSpec() );
    text += "--- !u!225 &211\nCanvasGroup:\n  m_ObjectHideFlags: 0\n  m_GameObject: {fileID: 200}\n  m_Enabled: 1\n  m_Alpha: 0.5\n  m_Interactable: 0\n  m_BlocksRaycasts: 1\n  m_IgnoreParentGroups: 0\n";
    return MakePrefab( text );
}

/** The widgets prefab: one node per kind of control or layout, below a canvas that expands with the screen */
TText
MakeWidgetsPrefab( void )
{
    const char* const unitCall =
        "  m_OnClick:\n    m_PersistentCalls:\n      m_Calls:\n      - m_Target: {fileID: 0}\n        m_TargetAssemblyTypeName: Game.MenuController, Assembly-CSharp\n        m_MethodName: OnStart\n"
        "        m_Mode: 3\n        m_Arguments:\n          m_ObjectArgument: {fileID: 0}\n          m_ObjectArgumentAssemblyTypeName: UnityEngine.Object, UnityEngine\n"
        "          m_IntArgument: 5\n          m_FloatArgument: 0\n          m_StringArgument: \n          m_BoolArgument: 0\n        m_CallState: 2\n";

    TText text = GameObject( 100, "Hud", 110, 111, 112 );
    text += RectTransform( 110, 100, 0, "210,310,410,510,610,710,810,910,1010,1110,1210", CRectSpec() );
    text += Canvas( 111, 100 );
    text += Mono( 112, 100, ScriptScaler, "  m_UiScaleMode: 1\n  m_ReferencePixelsPerUnit: 100\n  m_ScaleFactor: 1\n  m_ReferenceResolution: {x: 1280, y: 720}\n  m_ScreenMatchMode: 1\n"
                                          "  m_MatchWidthOrHeight: 0\n  m_PhysicalUnit: 3\n  m_FallbackScreenDPI: 96\n  m_DefaultSpriteDPI: 96\n  m_DynamicPixelsPerUnit: 1\n" );

    // a sliced picture of the package
    text += GameObject( 200, "Panel", 210, 211 );
    text += RectTransform( 210, 200, 110, "", CRectSpec( "x: 0, y: 1", "x: 0, y: 1", "x: 0, y: 0", "x: 300, y: 200", "x: 0, y: 1" ) );
    text += Mono( 211, 200, ScriptImage, ImageMembers( "  m_Sprite: {fileID: 21300000, guid: " + TText( GuidTexture ) + ", type: 3}\n", "r: 1, g: 1, b: 1, a: 1", 1 ).C_String() );

    // a TextMeshPro text
    text += GameObject( 300, "Title", 310, 311 );
    text += RectTransform( 310, 300, 110, "", CRectSpec( "x: 0.5, y: 1", "x: 0.5, y: 1", "x: 0, y: -10", "x: 400, y: 40", "x: 0.5, y: 1" ) );
    text += Mono( 311, 300, ScriptTmpText, "  m_Material: {fileID: 0}\n  m_Color: {r: 1, g: 1, b: 1, a: 1}\n  m_RaycastTarget: 1\n  m_text: Hello\n  m_isRichText: 1\n  m_fontAsset: {fileID: 0}\n"
                                           "  m_fontSize: 24\n  m_fontSizeBase: 24\n  m_fontStyle: 0\n  m_fontColor: {r: 1, g: 0, b: 0, a: 1}\n  m_HorizontalAlignment: 2\n  m_VerticalAlignment: 512\n"
                                           "  m_enableWordWrapping: 1\n  m_overflowMode: 0\n  m_margin: {x: 0, y: 0, z: 0, w: 0}\n" );

    // a button with a persistent call and the text of the label as its child
    text += GameObject( 400, "Start", 410, 411, 412 );
    text += RectTransform( 410, 400, 110, "421", CRectSpec( "x: 0.5, y: 0.5", "x: 0.5, y: 0.5", "x: 0, y: 0", "x: 160, y: 30", "x: 0.5, y: 0.5" ) );
    text += Mono( 411, 400, ScriptImage, ImageMembers( "  m_Sprite: {fileID: 0}\n", "r: 0.2, g: 0.4, b: 0.6, a: 1", 0 ).C_String() );
    text += Mono( 412, 400, ScriptButton, ( TText( SelectableMembers ) + unitCall ).C_String() );
    text += GameObject( 420, "Text", 421, 422 );
    text += RectTransform( 421, 420, 410, "", CRectSpec() );
    text += Mono( 422, 420, ScriptText, LegacyText( "Start", 4 ).C_String() );

    // a row: padding, spacing, a fixed child and a child that takes the room left
    text += GameObject( 500, "Row", 510, 511 );
    text += RectTransform( 510, 500, 110, "521,531", CRectSpec( "x: 0, y: 0", "x: 1, y: 0", "x: 0, y: 60", "x: 0, y: 40", "x: 0.5, y: 0" ) );
    text += Mono( 511, 500, ScriptHorizontalGroup, "  m_Padding:\n    m_Left: 4\n    m_Right: 4\n    m_Top: 4\n    m_Bottom: 4\n  m_ChildAlignment: 0\n  m_Spacing: 6\n"
                                                   "  m_ChildForceExpandWidth: 0\n  m_ChildForceExpandHeight: 1\n  m_ChildControlWidth: 0\n  m_ChildControlHeight: 0\n" );
    text += GameObject( 520, "Icon", 521, 522 );
    text += RectTransform( 521, 520, 510, "", CRectSpec( "x: 0.5, y: 0.5", "x: 0.5, y: 0.5", "x: 0, y: 0", "x: 32, y: 32", "x: 0.5, y: 0.5" ) );
    text += Mono( 522, 520, ScriptImage, ImageMembers( "  m_Sprite: {fileID: 0}\n", "r: 1, g: 1, b: 1, a: 1", 0 ).C_String() );
    text += GameObject( 530, "Fill", 531, 532, 533 );
    text += RectTransform( 531, 530, 510, "", CRectSpec( "x: 0.5, y: 0.5", "x: 0.5, y: 0.5", "x: 0, y: 0", "x: 0, y: 32", "x: 0.5, y: 0.5" ) );
    text += Mono( 532, 530, ScriptImage, ImageMembers( "  m_Sprite: {fileID: 0}\n", "r: 0, g: 1, b: 0, a: 1", 0 ).C_String() );
    text += Mono( 533, 530, ScriptElement, "  m_IgnoreLayout: 0\n  m_MinWidth: -1\n  m_MinHeight: -1\n  m_PreferredWidth: -1\n  m_PreferredHeight: -1\n  m_FlexibleWidth: 1\n  m_FlexibleHeight: -1\n" );

    // a toggle: the box, its mark and its label are drawn by the check box
    text += GameObject( 600, "Sound", 610, 612 );
    text += RectTransform( 610, 600, 110, "621,641", CRectSpec( "x: 0, y: 1", "x: 0, y: 1", "x: 0, y: -100", "x: 160, y: 20", "x: 0, y: 1" ) );
    text += Mono( 612, 600, ScriptToggle, ( TText( SelectableMembers ) + "  toggleTransition: 1\n  graphic: {fileID: 632}\n  m_Group: {fileID: 0}\n  m_IsOn: 1\n  m_TargetGraphic: {fileID: 622}\n" ).C_String() );
    text += GameObject( 620, "Background", 621, 622 );
    text += RectTransform( 621, 620, 610, "631", CRectSpec( "x: 0, y: 1", "x: 0, y: 1", "x: 10, y: -10", "x: 20, y: 20", "x: 0.5, y: 0.5" ) );
    text += Mono( 622, 620, ScriptImage, ImageMembers( BuiltinSprite( 10907 ), "r: 1, g: 1, b: 1, a: 1", 1 ).C_String() );
    text += GameObject( 630, "Checkmark", 631, 632 );
    text += RectTransform( 631, 630, 621, "", CRectSpec( "x: 0.5, y: 0.5", "x: 0.5, y: 0.5", "x: 0, y: 0", "x: 20, y: 20", "x: 0.5, y: 0.5" ) );
    text += Mono( 632, 630, ScriptImage, ImageMembers( BuiltinSprite( 10915 ), "r: 1, g: 1, b: 1, a: 1", 0 ).C_String() );
    text += GameObject( 640, "Label", 641, 642 );
    text += RectTransform( 641, 640, 610, "", CRectSpec( "x: 0, y: 0", "x: 1, y: 1", "x: 9, y: -0.5", "x: -28, y: -3", "x: 0.5, y: 0.5" ) );
    text += Mono( 642, 640, ScriptText, LegacyText( "Sound", 3 ).C_String() );

    // a slider: background, fill and handle are drawn by the slider
    text += GameObject( 700, "Volume", 710, 711 );
    text += RectTransform( 710, 700, 110, "721,731,751", CRectSpec( "x: 0, y: 1", "x: 0, y: 1", "x: 0, y: -130", "x: 160, y: 20", "x: 0, y: 1" ) );
    text += Mono( 711, 700, ScriptSlider, ( TText( SelectableMembers ) + "  m_FillRect: {fileID: 741}\n  m_HandleRect: {fileID: 761}\n  m_Direction: 0\n  m_MinValue: 0\n  m_MaxValue: 10\n"
                                            "  m_WholeNumbers: 1\n  m_Value: 3\n" ).C_String() );
    text += GameObject( 720, "Background", 721, 722 );
    text += RectTransform( 721, 720, 710, "", CRectSpec() );
    text += Mono( 722, 720, ScriptImage, ImageMembers( BuiltinSprite( 10907 ), "r: 0.2, g: 0.2, b: 0.2, a: 1", 1 ).C_String() );
    text += GameObject( 730, "Fill Area", 731 );
    text += RectTransform( 731, 730, 710, "741", CRectSpec() );
    text += GameObject( 740, "Fill", 741, 742 );
    text += RectTransform( 741, 740, 731, "", CRectSpec() );
    text += Mono( 742, 740, ScriptImage, ImageMembers( BuiltinSprite( 10907 ), "r: 1, g: 0.5, b: 0, a: 1", 1 ).C_String() );
    text += GameObject( 750, "Handle Slide Area", 751 );
    text += RectTransform( 751, 750, 710, "761", CRectSpec() );
    text += GameObject( 760, "Handle", 761, 762 );
    text += RectTransform( 761, 760, 751, "", CRectSpec( "x: 0, y: 0", "x: 0, y: 1", "x: 0, y: 0", "x: 20, y: 0", "x: 0.5, y: 0.5" ) );
    text += Mono( 762, 760, ScriptImage, ImageMembers( BuiltinSprite( 10913 ), "r: 1, g: 1, b: 1, a: 1", 0 ).C_String() );

    // a vertical scroll bar from the bottom
    text += GameObject( 800, "Bar", 810, 811, 812 );
    text += RectTransform( 810, 800, 110, "821", CRectSpec( "x: 1, y: 0", "x: 1, y: 1", "x: 0, y: 0", "x: 20, y: 0", "x: 1, y: 1" ) );
    text += Mono( 811, 800, ScriptImage, ImageMembers( BuiltinSprite( 10907 ), "r: 0.1, g: 0.1, b: 0.1, a: 1", 1 ).C_String() );
    text += Mono( 812, 800, ScriptScrollbar, ( TText( SelectableMembers ) + "  m_HandleRect: {fileID: 831}\n  m_Direction: 2\n  m_Value: 0.5\n  m_Size: 0.3\n  m_NumberOfSteps: 0\n" ).C_String() );
    text += GameObject( 820, "Sliding Area", 821 );
    text += RectTransform( 821, 820, 810, "831", CRectSpec() );
    text += GameObject( 830, "Handle", 831, 832 );
    text += RectTransform( 831, 830, 821, "", CRectSpec() );
    text += Mono( 832, 830, ScriptImage, ImageMembers( BuiltinSprite( 10907 ), "r: 0.8, g: 0.8, b: 0.8, a: 1", 1 ).C_String() );

    // a script of the game
    text += GameObject( 900, "Scripted", 910, 911 );
    text += RectTransform( 910, 900, 110, "", CRectSpec( "x: 0, y: 0", "x: 0, y: 0", "x: 0, y: 0", "x: 10, y: 10", "x: 0.5, y: 0.5" ) );
    text += Mono( 911, 900, GuidScript, "  speed: 3.5\n" );

    // an input field with a placeholder
    text += GameObject( 1000, "Name", 1010, 1011, 1012 );
    text += RectTransform( 1010, 1000, 110, "1021,1031", CRectSpec( "x: 0, y: 1", "x: 0, y: 1", "x: 0, y: -160", "x: 160, y: 30", "x: 0, y: 1" ) );
    text += Mono( 1011, 1000, ScriptImage, ImageMembers( BuiltinSprite( 10911 ), "r: 1, g: 1, b: 1, a: 1", 1 ).C_String() );
    text += Mono( 1012, 1000, ScriptInputField, ( TText( SelectableMembers ) + "  m_TextComponent: {fileID: 1032}\n  m_Placeholder: {fileID: 1022}\n  m_ContentType: 0\n  m_InputType: 0\n"
                                                  "  m_LineType: 0\n  m_CharacterLimit: 12\n  m_Text: Bob\n" ).C_String() );
    text += GameObject( 1020, "Placeholder", 1021, 1022 );
    text += RectTransform( 1021, 1020, 1010, "", CRectSpec() );
    text += Mono( 1022, 1020, ScriptText, LegacyText( "Enter name", 0 ).C_String() );
    text += GameObject( 1030, "Text", 1031, 1032 );
    text += RectTransform( 1031, 1030, 1010, "", CRectSpec() );
    text += Mono( 1032, 1030, ScriptText, LegacyText( "Bob", 0 ).C_String() );

    // a drop down
    text += GameObject( 1100, "Choice", 1110, 1111, 1112 );
    text += RectTransform( 1110, 1100, 110, "1121,1131,1141", CRectSpec( "x: 0, y: 1", "x: 0, y: 1", "x: 0, y: -200", "x: 160, y: 30", "x: 0, y: 1" ) );
    text += Mono( 1111, 1100, ScriptImage, ImageMembers( BuiltinSprite( 10905 ), "r: 1, g: 1, b: 1, a: 1", 1 ).C_String() );
    text += Mono( 1112, 1100, ScriptDropdown, ( TText( SelectableMembers ) + "  m_Template: {fileID: 1141}\n  m_CaptionText: {fileID: 1122}\n  m_Value: 1\n  m_Options:\n    m_Options:\n"
                                                "    - m_Text: A\n      m_Image: {fileID: 0}\n    - m_Text: B\n      m_Image: {fileID: 0}\n    - m_Text: C\n      m_Image: {fileID: 0}\n" ).C_String() );
    text += GameObject( 1120, "Label", 1121, 1122 );
    text += RectTransform( 1121, 1120, 1110, "", CRectSpec() );
    text += Mono( 1122, 1120, ScriptText, LegacyText( "B", 0 ).C_String() );
    text += GameObject( 1130, "Arrow", 1131, 1132 );
    text += RectTransform( 1131, 1130, 1110, "", CRectSpec( "x: 1, y: 0.5", "x: 1, y: 0.5", "x: -15, y: 0", "x: 20, y: 20", "x: 0.5, y: 0.5" ) );
    text += Mono( 1132, 1130, ScriptImage, ImageMembers( BuiltinSprite( 10917 ), "r: 1, g: 1, b: 1, a: 1", 0 ).C_String() );
    text += GameObject( 1140, "Template", 1141 );
    text += RectTransform( 1141, 1140, 1110, "", CRectSpec( "x: 0, y: 0", "x: 1, y: 0", "x: 0, y: 2", "x: 0, y: 150", "x: 0.5, y: 1" ) );

    // a scroll view: viewport with a mask, content with a layout group and a fitter, a scroll bar
    text += GameObject( 1200, "Scroll", 1210, 1212 );
    text += RectTransform( 1210, 1200, 110, "1221,1261", CRectSpec( "x: 0, y: 0", "x: 0, y: 0", "x: 0, y: 0", "x: 200, y: 100", "x: 0, y: 0" ) );
    text += Mono( 1212, 1200, ScriptScrollRect, "  m_Content: {fileID: 1231}\n  m_Horizontal: 0\n  m_Vertical: 1\n  m_MovementType: 1\n  m_Elasticity: 0.1\n  m_Inertia: 1\n  m_DecelerationRate: 0.135\n"
                                                "  m_ScrollSensitivity: 1\n  m_Viewport: {fileID: 1221}\n  m_VerticalScrollbar: {fileID: 1263}\n  m_HorizontalScrollbar: {fileID: 0}\n" );
    text += GameObject( 1220, "Viewport", 1221, 1222 );
    text += RectTransform( 1221, 1220, 1210, "1231", CRectSpec( "x: 0, y: 0", "x: 1, y: 1", "x: 0, y: 0", "x: -20, y: 0", "x: 0, y: 1" ) );
    text += Mono( 1222, 1220, ScriptRectMask2D, "" );
    text += GameObject( 1230, "Content", 1231, 1232, 1233 );
    text += RectTransform( 1231, 1230, 1221, "1241,1251", CRectSpec( "x: 0, y: 1", "x: 1, y: 1", "x: 0, y: 0", "x: 0, y: 0", "x: 0, y: 1" ) );
    text += Mono( 1232, 1230, ScriptVerticalGroup, "  m_Padding:\n    m_Left: 10\n    m_Right: 10\n    m_Top: 2\n    m_Bottom: 2\n  m_ChildAlignment: 0\n  m_Spacing: 4\n"
                                                   "  m_ChildForceExpandWidth: 1\n  m_ChildForceExpandHeight: 0\n  m_ChildControlWidth: 1\n  m_ChildControlHeight: 1\n" );
    text += Mono( 1233, 1230, ScriptFitter, "  m_HorizontalFit: 0\n  m_VerticalFit: 2\n" );
    text += GameObject( 1240, "Line1", 1241, 1242 );
    text += RectTransform( 1241, 1240, 1231, "", CRectSpec() );
    text += Mono( 1242, 1240, ScriptText, LegacyText( "First", 0 ).C_String() );
    text += GameObject( 1250, "Line2", 1251, 1252 );
    text += RectTransform( 1251, 1250, 1231, "", CRectSpec() );
    text += Mono( 1252, 1250, ScriptText, LegacyText( "Second", 0 ).C_String() );
    text += GameObject( 1260, "Scrollbar", 1261, 1262, 1263 );
    text += RectTransform( 1261, 1260, 1210, "1271", CRectSpec( "x: 1, y: 0", "x: 1, y: 1", "x: 0, y: 0", "x: 20, y: 0", "x: 1, y: 1" ) );
    text += Mono( 1262, 1260, ScriptImage, ImageMembers( BuiltinSprite( 10907 ), "r: 0.1, g: 0.1, b: 0.1, a: 1", 1 ).C_String() );
    text += Mono( 1263, 1260, ScriptScrollbar, ( TText( SelectableMembers ) + "  m_HandleRect: {fileID: 1271}\n  m_Direction: 3\n  m_Value: 0\n  m_Size: 0.5\n  m_NumberOfSteps: 0\n" ).C_String() );
    text += GameObject( 1270, "Handle", 1271, 1272 );
    text += RectTransform( 1271, 1270, 1261, "", CRectSpec() );
    text += Mono( 1272, 1270, ScriptImage, ImageMembers( BuiltinSprite( 10907 ), "r: 0.8, g: 0.8, b: 0.8, a: 1", 1 ).C_String() );
    return MakePrefab( text );
}

/** A prefab without UI */
TText
MakePlainPrefab( void )
{
    TText text = GameObject( 100, "Plain", 110 );
    text += "--- !u!4 &110\nTransform:\n  m_GameObject: {fileID: 100}\n  m_LocalRotation: {x: 0, y: 0, z: 0, w: 1}\n  m_LocalPosition: {x: 0, y: 0, z: 0}\n"
            "  m_LocalScale: {x: 1, y: 1, z: 1}\n  m_Children: []\n  m_Father: {fileID: 0}\n";
    return MakePrefab( text );
}

/** A canvas group that lets the pointer through, with a plain child, a group that ignores the groups above it with a child, and a sibling picture */
TText
MakeGroupsPrefab( void )
{
    const TText plainImage = ImageMembers( "  m_Sprite: {fileID: 0}\n", "r: 1, g: 1, b: 1, a: 1", 0 );
    TText text = GameObject( 100, "Groups", 110, 111 );
    text += RectTransform( 110, 100, 0, "210,310", CRectSpec() );
    text += Canvas( 111, 100 );
    text += GameObject( 200, "Locked", 210, 211, 212 );
    text += RectTransform( 210, 200, 110, "410,510", CRectSpec() );
    text += "--- !u!225 &211\nCanvasGroup:\n  m_ObjectHideFlags: 0\n  m_GameObject: {fileID: 200}\n  m_Enabled: 1\n  m_Alpha: 1\n  m_Interactable: 1\n  m_BlocksRaycasts: 0\n  m_IgnoreParentGroups: 0\n";
    text += Mono( 212, 200, ScriptImage, plainImage.C_String() );
    text += GameObject( 300, "Outside", 310, 311 );
    text += RectTransform( 310, 300, 110, "", CRectSpec() );
    text += Mono( 311, 300, ScriptImage, plainImage.C_String() );
    text += GameObject( 400, "Inner", 410, 411 );
    text += RectTransform( 410, 400, 210, "", CRectSpec() );
    text += Mono( 411, 400, ScriptImage, plainImage.C_String() );
    text += GameObject( 500, "Escape", 510, 511, 512 );
    text += RectTransform( 510, 500, 210, "610", CRectSpec() );
    text += "--- !u!225 &511\nCanvasGroup:\n  m_ObjectHideFlags: 0\n  m_GameObject: {fileID: 500}\n  m_Enabled: 1\n  m_Alpha: 1\n  m_Interactable: 1\n  m_BlocksRaycasts: 1\n  m_IgnoreParentGroups: 1\n";
    text += Mono( 512, 500, ScriptImage, plainImage.C_String() );
    text += GameObject( 600, "Deep", 610, 611 );
    text += RectTransform( 610, 600, 510, "", CRectSpec() );
    text += Mono( 611, 600, ScriptImage, plainImage.C_String() );
    return MakePrefab( text );
}

/** A canvas with sliced images of the built-in box sprite: with its centre, without it, and without it at a pixels per unit multiplier of 2 */
TText
MakeFramesPrefab( void )
{
    TText text = GameObject( 100, "Frames", 110, 111 );
    text += RectTransform( 110, 100, 0, "210,310,410,510,710", CRectSpec() );
    text += Canvas( 111, 100 );
    text += GameObject( 200, "Solid", 210, 211 );
    text += RectTransform( 210, 200, 110, "", CRectSpec() );
    text += Mono( 211, 200, ScriptImage, ImageMembers( BuiltinSprite( 10905 ), "r: 0, g: 0, b: 1, a: 1", 1, true ).C_String() );
    text += GameObject( 300, "Frame", 310, 311 );
    text += RectTransform( 310, 300, 110, "", CRectSpec() );
    text += Mono( 311, 300, ScriptImage, ImageMembers( BuiltinSprite( 10905 ), "r: 0, g: 0, b: 1, a: 1", 1, false ).C_String() );
    text += GameObject( 400, "FrameScaled", 410, 411 );
    text += RectTransform( 410, 400, 110, "", CRectSpec() );
    text += Mono( 411, 400, ScriptImage, ImageMembers( BuiltinSprite( 10905 ), "r: 0, g: 0, b: 1, a: 1", 1, false, "  m_PixelsPerUnitMultiplier: 2\n" ).C_String() );
    // a container without a Graphic with a picture below it, and a picture whose Raycast Target is off
    text += GameObject( 500, "Container", 510 );
    text += RectTransform( 510, 500, 110, "610", CRectSpec() );
    text += GameObject( 600, "Inside", 610, 611 );
    text += RectTransform( 610, 600, 510, "", CRectSpec() );
    text += Mono( 611, 600, ScriptImage, ImageMembers( "  m_Sprite: {fileID: 0}\n", "r: 1, g: 1, b: 1, a: 1", 0 ).C_String() );
    text += GameObject( 700, "Ghost", 710, 711 );
    text += RectTransform( 710, 700, 110, "", CRectSpec() );
    text += Mono( 711, 700, ScriptImage, ImageMembers( "  m_Sprite: {fileID: 0}\n", "r: 1, g: 1, b: 1, a: 1", 0 ).ReplaceSubstr( "m_RaycastTarget: 1", "m_RaycastTarget: 0" ).C_String() );
    return MakePrefab( text );
}

bool
WriteUiPackage( void )
{
    CORE::CDynamicBuffer png;
    if ( !MakeTestPng( 32, 32, 200, 100, 50, 255, png ) )
        return false;
    CTestUnityProject project;
    project.AddFolder( "Assets", "c1000000000000000000000000000020" );
    project.AddFolder( "Assets/UI", "c1000000000000000000000000000021" );
    project.AddBytes( "Assets/UI/Panel.png", GuidTexture, png, MakeMeta( GuidTexture, "TextureImporter:\n  spritePixelsToUnits: 100\n  spriteMode: 1\n  spriteBorder: {x: 8, y: 4, z: 12, w: 6}\n" ) );
    project.AddText( "Assets/UI/Menu.cs", GuidScript, "public class Menu {}\n", MakeMeta( GuidScript, "MonoImporter:\n  userData: \n" ) );
    project.AddText( "Assets/UI/Scaled.prefab", GuidScaled, MakeScaledPrefab(), MakeMeta( GuidScaled, "PrefabImporter:\n  userData: \n" ) );
    project.AddText( "Assets/UI/Widgets.prefab", GuidWidgets, MakeWidgetsPrefab(), MakeMeta( GuidWidgets, "PrefabImporter:\n  userData: \n" ) );
    project.AddText( "Assets/UI/Constant.prefab", GuidConstant, MakeConstantPrefab(), MakeMeta( GuidConstant, "PrefabImporter:\n  userData: \n" ) );
    project.AddText( "Assets/UI/Groups.prefab", GuidGroups, MakeGroupsPrefab(), MakeMeta( GuidGroups, "PrefabImporter:\n  userData: \n" ) );
    project.AddText( "Assets/UI/Plain.prefab", GuidPlain, MakePlainPrefab(), MakeMeta( GuidPlain, "PrefabImporter:\n  userData: \n" ) );
    project.AddText( "Assets/UI/Frames.prefab", GuidFrames, MakeFramesPrefab(), MakeMeta( GuidFrames, "PrefabImporter:\n  userData: \n" ) );
    return project.WritePackage( WorkDiskPath( PackagePath ) );
}

bool
OpenPack( CAssetPackContext& context, const CORE::CString& id )
{
    CAssetPackManifest manifest;
    manifest.id = id;
    manifest.source = "/work/canvas/ui.unitypackage";
    manifest.importer = "unity";
    manifest.intermediate = "/work/canvas/intermediate";
    return context.Open( manifest );
}

bool
ImportAsset( CAssetPackContext& context, CUnityImporter& importer, const CORE::CString& assetPath, CAssetScene& scene, CConversionReport& report )
{
    scene = CAssetScene();
    scene.name = CVfsPaths::StemOf( assetPath );
    CORE::CDataNode settings( "settings", GUCEF_DATATYPE_OBJECT );
    importer.GetDefaultSettings( settings );
    scene.settings = settings;
    report.Clear();
    report.SelectAsset( assetPath );
    return importer.Import( context.ToVfsPath( assetPath ), context, scene, report );
}

/** The widget with the name below a node of the layout, depth first */
const CORE::CDataNode*
FindWidget( const CORE::CDataNode& from, const CORE::CString& name )
{
    for ( CORE::CDataNode::const_iterator i = from.ConstBegin(); i != from.ConstEnd(); ++i )
    {
        const CORE::CDataNode* child = (*i);
        if ( child->GetName() == "Widget" )
        {
            if ( child->GetAttributeValue( "name" ).AsString() == name )
                return child;
            const CORE::CDataNode* below = FindWidget( *child, name );
            if ( GUCEF_NULL != below )
                return below;
        }
    }
    return GUCEF_NULL;
}

/** The value of a property of a widget node, empty when it has none */
CORE::CString
GetProperty( const CORE::CDataNode* widget, const char* name )
{
    if ( GUCEF_NULL == widget )
        return CORE::CString::Empty;
    for ( CORE::CDataNode::const_iterator i = widget->ConstBegin(); i != widget->ConstEnd(); ++i )
    {
        const CORE::CDataNode* child = (*i);
        if ( child->GetName() == "Property" && child->GetAttributeValue( "name" ).AsString() == name )
            return child->GetAttributeValue( "value" ).AsString();
    }
    return CORE::CString::Empty;
}

CORE::CString
GetAttribute( const CORE::CDataNode* widget, const char* name )
{
    return GUCEF_NULL == widget ? CORE::CString::Empty : widget->GetAttributeValue( name ).AsString();
}

/** The number of Widget children of a widget node */
UInt32
CountWidgets( const CORE::CDataNode* widget )
{
    UInt32 count = 0;
    if ( GUCEF_NULL != widget )
        for ( CORE::CDataNode::const_iterator i = widget->ConstBegin(); i != widget->ConstEnd(); ++i )
            if ( (*i)->GetName() == "Widget" )
                ++count;
    return count;
}

const CAssetDataObject*
FindLayout( const CAssetScene& scene )
{
    for ( size_t d=0; d<scene.dataObjects.size(); ++d )
        if ( scene.dataObjects[ d ].kind == CAssetDataObject::KindUiLayout )
            return &scene.dataObjects[ d ];
    return GUCEF_NULL;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformUnityCanvasTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetpluginUNITY.Canvas" );

    bool written = false;
    CAssetScene scaled;
    CConversionReport scaledReport;
    CAssetScene widgets;
    CConversionReport widgetsReport;
    const CAssetDataObject* scaledLayout = GUCEF_NULL;
    const CAssetDataObject* widgetLayout = GUCEF_NULL;

    GUCEF_TESTFW_TESTCASE( "Canvas: a package with canvases is written, indexed and its prefabs import" )
    try
    {
        written = WriteUiPackage();
        ASSERT_TRUE( written );
        CAssetPackContext context;
        ASSERT_TRUE( OpenPack( context, "canvaspack" ) );
        CUnityImporter importer;
        ASSERT_TRUE( importer.IndexPack( context ) );
        ASSERT_TRUE( importer.GetVersion() >= 7 );
        ASSERT_TRUE( ImportAsset( context, importer, "Assets/UI/Scaled.prefab", scaled, scaledReport ) );
        ASSERT_TRUE( ImportAsset( context, importer, "Assets/UI/Widgets.prefab", widgets, widgetsReport ) );
        scaledLayout = FindLayout( scaled );
        widgetLayout = FindLayout( widgets );
        ASSERT_TRUE( GUCEF_NULL != scaledLayout );
        ASSERT_TRUE( GUCEF_NULL != widgetLayout );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Layout object: one data object of the kind uiLayout with the name of the asset, the class Canvas and the layout format" )
    try
    {
        ASSERT_TRUE( GUCEF_NULL != scaledLayout );
        ASSERT_TRUE( 1 == scaled.dataObjects.size() );
        ASSERT_TRUE( scaledLayout->kind == "uiLayout" );
        ASSERT_TRUE( scaledLayout->name == "Scaled" );
        ASSERT_TRUE( scaledLayout->className == "Canvas" );
        ASSERT_TRUE( scaledLayout->sourcePath.EndsWith( "Assets/UI/Scaled.prefab" ) );
        ASSERT_TRUE( scaledLayout->payload.GetName() == "GUILayout" );
        ASSERT_TRUE( scaledLayout->payload.GetAttributeValue( "format" ).AsString() == "GUILayout" );
        ASSERT_TRUE( 1 == CountWidgets( &scaledLayout->payload ) );
        const CORE::CDataNode* root = FindWidget( scaledLayout->payload, "Scaled" );
        ASSERT_TRUE( GUCEF_NULL != root );
        ASSERT_TRUE( GetAttribute( root, "type" ) == "ScaledCanvas" );
        ASSERT_TRUE( GetAttribute( root, "position" ) == "0,0 0,0" );
        ASSERT_TRUE( GetAttribute( root, "size" ) == "1,0 1,0" );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "CanvasScaler: scale with screen size gives ScreenMatch, the reference size and the match" )
    try
    {
        ASSERT_TRUE( GUCEF_NULL != scaledLayout );
        const CORE::CDataNode* root = FindWidget( scaledLayout->payload, "Scaled" );
        ASSERT_TRUE( GetProperty( root, "ScaleMode" ) == "ScreenMatch" );
        ASSERT_TRUE( GetProperty( root, "ReferenceSize" ) == "1920,1080" );
        ASSERT_TRUE( GetProperty( root, "Match" ) == "0.25" );
        // what the scene keeps about the canvas
        const CORE::CDataNode& extras = scaled.nodes[ FindNode( scaled, "Scaled" ) ].extras;
        const CORE::CDataNode* canvas = extras.FindChild( "uiCanvas" );
        ASSERT_TRUE( GUCEF_NULL != canvas );
        ASSERT_TRUE( canvas->GetAttributeValue( "renderMode" ).AsString() == "ScreenSpaceOverlay" );
        ASSERT_TRUE( canvas->GetAttributeValue( "sortingOrder" ).AsInt32() == 3 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "CanvasScaler: the other modes give Expand and Constant with a factor, a canvas group gives opacity and interaction" )
    try
    {
        ASSERT_TRUE( GUCEF_NULL != widgetLayout );
        const CORE::CDataNode* hud = FindWidget( widgetLayout->payload, "Hud" );
        ASSERT_TRUE( GetProperty( hud, "ScaleMode" ) == "ScreenExpand" );
        ASSERT_TRUE( GetProperty( hud, "ReferenceSize" ) == "1280,720" );

        CAssetPackContext context;
        ASSERT_TRUE( OpenPack( context, "canvasconstant" ) );
        CUnityImporter importer;
        ASSERT_TRUE( importer.IndexPack( context ) );
        CAssetScene constant;
        CConversionReport report;
        ASSERT_TRUE( ImportAsset( context, importer, "Assets/UI/Constant.prefab", constant, report ) );
        const CAssetDataObject* layout = FindLayout( constant );
        ASSERT_TRUE( GUCEF_NULL != layout );
        const CORE::CDataNode* menu = FindWidget( layout->payload, "Menu" );
        ASSERT_TRUE( GetProperty( menu, "ScaleMode" ) == "Constant" );
        ASSERT_TRUE( GetProperty( menu, "ScaleFactor" ) == "2" );
        const CORE::CDataNode* faded = FindWidget( layout->payload, "Faded" );
        ASSERT_TRUE( GetProperty( faded, "Opacity" ) == "0.5" );
        ASSERT_TRUE( GetProperty( faded, "Enabled" ) == "false" );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "CanvasGroup: a group that does not block raycasts lets the pointer through for everything below it, up to a group that ignores the groups above it" )
    try
    {
        CAssetPackContext context;
        ASSERT_TRUE( OpenPack( context, "canvasgroups" ) );
        CUnityImporter importer;
        ASSERT_TRUE( importer.IndexPack( context ) );
        CAssetScene groups;
        CConversionReport report;
        ASSERT_TRUE( ImportAsset( context, importer, "Assets/UI/Groups.prefab", groups, report ) );
        const CAssetDataObject* layout = FindLayout( groups );
        ASSERT_TRUE( GUCEF_NULL != layout );
        ASSERT_TRUE( GetProperty( FindWidget( layout->payload, "Locked" ), "InputTransparent" ) == "true" );
        ASSERT_TRUE( GetProperty( FindWidget( layout->payload, "Inner" ), "InputTransparent" ) == "true" );
        ASSERT_TRUE( GetProperty( FindWidget( layout->payload, "Escape" ), "InputTransparent" ).IsNULLOrEmpty() );
        ASSERT_TRUE( GetProperty( FindWidget( layout->payload, "Deep" ), "InputTransparent" ).IsNULLOrEmpty() );
        ASSERT_TRUE( GetProperty( FindWidget( layout->payload, "Outside" ), "InputTransparent" ).IsNULLOrEmpty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Image: a sliced built-in box without its centre becomes a frame of the border of the sprite, a box with its centre stays a box, and only a Graphic with Raycast Target on is hit by a pointer" )
    try
    {
        CAssetPackContext context;
        ASSERT_TRUE( OpenPack( context, "canvasframes" ) );
        CUnityImporter importer;
        ASSERT_TRUE( importer.IndexPack( context ) );
        CAssetScene frames;
        CConversionReport report;
        ASSERT_TRUE( ImportAsset( context, importer, "Assets/UI/Frames.prefab", frames, report ) );
        const CAssetDataObject* layout = FindLayout( frames );
        ASSERT_TRUE( GUCEF_NULL != layout );

        const CORE::CDataNode* solid = FindWidget( layout->payload, "Solid" );
        ASSERT_TRUE( GUCEF_NULL != solid );
        ASSERT_TRUE( GetProperty( solid, "BackgroundColour" ) == "0,0,255,255" );
        ASSERT_TRUE( GetProperty( solid, "BorderColour" ).IsNULLOrEmpty() );

        // the border of the sprite is 10 pixels: the centre is see-through, the colour is the colour of the frame
        const CORE::CDataNode* frame = FindWidget( layout->payload, "Frame" );
        ASSERT_TRUE( GUCEF_NULL != frame );
        ASSERT_TRUE( GetProperty( frame, "BackgroundColour" ) == "0,0,0,0" );
        ASSERT_TRUE( GetProperty( frame, "BorderColour" ) == "0,0,255,255" );
        ASSERT_TRUE( GetProperty( frame, "BorderWidth" ) == "10" );
        ASSERT_TRUE( GetProperty( frame, "CornerRadii" ) == "8" );

        // only a Graphic with Raycast Target on is hit by a pointer: a container without one and a picture with it off let the pointer through
        ASSERT_TRUE( GetProperty( FindWidget( layout->payload, "Container" ), "InputTransparent" ) == "true" );
        ASSERT_TRUE( GetProperty( FindWidget( layout->payload, "Ghost" ), "InputTransparent" ) == "true" );
        ASSERT_TRUE( GetProperty( FindWidget( layout->payload, "Inside" ), "InputTransparent" ).IsNULLOrEmpty() );
        ASSERT_TRUE( GetProperty( FindWidget( layout->payload, "Solid" ), "InputTransparent" ).IsNULLOrEmpty() );

        // drawn at twice the pixels per unit the frame is half as wide
        const CORE::CDataNode* scaled = FindWidget( layout->payload, "FrameScaled" );
        ASSERT_TRUE( GUCEF_NULL != scaled );
        ASSERT_TRUE( GetProperty( scaled, "BorderWidth" ) == "5" );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RectTransform: top left, centre, stretch with margins and a stretch along the bottom give the exact positions and sizes" )
    try
    {
        ASSERT_TRUE( GUCEF_NULL != scaledLayout );
        const CORE::CDataNode* topLeft = FindWidget( scaledLayout->payload, "TopLeft" );
        ASSERT_TRUE( GUCEF_NULL != topLeft );
        ASSERT_TRUE( GetAttribute( topLeft, "position" ) == "0,10 0,20" );
        ASSERT_TRUE( GetAttribute( topLeft, "size" ) == "0,100 0,50" );

        const CORE::CDataNode* centre = FindWidget( scaledLayout->payload, "Centre" );
        ASSERT_TRUE( GetAttribute( centre, "position" ) == "0.5,-100 0.5,-50" );
        ASSERT_TRUE( GetAttribute( centre, "size" ) == "0,200 0,100" );

        const CORE::CDataNode* margins = FindWidget( scaledLayout->payload, "Margins" );
        ASSERT_TRUE( GetAttribute( margins, "position" ) == "0,10 0,20" );
        ASSERT_TRUE( GetAttribute( margins, "size" ) == "1,-20 1,-50" );

        const CORE::CDataNode* bar = FindWidget( scaledLayout->payload, "BottomBar" );
        ASSERT_TRUE( GetAttribute( bar, "position" ) == "0,20 1,-100" );
        ASSERT_TRUE( GetAttribute( bar, "size" ) == "1,-40 0,60" );
        ASSERT_TRUE( GetAttribute( bar, "type" ) == "Panel" );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Image: a sliced sprite is a panel with the picture and the insets of its border, and the layout lists the picture" )
    try
    {
        ASSERT_TRUE( GUCEF_NULL != widgetLayout );
        const CORE::CDataNode* panel = FindWidget( widgetLayout->payload, "Panel" );
        ASSERT_TRUE( GUCEF_NULL != panel );
        ASSERT_TRUE( GetAttribute( panel, "type" ) == "Panel" );
        ASSERT_TRUE( GetAttribute( panel, "size" ) == "0,300 0,200" );
        const CORE::CString alias = GetProperty( panel, "BackgroundImage" );
        ASSERT_FALSE( alias.IsNULLOrEmpty() );
        // left 8, top 6, right 12, bottom 4 of the border (x, y, z, w) = (left, bottom, right, top)
        ASSERT_TRUE( GetProperty( panel, "ImageInsets" ) == "8,6,12,4" );
        const CORE::CDataNode* resources = widgetLayout->payload.FindChild( "Resources" );
        ASSERT_TRUE( GUCEF_NULL != resources );
        bool found = false;
        for ( CORE::CDataNode::const_iterator i = resources->ConstBegin(); i != resources->ConstEnd(); ++i )
            if ( (*i)->GetName() == "Image" && (*i)->GetAttributeValue( "alias" ).AsString() == alias && (*i)->GetAttributeValue( "path" ).AsString().EndsWith( "Assets/UI/Panel.png" ) )
                found = true;
        ASSERT_TRUE( found );
        // the picture is a reference of the data object
        bool referenced = false;
        for ( size_t r=0; r<widgetLayout->references.size(); ++r )
            if ( widgetLayout->references[ r ].kind == CAssetReference::KindUsesTexture && widgetLayout->references[ r ].target.EndsWith( "Assets/UI/Panel.png" ) )
                referenced = true;
        ASSERT_TRUE( referenced );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "TextMeshPro: a text is a label with its text, size, colour, alignment and the default font reported" )
    try
    {
        ASSERT_TRUE( GUCEF_NULL != widgetLayout );
        const CORE::CDataNode* title = FindWidget( widgetLayout->payload, "Title" );
        ASSERT_TRUE( GUCEF_NULL != title );
        ASSERT_TRUE( GetAttribute( title, "type" ) == "Label" );
        ASSERT_TRUE( GetProperty( title, "Text" ) == "Hello" );
        ASSERT_TRUE( GetProperty( title, "FontSize" ) == "24" );
        ASSERT_TRUE( GetProperty( title, "TextColour" ) == "255,0,0,255" );
        ASSERT_TRUE( GetProperty( title, "HTextAlign" ) == "Center" );
        ASSERT_TRUE( GetProperty( title, "VTextAlign" ) == "Center" );
        ASSERT_TRUE( GetAttribute( title, "position" ) == "0.5,-200 0,10" );
        ASSERT_TRUE( GetAttribute( title, "size" ) == "0,400 0,40" );
        ASSERT_TRUE( CountItems( widgetsReport, REPORTITEM_APPROXIMATION, "font" ) > 0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Button: the persistent call is a binding, the colour is the background and the centred text child is the text of the button" )
    try
    {
        ASSERT_TRUE( GUCEF_NULL != widgetLayout );
        const CORE::CDataNode* start = FindWidget( widgetLayout->payload, "Start" );
        ASSERT_TRUE( GUCEF_NULL != start );
        ASSERT_TRUE( GetAttribute( start, "type" ) == "Button" );
        ASSERT_TRUE( GetProperty( start, "BackgroundColour" ) == "51,102,153,255" );
        ASSERT_TRUE( GetProperty( start, "Text" ) == "Start" );
        ASSERT_TRUE( 0 == CountWidgets( start ) );
        const CORE::CString bindings = GetProperty( start, "Bindings" );
        ASSERT_FALSE( bindings.IsNULLOrEmpty() );
        CORE::CString eventName, handler;
        CORE::CString::StringVector arguments;
        ASSERT_TRUE( GUI::CUiEventBindings::ParseBinding( bindings, eventName, handler, arguments ) );
        ASSERT_TRUE( eventName == "Clicked" );
        ASSERT_TRUE( handler == "Game.MenuController.OnStart" );
        ASSERT_TRUE( 1 == arguments.size() && arguments[ 0 ] == "5" );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Toggle: a check box with the state and the text, its box, mark and label are not widgets of their own" )
    try
    {
        ASSERT_TRUE( GUCEF_NULL != widgetLayout );
        const CORE::CDataNode* sound = FindWidget( widgetLayout->payload, "Sound" );
        ASSERT_TRUE( GUCEF_NULL != sound );
        ASSERT_TRUE( GetAttribute( sound, "type" ) == "Checkbox" );
        ASSERT_TRUE( GetProperty( sound, "Checked" ) == "true" );
        ASSERT_TRUE( GetProperty( sound, "Text" ) == "Sound" );
        ASSERT_TRUE( 0 == CountWidgets( sound ) );
        ASSERT_TRUE( CountItems( widgetsReport, REPORTITEM_APPROXIMATION, "built-in sprite" ) > 0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Slider and Scrollbar: values, orientation and thumb of the parts, a bottom to top direction is reported" )
    try
    {
        ASSERT_TRUE( GUCEF_NULL != widgetLayout );
        const CORE::CDataNode* volume = FindWidget( widgetLayout->payload, "Volume" );
        ASSERT_TRUE( GUCEF_NULL != volume );
        ASSERT_TRUE( GetAttribute( volume, "type" ) == "Slider" );
        ASSERT_TRUE( GetProperty( volume, "Min" ) == "0" );
        ASSERT_TRUE( GetProperty( volume, "Max" ) == "10" );
        ASSERT_TRUE( GetProperty( volume, "Value" ) == "3" );
        ASSERT_TRUE( GetProperty( volume, "Step" ) == "1" );
        ASSERT_TRUE( GetProperty( volume, "Orientation" ) == "Horizontal" );
        ASSERT_TRUE( GetProperty( volume, "ThumbSize" ) == "20" );
        ASSERT_TRUE( GetProperty( volume, "TrackColour" ) == "51,51,51,255" );
        ASSERT_TRUE( 0 == CountWidgets( volume ) );

        const CORE::CDataNode* bar = FindWidget( widgetLayout->payload, "Bar" );
        ASSERT_TRUE( GUCEF_NULL != bar );
        ASSERT_TRUE( GetAttribute( bar, "type" ) == "Scrollbar" );
        ASSERT_TRUE( GetProperty( bar, "Orientation" ) == "Vertical" );
        ASSERT_TRUE( GetProperty( bar, "Value" ) == "0.5" );
        ASSERT_TRUE( GetProperty( bar, "PageSize" ) == "0.3" );
        ASSERT_TRUE( 0 == CountWidgets( bar ) );
        ASSERT_TRUE( CountItems( widgetsReport, REPORTITEM_APPROXIMATION, "bottom to top" ) > 0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "InputField and Dropdown: the text, the limit and the choices, with the text, placeholder and template taken over" )
    try
    {
        ASSERT_TRUE( GUCEF_NULL != widgetLayout );
        const CORE::CDataNode* name = FindWidget( widgetLayout->payload, "Name" );
        ASSERT_TRUE( GUCEF_NULL != name );
        ASSERT_TRUE( GetAttribute( name, "type" ) == "Editbox" );
        ASSERT_TRUE( GetProperty( name, "Text" ) == "Bob" );
        ASSERT_TRUE( GetProperty( name, "MaxLength" ) == "12" );
        ASSERT_TRUE( 0 == CountWidgets( name ) );
        const CORE::CDataNode* facts = name->FindChild( "UnityFacts" );
        ASSERT_TRUE( GUCEF_NULL != facts );
        ASSERT_TRUE( facts->GetAttributeValue( "placeholder" ).AsString() == "Enter name" );

        const CORE::CDataNode* choice = FindWidget( widgetLayout->payload, "Choice" );
        ASSERT_TRUE( GUCEF_NULL != choice );
        ASSERT_TRUE( GetAttribute( choice, "type" ) == "Combobox" );
        ASSERT_TRUE( GetProperty( choice, "Items" ) == "A\nB\nC" );
        ASSERT_TRUE( GetProperty( choice, "SelectedIndex" ) == "1" );
        ASSERT_TRUE( GetProperty( choice, "Text" ) == "B" );
        ASSERT_TRUE( 0 == CountWidgets( choice ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "LayoutGroup: padding, spacing and slots of a row; a column with unequal padding is a box in a box that fits its content" )
    try
    {
        ASSERT_TRUE( GUCEF_NULL != widgetLayout );
        const CORE::CDataNode* row = FindWidget( widgetLayout->payload, "Row" );
        ASSERT_TRUE( GUCEF_NULL != row );
        ASSERT_TRUE( GetAttribute( row, "type" ) == "HBox" );
        ASSERT_TRUE( GetProperty( row, "Padding" ) == "4" );
        ASSERT_TRUE( GetProperty( row, "Spacing" ) == "6" );
        const CORE::CDataNode* icon = FindWidget( *row, "Icon" );
        ASSERT_TRUE( GUCEF_NULL != icon );
        ASSERT_TRUE( GetAttribute( icon, "size" ) == "0,32 0,32" );
        ASSERT_TRUE( GetAttribute( icon, "position" ).IsNULLOrEmpty() );
        ASSERT_TRUE( GetProperty( icon, "SlotFill" ).IsNULLOrEmpty() );
        const CORE::CDataNode* fill = FindWidget( *row, "Fill" );
        ASSERT_TRUE( GUCEF_NULL != fill );
        ASSERT_TRUE( GetProperty( fill, "SlotFill" ) == "1" );
        ASSERT_TRUE( GetProperty( fill, "BackgroundColour" ) == "0,255,0,255" );

        const CORE::CDataNode* content = FindWidget( widgetLayout->payload, "Content" );
        ASSERT_TRUE( GUCEF_NULL != content );
        ASSERT_TRUE( GetAttribute( content, "type" ) == "VBox" );
        ASSERT_TRUE( GetProperty( content, "AutoHeight" ) == "true" );
        const CORE::CDataNode* layout = FindWidget( *content, "Layout" );
        ASSERT_TRUE( GUCEF_NULL != layout );
        ASSERT_TRUE( GetAttribute( layout, "type" ) == "VBox" );
        ASSERT_TRUE( GetProperty( layout, "SlotPadding" ) == "10,2,10,2" );
        ASSERT_TRUE( GetProperty( layout, "Spacing" ) == "4" );
        ASSERT_TRUE( 2 == CountWidgets( layout ) );
        const CORE::CDataNode* first = FindWidget( *layout, "Line1" );
        ASSERT_TRUE( GetAttribute( first, "type" ) == "Label" );
        ASSERT_TRUE( GetProperty( first, "Text" ) == "First" );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ScrollRect: a panel around a scroll panel for the viewport, its scroll bar is the scroll bar of the panel and its mask clips" )
    try
    {
        ASSERT_TRUE( GUCEF_NULL != widgetLayout );
        const CORE::CDataNode* scroll = FindWidget( widgetLayout->payload, "Scroll" );
        ASSERT_TRUE( GUCEF_NULL != scroll );
        ASSERT_TRUE( GetAttribute( scroll, "type" ) == "Panel" );
        ASSERT_TRUE( 1 == CountWidgets( scroll ) );
        const CORE::CDataNode* viewport = FindWidget( *scroll, "Viewport" );
        ASSERT_TRUE( GUCEF_NULL != viewport );
        ASSERT_TRUE( GetAttribute( viewport, "type" ) == "ScrollPanel" );
        ASSERT_TRUE( GetProperty( viewport, "Clip" ) == "true" );
        ASSERT_TRUE( GetProperty( viewport, "ScrollBarWidth" ) == "20" );
        ASSERT_TRUE( GetProperty( viewport, "TrackColour" ) == "26,26,26,255" );
        ASSERT_TRUE( GetProperty( viewport, "ThumbColour" ) == "204,204,204,255" );
        ASSERT_TRUE( 1 == CountWidgets( viewport ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Unknown components: a script of the game is kept as a fact of the widget and reported, not dropped" )
    try
    {
        ASSERT_TRUE( GUCEF_NULL != widgetLayout );
        const CORE::CDataNode* scripted = FindWidget( widgetLayout->payload, "Scripted" );
        ASSERT_TRUE( GUCEF_NULL != scripted );
        ASSERT_TRUE( GetAttribute( scripted, "type" ) == "Panel" );
        const CORE::CDataNode* facts = scripted->FindChild( "UnityFacts" );
        ASSERT_TRUE( GUCEF_NULL != facts );
        ASSERT_TRUE( facts->GetAttributeValue( "engine" ).AsString() == "unity" );
        ASSERT_FALSE( facts->GetAttributeValue( "component1" ).AsString().IsNULLOrEmpty() );
        ASSERT_TRUE( CountItems( widgetsReport, REPORTITEM_INFO, "no counterpart in the layout" ) > 0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Validation: the layouts pass the validation of gucefGUI, the file name chooses the codec and the layout reads back" )
    try
    {
        ASSERT_TRUE( GUCEF_NULL != widgetLayout );
        ASSERT_TRUE( GUCEF_NULL != scaledLayout );
        GUI::CFormLayout::TStringVector problems;
        ASSERT_TRUE( GUI::CFormLayout::Validate( widgetLayout->payload, problems ) );
        ASSERT_TRUE( problems.empty() );
        ASSERT_TRUE( GUI::CFormLayout::Validate( scaledLayout->payload, problems ) );
        ASSERT_TRUE( 0 == CountItems( widgetsReport, REPORTITEM_WARNING, "layout has a problem" ) );

        const CORE::CString fileName = CDataFileCodec::MakeFileName( widgetLayout->name, "guilayout", "json" );
        ASSERT_TRUE( fileName == "Widgets.guilayout.json" );
        ASSERT_TRUE( CDataFileCodec::GetCodecName( fileName ) == "json" );
        ASSERT_TRUE( CDataFileCodec::IsCodecAvailable( fileName ) );
        CORE::CDynamicBuffer bytes;
        ASSERT_TRUE( CDataFileCodec::ToBuffer( widgetLayout->payload, fileName, bytes ) );
        ASSERT_TRUE( bytes.GetDataSize() > 0 );
        CORE::CDataNode again;
        ASSERT_TRUE( CDataFileCodec::FromBuffer( bytes, fileName, again ) );
        GUI::CFormLayout::TStringVector problemsAgain;
        const CORE::CDataNode* root = GUI::CFormLayout::FindLayoutRoot( again );
        ASSERT_TRUE( GUCEF_NULL != root );
        ASSERT_TRUE( GUI::CFormLayout::Validate( *root, problemsAgain ) );
        const CORE::CDataNode* start = FindWidget( *root, "Start" );
        ASSERT_TRUE( GetAttribute( start, "type" ) == "Button" );
        ASSERT_TRUE( GetProperty( start, "Text" ) == "Start" );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "No UI: a prefab without a canvas converts no layout" )
    try
    {
        ASSERT_TRUE( written );
        CAssetPackContext context;
        ASSERT_TRUE( OpenPack( context, "canvasplain" ) );
        CUnityImporter importer;
        ASSERT_TRUE( importer.IndexPack( context ) );
        CAssetScene plain;
        CConversionReport report;
        ASSERT_TRUE( ImportAsset( context, importer, "Assets/UI/Plain.prefab", plain, report ) );
        ASSERT_TRUE( 0 == plain.dataObjects.size() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}
