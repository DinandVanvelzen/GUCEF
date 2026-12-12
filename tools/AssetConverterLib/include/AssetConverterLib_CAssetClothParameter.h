/*
 *  a simulation parameter of a cloth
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

#ifndef ASSETCONVERTERLIB_CASSETCLOTHPARAMETER_H
#define ASSETCONVERTERLIB_CASSETCLOTHPARAMETER_H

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
 *  A simulation parameter of a cloth: a value between 'low' and 'high' that a weight map of the simulation vertices
 *  selects (0 at 'low', 1 at 'high'), or the value 'low' when there is no weight map. A parameter that names a string
 *  ('text') carries the setting as text. 'isDistance' marks a length of the source (max distance, thickness, backstop
 *  distance): the normalisation scales it with the scene units. The names are those of the source (Chaos property keys,
 *  Unity Cloth members) as the importer states them.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CAssetClothParameter
{
    public:

    typedef GUCEF::vector< CAssetClothParameter > TParameterVector;

    CORE::CString name;
    Float32 low;
    Float32 high;
    CORE::CString weightMap;                /**< name of a CAssetClothWeightMap of the cloth; empty: the value 'low' for every vertex */
    CORE::CString text;                     /**< a setting that is text */
    bool isDistance;                        /**< 'low' and 'high' are lengths in scene units */

    CAssetClothParameter( void );

    /** Writes the name and the values that differ from the defaults */
    bool Serialize( CORE::CDataNode& node ) const;

    /** Reads what Serialize() writes; a value that is not there is the default */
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

#endif /* ASSETCONVERTERLIB_CASSETCLOTHPARAMETER_H ? */
