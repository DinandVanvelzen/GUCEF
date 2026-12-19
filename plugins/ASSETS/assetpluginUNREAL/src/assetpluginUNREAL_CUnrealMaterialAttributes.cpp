/*
 *  assetpluginUNREAL: The material attributes of Unreal materials: names, GUIDs, order and defaults
 *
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALATTRIBUTES_H
#include "assetpluginUNREAL_CUnrealMaterialAttributes.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALATTRIBUTES_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALATTRIBUTES_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNREAL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The attributes in the order of the outputs of BreakMaterialAttributes, with the GUIDs of FMaterialAttributeDefinitionMap
 *  as they are stored in SetMaterialAttributes / GetMaterialAttributes of the store packages (FGuid A-B-C-D as
 *  CUnrealGuid::ToString() writes it; empty: not known). Tangent, WorldPositionOffset, ClearCoat and ClearCoatRoughness
 *  were not found in a package (no node of the packages sets them by GUID).
 */
static const char* const AttributeNames[] = {
    "BaseColor",
    "Metallic",
    "Specular",
    "Roughness",
    "Anisotropy",
    "EmissiveColor",
    "Opacity",
    "OpacityMask",
    "Normal",
    "Tangent",
    "WorldPositionOffset",
    "SubsurfaceColor",
    "ClearCoat",
    "ClearCoatRoughness",
    "AmbientOcclusion",
    "Refraction",
    "CustomizedUVs0",
    "CustomizedUVs1",
    "CustomizedUVs2",
    "CustomizedUVs3",
    "CustomizedUVs4",
    "CustomizedUVs5",
    "CustomizedUVs6",
    "CustomizedUVs7",
    "PixelDepthOffset",
    "ShadingModel",
    GUCEF_NULL };
static const char* const AttributeGuids[] = {
    "69B8D336-16ED-4D49-9AA4-97292F050F7A",
    "57C3A161-7F06-4296-B00B-24A5A496F34C",
    "9FDAB399-2556-4CC9-8CD2-D572C12C8FED",
    "D1DD967C-4CAD-47D3-9E63-46FB08ECF210",
    "55E2B4FB-C1C5-4DB2-9F11-875F7231EB1E",
    "B769B54D-D08D-4440-ABC2-1BA6CD27D0E2",
    "B8F50FBA-2A75-4EC1-9EF6-72CFEB27BF51",
    "679FFB17-2BB5-422C-AD52-0483166E0C75",
    "0FA2821A-200F-4A4A-B719-B789C1259C64",
    "D5F8E9CF-CDC3-468D-A10E-4465596A7BBA",
    "F905F895-D581-4314-916D-24348C40CE5B",
    "5B8FC679-51CE-4082-9D77-7BEEF4F72C44",
    "9E502E69-3C8F-48FA-9464-5CFD28E5428D",
    "BE4F2FFD-12FC-4296-B012-4EEA12C28D92",
    "E8EBD0AD-B165-4CBE-B079-C3A8B39B9F15",
    "D0B0FA03-14D7-4455-A851-BAC581A0788B",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "0AC97EC3-E3D0-47BA-B610-167DC4D919FF",
    "D9423FFF-D77E-4D82-8FF9-CF5E055D1255" };

/** The components of the default of each attribute, 0: no constant default; and the default values */
static const UInt32 AttributeDefaultCounts[] = { 3, 1, 1, 1, 1, 3, 1, 1, 3, 3, 3, 3, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1 };
static const Float32 AttributeDefaults[][ 4 ] = {
    { 0.0f, 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f, 0.0f },
    { 0.5f, 0.0f, 0.0f, 0.0f },
    { 0.5f, 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f, 0.0f },
    { 1.0f, 0.0f, 0.0f, 0.0f },
    { 1.0f, 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 1.0f, 0.0f },
    { 1.0f, 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f, 0.0f },
    { 1.0f, 1.0f, 1.0f, 0.0f },
    { 1.0f, 0.0f, 0.0f, 0.0f },
    { 0.1f, 0.0f, 0.0f, 0.0f },
    { 1.0f, 0.0f, 0.0f, 0.0f },
    { 1.0f, 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f, 0.0f } };

/** The row of an attribute in the tables, -1 when it is not known */
static Int32
RowOf( const CORE::CString& attribute )
{
    for ( Int32 row=0; GUCEF_NULL != AttributeNames[ row ]; ++row )
        if ( attribute == AttributeNames[ row ] )
            return row;
    return -1;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CORE::CString
CUnrealMaterialAttributes::NameOfGuid( const CORE::CString& guid )
{GUCEF_TRACE;

    if ( guid.IsNULLOrEmpty() )
        return CORE::CString();
    for ( UInt32 row=0; GUCEF_NULL != AttributeNames[ row ]; ++row )
        if ( guid.Equals( AttributeGuids[ row ], false ) )
            return AttributeNames[ row ];
    return CORE::CString();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CUnrealMaterialAttributes::GuidOf( const CORE::CString& attribute )
{GUCEF_TRACE;

    const Int32 row = RowOf( attribute );
    return row < 0 ? CORE::CString() : CORE::CString( AttributeGuids[ row ] );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CUnrealMaterialAttributes::BreakOutput( UInt32 index )
{GUCEF_TRACE;

    for ( UInt32 row=0; GUCEF_NULL != AttributeNames[ row ]; ++row )
        if ( row == index )
            return AttributeNames[ row ];
    return CORE::CString();
}

/*-------------------------------------------------------------------------*/

UInt32
CUnrealMaterialAttributes::DefaultOf( const CORE::CString& attribute, Float32 values[ 4 ] )
{GUCEF_TRACE;

    const Int32 row = RowOf( attribute );
    if ( row < 0 )
        return 0;
    for ( UInt32 c=0; c<4; ++c )
        values[ c ] = AttributeDefaults[ row ][ c ];
    return AttributeDefaultCounts[ row ];
}

/*-------------------------------------------------------------------------*/

bool
CUnrealMaterialAttributes::IsVertexAttribute( const CORE::CString& attribute )
{GUCEF_TRACE;

    return "WorldPositionOffset" == attribute || 0 == attribute.HasSubstr( "CustomizedUVs" );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
