/*
 *  assetpluginMAYA: CMayaSceneBuilder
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

#ifndef GUCEF_ASSETPLUGIN_MAYA_CMAYASCENEBUILDER_H
#define GUCEF_ASSETPLUGIN_MAYA_CMAYASCENEBUILDER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_ASSETPLUGIN_MAYA_CMAYASCENE_H
#include "assetpluginMAYA_CMayaScene.h"
#define GUCEF_ASSETPLUGIN_MAYA_CMAYASCENE_H
#endif /* GUCEF_ASSETPLUGIN_MAYA_CMAYASCENE_H ? */

#ifndef GUCEF_ASSETPLUGIN_MAYA_CMAYACONNECTIONINDEX_H
#include "assetpluginMAYA_CMayaConnectionIndex.h"
#define GUCEF_ASSETPLUGIN_MAYA_CMAYACONNECTIONINDEX_H
#endif /* GUCEF_ASSETPLUGIN_MAYA_CMAYACONNECTIONINDEX_H ? */

#ifndef GUCEF_ASSETPLUGIN_MAYA_CMAYATRANSFORMREADER_H
#include "assetpluginMAYA_CMayaTransformReader.h"
#define GUCEF_ASSETPLUGIN_MAYA_CMAYATRANSFORMREADER_H
#endif /* GUCEF_ASSETPLUGIN_MAYA_CMAYATRANSFORMREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_MAYA_CMAYAMESHREADER_H
#include "assetpluginMAYA_CMayaMeshReader.h"
#define GUCEF_ASSETPLUGIN_MAYA_CMAYAMESHREADER_H
#endif /* GUCEF_ASSETPLUGIN_MAYA_CMAYAMESHREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_MAYA_CMAYAMATERIALREADER_H
#include "assetpluginMAYA_CMayaMaterialReader.h"
#define GUCEF_ASSETPLUGIN_MAYA_CMAYAMATERIALREADER_H
#endif /* GUCEF_ASSETPLUGIN_MAYA_CMAYAMATERIALREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_MAYA_CMAYASKINREADER_H
#include "assetpluginMAYA_CMayaSkinReader.h"
#define GUCEF_ASSETPLUGIN_MAYA_CMAYASKINREADER_H
#endif /* GUCEF_ASSETPLUGIN_MAYA_CMAYASKINREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_MAYA_CMAYAANIMATIONREADER_H
#include "assetpluginMAYA_CMayaAnimationReader.h"
#define GUCEF_ASSETPLUGIN_MAYA_CMAYAANIMATIONREADER_H
#endif /* GUCEF_ASSETPLUGIN_MAYA_CMAYAANIMATIONREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_MAYA_CMAYACAMERAREADER_H
#include "assetpluginMAYA_CMayaCameraReader.h"
#define GUCEF_ASSETPLUGIN_MAYA_CMAYACAMERAREADER_H
#endif /* GUCEF_ASSETPLUGIN_MAYA_CMAYACAMERAREADER_H ? */

#ifndef ASSETCONVERTERLIB_CTEXTUREFILERESOLVER_H
#include "AssetConverterLib_CTextureFileResolver.h"
#define ASSETCONVERTERLIB_CTEXTUREFILERESOLVER_H
#endif /* ASSETCONVERTERLIB_CTEXTUREFILERESOLVER_H ? */

#ifndef ASSETCONVERTERLIB_CASSETPACKCONTEXT_H
#include "AssetConverterLib_CAssetPackContext.h"
#define ASSETCONVERTERLIB_CASSETPACKCONTEXT_H
#endif /* ASSETCONVERTERLIB_CASSETPACKCONTEXT_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

#ifndef GUCEF_ASSETPLUGIN_MAYA_MACROS_H
#include "assetpluginMAYA_macros.h"
#define GUCEF_ASSETPLUGIN_MAYA_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_MAYA_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace MAYA {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Converts a CMayaScene to the asset model. Transform and joint nodes become nodes, mesh shapes become meshes on the node
 *  of their transform (with the materials of their shading groups and the skin of their skin cluster), camera shapes become
 *  cameras, and the animation curves of the transform attributes become one animation. What the converter does not read
 *  (nurbs, lights, dynamics, deformers other than the skin cluster) is reported.
 */
class GUCEF_ASSETPLUGIN_MAYA_EXPORT_CPP CMayaSceneBuilder
{
    public:

    CMayaSceneBuilder( const CMayaScene& scene, const CORE::CString& vfsPath, ASSETCONVERTER::CAssetPackContext& context, ASSETCONVERTER::CAssetScene& out, ASSETCONVERTER::CConversionReport& report );

    ~CMayaSceneBuilder();

    /** Fills the scene; false when there is nothing to convert */
    bool Build( void );

    private:

    CMayaSceneBuilder( const CMayaSceneBuilder& src );
    CMayaSceneBuilder& operator=( const CMayaSceneBuilder& src );

    void ReadFacts( void );

    void ReadTransform( UInt32 mayaNode, UInt32 assetNode );

    void ReadShape( UInt32 mayaNode );

    void ReadMesh( UInt32 mayaNode, UInt32 assetNode );

    void ReadSkin( UInt32 skinCluster, UInt32 assetNode, UInt32 meshIndex, const GUCEF::vector< GUCEF::vector< UInt32 > >& subMeshPoints, const CORE::CString& name );

    void ReadCamera( UInt32 mayaNode, UInt32 assetNode );

    void ReadAnimation( UInt32 mayaNode, UInt32 assetNode );

    void FinishAnimation( void );

    void ReportUnconverted( void );

    /** The node that a shape is attached to: the node of its transform, or a new one when that has a mesh or camera already */
    UInt32 GetShapeNode( UInt32 mayaNode );

    Int32 GetParentAssetNode( UInt32 mayaNode ) const;

    CORE::CDataNode* GetNodeFacts( UInt32 assetNode );

    const CMayaScene& m_scene;
    CORE::CString m_vfsPath;
    ASSETCONVERTER::CAssetScene& m_out;
    ASSETCONVERTER::CConversionReport& m_report;
    CMayaConnectionIndex m_connections;
    ASSETCONVERTER::CTextureFileResolver m_resolver;
    CMayaTransformReader m_transforms;
    CMayaMeshReader m_meshes;
    CMayaMaterialReader m_materials;
    CMayaSkinReader m_skins;
    CMayaAnimationReader m_animation;
    CMayaCameraReader m_cameras;
    GUCEF::vector< Int32 > m_nodeMap;
    ASSETCONVERTER::CAssetAnimation m_clip;
    Float64 m_firstFrame;
    Float64 m_lastFrame;
    Float64 m_framesPerSecond;
    bool m_hasFrames;
    UInt32 m_skippedShared;
    UInt32 m_intermediates;
    UInt32 m_otherCurves;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace MAYA */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_MAYA_CMAYASCENEBUILDER_H ? */
