/*
 *  AssetWorkbenchLib: the kinds of things in a stage that a view or a photo can leave out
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

#ifndef ASSETWORKBENCHLIB_ESTAGEVISIBILITYKIND_H
#define ASSETWORKBENCHLIB_ESTAGEVISIBILITYKIND_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The visibility flags of what a view or a photo can leave out; everything else has all flags. The values are the bits of the
 *  visibility mask of an object of a stage: both Ogre lines leave them free (Ogre-Next reserves bits 30 and 31 only)
 */
enum EStageVisibilityKind
{
    STAGEVISIBILITY_CONTENT         = 0x0001 ,  /**< a part of what is shown, in every view and in captures: the strands of hair */
    STAGEVISIBILITY_GRID            = 0x0100 ,
    STAGEVISIBILITY_AXES            = 0x0200 ,
    STAGEVISIBILITY_BOUNDS          = 0x0400 ,
    STAGEVISIBILITY_OVERLAY         = 0x0800 ,  /**< the line sets other than the bounds: normals, skeleton lines */
    STAGEVISIBILITY_BACKGROUNDIMAGE = 0x1000    /**< the background picture of the preview */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_ESTAGEVISIBILITYKIND_H ? */
