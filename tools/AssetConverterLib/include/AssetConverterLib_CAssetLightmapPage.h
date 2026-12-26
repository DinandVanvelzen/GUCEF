/*
 *  a lightmap page of baked lighting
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

#ifndef ASSETCONVERTERLIB_CASSETLIGHTMAPPAGE_H
#define ASSETCONVERTERLIB_CASSETLIGHTMAPPAGE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef ASSETCONVERTERLIB_MACROS_H
#include "AssetConverterLib_macros.h"
#define ASSETCONVERTERLIB_MACROS_H
#endif /* ASSETCONVERTERLIB_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  One lightmap page of baked lighting: the texture that placed meshes sample with a scale and bias (CAssetLightmapBinding)
 *  and the texture that go with it. The files are paths relative to the intermediate (baked/...). A value type.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CAssetLightmapPage
{
    public:

    /** How the texels of the page are encoded: the shader that samples the page decodes them accordingly */
    enum EEncoding
    {
        ENCODING_UNREAL_HQ = 0,             /**< Unreal high quality: coefficient texels that the binding scale and add decode */
        ENCODING_UNREAL_LQ,                 /**< Unreal low quality */
        ENCODING_LINEAR,                    /**< linear radiance, HDR */
        ENCODING_LINEAR_DIRECTIONAL,        /**< linear radiance with a direction map (Unity combined directional) */
        ENCODING_SHADOW_DISTANCE_FIELD,     /**< Unreal signed distance field shadow map */
        ENCODING_SHADOWMASK                 /**< Unity shadow mask: one light occlusion per channel */
    };

    typedef GUCEF::vector< CAssetLightmapPage > TLightmapPageVector;

    EEncoding m_encoding;
    CORE::CString m_file;                     /**< intermediate-relative path (baked/...), a .png or .dds */
    CORE::CString m_directionFile;            /**< Unity combined directional map: rgb - 0.5 the direction, alpha the balance; empty: none */
    CORE::CString m_skyOcclusionFile;         /**< Unreal stationary sky light bent normal and visibility; empty: none */
    CORE::CString m_aoMaskFile;               /**< Unreal ambient occlusion material mask, 1 in red where nothing is occluded; empty: none */
    UInt32 m_width;
    UInt32 m_height;

    CAssetLightmapPage( void );

    /** The name of the encoding as the sidecar writes it */
    static const char* GetEncodingName( EEncoding encoding );

    /** The encoding of a name; false when the name is not one */
    static bool FindEncoding( const CORE::CString& name, EEncoding& encoding );

    bool Serialize( CORE::CDataNode& node ) const;

    /** Reads what Serialize() writes; false when the encoding is not known */
    bool Deserialize( const CORE::CDataNode& node );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CASSETLIGHTMAPPAGE_H ? */
