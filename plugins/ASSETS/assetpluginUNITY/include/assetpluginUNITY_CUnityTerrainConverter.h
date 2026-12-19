/*
 *  assetpluginUNITY: converts a Terrain component and a TerrainData asset of Unity into terrains, grass types, detail layers and tree batches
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

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYTERRAINCONVERTER_H
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYTERRAINCONVERTER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETCONVERTERLIB_CASSETPACKCONTEXT_H
#include "AssetConverterLib_CAssetPackContext.h"
#define ASSETCONVERTERLIB_CASSETPACKCONTEXT_H
#endif /* ASSETCONVERTERLIB_CASSETPACKCONTEXT_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYPROJECT_H
#include "assetpluginUNITY_CUnityProject.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYPROJECT_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYPROJECT_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYTERRAINDATA_H
#include "assetpluginUNITY_CUnityTerrainData.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYTERRAINDATA_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYTERRAINDATA_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYMATERIALREADER_H
#include "assetpluginUNITY_CUnityMaterialReader.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYMATERIALREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYMATERIALREADER_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNITY {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Turns a Unity terrain into the terrain model of the intermediate scene: the heights, the holes and the layer
 *  weights as files below the folder of the terrain, the layers as materials and terrain layers, the painted
 *  details as grass types with detail layers and the trees as foliage types with instance batches.
 */
class GUCEF_ASSETPLUGIN_UNITY_EXPORT_CPP CUnityTerrainConverter
{
    public:

    /**
     *  Converts the Terrain component 'terrain' (its mapping, overrides applied) of the file 'owner' at 'ownerPath' onto 'node':
     *  terrain, layer materials, grass types, detail layers, tree foliage types and batches; files go below 'folder'.
     *  Returns the index of the terrain in the scene, -1 when it cannot be converted (reported)
     */
    static Int32 AddTerrain( CUnityProject& project, CUnityMaterialReader& materials, const CORE::CDataNode& terrain,
                             const CUnityYamlFile& owner, const CORE::CString& ownerPath, UInt32 node, const CORE::CString& folder );

    /** A TerrainData .asset on its own: a node at the origin with the default Terrain settings */
    static bool ImportTerrainDataAsset( CUnityProject& project, CUnityMaterialReader& materials, const CORE::CString& vfsPath, const CORE::CString& folder );

    /** Whether the .asset holds a TerrainData as its main object (meta mainObjectFileID 15600000, or class 156 first) */
    static bool IsTerrainDataAsset( CUnityProject& project, const CORE::CString& vfsPath );

    /** The folder for the terrain files of an asset: <intermediate>/embedded/<asset stem>/terrain; empty without intermediate folder */
    static CORE::CString GetFolder( ASSETCONVERTER::CAssetPackContext& context, const CORE::CString& assetVfsPath );

    private:

    class CSettings;

    /** Everything after the TerrainData is read: files, layers, details, trees and the node; the index of the terrain */
    static Int32 Build( CUnityProject& project, CUnityMaterialReader& materials, const CORE::CDataNode& terrain, CUnityTerrainData& data, const CORE::CString& dataPath,
                        const CORE::CString& dataGuid, UInt32 node, const CORE::CString& folder, const CORE::CString& subject );

    static bool AddLayers( CUnityProject& project, CUnityMaterialReader& materials, const CORE::CDataNode& terrain, const CUnityTerrainData& data, const CORE::CString& dataPath,
                           const CORE::CString& prefix, const CORE::CString& subject, ASSETCONVERTER::CAssetTerrain& out );

    static void AddDetails( CUnityProject& project, const CUnityTerrainData& data, const CSettings& settings, const CORE::CString& prefix, const CORE::CString& subject,
                            ASSETCONVERTER::CAssetTerrain& out, UInt32& painted );

    static void AddTrees( CUnityProject& project, const CUnityTerrainData& data, const CSettings& settings, UInt32 terrainNode, const CORE::CString& subject,
                          UInt32& treeCount, UInt32& prototypeCount );

    CUnityTerrainConverter( void );
    ~CUnityTerrainConverter();
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNITY */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYTERRAINCONVERTER_H ? */
