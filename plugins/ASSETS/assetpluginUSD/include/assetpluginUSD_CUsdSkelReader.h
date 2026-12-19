/*
 *  assetpluginUSD: GUCEF asset converter plugin: USD import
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
#ifndef GUCEF_ASSETPLUGIN_USD_CUSDSKELREADER_H
#define GUCEF_ASSETPLUGIN_USD_CUSDSKELREADER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_USD_MACROS_H
#include "assetpluginUSD_macros.h"
#define GUCEF_ASSETPLUGIN_USD_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_USD_MACROS_H ? */

#ifndef GUCEF_ASSETPLUGIN_USD_CUSDIMPORTCONTEXT_H
#include "assetpluginUSD_CUsdImportContext.h"
#define GUCEF_ASSETPLUGIN_USD_CUSDIMPORTCONTEXT_H
#endif /* GUCEF_ASSETPLUGIN_USD_CUSDIMPORTCONTEXT_H ? */

#ifndef GUCEF_ASSETPLUGIN_USD_CUSDXFORMREADER_H
#include "assetpluginUSD_CUsdXformReader.h"
#define GUCEF_ASSETPLUGIN_USD_CUSDXFORMREADER_H
#endif /* GUCEF_ASSETPLUGIN_USD_CUSDXFORMREADER_H ? */

#ifndef ASSETCONVERTERLIB_CASSETMESH_H
#include "AssetConverterLib_CAssetMesh.h"
#define ASSETCONVERTERLIB_CASSETMESH_H
#endif /* ASSETCONVERTERLIB_CASSETMESH_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSKIN_H
#include "AssetConverterLib_CAssetSkin.h"
#define ASSETCONVERTERLIB_CASSETSKIN_H
#endif /* ASSETCONVERTERLIB_CASSETSKIN_H ? */

#ifndef ASSETCONVERTERLIB_CASSETANIMATION_H
#include "AssetConverterLib_CAssetAnimation.h"
#define ASSETCONVERTERLIB_CASSETANIMATION_H
#endif /* ASSETCONVERTERLIB_CASSETANIMATION_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace USD {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Converts UsdSkel: the skeleton of a Skeleton prim into the joint nodes and the skin of the model, the binding of a mesh
 *  (joint indices and weights, the geometry bind transform), its blend shapes as morph targets and the animation of a
 *  SkelAnimation prim as joint and weight channels.
 */
class GUCEF_ASSETPLUGIN_USD_EXPORT_CPP CUsdSkelReader
{
    public:

    explicit CUsdSkelReader( CUsdImportContext& context );

    /** The skeleton a prim is bound to: the one of its skel:skeleton relationship or of its closest ancestor with one */
    bool FindSkeleton( const CUsdPrim& prim, CUsdPrim& skeleton ) const;

    /** Makes the joint nodes below the node of the skeleton and the skin, once for a skeleton; the index of the skin, -1 when the skeleton has no joints */
    Int32 ReadSkeleton( const CUsdPrim& skeleton, UInt32 skeletonNode );

    /** Gives the vertices of the mesh their joints and weights and moves the mesh by its geometry bind transform; false when the mesh has no usable binding */
    bool SkinMesh( const CUsdPrim& meshPrim, const CUsdPrim& skeleton, Int32 skin, ASSETCONVERTER::CAssetMesh& mesh, const GUCEF::vector< GUCEF::vector< UInt32 > >& pointIndices );

    /** Adds the blend shapes of the mesh as morph targets to every submesh; the number of targets */
    UInt32 ReadBlendShapes( const CUsdPrim& meshPrim, ASSETCONVERTER::CAssetMesh& mesh, const GUCEF::vector< GUCEF::vector< UInt32 > >& pointIndices );

    /**
     *  Adds the animation the skeleton is bound to (its skel:animationSource) as an animation of the scene. 'morphNodes' are the
     *  nodes whose meshes have the blend shapes the animation weighs.
     */
    void ReadAnimation( const CUsdPrim& skeleton, Int32 skin, const GUCEF::vector< UInt32 >& morphNodes );

    private:

    CUsdSkelReader( const CUsdSkelReader& src );              /**< not implemented */
    CUsdSkelReader& operator=( const CUsdSkelReader& src );   /**< not implemented */

    static bool ReadGeomBind( const CUsdPrim& meshPrim, MATH::TFloat64Matrix4D& matrix );

    void ReadJointChannels( const CUsdPrim& animation, const char* attribute, UInt32 components, ASSETCONVERTER::TAnimationPath path, const GUCEF::vector< Int32 >& jointNodes, Float64 timeCodesPerSecond, ASSETCONVERTER::CAssetAnimation& result, Float64& first, Float64& last ) const;

    CUsdImportContext* m_context;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace USD */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_USD_CUSDSKELREADER_H ? */
