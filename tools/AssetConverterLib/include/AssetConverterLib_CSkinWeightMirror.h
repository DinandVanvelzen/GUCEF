/*
 *  AssetConverterLib: mirrors the skin weights of one side of a rig onto the other by the positions of the vertices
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

#ifndef ASSETCONVERTERLIB_CSKINWEIGHTMIRROR_H
#define ASSETCONVERTERLIB_CSKINWEIGHTMIRROR_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef ASSETCONVERTERLIB_CRIGEDITWEIGHTSET_H
#include "AssetConverterLib_CRigEditWeightSet.h"
#define ASSETCONVERTERLIB_CRIGEDITWEIGHTSET_H
#endif /* ASSETCONVERTERLIB_CRIGEDITWEIGHTSET_H ? */

#ifndef ASSETCONVERTERLIB_CRIGMIRRORPLANE_H
#include "AssetConverterLib_CRigMirrorPlane.h"
#define ASSETCONVERTERLIB_CRIGMIRRORPLANE_H
#endif /* ASSETCONVERTERLIB_CRIGMIRRORPLANE_H ? */

#ifndef ASSETCONVERTERLIB_CSKINWEIGHTTRANSFER_H
#include "AssetConverterLib_CSkinWeightTransfer.h"
#define ASSETCONVERTERLIB_CSKINWEIGHTTRANSFER_H
#endif /* ASSETCONVERTERLIB_CSKINWEIGHTTRANSFER_H ? */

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

/**
 *  Mirrors skin weights across a plane by position. The submeshes the skin deforms are taken together, so the two
 *  sides may be separate submeshes or meshes. Joints are given as pairs: 'partners' names for every joint of the skin
 *  the joint on the other side (the joint itself for a bone of the middle or one without a counterpart); the 'sources'
 *  are the joints whose weights are mirrored, their partners the destinations.
 *
 *  - A vertex on the other side than the source side takes the weights of the closest point of the mirrored surface
 *    within the tolerance (CSkinWeightTransfer: on a symmetric mesh that is its mirror vertex), every joint replaced by
 *    its partner. It is only changed when those weights reach a destination joint, or when it had weight on one.
 *  - A vertex on the plane (within the plane band) with weight on a source or destination joint is made symmetric: half
 *    of its own weights and half of their mirror image.
 *  - Every other vertex is left as it is, the source side in particular.
 *  Unmatched are the vertices of the source side with weight on a source joint that have no mirror surface within the
 *  tolerance (their weights have nowhere to go), and the vertices of the other side with weight on a destination joint
 *  without one (they keep their weights).
 *
 *  The result is one weight set per submesh with vertices to change, in the joint names given (they must differ).
 *  The scene is not changed. Everything runs on the calling thread and the same input gives the same bytes.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CSkinWeightMirror
{
    public:

    typedef GUCEF::vector< UInt32 > TUInt32Vector;
    typedef GUCEF::vector< CRigEditWeightSet > TWeightSetVector;

    class ASSETCONVERTERLIB_PUBLIC_CPP SSettings
    {
        public:

        Float64 tolerance;      /**< the match distance; 0: GetDefaultTolerance() */
        Float64 planeBand;      /**< vertices this close to the plane are on it; 0: a fiftieth of the tolerance */
        UInt32 maxInfluences;   /**< of a vertex made symmetric; 0: those of its submesh, at least 4 */

        SSettings( void );
    };

    class ASSETCONVERTERLIB_PUBLIC_CPP SStatistics
    {
        public:

        UInt32 mirroredCount;           /**< vertices of the other side that took mirrored weights */
        UInt32 symmetrisedCount;        /**< vertices on the plane made symmetric */
        UInt32 unmatchedSourceCount;
        UInt32 unmatchedTargetCount;
        Float64 tolerance;              /**< the match distance used */

        SStatistics( void );
    };

    CSkinWeightMirror( void );

    /** The meshes that nodes skinned by the skin hold, each once, in node order */
    static void GetSkinnedMeshes( const CAssetScene& scene, Int32 skin, TUInt32Vector& meshes );

    /** 0.005 x the diagonal of the bounds of the submeshes the skin deforms; 0.001 when there are none */
    static Float64 GetDefaultTolerance( const CAssetScene& scene, Int32 skin );

    /** The plane band that goes with the settings and the tolerance used */
    static Float64 GetPlaneBand( const SSettings& settings, Float64 tolerance );

    /**
     *  Computes the weight sets (see the class comment). 'sourceSide' is the sign of the signed distance of the side
     *  mirrored from (1 or -1). 'jointNames' and 'partners' have one entry per joint of the skin; partners of partners
     *  are the joint itself. False with the reason in 'problem' for broken arguments or when no submesh of the skin has
     *  influences and triangles.
     */
    bool Mirror( const CAssetScene& scene, Int32 skin, const CRigMirrorPlane& plane, Int32 sourceSide,
                 const TUInt32Vector& sources, const TUInt32Vector& partners, const CORE::CString::StringVector& jointNames,
                 const SSettings& settings, TWeightSetVector& result, SStatistics& statistics, CORE::CString& problem );

    private:

    CSkinWeightMirror( const CSkinWeightMirror& src );              /**< not implemented */
    CSkinWeightMirror& operator=( const CSkinWeightMirror& src );   /**< not implemented */

    CSkinWeightTransfer m_transfer;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CSKINWEIGHTMIRROR_H ? */
