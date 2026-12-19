/*
 *  AssetWorkbenchLib: the block compressed picture formats the workbench decodes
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

#ifndef ASSETWORKBENCHLIB_ESTAGEBLOCKFORMAT_H
#define ASSETWORKBENCHLIB_ESTAGEBLOCKFORMAT_H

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
 *  The block compressed formats of the picture decoder: every format is 4 x 4 blocks of 8 or 16 bytes. DXT2 and DXT3 are
 *  BC2, DXT4 and DXT5 are BC3
 */
enum EStageBlockFormat
{
    STAGEBLOCKFORMAT_NONE = 0   ,   /**< not a block format */
    STAGEBLOCKFORMAT_BC1        ,
    STAGEBLOCKFORMAT_BC2        ,
    STAGEBLOCKFORMAT_BC3        ,
    STAGEBLOCKFORMAT_BC4_UNORM  ,
    STAGEBLOCKFORMAT_BC4_SNORM  ,
    STAGEBLOCKFORMAT_BC5_UNORM  ,
    STAGEBLOCKFORMAT_BC5_SNORM  ,
    STAGEBLOCKFORMAT_OTHER      ,   /**< another compressed format (BC6H, BC7, ETC, ASTC, PVRTC): the facts are known, the blocks are not decoded */
    STAGEBLOCKFORMAT_COUNT
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_ESTAGEBLOCKFORMAT_H ? */
