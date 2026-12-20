/*
 *  assetcookerOGRECOMMON: A runtime virtual texture volume of a cooked scene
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

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CRUNTIMEVIRTUALTEXTUREVOLUME_H
#define GUCEF_ASSETCOOKER_OGRECOMMON_CRUNTIMEVIRTUALTEXTUREVOLUME_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_MACROS_H
#include "assetcookerOGRECOMMON_macros.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_MACROS_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRECOMMON {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** A runtime virtual texture volume that the scene of a cooked asset holds: a box centred on a node */
class GUCEF_ASSETCOOKER_OGRECOMMON_PRIVATE_CPP CRuntimeVirtualTextureVolume
{
    public:

    CORE::CString name;             /**< unique in the scene, one word */
    UInt32 node;                    /**< the index of the node in the scene of the intermediate */
    CORE::CString nodeName;         /**< the written name of the node */
    Float32 size[ 3 ];              /**< along the local axes of the node, before its scale */
    Float32 worldSize[ 3 ];         /**< the same in metres of the world */
    CORE::CString terrainNodeName;  /**< the node of the terrain that the world height is of; empty for none */
    bool hasWorldHeight;
    bool hasSurface;
    UInt32 levels;                  /**< 0 for the default of the runtime, as for the values below */
    UInt32 resolution;
    Float32 firstLevelSide;         /**< metres */
    UInt32 mipCount;                /**< 0 for the default of the runtime */
    bool isCompressed;              /**< whether the runtime may compress the textures */

    CRuntimeVirtualTextureVolume( void );

    /** "surface", "worldHeight" or "worldHeight+surface" */
    CORE::CString GetKindName( void ) const;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRECOMMON */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CRUNTIMEVIRTUALTEXTUREVOLUME_H ? */
