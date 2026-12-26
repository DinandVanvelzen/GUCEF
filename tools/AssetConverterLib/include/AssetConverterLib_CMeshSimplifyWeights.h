/*
 *  AssetConverterLib: the weights that the levels of detail of a mesh are reduced with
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

#ifndef ASSETCONVERTERLIB_CMESHSIMPLIFYWEIGHTS_H
#define ASSETCONVERTERLIB_CMESHSIMPLIFYWEIGHTS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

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

class CMeshSimplifySettings;

/*-------------------------------------------------------------------------*/

/**
 *  Weights of CMeshSimplifySettings that are given in place of others: "normalWeight", "uvWeight", "colourWeight", "skinWeight" and "morphWeight".
 *  A weight that is not given leaves the one that it would replace as it is.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CMeshSimplifyWeights
{
    public:

    enum EWeight
    {
        WEIGHT_NORMAL = 0,
        WEIGHT_UV,
        WEIGHT_COLOUR,
        WEIGHT_SKIN,
        WEIGHT_MORPH
    };
    typedef enum EWeight TWeight;

    static const UInt32 WeightCount = 5;

    CMeshSimplifyWeights( void );

    ~CMeshSimplifyWeights();

    bool operator==( const CMeshSimplifyWeights& other ) const;

    bool operator!=( const CMeshSimplifyWeights& other ) const;

    /** Whether no weight is given */
    bool IsEmpty( void ) const;

    bool IsGiven( TWeight weight ) const;

    /** The value of a weight, below 0 when it is not given */
    Float32 GetWeight( TWeight weight ) const;

    /** Gives a weight; a value below 0 takes it back */
    void SetWeight( TWeight weight, Float32 value );

    /** Puts the weights that are given into the settings */
    void ApplyTo( CMeshSimplifySettings& settings ) const;

    /** Writes the weights that are given */
    void Serialize( CORE::CDataNode& node ) const;

    /** Reads what the node has over the weights there are; false, with the problem, for a value that is not allowed or a member that is no weight */
    bool Deserialize( const CORE::CDataNode& node, CORE::CString& problem );

    /** The name of a weight in the settings: "normalWeight" */
    static CORE::CString WeightToString( TWeight weight );

    /** Reads a number that has to be from 'minimum' to 'maximum', when the node has it; one that is not leaves the value as it is and names the problem */
    static bool ReadNumber( const CORE::CDataNode& node, const CORE::CString& name, Float32 minimum, Float32 maximum, Float32& value, CORE::CString& problem );

    private:

    Float32 m_weights[ WeightCount ];   /**< below 0: not given */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CMESHSIMPLIFYWEIGHTS_H ? */
