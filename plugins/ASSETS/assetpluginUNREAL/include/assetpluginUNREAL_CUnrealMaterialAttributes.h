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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALATTRIBUTES_H
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALATTRIBUTES_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_MACROS_H
#include "assetpluginUNREAL_macros.h"
#define GUCEF_ASSETPLUGIN_UNREAL_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_MACROS_H ? */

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
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The attributes a material attributes bundle carries (MakeMaterialAttributes, SetMaterialAttributes, ...), by the
 *  names of the material inputs: BaseColor, Metallic, Specular, Roughness, Anisotropy, EmissiveColor, Opacity,
 *  OpacityMask, Normal, Tangent, WorldPositionOffset, SubsurfaceColor, ClearCoat, ClearCoatRoughness, AmbientOcclusion,
 *  Refraction, CustomizedUVs0..7, PixelDepthOffset, ShadingModel.
 *
 *  SetMaterialAttributes and GetMaterialAttributes name an attribute by the GUID of FMaterialAttributeDefinitionMap
 *  (AttributeSetTypes / AttributeGetTypes), which the property reader writes as the text of CUnrealGuid::ToString().
 *  BreakMaterialAttributes gives the attributes as outputs in a fixed order. An attribute a bundle does not set has the
 *  default of the material input.
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealMaterialAttributes
{
    public:

    /** The attribute of a GUID in the text of CUnrealGuid::ToString(); empty when the GUID is not known */
    static CORE::CString NameOfGuid( const CORE::CString& guid );

    /** The GUID text of an attribute; empty when the attribute has no known GUID */
    static CORE::CString GuidOf( const CORE::CString& attribute );

    /** The attribute of output 'index' of BreakMaterialAttributes; empty past the last output */
    static CORE::CString BreakOutput( UInt32 index );

    /**
     *  The default of an attribute that a bundle does not set: the number of components written into 'values', 0 when the
     *  attribute has no constant default (CustomizedUVs<i> is the texture coordinate i) or is not known
     */
    static UInt32 DefaultOf( const CORE::CString& attribute, Float32 values[ 4 ] );

    /** Whether the attribute is computed per vertex (WorldPositionOffset, CustomizedUVs0..7) */
    static bool IsVertexAttribute( const CORE::CString& attribute );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALATTRIBUTES_H ? */
