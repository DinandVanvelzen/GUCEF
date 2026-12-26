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

#ifndef ASSETWORKBENCHLIB_SCHAINOPTIONS_H
#define ASSETWORKBENCHLIB_SCHAINOPTIONS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef ASSETWORKBENCHLIB_MACROS_H
#include "AssetWorkbenchLib_macros.h"
#define ASSETWORKBENCHLIB_MACROS_H
#endif /* ASSETWORKBENCHLIB_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  What the user chooses for a bone chain that is fitted along a tube of the model: the
 *  chain options form shows them, the add chain tool fits and creates the chain with them, and "rig chain" sets them.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP SChainOptions
{
    public:

    enum { MinBoneCount = 2, MaxBoneCount = 64, DefaultBoneCount = 10 };

    CORE::CString name;         /**< the joints are named "<name>_01" .. ; "Tail" by default */
    UInt32 boneCount;           /**< N: the chain gets N new joints, MinBoneCount .. MaxBoneCount */
    bool tapered;               /**< bones get shorter towards the tip (true, the default), else even */
    bool replaceDescendants;    /**< the joints below the attach joint are removed, their weights go to the nearest new bone */
    bool autoWeights;           /**< automatic weights for the region of the chain after it is created (true by default) */

    SChainOptions( void );

    /** The bone count within its range */
    void Clamp( void );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_SCHAINOPTIONS_H ? */
