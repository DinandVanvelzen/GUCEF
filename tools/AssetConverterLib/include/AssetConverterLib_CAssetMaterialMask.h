/*
 *  AssetConverterLib: a further texture of a material, by name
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

#ifndef ASSETCONVERTERLIB_CASSETMATERIALMASK_H
#define ASSETCONVERTERLIB_CASSETMATERIALMASK_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETCONVERTERLIB_MACROS_H
#include "AssetConverterLib_macros.h"
#define ASSETCONVERTERLIB_MACROS_H
#endif /* ASSETCONVERTERLIB_MACROS_H ? */

#ifndef ASSETCONVERTERLIB_CASSETTEXTUREREFERENCE_H
#include "AssetConverterLib_CAssetTextureReference.h"
#define ASSETCONVERTERLIB_CASSETTEXTUREREFERENCE_H
#endif /* ASSETCONVERTERLIB_CASSETTEXTUREREFERENCE_H ? */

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
 *  A texture of a material that no other slot has, such as one with the parts that take the colour of a player. Its channels are data, not colours;
 *  what they mean is up to the program that draws the material.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CAssetMaterialMask
{
    public:

    CORE::CString m_name;
    CAssetTextureReference m_texture;

    CAssetMaterialMask( void );

    CAssetMaterialMask( const CORE::CString& theName, const CAssetTextureReference& theTexture );

    ~CAssetMaterialMask();

    bool operator==( const CAssetMaterialMask& other ) const;
    bool operator!=( const CAssetMaterialMask& other ) const;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CASSETMATERIALMASK_H ? */
