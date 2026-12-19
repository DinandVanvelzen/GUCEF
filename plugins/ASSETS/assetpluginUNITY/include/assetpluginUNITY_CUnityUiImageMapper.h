/*
 *  assetpluginUNITY: the Image and RawImage components as the look of widgets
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

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYUIIMAGEMAPPER_H
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYUIIMAGEMAPPER_H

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

#ifndef GUCEF_GUI_EWIDGETPROPERTY_H
#include "gucefGUI_EWidgetProperty.h"
#define GUCEF_GUI_EWIDGETPROPERTY_H
#endif /* GUCEF_GUI_EWIDGETPROPERTY_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYUICOMPONENT_H
#include "assetpluginUNITY_CUnityUiComponent.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYUICOMPONENT_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYUICOMPONENT_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYUISPRITE_H
#include "assetpluginUNITY_CUnityUiSprite.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYUISPRITE_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYUISPRITE_H ? */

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

/** How a graphic of the UI (Image, RawImage) is drawn in the layout */
enum EUnityUiImageLook
{
    UNITYUI_LOOK_NONE = 0 ,     /**< nothing is drawn: no sprite and no colour, or a built-in sprite the layout draws itself */
    UNITYUI_LOOK_BOX      ,     /**< a coloured box, rounded for a built-in sprite: the background of a panel */
    UNITYUI_LOOK_NINESLICE,     /**< a picture drawn in nine parts: the background picture of a panel with insets */
    UNITYUI_LOOK_PICTURE        /**< a picture drawn over the whole widget: an image frame, also for tiled and filled images */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The Image and RawImage components of the UI as the look of widgets: a plain colour or a built-in sprite as a coloured (rounded)
 *  box, a sliced sprite as a background picture with insets, a simple, tiled or filled sprite as an image frame with the scale mode and
 *  fill properties of the layout, a sprite sheet sprite as the SubRect of the picture. What a widget has no property for (the tint of
 *  a background picture, a hole in the middle of a sliced picture) is kept as facts and reported.
 */
class GUCEF_ASSETPLUGIN_UNITY_EXPORT_CPP CUnityUiImageMapper
{
    public:

    /** The look of the graphic; 'sprite' holds the sprite it names. A sprite that is not in the package is reported */
    static EUnityUiImageLook GetLook( CUnityUiBuildContext& context, UInt32 node, const CUnityUiComponent& graphic, CUnityUiSprite& sprite );

    /**
     *  Sets the look of a widget that draws a box (Panel, Button, Editbox, Combobox, ScrollPanel): BackgroundColour, and for a picture the
     *  property 'imageProperty' (BackgroundImage, NormalImage) with ImageInsets. A picture look of the graphic becomes the picture of the box too.
     */
    static void ApplyBox( CUnityUiBuildContext& context, UInt32 node, const CUnityUiComponent& graphic, CORE::CDataNode& widget, GUI::EWidgetProperty imageProperty );

    /** Sets Image, SubRect, ScaleMode, Tint and the fill of an image frame from the graphic; a graphic without a picture gives BackgroundColour */
    static void ApplyPicture( CUnityUiBuildContext& context, UInt32 node, const CUnityUiComponent& graphic, CORE::CDataNode& widget );

    /** The alias of the picture of a sprite in the layout, registering it; empty for a built-in sprite or one that is not in the package */
    static CORE::CString GetImageAlias( CUnityUiBuildContext& context, const CUnityUiSprite& sprite );

    /** The colour (m_Color) of the graphic as "r,g,b,a" */
    static CORE::CString GetColourText( const CUnityUiComponent& graphic );

    /** Whether the colour (m_Color) of the graphic is opaque white: the picture is shown as it is */
    static bool IsWhite( const CUnityUiComponent& graphic );

    private:

    CUnityUiImageMapper( void );    /**< not implemented */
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

#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYUIIMAGEMAPPER_H ? */
