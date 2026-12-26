/*
 *  AssetConverterLib: the input of the skin weight solver: one submesh, the bones and the parameters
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

#ifndef ASSETCONVERTERLIB_SSKINWEIGHTPROBLEM_H
#define ASSETCONVERTERLIB_SSKINWEIGHTPROBLEM_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef ASSETCONVERTERLIB_MACROS_H
#include "AssetConverterLib_macros.h"
#define ASSETCONVERTERLIB_MACROS_H
#endif /* ASSETCONVERTERLIB_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CAssetSubMesh;

/**
 *  What CSkinWeightSolver solves: new weights of one submesh for the target bones.
 *
 *  - Positions of the submesh and the bone segments are in the same space: the normalised intermediate, in which the
 *    rig edit document and CRigEditApplier work (submesh positions taken as they are, bones at their bind).
 *  - 'bones' lists every bone the vertices may see, the target bones (the new or re-weighted chain) and the others:
 *    the default region is decided by which bone a vertex sees nearest. A bone is a segment from 'head' (its joint)
 *    to 'tail' (its child joint, or an extension for a leaf); head == tail is a point bone.
 *  - 'joint' is the index of the bone in the joints of the skin of the submesh, -1 for a bone the skin does not have
 *    yet. The existing influences of the submesh name joints: an influence on a joint no bone lists is left out.
 *  - 'attach' is the joint the target bones hang from (the bind position of the attach bone); the blend band lies
 *    around it. Without it there is no band.
 *  - 'region': the vertices the solver may change. Empty: the default region (see CSkinWeightSolver).
 *  - The submesh must outlive the problem; the problem holds no copy of it.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP SSkinWeightProblem
{
    public:

    typedef GUCEF::vector< UInt32 > TUInt32Vector;

    /** One bone as a segment in bind space */
    class ASSETCONVERTERLIB_PUBLIC_CPP SBone
    {
        public:

        CORE::CString name;
        Int32 joint;                /**< index in the joints of the skin, -1 for a bone the skin does not have */
        Float64 head[ 3 ];
        Float64 tail[ 3 ];
        bool target;                /**< the solver gives this bone new weights */

        SBone( void );
    };
    typedef GUCEF::vector< SBone > TBoneVector;

    /** The settings of a solve; they are stored in the autoWeights operation next to its result */
    class ASSETCONVERTERLIB_PUBLIC_CPP SParameters
    {
        public:

        CORE::CString method;       /**< the registered method, "envelopeVisibility" by default */
        Float64 power;              /**< envelope falloff: weight 1 / distance^power, 4 by default */
        UInt32 smoothPasses;        /**< Laplacian passes over the welded edge graph inside the region, 2 by default */
        UInt32 maxInfluences;       /**< the strongest influences kept per vertex, 4 by default */
        Float64 minWeight;          /**< smaller weights are dropped, 0.01 by default */
        Float64 blendBand;          /**< the width of the blend band in mean target bone lengths, 1 by default; 0 for none */
        Float64 weldTolerance;      /**< vertices this close are one vertex of the edge graph, 1e-5 by default */
        Float64 candidateRatio;     /**< target bones further than this times the nearest target bone get no weight, 3 by default */
        bool visibility;            /**< test that the straight line from a vertex to a bone stays inside the mesh, true by default */

        SParameters( void );
    };

    const CAssetSubMesh* subMesh;
    UInt32 mesh;                    /**< index of the mesh in the scene, written into the weight set */
    UInt32 subMeshIndex;            /**< index of the submesh in the mesh, written into the weight set */
    TBoneVector bones;
    bool hasAttach;
    Float64 attach[ 3 ];
    TUInt32Vector region;
    SParameters parameters;

    SSkinWeightProblem( void );

    /** The number of bones with 'target' set */
    UInt32 GetTargetCount( void ) const;

    /** The index of the bone with the name, -1 when there is none */
    Int32 FindBone( const CORE::CString& name ) const;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_SSKINWEIGHTPROBLEM_H ? */
