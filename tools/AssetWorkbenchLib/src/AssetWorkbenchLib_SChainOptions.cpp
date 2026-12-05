/*
 *  AssetWorkbenchLib: the choices of a bone chain that is added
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

#include "AssetWorkbenchLib_SChainOptions.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

SChainOptions::SChainOptions( void )
    : name( "Tail" )
    , boneCount( DefaultBoneCount )
    , tapered( true )
    , replaceDescendants( false )
    , autoWeights( true )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
SChainOptions::Clamp( void )
{GUCEF_TRACE;

    if ( boneCount < (UInt32) MinBoneCount )
        boneCount = MinBoneCount;
    if ( boneCount > (UInt32) MaxBoneCount )
        boneCount = MaxBoneCount;
    if ( name.IsNULLOrEmpty() )
        name = "Tail";
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
