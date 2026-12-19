/*
 *  assetpluginASSIMP: CAssimpMeshReader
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

#ifndef GUCEF_ASSETPLUGIN_ASSIMP_CASSIMPMESHREADER_H
#define GUCEF_ASSETPLUGIN_ASSIMP_CASSIMPMESHREADER_H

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

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

#ifndef GUCEF_ASSETPLUGIN_ASSIMP_CASSIMPNODEMAP_H
#include "assetpluginASSIMP_CAssimpNodeMap.h"
#define GUCEF_ASSETPLUGIN_ASSIMP_CASSIMPNODEMAP_H
#endif /* GUCEF_ASSETPLUGIN_ASSIMP_CASSIMPNODEMAP_H ? */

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
 *  Builds the model meshes and skins of the nodes of an assimp scene.
 *
 *  - The meshes of a node become one model mesh with a submesh per assimp mesh (an assimp mesh has one material), with
 *    all UV sets that the model holds (4), the first colour set, the normals and, where the file has them, the tangents
 *    with their handedness. UV coordinates go from the V up convention of assimp to the V down convention of glTF.
 *    Meshes of points and lines are not part of the model.
 *  - The bones of the meshes of a node become one skin: a joint per node that a bone names, with the offset matrix as
 *    inverse bind matrix. Every influence of a vertex is kept (the influences per vertex of a submesh are the highest
 *    count of the mesh), strongest first, the weights summing to one.
 *  - The animation meshes of a mesh become morph targets as deltas to the vertices of the mesh, in the order of the
 *    animation meshes. The submeshes of one model mesh get the same targets.
 *  - Nodes with the same meshes share the model mesh and the skin.
 */
class GUCEF_ASSETPLUGIN_ASSIMP_EXPORT_CPP CAssimpMeshReader
{
    public:

    /** 'nodes' gives the index in the model of every node of the scene */
    CAssimpMeshReader( const aiScene& source                    ,
                       const CAssimpNodeMap& nodes              ,
                       ASSETCONVERTER::CAssetScene& scene       ,
                       ASSETCONVERTER::CConversionReport& report );

    ~CAssimpMeshReader();

    /** The mesh and the skin of a node that has meshes (-1 for none); false when the node has no mesh the model can hold */
    bool ReadNodeMeshes( const aiNode& node, Int32& meshIndex, Int32& skinIndex );

    /** Whether the mesh has triangles: meshes of points and lines are not part of the model */
    static bool IsTriangleMesh( const aiMesh& mesh );

    /** The name of the morph target of an animation mesh: its own name, else "morph<ordinal>" */
    static CORE::CString GetMorphTargetName( const aiAnimMesh* target, UInt32 ordinal );

    private:

    CAssimpMeshReader( const CAssimpMeshReader& src );              /**< not implemented */
    CAssimpMeshReader& operator=( const CAssimpMeshReader& src );   /**< not implemented */

    typedef GUCEF::map< UInt32, UInt32 > TJointOfNodeMap;
    typedef GUCEF::map< CORE::CString, UInt32 > TGroupMap;
    typedef GUCEF::vector< GUCEF::vector< Float32 > > TDenseVector;

    Int32 ReadSkin( const GUCEF::vector< UInt32 >& sources, const CORE::CString& name, TJointOfNodeMap& jointOfNode );
    Int32 FindBoneNode( const aiBone& bone ) const;
    void BuildSubMesh( const aiMesh& mesh, const TJointOfNodeMap& jointOfNode, bool skinned, ASSETCONVERTER::CAssetSubMesh& subMesh );
    void BuildMorphTargets( const aiMesh& mesh, ASSETCONVERTER::CAssetSubMesh& subMesh );
    void EqualiseMorphTargets( ASSETCONVERTER::CAssetMesh& mesh );

    private:

    const aiScene& m_source;
    const CAssimpNodeMap& m_nodes;
    ASSETCONVERTER::CAssetScene& m_scene;
    ASSETCONVERTER::CConversionReport& m_report;
    TGroupMap m_meshes;         /**< the model mesh of a combination of assimp meshes */
    TGroupMap m_skins;          /**< the skin of a combination of assimp meshes */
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

#endif /* GUCEF_ASSETPLUGIN_ASSIMP_CASSIMPMESHREADER_H ? */
