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
#ifndef GUCEF_ASSETPLUGIN_USD_CUSDSCENEBUILDER_H
#define GUCEF_ASSETPLUGIN_USD_CUSDSCENEBUILDER_H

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

#ifndef GUCEF_ASSETPLUGIN_USD_CUSDSHADEREADER_H
#include "assetpluginUSD_CUsdShadeReader.h"
#define GUCEF_ASSETPLUGIN_USD_CUSDSHADEREADER_H
#endif /* GUCEF_ASSETPLUGIN_USD_CUSDSHADEREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_USD_CUSDGEOMREADER_H
#include "assetpluginUSD_CUsdGeomReader.h"
#define GUCEF_ASSETPLUGIN_USD_CUSDGEOMREADER_H
#endif /* GUCEF_ASSETPLUGIN_USD_CUSDGEOMREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_USD_CUSDSKELREADER_H
#include "assetpluginUSD_CUsdSkelReader.h"
#define GUCEF_ASSETPLUGIN_USD_CUSDSKELREADER_H
#endif /* GUCEF_ASSETPLUGIN_USD_CUSDSKELREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_USD_CUSDLUXREADER_H
#include "assetpluginUSD_CUsdLuxReader.h"
#define GUCEF_ASSETPLUGIN_USD_CUSDLUXREADER_H
#endif /* GUCEF_ASSETPLUGIN_USD_CUSDLUXREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_USD_CUSDINSTANCERREADER_H
#include "assetpluginUSD_CUsdInstancerReader.h"
#define GUCEF_ASSETPLUGIN_USD_CUSDINSTANCERREADER_H
#endif /* GUCEF_ASSETPLUGIN_USD_CUSDINSTANCERREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_USD_CUSDXFORMREADER_H
#include "assetpluginUSD_CUsdXformReader.h"
#define GUCEF_ASSETPLUGIN_USD_CUSDXFORMREADER_H
#endif /* GUCEF_ASSETPLUGIN_USD_CUSDXFORMREADER_H ? */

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
 *  Builds the scene of the model from a stage: the coordinate system and the units of the stage, the nodes with their
 *  transforms for the prims, the meshes, skins, cameras, lights, instancers and materials, and the animations (animated
 *  transforms and the skeleton animations). What is not converted is reported through the context.
 */
class GUCEF_ASSETPLUGIN_USD_EXPORT_CPP CUsdSceneBuilder
{
    public:

    explicit CUsdSceneBuilder( CUsdImportContext& context );

    void Build( void );

    private:

    CUsdSceneBuilder( const CUsdSceneBuilder& src );              /**< not implemented */
    CUsdSceneBuilder& operator=( const CUsdSceneBuilder& src );   /**< not implemented */

    void SetUpScene( void );

    void Visit( const CUsdPrim& prim, Int32 parentNode, UInt32 depth );

    /** Whether the prim and what is below it are not part of the scene: inactive, class or override prims, hidden ones and the guide and proxy purposes */
    bool IsExcluded( const CUsdPrim& prim ) const;

    /** Whether the prim has a type that no node stands for: materials, shaders and the data of the skeleton schema */
    static bool IsDataPrim( const CORE::CString& typeName );

    UInt32 AddNodeFor( const CUsdPrim& prim, Int32 parentNode );

    /** A child node that turns the axes of a camera or a light of USD (looking along -Z with +Y up) to those of the scene when the stage is not Y up */
    UInt32 AddAimNode( UInt32 node );

    void ConvertMesh( const CUsdPrim& prim, UInt32 node );

    void ConvertCamera( const CUsdPrim& prim, UInt32 node );

    void ConvertLight( const CUsdPrim& prim, UInt32 node );

    /** The meshes with a skeleton or blend shapes are converted when the skeletons are known */
    void ConvertBoundMeshes( void );

    void ConvertSkeletonAnimations( void );

    void ConvertTransformAnimations( void );

    typedef GUCEF::map< CORE::CString, UInt32 > TNodeMap;

    CUsdImportContext* m_context;
    CUsdShadeReader m_shade;
    CUsdGeomReader m_geom;
    CUsdSkelReader m_skel;
    CUsdLuxReader m_lux;
    CUsdInstancerReader m_instancer;
    bool m_isZUp;
    TNodeMap m_animatedNodes;        /**< prim path to the node of a prim with an animated transform */
    TNodeMap m_skeletonNodes;        /**< prim path of a skeleton to its node */
    TNodeMap m_boundMeshes;          /**< prim path of a mesh with a skeleton binding or blend shapes to its node */
    GUCEF::map< CORE::CString, GUCEF::vector< UInt32 > > m_morphNodes;    /**< skeleton path to the nodes of its meshes with blend shapes */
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

#endif /* GUCEF_ASSETPLUGIN_USD_CUSDSCENEBUILDER_H ? */
