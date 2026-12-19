/*
 *  assetpluginUNITY: the text of the UI as the properties of layout widgets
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

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYUITEXTMAPPER_H
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYUITEXTMAPPER_H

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

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYRECTTRANSFORM_H
#include "assetpluginUNITY_CUnityRectTransform.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYRECTTRANSFORM_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYRECTTRANSFORM_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYUICOMPONENT_H
#include "assetpluginUNITY_CUnityUiComponent.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYUICOMPONENT_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYUICOMPONENT_H ? */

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
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Which text properties the widget that takes the text has */
enum EUnityUiTextStyleSet
{
    UNITYUI_TEXTSTYLE_FULL = 0 ,    /**< Font, TextColour and the style properties (Label, Button) */
    UNITYUI_TEXTSTYLE_BASIC         /**< Font and TextColour only (Editbox, Combobox): what else the text has is kept as facts */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The text of the UI: Text (legacy) and TextMeshProUGUI components as the properties of Label widgets and of the widgets that
 *  show text: the font (the source font file of a TextMeshPro font asset, else a file of the pack), its size, auto size, style,
 *  colour, alignment, wrapping, overflow, margins and character spacing; the Outline and Shadow components of the node as the shadow
 *  and outline of the text. What the layout has no property for (line and paragraph spacing, rich text tags, gradients, the effects of
 *  a TextMeshPro material, justified alignment) is kept as facts of the widget and reported.
 */
class GUCEF_ASSETPLUGIN_UNITY_EXPORT_CPP CUnityUiTextMapper
{
    public:

    /** Sets Text, the alignment, wrapping and overflow of a Label from a text component, and what ApplyStyle() sets; a TextMeshPro margin shrinks 'rect' */
    static void ApplyLabel( CUnityUiBuildContext& context, UInt32 node, const CUnityUiComponent& text, CORE::CDataNode& widget, CUnityRectTransform& rect );

    /** Sets the font, size, colour, style, spacing and auto size of a text component on a widget */
    static void ApplyStyle( CUnityUiBuildContext& context, UInt32 node, const CUnityUiComponent& text, CORE::CDataNode& widget, EUnityUiTextStyleSet set );

    /** Sets the shadow and outline of the text from the Shadow and Outline components of the node */
    static void ApplyEffects( CUnityUiBuildContext& context, UInt32 node, CORE::CDataNode& widget );

    /** The text of a text component (m_Text or m_text) */
    static CORE::CString GetText( const CUnityUiComponent& text );

    /** The colour of the text component as "r,g,b,a" */
    static CORE::CString GetColourText( const CUnityUiComponent& text );

    /** Whether the text is centred horizontally and vertically in its rectangle (the alignment of the text of a button) */
    static bool IsCentered( const CUnityUiComponent& text );

    /** The style words of the font style of a component ("Bold,Italic"), empty for the plain style */
    static CORE::CString GetStyleText( const CUnityUiComponent& text );

    private:

    CUnityUiTextMapper( void ); /**< not implemented */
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

#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYUITEXTMAPPER_H ? */
