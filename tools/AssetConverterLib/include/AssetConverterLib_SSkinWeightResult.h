/*
 *  AssetConverterLib: the output of the skin weight solver: a weight set and what the solve found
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

#ifndef ASSETCONVERTERLIB_SSKINWEIGHTRESULT_H
#define ASSETCONVERTERLIB_SSKINWEIGHTRESULT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETCONVERTERLIB_CRIGEDITWEIGHTSET_H
#include "AssetConverterLib_CRigEditWeightSet.h"
#define ASSETCONVERTERLIB_CRIGEDITWEIGHTSET_H
#endif /* ASSETCONVERTERLIB_CRIGEDITWEIGHTSET_H ? */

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
 *  What CSkinWeightSolver produced.
 *
 *  - 'weightSet' holds the new influences of the vertices of the region, in ascending vertex order, ready for
 *    CRigEditDocument::SetWeightSet and an autoWeights operation; CRigEditApplier writes them into the submesh. The
 *    bone table lists the bones the set uses, in the order of the problem.
 *  - 'blend' is the share of the new target weights per listed vertex (same order as the vertices of the set): 1 in
 *    the core of the region, falling to 0 over the blend band.
 *  - The counts describe the solve; 'problem' says why a solve failed.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP SSkinWeightResult
{
    public:

    typedef GUCEF::vector< Float32 > TFloatVector;

    CRigEditWeightSet weightSet;
    TFloatVector blend;
    UInt32 weldedVertexCount;       /**< vertices of the edge graph after welding by position */
    UInt32 coreVertexCount;         /**< submesh vertices with blend 1 */
    UInt32 bandVertexCount;         /**< submesh vertices with a blend between 0 and 1 */
    UInt32 hiddenVertexCount;       /**< welded vertices of the region that saw no bone: they took the nearest bone */
    UInt32 droppedInfluenceCount;   /**< existing influences on joints that no bone of the problem lists */
    CORE::CString problem;

    SSkinWeightResult( void );

    void Clear( void );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_SSKINWEIGHTRESULT_H ? */
