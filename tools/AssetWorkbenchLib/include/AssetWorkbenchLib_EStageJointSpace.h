/*
 *  AssetWorkbenchLib: the space and the state a joint transform of a stage model is given in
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

#ifndef ASSETWORKBENCHLIB_ESTAGEJOINTSPACE_H
#define ASSETWORKBENCHLIB_ESTAGEJOINTSPACE_H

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

/** The space and the state a joint transform is read or written in */
enum EStageJointSpace
{
    STAGEJOINTSPACE_POSED_LOCAL = 0 ,   /**< relative to the parent joint, as posed now */
    STAGEJOINTSPACE_POSED_MODEL     ,   /**< relative to the model, as posed now */
    STAGEJOINTSPACE_BIND_LOCAL      ,   /**< relative to the parent joint, in the bind pose */
    STAGEJOINTSPACE_BIND_MODEL      ,   /**< relative to the model, in the bind pose */
    STAGEJOINTSPACE_COUNT
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_ESTAGEJOINTSPACE_H ? */
