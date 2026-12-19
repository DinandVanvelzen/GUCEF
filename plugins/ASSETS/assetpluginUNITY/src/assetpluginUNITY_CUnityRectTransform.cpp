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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <math.h>
#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "gucefMATH_quaternions.h"

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLREADER_H
#include "assetpluginUNITY_CUnityYamlReader.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYUINUMBERS_H
#include "assetpluginUNITY_CUnityUiNumbers.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYUINUMBERS_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYUINUMBERS_H ? */

#include "assetpluginUNITY_CUnityRectTransform.h"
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
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const char* const CUnityRectTransform::MemberName = "rectTransform";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CUnityRectTransform::CUnityRectTransform( void )
    : fileId( 0 )
{GUCEF_TRACE;

    anchorMin[ 0 ] = anchorMin[ 1 ] = 0.5f;
    anchorMax[ 0 ] = anchorMax[ 1 ] = 0.5f;
    anchoredPosition[ 0 ] = anchoredPosition[ 1 ] = 0.0f;
    sizeDelta[ 0 ] = sizeDelta[ 1 ] = 0.0f;
    pivot[ 0 ] = pivot[ 1 ] = 0.5f;
    scale[ 0 ] = scale[ 1 ] = scale[ 2 ] = 1.0f;
    rotation[ 0 ] = rotation[ 1 ] = rotation[ 2 ] = 0.0f;
    rotation[ 3 ] = 1.0f;
}

/*-------------------------------------------------------------------------*/

