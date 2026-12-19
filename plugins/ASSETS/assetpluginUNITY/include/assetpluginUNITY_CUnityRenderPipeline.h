/*
 *  assetpluginUNITY: the render pipeline of a Unity project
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

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYRENDERPIPELINE_H
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYRENDERPIPELINE_H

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

class CUnityProject;

/**
 *  The render pipeline a Unity project renders with, read from the project itself:
 *  - ProjectSettings/GraphicsSettings.asset 'm_CustomRenderPipeline' is the pipeline asset of the project (none: the Built-in
 *    pipeline); ProjectSettings/QualitySettings.asset 'customRenderPipeline' of the quality level that is current overrides it;
 *  - the class of the pipeline asset decides between URP (UniversalRenderPipelineAsset: 'm_RendererDataList') and HDRP
 *    (HDRenderPipelineAsset: 'm_RenderPipelineSettings');
 *  - when the project has no pipeline asset in its settings (a package of assets, an incomplete project), the packages of
 *    Packages/manifest.json (com.unity.render-pipelines.universal, com.unity.render-pipelines.high-definition) and the Global Settings asset of the
 *    pipeline (UniversalRenderPipelineGlobalSettings.asset, HDRenderPipelineGlobalSettings.asset) in the pack are the evidence.
 *  The result says where it comes from, so a report can name it.
 */
class GUCEF_ASSETPLUGIN_UNITY_EXPORT_CPP CUnityRenderPipeline
{
    public:

    enum EKind
    {
        KIND_UNKNOWN = 0,       /**< nothing in the pack tells */
        KIND_BUILTIN,           /**< the Built-in render pipeline */
        KIND_URP,               /**< the Universal render pipeline */
        KIND_HDRP               /**< the High Definition render pipeline */
    };

    EKind kind;
    CORE::CString source;               /**< where the decision comes from, as text for a report; empty when unknown */
    CORE::CString pipelineAssetPath;    /**< the VFS path of the pipeline asset in effect; empty when none */
    bool hasUrpPackage;                 /**< the manifest lists the Universal RP package */
    bool hasHdrpPackage;                /**< the manifest lists the High Definition RP package */
    bool qualityLevelsDiffer;           /**< quality levels name pipelines of different kinds */

    CUnityRenderPipeline( void );

    /** Reads the render pipeline of the project in the pack of 'project' */
    static CUnityRenderPipeline Detect( CUnityProject& project );

    /** The kind of a pipeline asset (a MonoBehaviour body) by its class name or its members; KIND_UNKNOWN when it is neither */
    static EKind ClassifyPipelineAsset( const CORE::CDataNode& body );

    /** Whether the text of a manifest.json lists the package as a dependency */
    static bool ManifestHasPackage( const CORE::CString& manifestText, const CORE::CString& packageName );

    /** "unknown", "builtin", "urp", "hdrp" */
    static const char* GetKindName( EKind kind );

    /** Whether the target type of a Shader Graph (the name of its class) belongs to the pipeline */
    static bool IsTargetOf( EKind kind, const CORE::CString& targetType );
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

#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYRENDERPIPELINE_H ? */
