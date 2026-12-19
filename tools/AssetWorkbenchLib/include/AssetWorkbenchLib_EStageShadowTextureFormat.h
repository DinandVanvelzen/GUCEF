/*
 *  AssetWorkbenchLib: the pixel formats of the shadow textures of a stage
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

#ifndef ASSETWORKBENCHLIB_ESTAGESHADOWTEXTUREFORMAT_H
#define ASSETWORKBENCHLIB_ESTAGESHADOWTEXTUREFORMAT_H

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

/** The pixel format of the shadow textures of all stages of a backend */
enum EStageShadowTextureFormat
{
    STAGESHADOWFORMAT_DEPTH16 = 0   ,   /**< depth compare in the sampler: the standard path */
    STAGESHADOWFORMAT_DEPTH32F      ,
    STAGESHADOWFORMAT_FLOAT32_R     ,
    STAGESHADOWFORMAT_FLOAT16_R     ,
    STAGESHADOWFORMAT_COUNT
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_ESTAGESHADOWTEXTUREFORMAT_H ? */
