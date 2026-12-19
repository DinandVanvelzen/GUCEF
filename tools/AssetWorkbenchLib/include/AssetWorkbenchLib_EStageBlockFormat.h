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
 *  The block compressed formats of the picture decoder, linear and sRGB alike. DXT2 and DXT3 are BC2, DXT4 and DXT5 are BC3.
 *  The blocks have 4 x 4 pixels, those of ASTC the size in their name, and take 8 or 16 bytes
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
    STAGEBLOCKFORMAT_BC7        ,
    STAGEBLOCKFORMAT_ETC1       ,
    STAGEBLOCKFORMAT_ETC2_RGB   ,
    STAGEBLOCKFORMAT_ETC2_RGB_A1,
    STAGEBLOCKFORMAT_ETC2_RGBA  ,
    STAGEBLOCKFORMAT_ASTC_4X4  ,
    STAGEBLOCKFORMAT_ASTC_5X4  ,
    STAGEBLOCKFORMAT_ASTC_5X5  ,
    STAGEBLOCKFORMAT_ASTC_6X5  ,
    STAGEBLOCKFORMAT_ASTC_6X6  ,
    STAGEBLOCKFORMAT_ASTC_8X5  ,
    STAGEBLOCKFORMAT_ASTC_8X6  ,
    STAGEBLOCKFORMAT_ASTC_8X8  ,
    STAGEBLOCKFORMAT_ASTC_10X5 ,
    STAGEBLOCKFORMAT_ASTC_10X6 ,
    STAGEBLOCKFORMAT_ASTC_10X8 ,
    STAGEBLOCKFORMAT_ASTC_10X10,
    STAGEBLOCKFORMAT_ASTC_12X10,
    STAGEBLOCKFORMAT_ASTC_12X12,
    STAGEBLOCKFORMAT_OTHER      ,   /**< another compressed format (BC6H, EAC, PVRTC): the facts are known, the blocks are not decoded */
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
