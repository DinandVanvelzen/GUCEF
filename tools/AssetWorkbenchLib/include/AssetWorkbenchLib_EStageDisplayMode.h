/*
 *  AssetWorkbenchLib: how a stage shows the surface of a model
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

#ifndef ASSETWORKBENCHLIB_ESTAGEDISPLAYMODE_H
#define ASSETWORKBENCHLIB_ESTAGEDISPLAYMODE_H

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

/** How a model is drawn */
enum EStageDisplayMode
{
    STAGEDISPLAYMODE_SHADED = 0     ,
    STAGEDISPLAYMODE_WIREFRAME      ,
    STAGEDISPLAYMODE_UV_CHECKER     ,   /**< a checker picture on the texture coordinates */
    STAGEDISPLAYMODE_VERTEX_COLOURS ,   /**< the colours the vertices have */
    STAGEDISPLAYMODE_WEIGHT_COLOURS ,   /**< the colours of the skin weight display (CIStageModel::GetWeightDisplay()) */
    STAGEDISPLAYMODE_COUNT
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_ESTAGEDISPLAYMODE_H ? */
