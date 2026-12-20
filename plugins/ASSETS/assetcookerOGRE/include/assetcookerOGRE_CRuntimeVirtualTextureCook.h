/*
 *  assetcookerOGRE: Cooks the runtime virtual texture volumes of a scene of an asset of the intermediate into node user data of the DotScene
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

#ifndef GUCEF_ASSETCOOKER_OGRE_CRUNTIMEVIRTUALTEXTURECOOK_H
#define GUCEF_ASSETCOOKER_OGRE_CRUNTIMEVIRTUALTEXTURECOOK_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CRUNTIMEVIRTUALTEXTUREVOLUME_H
#include "assetcookerOGRECOMMON_CRuntimeVirtualTextureVolume.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CRUNTIMEVIRTUALTEXTUREVOLUME_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CRUNTIMEVIRTUALTEXTUREVOLUME_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRE_CDOTSCENEWRITER_H
#include "assetcookerOGRE_CDotSceneWriter.h"
#define GUCEF_ASSETCOOKER_OGRE_CDOTSCENEWRITER_H
#endif /* GUCEF_ASSETCOOKER_OGRE_CDOTSCENEWRITER_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRE_MACROS_H
#include "assetcookerOGRE_macros.h"
#define GUCEF_ASSETCOOKER_OGRE_MACROS_H
#endif /* GUCEF_ASSETCOOKER_OGRE_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Cooks the runtime virtual texture volumes of a scene (CAssetRuntimeVirtualTextureVolume; those of the scene, else those of the
 *  sidecar, found by the name of their node) into the DotScene. A volume of the intermediate is a box centred on its node; the
 *  runtime (CSceneLoaderHooks) takes a corner and the size in metres from the user data "rvt" of a node, so the cooker adds a
 *  child node "<node>.rvt" of the node at the corner of the box (minus half the size, along the local axes) that holds the text
 *
 *    <name> size=<x>,<y>,<z> [terrain=<node>] [type=worldHeight|surface|worldHeight+surface] [levels=<n>] [resolution=<n>] [firstLevelSide=<m>]
 *    [mips=<n>]
 *
 *  with the size in world metres (the size of the volume times the length of the axes of the world matrix of its node). A volume
 *  that the runtime could not read is left out with the reason in the report: a name that is empty or holds a space or '=', a
 *  name used by an earlier volume, a size that is not above 0 along all axes, a node that is not in the scene file, a terrain
 *  node whose name holds a space. A world height without a terrain node is left out of the kind with a warning; a volume left
 *  without a kind is left out.
 */
class GUCEF_ASSETCOOKER_OGRE_EXPORT_CPP CRuntimeVirtualTextureCook
{
    public:

    CRuntimeVirtualTextureCook( const ASSETCONVERTER::CAssetScene& scene     ,
                                ASSETCONVERTER::CConversionReport& report    );

    /** The volumes of the sidecar when the scene has none */
    void SetSidecar( const CORE::CDataNode& sidecar );

    /** The names the DotScene writer gives the nodes of the scene (CDotSceneWriter::PreviewNodeNames()) */
    void SetNodeNames( const CDotSceneWriter::TNameMap& nodeNames );

    /** Adds the corner nodes to 'dotScene' (before it writes). The number of volumes cooked; the others are in the report */
    UInt32 Cook( CDotSceneWriter& dotScene );

    /** The text of the user data "rvt": the name, the size in metres, the terrain node name and the settings of the volume */
    static CORE::CString MakeText( const OGRECOMMON::CRuntimeVirtualTextureVolume& volume );

    private:

    CRuntimeVirtualTextureCook( const CRuntimeVirtualTextureCook& src );              /**< not implemented */
    CRuntimeVirtualTextureCook& operator=( const CRuntimeVirtualTextureCook& src );   /**< not implemented */

    private:

    const ASSETCONVERTER::CAssetScene& m_scene;
    ASSETCONVERTER::CConversionReport& m_report;
    const CORE::CDataNode* m_sidecar;
    CDotSceneWriter::TNameMap m_nodeNames;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETCOOKER_OGRE_CRUNTIMEVIRTUALTEXTURECOOK_H ? */
