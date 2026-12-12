/*
 *  AssetConverterLib: library with the asset conversion pipeline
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

#ifndef ASSETCONVERTERLIB_CASSETGRASSTYPE_H
#define ASSETCONVERTERLIB_CASSETGRASSTYPE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETCONVERTERLIB_CASSETFOLIAGETYPE_H
#include "AssetConverterLib_CAssetFoliageType.h"
#define ASSETCONVERTERLIB_CASSETFOLIAGETYPE_H
#endif /* ASSETCONVERTERLIB_CASSETFOLIAGETYPE_H ? */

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
 *  A named list of placement rules that a terrain scatters over its layers (a grass type): every variety is a
 *  CAssetFoliageType. A value type.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CAssetGrassType
{
    public:

    typedef GUCEF::vector< CAssetGrassType > TGrassTypeVector;

    CORE::CString name;
    CAssetFoliageType::TFoliageTypeVector varieties;
    CORE::CDataNode extras;             /**< the settings of the grass type that are not a variety */

    CAssetGrassType( void );

    /** Converts every variety, see CAssetFoliageType::ConvertSpace */
    void ConvertSpace( Float32 scale );

    bool Serialize( CORE::CDataNode& node ) const;

    /** Reads what Serialize() writes; false when a variety cannot be read, the object is left alone then */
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

#endif /* ASSETCONVERTERLIB_CASSETGRASSTYPE_H ? */
