/*
 *  the reader of the precomputed occlusion culling data of a Unity scene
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

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYOCCLUSIONCULLINGREADER_H
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYOCCLUSIONCULLINGREADER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_MACROS_H
#include "assetpluginUNITY_macros.h"
#define GUCEF_ASSETPLUGIN_UNITY_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_MACROS_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLFILE_H
#include "assetpluginUNITY_CUnityYamlFile.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLFILE_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLFILE_H ? */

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
 *  Reads the OcclusionCullingData asset (class 363) of a Unity scene, text or binary. The data is the potentially visible
 *  set of the editor bake (cells and the static renderers they see); the engine culls by frustum and occlusion is a
 *  choice of the runtime, so the data has no place in the intermediate model and is only counted. The counts are added
 *  as attributes of a notConverted node (the one of CAssetBakedLighting):
 *   - occlusionCullingPvsBytes: the size of m_PVSData
 *   - occlusionCullingScenes: the entries of m_Scenes
 *   - occlusionCullingStaticRenderers: the entries of m_StaticRenderers
 *   - occlusionCullingPortals: the entries of m_Portals
 *  The fields are read by name; an absent field counts as 0.
 */
class GUCEF_ASSETPLUGIN_UNITY_EXPORT_CPP CUnityOcclusionCullingReader
{
    public:

    static const Int32 OcclusionCullingDataClassId = 363;

    /** False, with 'problem', when the file has no OcclusionCullingData or its m_PVSData cannot be read */
    static bool Read( const CUnityYamlFile& file, CORE::CDataNode& notConverted, CORE::CString& problem );

    private:

    CUnityOcclusionCullingReader( void );
    ~CUnityOcclusionCullingReader();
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

#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYOCCLUSIONCULLINGREADER_H ? */
