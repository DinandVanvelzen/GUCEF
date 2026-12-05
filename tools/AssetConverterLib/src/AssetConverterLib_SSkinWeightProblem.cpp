/*
 *  AssetConverterLib: the input of the skin weight solver: one submesh, the bones and the parameters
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

#include "AssetConverterLib_SSkinWeightProblem.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

SSkinWeightProblem::SBone::SBone( void )
    : name()
    , joint( -1 )
    , target( false )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<3; ++i )
    {
        head[ i ] = 0.0;
        tail[ i ] = 0.0;
    }
}

/*-------------------------------------------------------------------------*/

SSkinWeightProblem::SParameters::SParameters( void )
    : method( "envelopeVisibility" )
    , power( 4.0 )
    , smoothPasses( 2 )
    , maxInfluences( 4 )
    , minWeight( 0.01 )
    , blendBand( 1.0 )
    , weldTolerance( 1e-5 )
    , candidateRatio( 3.0 )
    , visibility( true )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

SSkinWeightProblem::SSkinWeightProblem( void )
    : subMesh( GUCEF_NULL )
    , mesh( 0 )
    , subMeshIndex( 0 )
    , bones()
    , hasAttach( false )
    , region()
    , parameters()
{GUCEF_TRACE;

    attach[ 0 ] = attach[ 1 ] = attach[ 2 ] = 0.0;
}

/*-------------------------------------------------------------------------*/

UInt32
SSkinWeightProblem::GetTargetCount( void ) const
{GUCEF_TRACE;

    UInt32 count = 0;
    for ( size_t b=0; b<bones.size(); ++b )
        if ( bones[ b ].target )
            ++count;
    return count;
}

/*-------------------------------------------------------------------------*/

Int32
SSkinWeightProblem::FindBone( const CORE::CString& name ) const
{GUCEF_TRACE;

    for ( size_t b=0; b<bones.size(); ++b )
        if ( bones[ b ].name == name )
            return (Int32) b;
    return -1;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
