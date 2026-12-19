/*
 *  assetpluginASSIMP: CAssimpAnimationReader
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

#ifndef GUCEF_ASSETPLUGIN_ASSIMP_CASSIMPANIMATIONREADER_H
#define GUCEF_ASSETPLUGIN_ASSIMP_CASSIMPANIMATIONREADER_H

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
 *  Reads the animations of an assimp scene into animation clips of the model, with the keys of the source (they are not
 *  sampled). Times go from the ticks of assimp to seconds with the ticks per second of the animation (25 when the file does not
 *  state them).
 *
 *  - The channels of nodes give the translation, rotation and scale channels of the node of the same name. An animation
 *    that repeats after its last key is a looping clip.
 *  - The morph mesh channels give the weights channel of the nodes that show the mesh: the weights of the targets at each key.
 *  - The mesh channels, which switch between animation meshes, give a weights channel that holds the weight 1 for the
 *    target that is shown and steps from key to key.
 */
class GUCEF_ASSETPLUGIN_ASSIMP_EXPORT_CPP CAssimpAnimationReader
{
    public:

    CAssimpAnimationReader( const aiScene& source                    ,
                            const CAssimpNodeMap& nodes              ,
                            ASSETCONVERTER::CAssetScene& scene       ,
                            ASSETCONVERTER::CConversionReport& report );

    ~CAssimpAnimationReader();

    /** Adds a clip to the scene for every animation of the assimp scene that animates something */
    void ReadAnimations( void );

    private:

    CAssimpAnimationReader( const CAssimpAnimationReader& src );            /**< not implemented */
    CAssimpAnimationReader& operator=( const CAssimpAnimationReader& src ); /**< not implemented */

    typedef GUCEF::vector< Float32 > TFloatVector;

    void ReadAnimation( const aiAnimation& source, UInt32 ordinal );
    void ReadNodeChannel( const aiNodeAnim& source, Float64 ticksPerSecond, ASSETCONVERTER::CAssetAnimation& animation );
    void ReadMorphChannel( const aiMeshMorphAnim& source, Float64 ticksPerSecond, ASSETCONVERTER::CAssetAnimation& animation );
    void ReadMeshChannel( const aiMeshAnim& source, Float64 ticksPerSecond, ASSETCONVERTER::CAssetAnimation& animation );

    /** The nodes of the model that show a mesh of the name, and the mesh of the assimp scene */
    void FindMeshNodes( const CORE::CString& meshName, GUCEF::vector< UInt32 >& nodes, const aiMesh*& mesh ) const;
    void CollectMeshNodes( const aiNode& node, const CORE::CString& meshName, GUCEF::vector< UInt32 >& nodes, const aiMesh*& mesh ) const;

    /** The names of the morph targets of the mesh of a node of the model, in order; empty when the node has none */
    void GetTargetNames( UInt32 node, CORE::CString::StringVector& names ) const;

    /** Adds the time in seconds when it follows the last; false for a time that does not */
    static bool AddTime( TFloatVector& times, Float64 seconds );

    private:

    const aiScene& m_source;
    const CAssimpNodeMap& m_nodes;
    ASSETCONVERTER::CAssetScene& m_scene;
    ASSETCONVERTER::CConversionReport& m_report;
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

#endif /* GUCEF_ASSETPLUGIN_ASSIMP_CASSIMPANIMATIONREADER_H ? */
