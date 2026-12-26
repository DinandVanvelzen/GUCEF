/*
 *  assetpluginUNREAL: Compiles the rule graph of a transition of an AnimBlueprint into conditions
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALTRANSITIONRULE_H
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALTRANSITIONRULE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALANIMBLUEPRINT_H
#include "assetpluginUNREAL_CUnrealAnimBlueprint.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALANIMBLUEPRINT_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALANIMBLUEPRINT_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNREAL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A transition rule of an AnimBlueprint as conditions on parameters and exit rules (disjunctive normal form: an OR of
 *  groups, each an AND of atoms), or why it is none.
 *
 *  The expression is walked from the result pin back over the wires of the node map of the blueprint. Supported: variable
 *  gets, reroute nodes, the Not/And/Or/Nand/Nor functions of the math library, the comparisons Greater, GreaterEqual, Less,
 *  LessEqual, EqualEqual and NotEqual of a variable with a constant, and the getters of the time of the animation asset
 *  of the source state (they become exit rules). A negation is pushed to the comparisons (a comparison inverts); a bool
 *  variable v is the atom v == 1. The exit rules are: TimeFromEndFraction below f is exitTime 1 - f, CurrentTimeFraction
 *  above f is exitTime f, TimeFromEnd or the remaining time below s is exitRemaining s.
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealTransitionRule
{
    public:

    /** A comparison of a parameter with a number; 'op' is one of < <= > >= == != */
    class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP SAtom
    {
        public:

        CORE::CString parameter;
        CORE::CString op;
        Float64 value;

        SAtom( void );
    };

    /** One AND group; with an exit time or remaining time the group also waits for the source state to reach it */
    class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP SGroup
    {
        public:

        GUCEF::vector< SAtom > atoms;
        bool hasExitTime;
        Float64 exitTime;                   /**< normalised time of the source state */
        bool hasExitRemaining;
        Float64 exitRemaining;              /**< seconds that remain of the source state */

        SGroup( void );
    };

    typedef GUCEF::vector< SGroup > TGroupVector;

    enum EResult
    {
        RESULT_CONDITIONS = 0   ,           /**< the groups are the rule */
        RESULT_ALWAYS           ,           /**< the rule is true */
        RESULT_NEVER            ,           /**< the rule is false */
        RESULT_UNSUPPORTED                  /**< the rule holds logic that is not data: 'reason' tells which */
    };

    /**
     *  Compiles the expression that ends at the input pin 'resultPinName' of the node 'resultNode' (the TransitionResult)
     *  of 'blueprint'. Variables become atoms on parameters of their name (a bool v is v == 1); the types are taken from
     *  blueprint.variables (unknown: float). RESULT_UNSUPPORTED sets 'reason' (the first node class or function that is
     *  not supported); more groups than 'maxGroups' are unsupported.
     */
    static EResult Compile( const CUnrealAnimBlueprint& blueprint, Int32 resultNode, const CORE::CString& resultPinName,
                            TGroupVector& groups, CORE::CString& reason, UInt32 maxGroups = 64 );

    /**
     *  The AND of two rules in groups: every group of 'a' with every group of 'b'. False when the product holds more than
     *  'maxGroups' groups ('out' is empty then). The exit time of a merged group is the later of both, the remaining time
     *  the shorter of both.
     */
    static bool And( const TGroupVector& a, const TGroupVector& b, UInt32 maxGroups, TGroupVector& out );

    private:
    CUnrealTransitionRule( void );          /**< only static members */
};

/*-------------------------------------------------------------------------*/


/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALTRANSITIONRULE_H ? */
