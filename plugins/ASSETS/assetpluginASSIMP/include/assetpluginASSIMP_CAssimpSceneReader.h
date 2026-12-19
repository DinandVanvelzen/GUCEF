/*
 *  assetpluginASSIMP: CAssimpSceneReader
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

#ifndef GUCEF_ASSETPLUGIN_ASSIMP_CASSIMPSCENEREADER_H
#define GUCEF_ASSETPLUGIN_ASSIMP_CASSIMPSCENEREADER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <assimp/scene.h>

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef ASSETCONVERTERLIB_CASSETPACKCONTEXT_H
#include "AssetConverterLib_CAssetPackContext.h"
#define ASSETCONVERTERLIB_CASSETPACKCONTEXT_H
#endif /* ASSETCONVERTERLIB_CASSETPACKCONTEXT_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

#ifndef GUCEF_ASSETPLUGIN_ASSIMP_CASSIMPNODEMAP_H
#include "assetpluginASSIMP_CAssimpNodeMap.h"
#define GUCEF_ASSETPLUGIN_ASSIMP_CASSIMPNODEMAP_H
#endif /* GUCEF_ASSETPLUGIN_ASSIMP_CASSIMPNODEMAP_H ? */

#ifndef GUCEF_ASSETPLUGIN_ASSIMP_CASSIMPMESHREADER_H
#include "assetpluginASSIMP_CAssimpMeshReader.h"
#define GUCEF_ASSETPLUGIN_ASSIMP_CASSIMPMESHREADER_H
#endif /* GUCEF_ASSETPLUGIN_ASSIMP_CASSIMPMESHREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_ASSIMP_MACROS_H
#include "assetpluginASSIMP_macros.h"
#define GUCEF_ASSETPLUGIN_ASSIMP_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_ASSIMP_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace ASSIMP {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Reads a model file of one of the formats of assimp into the model of the asset converter: the file is read through the
 *  VFS (CAssimpVfsIOSystem) and assimp triangulates the faces, joins the vertices that are the same, generates smooth normals
 *  where the file has none and sorts points and lines out of the meshes. Nothing else is changed: the bones, the node tree, the
 *  animations and the materials are those of the file.
 *
 *  - The node tree with its transforms, the meshes with skins and morph targets (CAssimpMeshReader), the materials
 *    (CAssimpMaterialReader) and the animations (CAssimpAnimationReader).
 *  - Lights and cameras sit on the node of their name. Assimp gives them a position and a direction in the space of that
 *    node, so where those are not the origin and the forward axis of the scene a child node holds the light or camera.
 *  - The scene states the axes and the unit of glTF: the formats here do not state their own, except Collada, which assimp
 *    turns to Y up and metres itself.
 *  - The files that the import opened besides the model are dependencies of the asset.
 */
class GUCEF_ASSETPLUGIN_ASSIMP_EXPORT_CPP CAssimpSceneReader
{
    public:

    CAssimpSceneReader( const CORE::CString& vfsPath                ,
                        ASSETCONVERTER::CAssetPackContext& context  ,
                        ASSETCONVERTER::CAssetScene& scene          ,
                        ASSETCONVERTER::CConversionReport& report   );

    ~CAssimpSceneReader();

    /** Reads the file into the scene; false (with the reason in the report) when the file cannot be read */
    bool Read( void );

    private:

    CAssimpSceneReader( const CAssimpSceneReader& src );                /**< not implemented */
    CAssimpSceneReader& operator=( const CAssimpSceneReader& src );     /**< not implemented */

    void ReadFacts( const aiScene& source, const CORE::CString& importerName );
    void ReadNode( const aiNode& node, Int32 parent );
    void ReadMeshes( const aiNode& node, CAssimpMeshReader& meshes );
    void ReadLights( const aiScene& source );
    void ReadCameras( const aiScene& source );

    /**
     *  The node that holds a light or camera: 'node' itself, or a new child of it that has the position and the direction
     *  of the light or camera when those are not the origin and the forward axis of the scene
     */
    Int32 AddHolder( Int32 node, const CORE::CString& name, const aiVector3D& position, const aiVector3D& direction, const aiVector3D& up, bool useDirection );

    static void ReadMetaData( const aiMetadata& source, CORE::CDataNode& node );

    private:

    CORE::CString m_vfsPath;
    ASSETCONVERTER::CAssetPackContext& m_context;
    ASSETCONVERTER::CAssetScene& m_scene;
    ASSETCONVERTER::CConversionReport& m_report;
    CAssimpNodeMap m_nodes;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSIMP */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_ASSIMP_CASSIMPSCENEREADER_H ? */
