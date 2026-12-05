/*
 *  AssetWorkbenchLib: the operations of a rig edit document that the bone tools commit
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

#ifndef ASSETWORKBENCHLIB_CRIGEDITOPERATIONS_H
#define ASSETWORKBENCHLIB_CRIGEDITOPERATIONS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_MATH_MATRICES_H
#include "gucefMATH_matrices.h"
#define GUCEF_MATH_MATRICES_H
#endif /* GUCEF_MATH_MATRICES_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef ASSETCONVERTERLIB_SSKINWEIGHTPROBLEM_H
#include "AssetConverterLib_SSkinWeightProblem.h"
#define ASSETCONVERTERLIB_SSKINWEIGHTPROBLEM_H
#endif /* ASSETCONVERTERLIB_SSKINWEIGHTPROBLEM_H ? */

#ifndef ASSETWORKBENCHLIB_CRIGSURFACEPROBE_H
#include "AssetWorkbenchLib_CRigSurfaceProbe.h"
#define ASSETWORKBENCHLIB_CRIGSURFACEPROBE_H
#endif /* ASSETWORKBENCHLIB_CRIGSURFACEPROBE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Makes the operations of a rig edit document (ASSETCONVERTER::CRigEditDocument) that the
 *  bone tools, the Rig menu and the rig console command commit, and answers what they need to know about the bones of a scene.
 *  Positions and bind transforms are in the space of the document. Stateless.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CRigEditOperations
{
    public:

    typedef MATH::TFloat32Matrix4D TMatrix;
    typedef GUCEF::vector< TMatrix > TMatrixVector;
    typedef GUCEF::vector< CORE::CDataNode > TOperationVector;

    /** The role of a fitted chain */
    static const CORE::CString ChainRole;

    /** addBone { name, parent, bindWorld, role }; an empty parent hangs it from the root joint of the skin */
    static CORE::CDataNode MakeAddBone( const CORE::CString& name, const CORE::CString& parent, const TMatrix& bindWorld, const CORE::CString& role );

    /** addChain { attach, role, joints: [ { name, bindWorld } ], tip, count, spacing }: the fit parameters are kept for display and re-fit */
    static CORE::CDataNode MakeAddChain( const CORE::CString& attach, const CORE::CString::StringVector& names, const TMatrixVector& binds,
                                         const CORE::CString& role, const Float64* tip, UInt32 count, const CORE::CString& spacing );

    /** insertBone { bone, at, name }, with { child } when given */
    static CORE::CDataNode MakeInsertBone( const CORE::CString& bone, Float32 at, const CORE::CString& name, const CORE::CString& child );

    /** deleteBone { bone, weightsTo }, with { target } for "explicit" */
    static CORE::CDataNode MakeDeleteBone( const CORE::CString& bone, const CORE::CString& weightsTo, const CORE::CString& target );

    /** renameBone { from, to } */
    static CORE::CDataNode MakeRenameBone( const CORE::CString& from, const CORE::CString& to );

    /** reparentBone { name, parent }; an empty parent makes it a root */
    static CORE::CDataNode MakeReparentBone( const CORE::CString& name, const CORE::CString& parent );

    /** mirrorBones { bones, plane: "x=0", nameRule: "auto", weights } */
    static CORE::CDataNode MakeMirrorBones( const CORE::CString::StringVector& bones, bool weights );

    /** autoWeights { mesh, subMesh, targets, attach, method, power, smoothPasses, maxInfluences, blendBand }; the history adds its "result" */
    static CORE::CDataNode MakeAutoWeights( UInt32 mesh, UInt32 subMesh, const CORE::CString::StringVector& targets, const CORE::CString& attach,
                                            const ASSETCONVERTER::SSkinWeightProblem::SParameters& parameters );

    /**
     *  The bind transforms of the joints of a fitted chain: joints 1 .. N of the fit (joint 0 is the attach joint), each at its point
     *  with its primary axis (to its child) as local +Y and its up axis as +Z, the convention the cooker builds bones in
     */
    static void GetChainBinds( const CRigSurfaceProbe::TFitter::SResult& fit, TMatrixVector& binds );

    /** The bind of a joint pointing along 'primary' (local +Y) with 'up' as near to local +Z as it can be */
    static TMatrix MakeBind( const CRigSurfaceProbe::TPoint& position, const CRigSurfaceProbe::TVector& primary, const CRigSurfaceProbe::TVector& up );

    /** 'base', or 'base' with the first free number ("Tail_2") when a node of the scene has that name */
    static CORE::CString MakeUniqueName( const ASSETCONVERTER::CAssetScene& scene, const CORE::CString& base );

    /** Names for the joints of a chain: "<chain>_01" .. "<chain>_<count>", with a chain name that no node of the scene starts them with */
    static void MakeChainNames( const ASSETCONVERTER::CAssetScene& scene, const CORE::CString& chain, UInt32 count, CORE::CString::StringVector& names );

    /** The skin a node is a joint of, -1 for none */
    static Int32 FindSkinOf( const ASSETCONVERTER::CAssetScene& scene, Int32 node );

    /** The joints below a joint (depth first), by name */
    static void GetDescendantJoints( const ASSETCONVERTER::CAssetScene& scene, const CORE::CString& joint, CORE::CString::StringVector& names );

    /** The child joints of a joint, by name */
    static void GetChildJoints( const ASSETCONVERTER::CAssetScene& scene, const CORE::CString& joint, CORE::CString::StringVector& names );

    /** The bind of a node of the scene: of a joint the inverse of its inverse bind matrix, of another node its world transform; false for an unknown name */
    static bool GetBindWorld( const ASSETCONVERTER::CAssetScene& scene, const CORE::CString& name, TMatrix& bind );

    /** The mesh and submesh pairs the auto weights of a skin solve: the submeshes of meshes the skin skins, and those of meshes that no skin skins yet */
    static void GetWeightedSubMeshes( const ASSETCONVERTER::CAssetScene& scene, Int32 skin, GUCEF::vector< UInt32 >& meshes, GUCEF::vector< UInt32 >& subMeshes );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CRIGEDITOPERATIONS_H ? */
