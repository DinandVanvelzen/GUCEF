/*
 *  assetpluginUNITY: the uGUI canvases of a scene as a GUILayout document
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

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYCANVASCONVERTER_H
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYCANVASCONVERTER_H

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

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYPROJECT_H
#include "assetpluginUNITY_CUnityProject.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYPROJECT_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYPROJECT_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYUITREE_H
#include "assetpluginUNITY_CUnityUiTree.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYUITREE_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYUITREE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYUIBUILDCONTEXT_H
#include "assetpluginUNITY_CUnityUiBuildContext.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYUIBUILDCONTEXT_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYUIBUILDCONTEXT_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYUILAYOUTMAPPER_H
#include "assetpluginUNITY_CUnityUiLayoutMapper.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYUILAYOUTMAPPER_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYUILAYOUTMAPPER_H ? */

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
 *  Converts the uGUI canvases of a scene or prefab that the importer has read into a GUILayout document: a data object of the kind
 *  uiLayout, which the cook step writes as "<name>.guilayout.<codec>".
 *
 *  A root Canvas becomes a ScaledCanvas widget with the mode of its CanvasScaler; the RectTransforms become the Position and Size of the
 *  widgets with the anchors as the relative part and the offsets as the pixels; Image, Text, Button, Toggle, Slider, Scrollbar, ScrollRect,
 *  InputField, Dropdown and the layout groups become the widgets and slots of gucefGUI. A scene with several canvases (or UI without
 *  a canvas) gets an Overlay around them, as the first widget of a layout is the only one a form loads. What the layout has no
 *  property for stays with the widget as facts (the node UnityFacts) and is reported; the nodes the importer keeps in the scene are not changed.
 *
 *  The RectTransforms and the file IDs of the components are read from the extras of the nodes (CUnityRectTransform, the "components"
 *  of the extras): the importer records them.
 */
class GUCEF_ASSETPLUGIN_UNITY_EXPORT_CPP CUnityCanvasConverter
{
    public:

    explicit CUnityCanvasConverter( CUnityProject& project );

    ~CUnityCanvasConverter();

    /** Adds the layout of the UI of the scene of the project as a data object of the scene; the number of data objects added: 0 when the scene has no UI */
    UInt32 Convert( void );

    private:

    CUnityCanvasConverter( const CUnityCanvasConverter& src );              /**< not implemented */
    CUnityCanvasConverter& operator=( const CUnityCanvasConverter& src );   /**< not implemented */

    typedef GUCEF::map< const CORE::CDataNode*, CORE::CString::StringSet > TNameMap;

    CORE::CString MakeName( CORE::CDataNode& parent, const CORE::CString& wanted );

    CORE::CDataNode* AddWidget( CORE::CDataNode& parent, const CORE::CString& type, const CORE::CString& wanted );

    CORE::CDataNode* BuildCanvas( CORE::CDataNode& parent, UInt32 node );

    CORE::CDataNode* BuildDetachedRoot( CORE::CDataNode& parent, UInt32 node );

    void BuildChildren( CORE::CDataNode& widget, UInt32 node );

    CORE::CDataNode* BuildNode( CORE::CDataNode& parent, UInt32 node, const CUnityUiSlot* slot );

    void BuildGroupChildren( CORE::CDataNode& box, UInt32 node, const CUnityUiComponent& group, const GUCEF::vector< UInt32 >& placed );

    void ApplyCanvas( UInt32 node, CORE::CDataNode& widget );

    bool BlocksRaycasts( UInt32 node ) const;
    void ApplyCommon( UInt32 node, CORE::CDataNode& widget, bool isRoot );

    void ApplyRenderTransform( UInt32 node, CORE::CDataNode& widget );

    void SetPlace( CORE::CDataNode& widget, const CORE::CString& position, const CORE::CString& size ) const;

    CUnityProject& m_project;
    CUnityUiBuildContext* m_context;
    TNameMap m_names;
    GUCEF::vector< bool > m_isViewport;
    GUCEF::vector< Int32 > m_viewportOwner;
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

#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYCANVASCONVERTER_H ? */
