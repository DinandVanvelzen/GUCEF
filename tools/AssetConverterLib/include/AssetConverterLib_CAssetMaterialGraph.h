/*
 *  AssetConverterLib: the material graph (IR) with the hash of the converter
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

#ifndef ASSETCONVERTERLIB_CASSETMATERIALGRAPH_H
#define ASSETCONVERTERLIB_CASSETMATERIALGRAPH_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MATERIAL_CMATERIALGRAPH_H
#include "gucefMATERIAL_CMaterialGraph.h"
#define GUCEF_MATERIAL_CMATERIALGRAPH_H
#endif /* GUCEF_MATERIAL_CMATERIALGRAPH_H ? */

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
 *  The material graph (MATERIAL::CMaterialGraph, the ".gupmatgraph" document of gucefMATERIAL) as the converters use it:
 *  the graph with the hash that names the graph files of the pipeline. The ops, the file format, the validation, the
 *  stages and the CPU evaluator (MATERIAL::CMaterialGraphEvaluator) are those of gucefMATERIAL, which the runtime uses too.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CAssetMaterialGraph : public MATERIAL::CMaterialGraph
{
    public:

    typedef GUCEF::vector< CAssetMaterialGraph > TGraphVector;

    CAssetMaterialGraph( void );

    /** SHA-256 (hex) of the canonical JSON of the graph without its name: graphs that render the same share it */
    CORE::CString GetHash( void ) const;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CASSETMATERIALGRAPH_H ? */