bool
CUnityRectTransform::Record( Int64 fileId, const CORE::CDataNode& body, CORE::CDataNode& nodeExtras )
{GUCEF_TRACE;

    if ( GUCEF_NULL == body.FindChild( "m_AnchorMin" ) && GUCEF_NULL == body.FindChild( "m_SizeDelta" ) )
        return false;

    Float32 min[ 2 ] = { 0.5f, 0.5f };
    Float32 max[ 2 ] = { 0.5f, 0.5f };
    Float32 position[ 2 ] = { 0.0f, 0.0f };
    Float32 size[ 2 ] = { 0.0f, 0.0f };
    Float32 center[ 2 ] = { 0.5f, 0.5f };
    CUnityYamlReader::GetComponents( body, "m_AnchorMin", "xy", min );
    CUnityYamlReader::GetComponents( body, "m_AnchorMax", "xy", max );
    CUnityYamlReader::GetComponents( body, "m_AnchoredPosition", "xy", position );
    CUnityYamlReader::GetComponents( body, "m_SizeDelta", "xy", size );
    CUnityYamlReader::GetComponents( body, "m_Pivot", "xy", center );

    CORE::CDataNode* rect = nodeExtras.FindOrAddChild( MemberName, GUCEF_DATATYPE_OBJECT );
    rect->SetAttribute( "fileId", CORE::Int64ToString( fileId ) );
    rect->SetAttribute( "anchorMinX", min[ 0 ] );
    rect->SetAttribute( "anchorMinY", min[ 1 ] );
    rect->SetAttribute( "anchorMaxX", max[ 0 ] );
    rect->SetAttribute( "anchorMaxY", max[ 1 ] );
    rect->SetAttribute( "anchoredPositionX", position[ 0 ] );
    rect->SetAttribute( "anchoredPositionY", position[ 1 ] );
    rect->SetAttribute( "sizeDeltaX", size[ 0 ] );
    rect->SetAttribute( "sizeDeltaY", size[ 1 ] );
    rect->SetAttribute( "pivotX", center[ 0 ] );
    rect->SetAttribute( "pivotY", center[ 1 ] );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUnityRectTransform::Read( const ASSETCONVERTER::CAssetNode& node )
{GUCEF_TRACE;

    const CORE::CDataNode* rect = node.extras.FindChild( MemberName );
    if ( GUCEF_NULL == rect )
        return false;

    fileId = 0;
    CUnityYamlReader::ParseInt64( rect->GetAttributeValueOrChildValueByName( "fileId" ).AsString(), fileId );
    anchorMin[ 0 ] = CUnityYamlReader::GetFloat( *rect, "anchorMinX", 0.5f );
    anchorMin[ 1 ] = CUnityYamlReader::GetFloat( *rect, "anchorMinY", 0.5f );
    anchorMax[ 0 ] = CUnityYamlReader::GetFloat( *rect, "anchorMaxX", 0.5f );
    anchorMax[ 1 ] = CUnityYamlReader::GetFloat( *rect, "anchorMaxY", 0.5f );
    anchoredPosition[ 0 ] = CUnityYamlReader::GetFloat( *rect, "anchoredPositionX", 0.0f );
    anchoredPosition[ 1 ] = CUnityYamlReader::GetFloat( *rect, "anchoredPositionY", 0.0f );
    sizeDelta[ 0 ] = CUnityYamlReader::GetFloat( *rect, "sizeDeltaX", 0.0f );
    sizeDelta[ 1 ] = CUnityYamlReader::GetFloat( *rect, "sizeDeltaY", 0.0f );
    pivot[ 0 ] = CUnityYamlReader::GetFloat( *rect, "pivotX", 0.5f );
    pivot[ 1 ] = CUnityYamlReader::GetFloat( *rect, "pivotY", 0.5f );
    scale[ 0 ] = node.transform.scale.x;
    scale[ 1 ] = node.transform.scale.y;
    scale[ 2 ] = node.transform.scale.z;
    rotation[ 0 ] = node.transform.rotation.x;
    rotation[ 1 ] = node.transform.rotation.y;
    rotation[ 2 ] = node.transform.rotation.z;
    rotation[ 3 ] = node.transform.rotation.w;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CUnityRectTransform::GetOffsets( Float32 offsetMin[ 2 ], Float32 offsetMax[ 2 ] ) const
{GUCEF_TRACE;

    for ( UInt32 axis=0; axis<2; ++axis )
    {
        offsetMin[ axis ] = anchoredPosition[ axis ] - sizeDelta[ axis ] * pivot[ axis ];
        offsetMax[ axis ] = offsetMin[ axis ] + sizeDelta[ axis ];
    }
}

/*-------------------------------------------------------------------------*/

bool
CUnityRectTransform::IsStretched( UInt32 axis ) const
{GUCEF_TRACE;

    return axis < 2 && anchorMin[ axis ] != anchorMax[ axis ];
}

/*-------------------------------------------------------------------------*/

CORE::CString
CUnityRectTransform::GetPositionText( bool& rounded ) const
{GUCEF_TRACE;

    Float32 offsetMin[ 2 ];
    Float32 offsetMax[ 2 ];
    GetOffsets( offsetMin, offsetMax );
    return CUnityUiNumbers::FormatFloat( anchorMin[ 0 ] ) + ',' + CORE::Int32ToString( CUnityUiNumbers::RoundPixels( offsetMin[ 0 ], &rounded ) ) + ' ' +
           CUnityUiNumbers::FormatFloat( 1.0f - anchorMax[ 1 ] ) + ',' + CORE::Int32ToString( CUnityUiNumbers::RoundPixels( -offsetMax[ 1 ], &rounded ) );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CUnityRectTransform::GetSizeText( bool& rounded ) const
{GUCEF_TRACE;

    Float32 offsetMin[ 2 ];
    Float32 offsetMax[ 2 ];
    GetOffsets( offsetMin, offsetMax );
    return CUnityUiNumbers::FormatFloat( anchorMax[ 0 ] - anchorMin[ 0 ] ) + ',' + CORE::Int32ToString( CUnityUiNumbers::RoundPixels( offsetMax[ 0 ] - offsetMin[ 0 ], &rounded ) ) + ' ' +
           CUnityUiNumbers::FormatFloat( anchorMax[ 1 ] - anchorMin[ 1 ] ) + ',' + CORE::Int32ToString( CUnityUiNumbers::RoundPixels( offsetMax[ 1 ] - offsetMin[ 1 ], &rounded ) );
}

/*-------------------------------------------------------------------------*/

CUnityRectTransform
CUnityRectTransform::GetInset( Float32 left, Float32 top, Float32 right, Float32 bottom ) const
{GUCEF_TRACE;

    // the offsets move in; the anchored position and the size delta that give them, with the pivot kept
    Float32 offsetMin[ 2 ];
    Float32 offsetMax[ 2 ];
    GetOffsets( offsetMin, offsetMax );
    offsetMin[ 0 ] += left;
    offsetMax[ 0 ] -= right;
    offsetMin[ 1 ] += bottom;
    offsetMax[ 1 ] -= top;
    CUnityRectTransform result( *this );
    for ( UInt32 axis=0; axis<2; ++axis )
    {
        result.sizeDelta[ axis ] = offsetMax[ axis ] - offsetMin[ axis ];
        result.anchoredPosition[ axis ] = offsetMin[ axis ] + result.sizeDelta[ axis ] * pivot[ axis ];
    }
    return result;
}

/*-------------------------------------------------------------------------*/

bool
CUnityRectTransform::GetPlanarRotation( Float32& degrees ) const
{GUCEF_TRACE;

    degrees = 0.0f;
    const MATH::TFloat32Quaternion q = MATH::TFloat32Quaternion::FromXYZW( rotation[ 0 ], rotation[ 1 ], rotation[ 2 ], rotation[ 3 ] );
    if ( fabsf( rotation[ 0 ] ) > 1e-5f || fabsf( rotation[ 1 ] ) > 1e-5f )
        return false;
    const MATH::TFloat32EulerAngles euler = q.Normalized().ToEuler( MATH::EULERORDER_ZXY, MATH::EULERFRAME_INTRINSIC );
    degrees = euler.first.GetDegrees();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUnityRectTransform::HasRenderTransform( void ) const
{GUCEF_TRACE;

    return scale[ 0 ] != 1.0f || scale[ 1 ] != 1.0f || fabsf( rotation[ 0 ] ) > 1e-6f || fabsf( rotation[ 1 ] ) > 1e-6f || fabsf( rotation[ 2 ] ) > 1e-6f;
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
