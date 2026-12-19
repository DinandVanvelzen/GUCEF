/*
 *  assetpluginUNITY: the RectTransform of a UI object and its conversion to layout positions and sizes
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

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYRECTTRANSFORM_H
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYRECTTRANSFORM_H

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

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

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
 *  The RectTransform of a UI object: the anchors, the pivot, the anchored position and the size delta, with the local scale and
 *  rotation of the transform. Unity's y axis grows up, the UI layouts of gucefGUI grow down; the conversions here are exact:
 *
 *      offsetMin = anchoredPosition - sizeDelta * pivot,  offsetMax = offsetMin + sizeDelta
 *      x: position = ( anchorMin.x, offsetMin.x ),          size = ( anchorMax.x - anchorMin.x, offsetMax.x - offsetMin.x )
 *      y: position = ( 1 - anchorMax.y, -offsetMax.y ),     size = ( anchorMax.y - anchorMin.y, offsetMax.y - offsetMin.y )
 *
 *  as pairs "relative,pixels" of the size of the parent. The importer of prefabs and scenes keeps the rectangle of a RectTransform in
 *  the member "rectTransform" of the extras of its node (Record()); Read() takes it back with the scale and rotation of the node.
 */
class GUCEF_ASSETPLUGIN_UNITY_EXPORT_CPP CUnityRectTransform
{
    public:

    static const char* const MemberName;    /**< "rectTransform": the member of the extras of a node */

    Int64 fileId;                   /**< the file ID of the RectTransform document, 0 when it is not known */
    Float32 anchorMin[ 2 ];
    Float32 anchorMax[ 2 ];
    Float32 anchoredPosition[ 2 ];
    Float32 sizeDelta[ 2 ];
    Float32 pivot[ 2 ];
    Float32 scale[ 3 ];             /**< m_LocalScale */
    Float32 rotation[ 4 ];           /**< m_LocalRotation as x, y, z, w */

    /** The Unity defaults: anchors and pivot at the middle, no size, no rotation, scale 1 */
    CUnityRectTransform( void );

    /**
     *  Writes the members of the RectTransform mapping 'body' (document 'fileId') into the extras of a node. False, with nothing
     *  written, when the body is no RectTransform (a Transform has no anchors).
     */
    static bool Record( Int64 fileId, const CORE::CDataNode& body, CORE::CDataNode& nodeExtras );

    /** Reads what Record() wrote and the scale and rotation of the node; false when the node has no RectTransform */
    bool Read( const ASSETCONVERTER::CAssetNode& node );

    /** The offsets of the rectangle from its anchors in Unity's axes (y up) */
    void GetOffsets( Float32 offsetMin[ 2 ], Float32 offsetMax[ 2 ] ) const;

    /** Whether the anchors of an axis (0 x, 1 y) are apart: the rectangle stretches with the parent along it */
    bool IsStretched( UInt32 axis ) const;

    /** The position in the parent as the layout property: "relX,pixelsX relY,pixelsY"; 'rounded' is set when a pixel value moved by rounding */
    CORE::CString GetPositionText( bool& rounded ) const;

    /** The size as the layout property: "relX,pixelsX relY,pixelsY" */
    CORE::CString GetSizeText( bool& rounded ) const;

    /** The rectangle with its offsets moved in by the margins left, top (down), right and bottom in pixels: the area a margin leaves */
    CUnityRectTransform GetInset( Float32 left, Float32 top, Float32 right, Float32 bottom ) const;

    /** The rotation about the axis out of the screen in degrees, positive counter clockwise as Unity has it; false when the rotation turns about another axis too */
    bool GetPlanarRotation( Float32& degrees ) const;

    /** Whether the local scale is not 1 in x or y, or the rotation is not the identity */
    bool HasRenderTransform( void ) const;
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

#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYRECTTRANSFORM_H ? */
