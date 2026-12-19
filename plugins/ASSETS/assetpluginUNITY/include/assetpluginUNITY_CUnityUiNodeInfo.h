/*
 *  assetpluginUNITY: a node of a scene as the UI conversion sees it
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

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYUINODEINFO_H
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYUINODEINFO_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYRECTTRANSFORM_H
#include "assetpluginUNITY_CUnityRectTransform.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYRECTTRANSFORM_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYRECTTRANSFORM_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYUICOMPONENT_H
#include "assetpluginUNITY_CUnityUiComponent.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYUICOMPONENT_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYUICOMPONENT_H ? */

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

/** A node of the scene as the UI sees it: its rectangle, whether it is active and its UI components */
class GUCEF_ASSETPLUGIN_UNITY_EXPORT_CPP CUnityUiNodeInfo
{
    public:

    typedef GUCEF::vector< CUnityUiComponent > TComponentVector;

    Int32 node;                         /**< the index in the scene */
    Int32 parent;                       /**< the index of the parent, -1 for a root */
    GUCEF::vector< UInt32 > children;   /**< the indices of the children, in sibling order */
    CORE::CString name;
    bool isActive;                      /**< the GameObject is active */
    bool hasRect;                       /**< the node has a RectTransform */
    CUnityRectTransform rect;
    TComponentVector components;        /**< the components that are not Transforms, in the order of the file */

    CUnityUiNodeInfo( void );

    /** Reads the node of a scene: the rectangle, the activity and the components of its extras */
    void Read( const ASSETCONVERTER::CAssetScene& scene, UInt32 nodeIndex );

    /** The first component of the kind, NULL when the node has none */
    const CUnityUiComponent* Find( EUnityUiKind kind ) const;

    bool Has( EUnityUiKind kind ) const;

    /** The Image, RawImage, Text or TextMeshProUGUI of the node, NULL when it has none that is enabled */
    const CUnityUiComponent* FindGraphic( void ) const;

    /** Whether the node has any UI component (a component of the table, not a script of the game) */
    bool HasUiComponent( void ) const;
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

#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYUINODEINFO_H ? */
