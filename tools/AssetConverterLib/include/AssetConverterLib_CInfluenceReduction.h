/*
 *  AssetConverterLib: what reducing the influences of vertices costs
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

#ifndef ASSETCONVERTERLIB_CINFLUENCEREDUCTION_H
#define ASSETCONVERTERLIB_CINFLUENCEREDUCTION_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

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
 *  What the reduction of the influences of the vertices of submeshes to the number an output keeps cost
 *  (CMeshPreparation::ReduceInfluences()); one object can add up several submeshes
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CInfluenceReduction
{
    public:

    CInfluenceReduction( void );

    void Clear( void );

    /** Counts a vertex that had more influences than the output keeps */
    void AddReducedVertex( UInt32 influences );

    /** Adds the part (0 to 1) of the weight of a vertex that the dropped influences had */
    void AddLostWeight( Float32 part );

    /** The vertices that had more influences than the output keeps */
    UInt32 GetReducedVertices( void ) const;

    /** The most influences one reduced vertex had */
    UInt32 GetMostInfluences( void ) const;

    /** The mean, over the reduced vertices, of the part of the weight that the dropped influences had; 0 without reduced vertices */
    Float64 GetMeanLostWeight( void ) const;

    /** The biggest such part of one vertex */
    Float32 GetMaxLostWeight( void ) const;

    private:

    UInt32 m_reducedVertices;
    UInt32 m_mostInfluences;
    Float64 m_lostWeightSum;
    Float32 m_lostWeightMax;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CINFLUENCEREDUCTION_H ? */
