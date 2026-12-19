/*
 *  assetcookerOGRECOMMON: the LOD side data of a cooked mesh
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

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CMESHLODDOCUMENT_H
#define GUCEF_ASSETCOOKER_OGRECOMMON_CMESHLODDOCUMENT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CLODTABLE_H
#include "assetcookerOGRECOMMON_CLodTable.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CLODTABLE_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CLODTABLE_H ? */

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

/**
 *  The LOD side data of a cooked mesh, the document "<mesh name>.meshlod.json" next to the mesh:
 *      { "format": "meshlod", "version": 1, "minLod": 1,
 *        "levels": [ { "lod": 1, "screenSize": 0.5, "hysteresis": 0.21 }, ... ] }
 *  "minLod" is the first LOD of the source that the cooked mesh shows as its level 0. "levels" holds per level of the
 *  cooked mesh from level 1 the screen relative height at which the level starts and "hysteresis": the part of the
 *  LOD value that the object has to fall below the start of the level by before the switch to that level is made
 *  (the CLodHysteresisListener of pluginglueOGRE reads it). The hysteresis of the source is a screen height; the
 *  LOD value grows with the square of the height, so the document holds ((h / (h - d))^2 - 1) for the height h of the
 *  level and the hysteresis d.
 */
class GUCEF_ASSETCOOKER_OGRECOMMON_PRIVATE_CPP CMeshLodDocument
{
    public:

    /** The part of the LOD value for a hysteresis in screen height at a level that starts at a screen height */
    static Float32 ToValueFraction( Float32 screenSize, Float32 hysteresis );

    /** Writes the document; false (and an empty document) when no level has a hysteresis and minLod is 0: nothing is worth a file */
    static bool Build( UInt32 minLod, const CLodTable::TLevelVector& appliedLevels, CORE::CDataNode& document );

    private:

    CMeshLodDocument( void );
    ~CMeshLodDocument();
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

#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CMESHLODDOCUMENT_H ? */
