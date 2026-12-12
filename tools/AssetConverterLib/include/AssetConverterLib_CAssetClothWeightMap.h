/*
 *  a weight per simulation vertex of a cloth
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

#ifndef ASSETCONVERTERLIB_CASSETCLOTHWEIGHTMAP_H
#define ASSETCONVERTERLIB_CASSETCLOTHWEIGHTMAP_H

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
 *  A named float per simulation vertex of a cloth: the weight maps of the source (max distance, backstop, stiffness
 *  paint). The values are an array (one per simulation vertex) that the carriage keeps as a buffer; Serialize() writes
 *  the name and the number of values.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CAssetClothWeightMap
{
    public:

    typedef GUCEF::vector< CAssetClothWeightMap > TWeightMapVector;
    typedef GUCEF::vector< Float32 > TFloatVector;

    CORE::CString name;
    TFloatVector values;                    /**< one per simulation vertex */

    CAssetClothWeightMap( void );

    /** The name and the attribute "count" (the number of values); the values are not written */
    bool Serialize( CORE::CDataNode& node ) const;

    /** Reads the name; the values are left alone */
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

#endif /* ASSETCONVERTERLIB_CASSETCLOTHWEIGHTMAP_H ? */
