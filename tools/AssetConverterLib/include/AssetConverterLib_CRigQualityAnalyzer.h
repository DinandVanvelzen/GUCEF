/*
 *  AssetConverterLib: checks of the rig and the skin weights of a scene, with the vertices found grouped into regions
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

#ifndef ASSETCONVERTERLIB_CRIGQUALITYANALYZER_H
#define ASSETCONVERTERLIB_CRIGQUALITYANALYZER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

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

/**
 *  Checks of the rig of a scene on its data alone: the skinned meshes (nodes with a mesh and a skin) and the joints of
 *  their skins, in the space the submesh positions and the binds of the joints share (the inverse of the inverse bind
 *  matrices). Bones are the segments CSkinWeightSolver::BuildProblem() makes: head at the joint, tail at its child joints.
 *
 *  Analyze() checks, as SSettings::checks selects:
 *  - influences-over-limit: vertices with more influences above weightEpsilon than maxInfluences;
 *  - unweighted: vertices whose weights sum to at most weightEpsilon;
 *  - far-from-bone: vertices outside the reach of every bone, a notice and no fault in itself. The reach of a bone is
 *    farFromBoneRelative times the diagonal of the bounds, or farFromBoneThickness times the thickness of the body around the
 *    bone when that is more. The thickness is the median distance of the vertices nearest to the bone that lie beside its
 *    segment (not past an end); a bone with fewer than 8 such vertices takes the largest thickness of its parent and child
 *    bones. A thick body or armour stays within reach; a part that sticks out past the bones does not;
 *  - not-normalised: weighted vertices whose weights do not sum to 1 within normalisationTolerance;
 *  - asymmetry: vertices off the mirror plane (axis 'mirrorAxis' through the middle of the bounds) whose weights differ
 *    from those of their mirror vertex by more than asymmetryTolerance (half the sum of the differences over the joints and
 *    their counterparts: across x the joint of the other side name (CBoneNameMirror), else the joint at the mirror image of
 *    the bind position); only when most vertices off the plane have a mirror vertex;
 *  - zero-length-bone: joints at the place of their parent joint.
 *  FindExtremities(), FindFurthest() and FindNearest() name points of the surface (vertices of the skinned meshes), for
 *  placing bones: the parts that stick out, the end in a direction, the surface at a place.
 *  AnalyzeDeformation() poses joints in data (rotations about their bind position) and finds vertices that stay where
 *  they are while the bone they lie at moves (missing weights), and triangle edges that stretch or shrink strongly.
 *
 *  Vertices found are grouped into regions: connected through the triangles, with vertices at the same position (seams)
 *  joined. A region tells its size, centroid, bounds, the nearest bone and where it lies in the bounds. Pure data, no
 *  allocations kept between calls; one call at a time per object.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CRigQualityAnalyzer
{
    public:

    typedef GUCEF::vector< UInt32 > TUInt32Vector;

    enum ECheck
    {
        CHECK_INFLUENCES        = 1     ,
        CHECK_UNWEIGHTED        = 2     ,
        CHECK_FAR_FROM_BONE     = 4     ,
        CHECK_NOT_NORMALISED    = 8     ,
        CHECK_ASYMMETRY         = 16    ,
        CHECK_ZERO_LENGTH_BONE  = 32    ,
        CHECK_STATIC_UNDER_MOTION = 64  ,   /**< AnalyzeDeformation() */
        CHECK_STRETCH           = 128   ,   /**< AnalyzeDeformation() */

        CHECK_ALL_STATIC        = 63
    };

    /** The code of a check: "influences-over-limit", "unweighted", "far-from-bone", "not-normalised", "asymmetry", "zero-length-bone", "static-under-motion", "stretch" */
    static const char* GetCheckCode( ECheck check );

    /** The check of a code; false for another text */
    static bool ParseCheckCode( const CORE::CString& code, ECheck& check );

    class ASSETCONVERTERLIB_PUBLIC_CPP SSettings
    {
        public:

        UInt32 checks;                      /**< ECheck bits, CHECK_ALL_STATIC by default */
        UInt32 maxInfluences;               /**< 4 */
        Float64 farFromBoneRelative;        /**< 0.06 of the bounds diagonal, the least reach of a bone */
        Float64 farFromBoneThickness;       /**< the reach of a bone in thicknesses of the body around it: 2; 0 leaves the thickness out */
        Float64 normalisationTolerance;     /**< 0.001 */
        Float64 asymmetryTolerance;         /**< 0.05 */
        UInt32 mirrorAxis;                  /**< 0: x, 1: y, 2: z */
        Float64 weightEpsilon;              /**< 0.0001: a smaller weight is no influence */
        Float64 zeroLengthRelative;         /**< 0.0001 of the bounds diagonal */
        UInt32 maxRegions;                  /**< per finding, the largest first; 16 */

        SSettings( void );
    };

    /** A connected set of vertices of one submesh that a check found */
    class ASSETCONVERTERLIB_PUBLIC_CPP SRegion
    {
        public:

        UInt32 mesh;
        UInt32 subMesh;
        UInt32 vertexCount;
        Float64 centroid[ 3 ];
        Float64 boundsMin[ 3 ];
        Float64 boundsMax[ 3 ];
        CORE::CString nearestBone;          /**< the bone nearest to the centroid */
        Float64 distanceToNearestBone;      /**< of the centroid */
        Float64 thickness;                  /**< far-from-bone: the thickness of the body around the nearest bone, 0 when not known */
        Float64 farPoint[ 3 ];              /**< the vertex of the region furthest from the head of the nearest bone */
        CORE::CString relative;             /**< where the region lies in the bounds, in words: "rear end along -Z, 18 % of length" */
        Float64 worstValue;                 /**< the largest value of the check in the region (distance, influence count, difference, ratio) */
        TUInt32Vector vertices;             /**< indices into the submesh */

        SRegion( void );
    };
    typedef GUCEF::vector< SRegion > TRegionVector;

    class ASSETCONVERTERLIB_PUBLIC_CPP SFinding
    {
        public:

        ECheck check;
        CORE::CString code;
        CORE::CString severity;             /**< "error", "warning" or "info" */
        UInt32 vertexCount;                 /**< every vertex found, also those of regions left out */
        UInt32 regionCount;                 /**< every region, also those left out */
        TRegionVector regions;              /**< at most maxRegions, the largest first */
        CORE::CString::StringVector bones;  /**< the bones of the finding (zero-length-bone; the nearest bones of the regions) */
        Float64 worstValue;

        SFinding( void );
    };
    typedef GUCEF::vector< SFinding > TFindingVector;

    /** A point of the surface of the skinned meshes */
    class ASSETCONVERTERLIB_PUBLIC_CPP SSurfacePoint
    {
        public:

        Float64 point[ 3 ];
        CORE::CString nearestBone;
        Float64 distanceToNearestBone;
        CORE::CString relative;             /**< where it lies in the bounds, in words */

        SSurfacePoint( void );
    };
    typedef GUCEF::vector< SSurfacePoint > TSurfacePointVector;

    /** A joint of a skin */
    class ASSETCONVERTERLIB_PUBLIC_CPP SJoint
    {
        public:

        CORE::CString name;
        CORE::CString parent;               /**< the parent joint, empty for a root */
        Int32 skin;
        UInt32 childCount;                  /**< child joints */
        Float64 head[ 3 ];
        Float64 tail[ 3 ];
        Float64 length;
        UInt32 weightedVertices;            /**< vertices with a weight above weightEpsilon on it */
        Float64 weightSum;

        SJoint( void );
    };
    typedef GUCEF::vector< SJoint > TJointVector;

    class ASSETCONVERTERLIB_PUBLIC_CPP SResult
    {
        public:

        TFindingVector findings;            /**< only checks that found something */
        TJointVector joints;                /**< of every skin, in skin and joint order */
        UInt32 influenceHistogram[ 6 ];     /**< vertices with 0, 1, 2, 3, 4 and more than 4 influences */
        UInt32 skinnedMeshCount;
        UInt32 vertexCount;                 /**< of the skinned meshes */
        Float64 boundsMin[ 3 ];
        Float64 boundsMax[ 3 ];
        Float64 diagonal;
        Float64 mirrorMatchedFraction;      /**< of the vertices off the mirror plane that have a mirror vertex; -1 when not checked */
        CORE::CString problem;

        SResult( void );
        void Clear( void );
        const SFinding* FindFinding( ECheck check ) const;
    };

    /** A joint turned in AnalyzeDeformation(): by 'degrees' about 'axis' (model space) through its bind position */
    class ASSETCONVERTERLIB_PUBLIC_CPP SJointTurn
    {
        public:

        CORE::CString joint;
        Float64 axis[ 3 ];
        Float64 degrees;

        SJointTurn( void );
    };
    typedef GUCEF::vector< SJointTurn > TJointTurnVector;

    class ASSETCONVERTERLIB_PUBLIC_CPP SDeformationSettings
    {
        public:

        Float64 staticFraction;             /**< a vertex moving less than this part of the movement of its bone is static: 0.25 */
        Float64 minMovementRelative;        /**< movements below this part of the bounds diagonal count as none: 0.01 */
        Float64 stretchRatio;               /**< an edge longer than this times its rest length, or shorter than its inverse: 1.5 */
        UInt32 maxRegions;                  /**< 16 */

        SDeformationSettings( void );
    };

    CRigQualityAnalyzer( void );

    /**
     *  Up to 'count' extremities of the surface: the vertex furthest from the middle of the vertices, then each time the
     *  vertex furthest from the middle and from those taken (a tail end, hands, feet, the top); listed with the one furthest
     *  from every bone first. Also gives the bounds. False with the reason when the scene has no skinned mesh
     */
    bool FindExtremities( const CAssetScene& scene, UInt32 count, TSurfacePointVector& points, Float64* boundsMin, Float64* boundsMax,
                          CORE::CString& problem );

    /** The vertex furthest along 'direction'; false with the reason */
    bool FindFurthest( const CAssetScene& scene, const Float64* direction, SSurfacePoint& result, CORE::CString& problem );

    /** The vertex nearest to 'place'; false with the reason */
    bool FindNearest( const CAssetScene& scene, const Float64* place, SSurfacePoint& result, CORE::CString& problem );

    /** The checks of SSettings; false with the reason in result.problem when the scene has no skinned mesh */
    bool Analyze( const CAssetScene& scene, const SSettings& settings, SResult& result );

    /**
     *  Poses the joints in data (each turn moves the joint and the joints below it, turns are applied in their order) and
     *  checks the deformed skinned meshes: static-under-motion and stretch. 'maxMovement' is the largest movement of a
     *  vertex. False with the reason in result.problem for an unknown joint or a scene without a skinned mesh
     */
    bool AnalyzeDeformation( const CAssetScene& scene, const TJointTurnVector& turns, const SDeformationSettings& settings,
                             SResult& result, Float64& maxMovement );

    private:

    CRigQualityAnalyzer( const CRigQualityAnalyzer& src );              /**< not implemented */
    CRigQualityAnalyzer& operator=( const CRigQualityAnalyzer& src );   /**< not implemented */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CRIGQUALITYANALYZER_H ? */
