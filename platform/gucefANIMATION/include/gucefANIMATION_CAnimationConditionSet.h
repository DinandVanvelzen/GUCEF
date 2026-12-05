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

#ifndef GUCEF_ANIMATION_CANIMATIONCONDITIONSET_H
#define GUCEF_ANIMATION_CANIMATIONCONDITIONSET_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ANIMATION_CANIMATIONPARAMETERBLOCK_H
#include "gucefANIMATION_CAnimationParameterBlock.h"
#define GUCEF_ANIMATION_CANIMATIONPARAMETERBLOCK_H
#endif /* GUCEF_ANIMATION_CANIMATIONPARAMETERBLOCK_H ? */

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
 *  A condition on the parameters of a CAnimationParameterBlock: an OR of groups, each an
 *  AND of comparisons. A comparison compares a number of the block (a parameter or a vector component) with a value
 *  ('<', '<=', '>', '>=', '==', '!='), or tests that a trigger is set. Bools compare with '==' to 0 or 1.
 *  Evaluation is by index, in the order of the groups, deterministic and realtime-safe; a set without groups holds
 *  never. The trigger tests of the group that held can be consumed (ConsumeTriggers()), the rule of transitions.
 *  The JSON form is the "when" member of a transition: an array of groups, each an array of objects
 *  { "param": "speed", "op": ">", "value": 0.1 }; a trigger needs only "param", a bool "param" and optionally
 *  "value": false. Building and reading allocate.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CAnimationConditionSet
{
    public:

    struct GUCEF_ANIMATION_PUBLIC_CPP SComparison
    {
        CAnimationParameterBlock::SReference parameter;
        TAnimationComparison comparison;
        Float32 value;

        SComparison( void );
    };

    CAnimationConditionSet( void );

    void Clear( void );

    bool IsEmpty( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** Starts a new group (OR); the comparisons added next belong to it (AND) */
    void BeginGroup( void );

    /** Adds to the last group, starting the first when there is none. False for an invalid reference or comparison */
    bool AddComparison( const SComparison& comparison );

    UInt32 GetGroupCount( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;
    UInt32 GetComparisonCount( UInt32 group ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** 'group' and 'index' must be in range */
    const SComparison& GetComparison( UInt32 group, UInt32 index ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** The first group whose comparisons all hold, -1 when none does */
    Int32 Evaluate( const CAnimationParameterBlock& parameters ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** Whether one comparison holds */
    static bool Holds( const SComparison& comparison, const CAnimationParameterBlock& parameters ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** Resets the triggers that the comparisons of 'group' test; nothing for -1 */
    void ConsumeTriggers( CAnimationParameterBlock& parameters, Int32 group ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /**
     *  Reads the JSON form from an array node, resolving the names with 'parameters'. False, with the reason, for an
     *  unknown parameter, a comparison that does not fit its type or a malformed entry; the set is then unchanged.
     */
    bool Deserialize( const CORE::CDataNode& whenNode, const CAnimationParameterBlock& parameters, CORE::CString& problem );

    /** Writes the groups as the children of an array node */
    bool Serialize( CORE::CDataNode& whenNode, const CAnimationParameterBlock& parameters ) const;

    private:

    typedef GUCEF::vector< SComparison > TComparisonVector;
    typedef GUCEF::vector< UInt32 > TUInt32Vector;

    TComparisonVector m_comparisons;
    TUInt32Vector m_groupStarts;        /**< the first comparison of every group */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CANIMATIONCONDITIONSET_H ? */
