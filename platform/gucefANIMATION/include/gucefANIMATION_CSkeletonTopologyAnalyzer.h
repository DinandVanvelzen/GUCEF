/*
 *  gucefANIMATION: GUCEF module providing skeletal animation: skeletons, poses, clips and retargeting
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


#ifndef GUCEF_ANIMATION_CSKELETONTOPOLOGYANALYZER_H
#define GUCEF_ANIMATION_CSKELETONTOPOLOGYANALYZER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MATH_VECTORS_H
#include "gucefMATH_vectors.h"
#define GUCEF_MATH_VECTORS_H
#endif /* GUCEF_MATH_VECTORS_H ? */

#ifndef GUCEF_ANIMATION_ETYPES_H
#include "gucefANIMATION_ETypes.h"
#define GUCEF_ANIMATION_ETYPES_H
#endif /* GUCEF_ANIMATION_ETYPES_H ? */

#ifndef GUCEF_ANIMATION_MACROS_H
#include "gucefANIMATION_macros.h"
#define GUCEF_ANIMATION_MACROS_H
#endif /* GUCEF_ANIMATION_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CSkeletonDefinition;

/*-------------------------------------------------------------------------*/

/**
 *  The shape of a skeleton in its bind pose, without regard to bone names: joint positions in model space, branch
 *  points, leaves, unbranched chains with their lengths and directions, bones that mirror each other across the middle
 *  plane, the side of every bone, heights above the lowest joint, and the up, forward and left axes.
 *
 *  Axes: the scene convention of the settings (default +Y up, +Z forward, left = up x forward) is kept unless the bones
 *  are clearly symmetric across another plane; then the left axis is the normal of that plane, up the remaining axis
 *  closest to the convention and forward the one that leaves the low end joints (toes) pointing forward. When the low end
 *  joints of the pairs clearly point against the forward of the convention the body faces the other way: forward and left
 *  turn around.
 *
 *  Symmetric pairs: two bones at the same depth whose parents are the same bone or a pair themselves, on opposite sides
 *  of the middle plane, whose positions mirror within a tolerance relative to the size of the skeleton; the closest
 *  candidates pair first. A bone has a side when it is part of a pair, or when it is far from the middle plane.
 *
 *  A skeleton whose joints lie on a line or in one point has no usable geometry (HasGeometry() false); its topology is
 *  still analysed. Not for the hot path: the analysis allocates.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CSkeletonTopologyAnalyzer
{
    public:

    typedef GUCEF::vector< UInt32 > TUInt32Vector;
    typedef GUCEF::vector< Int32 > TInt32Vector;
    typedef GUCEF::vector< Float32 > TFloat32Vector;
    typedef GUCEF::vector< MATH::TFloat32Vector3D > TVector3DVector;
    typedef GUCEF::vector< TUInt32Vector > TUInt32VectorVector;
    typedef GUCEF::vector< TRoleSide > TSideVector;

    class GUCEF_ANIMATION_PUBLIC_CPP SSettings
    {
        public:

        MATH::TFloat32Vector3D up;          /**< the up axis of the scene convention, default +Y */
        MATH::TFloat32Vector3D forward;     /**< the forward axis of the scene convention, default +Z */
        bool checkAxes;                     /**< check the convention against the symmetry of the bones, default true */
        Float32 symmetryTolerance;          /**< how far a mirrored position may be from its counterpart, share of the size, default 0.08 */
        Float32 sideTolerance;              /**< how far from the middle plane a bone of a pair must be, share of the size, default 0.02 */
        Float32 flatTolerance;              /**< extents below this share of the size do not count as an axis of the geometry, default 0.01 */

        SSettings( void );
    };

    /** A maximal run of bones in which every bone but the last has exactly one child */
    class GUCEF_ANIMATION_PUBLIC_CPP SChain
    {
        public:

        TUInt32Vector bones;                /**< parent to child */
        Int32 parent;                       /**< the bone the chain hangs on, -1 when it starts at a root */
        Float32 length;                     /**< along the joints, from the joint of 'parent' (the first bone of a root chain) to the last */
        MATH::TFloat32Vector3D direction;   /**< unit, from that start to the last joint; zero without extent */

        SChain( void );
    };
    typedef GUCEF::vector< SChain > TChainVector;

    class GUCEF_ANIMATION_PUBLIC_CPP SAnalysis
    {
        public:

        TVector3DVector positions;          /**< per bone the joint position in model space at bind */
        TInt32Vector parents;               /**< per bone the parent, -1 for a root */
        TUInt32VectorVector children;       /**< per bone its children, in order */
        TUInt32Vector depths;               /**< per bone the number of ancestors */
        TUInt32Vector roots;
        TUInt32Vector branchPoints;         /**< bones with two or more children */
        TUInt32Vector leaves;
        TChainVector chains;
        TInt32Vector chainOfBone;           /**< per bone the index of its chain */
        TInt32Vector mirrors;               /**< per bone its symmetric counterpart, -1 for none */
        TSideVector sides;                  /**< per bone its side by position */
        TFloat32Vector heights;             /**< per bone the height of the joint above the lowest joint */
        TFloat32Vector reaches;             /**< per bone the largest distance from its joint to a joint below it, 0 for a leaf */
        TFloat32Vector subtreeLowest;       /**< per bone the lowest height of its joint and the joints below it */
        TFloat32Vector subtreeHighest;      /**< per bone the highest height of its joint and the joints below it */
        MATH::TFloat32Vector3D up;
        MATH::TFloat32Vector3D forward;
        MATH::TFloat32Vector3D left;        /**< up x forward */
        Float32 middle;                     /**< the coordinate of the middle plane along 'left' */
        Float32 height;                     /**< the extent along 'up' */
        Float32 size;                       /**< the largest extent of the bounds along an axis of the model */
        UInt32 symmetricPairs;
        bool axesFromConvention;            /**< false when the symmetry or the toes overruled the scene convention */
        bool hasGeometry;                   /**< the joints span at least a plane */

        SAnalysis( void );

        void Clear( void );

        UInt32 GetBoneCount( void ) const;

        /** Signed distance of a point from the middle plane, positive on the left */
        Float32 GetLateral( const MATH::TFloat32Vector3D& p ) const;

        /** The distance from the joint of 'bone' towards its children: to the only child, to the mean of several, 0 for a leaf */
        Float32 GetSegmentLength( UInt32 bone ) const;

        /** Whether 'bone' is 'ancestor' or below it */
        bool IsInSubtree( UInt32 bone, UInt32 ancestor ) const;

        /** The bones from below 'ancestor' down to 'bone', 'bone' included; empty when 'bone' is not below 'ancestor' */
        void GetPathBelow( UInt32 ancestor, UInt32 bone, TUInt32Vector& path ) const;
    };

    CSkeletonTopologyAnalyzer( void );

    explicit CSkeletonTopologyAnalyzer( const SSettings& settings );

    SSettings& GetSettings( void );

    const SSettings& GetSettings( void ) const;

    /** False, with an empty analysis, for a skeleton without bones */
    bool Analyze( const CSkeletonDefinition& skeleton, SAnalysis& analysis ) const;

    private:

    UInt32 FindPairs( SAnalysis& analysis, const MATH::TFloat32Vector3D& lateral, Float32 middle, bool keep ) const;

    /** How far the end joints near the ground lie before their parents along 'forward', summed; with 'pairedOnly' those with a counterpart only */
    static Float32 GetLowEndPointing( const SAnalysis& analysis              ,
                                      const MATH::TFloat32Vector3D& up       ,
                                      const MATH::TFloat32Vector3D& forward  ,
                                      const TInt32Vector* pairedOnly         );

    private:

    SSettings m_settings;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CSKELETONTOPOLOGYANALYZER_H ? */
