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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "AssetConverterLib_CAssetMaterialMask.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {
/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CAssetMaterialMask::CAssetMaterialMask( void )
    : name()
    , texture()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAssetMaterialMask::CAssetMaterialMask( const CORE::CString& theName, const CAssetTextureReference& theTexture )
    : name( theName )
    , texture( theTexture )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAssetMaterialMask::~CAssetMaterialMask()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CAssetMaterialMask::operator==( const CAssetMaterialMask& other ) const
{GUCEF_TRACE;

    return !( *this != other );
}

/*-------------------------------------------------------------------------*/

bool
CAssetMaterialMask::operator!=( const CAssetMaterialMask& other ) const
{GUCEF_TRACE;

    return name != other.name || texture != other.texture;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
