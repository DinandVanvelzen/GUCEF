/*
 *  AssetConverterLib: binds named morph weight channels to the meshes that show them
 *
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

#ifndef ASSETCONVERTERLIB_CASSETMORPHWEIGHTBINDER_H
#define ASSETCONVERTERLIB_CASSETMORPHWEIGHTBINDER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

class CConversionReport;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Importers whose sources address morph weights by name (Unity blend shape curves, Unreal float curves) write weights
 *  channels with targetNames. The binder turns them into channels in the order of the morph targets of the mesh, on
 *  the nodes that show the mesh, which is the form the exporters and the cooker consume.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CAssetMorphWeightBinder
{
    public:

    /** The targets of a mesh: those of its first submesh with targets (all submeshes of a mesh have the same list); null when none */
    static const CAssetSubMesh::TMorphTargetVector* GetTargets( const CAssetScene& scene, Int32 meshIndex );

    /** Index of a target by name: exact match first, then the part after the last '.' of both names; -1 when none */
    static Int32 FindTarget( const CAssetSubMesh::TMorphTargetVector& targets, const CORE::CString& name );

    /**
     *  Every weights channel with targetNames becomes, for each node in the subtree of its targetNode (the node itself
     *  first) whose mesh has targets matching at least one name, a channel on that node in the order of the mesh's
     *  targets (unmatched targets keep their default weight; cubic in/out tangents of unmatched targets are 0). Names
     *  that match no target of any such mesh are reported once per animation (info). A channel that binds to no mesh
     *  stays as it is (named) and is reported (approximation: "weights of <names> have no mesh to drive").
     *  Returns the number of channels bound.
     */
    static UInt32 Bind( CAssetScene& scene, CConversionReport* report );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CASSETMORPHWEIGHTBINDER_H ? */
