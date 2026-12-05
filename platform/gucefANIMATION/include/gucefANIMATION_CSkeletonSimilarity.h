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

#ifndef GUCEF_ANIMATION_CSKELETONSIMILARITY_H
#define GUCEF_ANIMATION_CSKELETONSIMILARITY_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ANIMATION_CSKELETONSIGNATURE_H
#include "gucefANIMATION_CSkeletonSignature.h"
#define GUCEF_ANIMATION_CSKELETONSIGNATURE_H
#endif /* GUCEF_ANIMATION_CSKELETONSIGNATURE_H ? */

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

/**
 *  Compares two skeleton signatures and gives a score in [0, 1], the relation of
 *  the skeletons and a bone correspondence:
 *
 *  - identical: the same topology string and the same normalised names; the rigs share clips without retargeting;
 *  - structurally equal: the same topology string with other names; clips transfer bone for bone;
 *  - similar: the score reaches the threshold (default 0.8);
 *  - different: below it.
 *
 *  The score is the weighted sum of
 *  - the tree similarity: 2 * matched bones / ( bones of a + bones of b ), where the trees are matched top-down: every
 *    pair of bones gets the size of the best matching of their subtrees, and the children of a matched pair are paired
 *    greedily, largest matching first (ties: same comparison term, same side, nearest offset from the parent);
 *  - the name similarity: Jaccard of the comparison terms of the bones (roles when the signatures were made with a
 *    mapping proposal, else normalised names). When a signature has no term (generic names only) the names say
 *    nothing and their weight is left out;
 *  - the length similarity: 1 - sum | ratio a - ratio b | / sum max( ratio a, ratio b ) over the matched bones.
 *
 *  The correspondence gives per bone of a (skeleton index) the bone of b, -1 where there is none. Both the auto
 *  mapper and the weight transfer of the rigging tools can use it. Not for the hot path.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CSkeletonSimilarity
{
    public:

    enum ERelation
    {
        RELATION_DIFFERENT = 0      ,
        RELATION_SIMILAR            ,
        RELATION_STRUCTURALLY_EQUAL ,
        RELATION_IDENTICAL
    };
    typedef enum ERelation TRelation;

    typedef GUCEF::vector< Int32 > TInt32Vector;

    struct GUCEF_ANIMATION_PUBLIC_CPP SSettings
    {
        Float32 treeWeight;         /**< default 0.5 */
        Float32 nameWeight;         /**< default 0.3 */
        Float32 lengthWeight;       /**< default 0.2 */
        Float32 threshold;          /**< the score from which skeletons are similar, default 0.8 */

        SSettings( void );
    };

    struct GUCEF_ANIMATION_PUBLIC_CPP SResult
    {
        TRelation relation;
        Float32 score;
        Float32 treeSimilarity;
        Float32 nameSimilarity;     /**< -1 when a skeleton has no comparison terms */
        Float32 lengthSimilarity;
        UInt32 matchedBones;
        TInt32Vector correspondence;    /**< per bone of a (skeleton index) the bone of b, -1 for none */

        SResult( void );
        void Clear( void );
    };

    CSkeletonSimilarity( void );

    explicit CSkeletonSimilarity( const SSettings& settings );

    SSettings& GetSettings( void );

    const SSettings& GetSettings( void ) const;

    /** Empty signatures are different from everything */
    void Compare( const CSkeletonSignature& a, const CSkeletonSignature& b, SResult& result ) const;

    /** "different", "similar", "structurally-equal", "identical" */
    static const char* RelationToString( TRelation relation );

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

#endif /* GUCEF_ANIMATION_CSKELETONSIMILARITY_H ? */
