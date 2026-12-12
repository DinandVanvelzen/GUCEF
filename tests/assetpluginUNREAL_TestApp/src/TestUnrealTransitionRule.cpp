/*
 *  assetpluginUNREAL_TestApp: Tests of the transition rule compiler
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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include <math.h>

#include "assetpluginUNREAL_CUnrealTransitionRule.h"

#include "TestUnrealTransitionRule.h"

using namespace GUCEF;
using namespace GUCEF::ASSETPLUGIN::UNREAL;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)

typedef CUnrealAnimBlueprint::SPoseNode TNode;
typedef CUnrealTransitionRule TRule;

/** A hand built node map of a rule graph */
class CRuleFixture
{
    public:

    CUnrealAnimBlueprint blueprint;
    Int32 result;

    CRuleFixture( void )
        : blueprint()
        , result( -1 )
    {
        result = AddNode( "AnimGraphNode_TransitionResult" );
        AddPin( result, "bCanEnterTransition", false, "bool", "" );
    }

    Int32 AddNode( const char* className )
    {
        const Int32 index = (Int32) blueprint.nodes.size();
        TNode node;
        node.className = className;
        node.exportIndex = index;
        blueprint.nodes[ index ] = node;
        return index;
    }

    void AddPin( Int32 node, const char* name, bool output, const char* category, const char* defaultValue )
    {
        CUnrealEdGraphPin pin;
        pin.name = name;
        pin.direction = output ? CUnrealEdGraphPin::DIRECTION_OUTPUT : CUnrealEdGraphPin::DIRECTION_INPUT;
        pin.category = category;
        pin.defaultValue = defaultValue;
        blueprint.nodes[ node ].pins.push_back( pin );
    }

    void SetFunction( Int32 node, const char* function )
    {
        blueprint.nodes[ node ].node.AddChild( "FunctionReference" )->AddChild( "MemberName" )->SetValue( function );
    }

    void Variable( const char* name, const char* category )
    {
        CUnrealAnimBlueprint::SVariable variable;
        variable.name = name;
        variable.category = category;
        blueprint.variables.push_back( variable );
    }

    /** Wires the first output pin of 'from' to the input pin 'inName' of 'to' */
    void Link( Int32 from, Int32 to, const char* inName )
    {
        TNode& source = blueprint.nodes[ from ];
        TNode& target = blueprint.nodes[ to ];
        for ( size_t o=0; o<source.pins.size(); ++o )
        {
            if ( CUnrealEdGraphPin::DIRECTION_OUTPUT != source.pins[ o ].direction )
                continue;
            for ( size_t i=0; i<target.pins.size(); ++i )
            {
                if ( CUnrealEdGraphPin::DIRECTION_INPUT != target.pins[ i ].direction || target.pins[ i ].name != inName )
                    continue;
                CUnrealEdGraphPinRef toTarget;
                toTarget.owningNode = to + 1;
                source.pins[ o ].linkedTo.push_back( toTarget );
                CUnrealEdGraphPinRef toSource;
                toSource.owningNode = from + 1;
                target.pins[ i ].linkedTo.push_back( toSource );
                return;
            }
        }
    }

    Int32 Get( const char* variable )
    {
        const Int32 node = AddNode( "K2Node_VariableGet" );
        blueprint.nodes[ node ].node.AddChild( "VariableReference" )->AddChild( "MemberName" )->SetValue( variable );
        AddPin( node, variable, true, "real", "" );
        return node;
    }

    Int32 Call( const char* function, const char* defaultA = "", const char* defaultB = "" )
    {
        const Int32 node = AddNode( "K2Node_CallFunction" );
        SetFunction( node, function );
        AddPin( node, "A", false, "real", defaultA );
        AddPin( node, "B", false, "real", defaultB );
        AddPin( node, "ReturnValue", true, "bool", "" );
        return node;
    }

    Int32 Logic( const char* function )
    {
        const Int32 node = AddNode( "K2Node_CommutativeAssociativeBinaryOperator" );
        SetFunction( node, function );
        AddPin( node, "self", false, "object", "" );
        AddPin( node, "A", false, "bool", "" );
        AddPin( node, "B", false, "bool", "" );
        AddPin( node, "ReturnValue", true, "bool", "" );
        return node;
    }

    Int32 Not( void )
    {
        const Int32 node = AddNode( "K2Node_CallFunction" );
        SetFunction( node, "Not_PreBool" );
        AddPin( node, "A", false, "bool", "" );
        AddPin( node, "ReturnValue", true, "bool", "" );
        return node;
    }

    Int32 Getter( const char* type )
    {
        const Int32 node = AddNode( "K2Node_TransitionRuleGetter" );
        blueprint.nodes[ node ].node.AddChild( "GetterType" )->SetValue( type );
        AddPin( node, "Value", true, "real", "" );
        return node;
    }

    TRule::EResult Compile( TRule::TGroupVector& groups, CORE::CString& reason, UInt32 maxGroups = 64 )
    {
        return TRule::Compile( blueprint, result, "bCanEnterTransition", groups, reason, maxGroups );
    }
};

static bool
IsAtom( const TRule::SAtom& atom, const char* parameter, const char* op, Float64 value )
{
    return atom.parameter == parameter && atom.op == op && fabs( atom.value - value ) < 1e-9;
}

/*-------------------------------------------------------------------------*/

void
PerformUnrealTransitionRuleTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetpluginUNREAL.TransitionRule" );

    GUCEF_TESTFW_TESTCASE( "TransitionRule: a variable compared with a constant is one group with one atom" )
    try
    {
        CRuleFixture f;
        f.Variable( "Speed", "real" );
        const Int32 greater = f.Call( "Greater_DoubleDouble", "", "10.0" );
        f.Link( f.Get( "Speed" ), greater, "A" );
        f.Link( greater, f.result, "bCanEnterTransition" );
        TRule::TGroupVector groups;
        CORE::CString reason;
        ASSERT_TRUE( TRule::RESULT_CONDITIONS == f.Compile( groups, reason ) );
        ASSERT_TRUE( 1 == groups.size() && 1 == groups[ 0 ].atoms.size() && IsAtom( groups[ 0 ].atoms[ 0 ], "Speed", ">", 10.0 ) );
        ASSERT_TRUE( !groups[ 0 ].hasExitTime && !groups[ 0 ].hasExitRemaining );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "TransitionRule: a negated AND becomes an OR of the negated operands, and a negated comparison inverts" )
    try
    {
        CRuleFixture f;
        f.Variable( "a", "bool" );
        f.Variable( "b", "bool" );
        const Int32 no = f.Not();
        const Int32 both = f.Logic( "BooleanAND" );
        f.Link( f.Get( "a" ), both, "A" );
        f.Link( f.Get( "b" ), both, "B" );
        f.Link( both, no, "A" );
        f.Link( no, f.result, "bCanEnterTransition" );
        TRule::TGroupVector groups;
        CORE::CString reason;
        ASSERT_TRUE( TRule::RESULT_CONDITIONS == f.Compile( groups, reason ) );
        ASSERT_TRUE( 2 == groups.size() && 1 == groups[ 0 ].atoms.size() && 1 == groups[ 1 ].atoms.size() );
        ASSERT_TRUE( IsAtom( groups[ 0 ].atoms[ 0 ], "a", "==", 0.0 ) && IsAtom( groups[ 1 ].atoms[ 0 ], "b", "==", 0.0 ) );

        CRuleFixture g;
        g.Variable( "Speed", "real" );
        const Int32 notGreater = g.Not();
        const Int32 greater = g.Call( "Greater_DoubleDouble", "", "10.0" );
        g.Link( g.Get( "Speed" ), greater, "A" );
        g.Link( greater, notGreater, "A" );
        g.Link( notGreater, g.result, "bCanEnterTransition" );
        ASSERT_TRUE( TRule::RESULT_CONDITIONS == g.Compile( groups, reason ) );
        ASSERT_TRUE( 1 == groups.size() && 1 == groups[ 0 ].atoms.size() && IsAtom( groups[ 0 ].atoms[ 0 ], "Speed", "<=", 10.0 ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "TransitionRule: (a OR b) AND Speed <= 5 is two groups that both hold the speed atom" )
    try
    {
        CRuleFixture f;
        f.Variable( "a", "bool" );
        f.Variable( "b", "bool" );
        f.Variable( "Speed", "real" );
        const Int32 both = f.Logic( "BooleanAND" );
        const Int32 either = f.Logic( "BooleanOR" );
        const Int32 less = f.Call( "LessEqual_DoubleDouble", "", "5.0" );
        f.Link( f.Get( "a" ), either, "A" );
        f.Link( f.Get( "b" ), either, "B" );
        f.Link( f.Get( "Speed" ), less, "A" );
        f.Link( either, both, "A" );
        f.Link( less, both, "B" );
        f.Link( both, f.result, "bCanEnterTransition" );
        TRule::TGroupVector groups;
        CORE::CString reason;
        ASSERT_TRUE( TRule::RESULT_CONDITIONS == f.Compile( groups, reason ) );
        ASSERT_TRUE( 2 == groups.size() && 2 == groups[ 0 ].atoms.size() && 2 == groups[ 1 ].atoms.size() );
        ASSERT_TRUE( IsAtom( groups[ 0 ].atoms[ 0 ], "a", "==", 1.0 ) && IsAtom( groups[ 0 ].atoms[ 1 ], "Speed", "<=", 5.0 ) );
        ASSERT_TRUE( IsAtom( groups[ 1 ].atoms[ 0 ], "b", "==", 1.0 ) && IsAtom( groups[ 1 ].atoms[ 1 ], "Speed", "<=", 5.0 ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "TransitionRule: a constant on the left flips the comparison, and a reroute node is followed" )
    try
    {
        CRuleFixture f;
        f.Variable( "Speed", "real" );
        const Int32 less = f.Call( "Less_DoubleDouble", "10.0", "" );
        const Int32 knot = f.AddNode( "K2Node_Knot" );
        f.AddPin( knot, "InputPin", false, "real", "" );
        f.AddPin( knot, "OutputPin", true, "real", "" );
        f.Link( f.Get( "Speed" ), knot, "InputPin" );
        f.Link( knot, less, "B" );
        f.Link( less, f.result, "bCanEnterTransition" );
        TRule::TGroupVector groups;
        CORE::CString reason;
        ASSERT_TRUE( TRule::RESULT_CONDITIONS == f.Compile( groups, reason ) );
        ASSERT_TRUE( 1 == groups.size() && 1 == groups[ 0 ].atoms.size() && IsAtom( groups[ 0 ].atoms[ 0 ], "Speed", ">", 10.0 ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "TransitionRule: the time left of the animation of the state is an exit rule" )
    try
    {
        CRuleFixture f;
        f.Variable( "bJump", "bool" );
        const Int32 both = f.Logic( "BooleanAND" );
        const Int32 less = f.Call( "Less_DoubleDouble", "", "0.1" );
        f.Link( f.Getter( "ETransitionGetter::AnimationAsset_GetTimeFromEndFraction" ), less, "A" );
        f.Link( less, both, "A" );
        f.Link( f.Get( "bJump" ), both, "B" );
        f.Link( both, f.result, "bCanEnterTransition" );
        TRule::TGroupVector groups;
        CORE::CString reason;
        ASSERT_TRUE( TRule::RESULT_CONDITIONS == f.Compile( groups, reason ) );
        ASSERT_TRUE( 1 == groups.size() && groups[ 0 ].hasExitTime && fabs( groups[ 0 ].exitTime - 0.9 ) < 1e-9 && !groups[ 0 ].hasExitRemaining );
        ASSERT_TRUE( 1 == groups[ 0 ].atoms.size() && IsAtom( groups[ 0 ].atoms[ 0 ], "bJump", "==", 1.0 ) );

        CRuleFixture g;
        const Int32 remaining = g.Call( "Less_DoubleDouble", "", "0.3" );
        const Int32 getter = g.AddNode( "K2Node_AnimGetter" );
        g.SetFunction( getter, "GetInstanceAssetPlayerTimeFromEnd" );
        g.AddPin( getter, "ReturnValue", true, "real", "" );
        g.Link( getter, remaining, "A" );
        g.Link( remaining, g.result, "bCanEnterTransition" );
        ASSERT_TRUE( TRule::RESULT_CONDITIONS == g.Compile( groups, reason ) );
        ASSERT_TRUE( 1 == groups.size() && groups[ 0 ].atoms.empty() && groups[ 0 ].hasExitRemaining && fabs( groups[ 0 ].exitRemaining - 0.3 ) < 1e-9 && !groups[ 0 ].hasExitTime );

        CRuleFixture h;
        const Int32 reached = h.Call( "Greater_DoubleDouble", "", "0.5" );
        h.Link( h.Getter( "AnimationAsset_GetCurrentTimeFraction" ), reached, "A" );
        h.Link( reached, h.result, "bCanEnterTransition" );
        ASSERT_TRUE( TRule::RESULT_CONDITIONS == h.Compile( groups, reason ) );
        ASSERT_TRUE( 1 == groups.size() && groups[ 0 ].hasExitTime && fabs( groups[ 0 ].exitTime - 0.5 ) < 1e-9 );

        // a time left ABOVE a limit is not an exit rule
        CRuleFixture k;
        const Int32 above = k.Call( "Greater_DoubleDouble", "", "0.5" );
        k.Link( k.Getter( "AnimationAsset_GetTimeFromEnd" ), above, "A" );
        k.Link( above, k.result, "bCanEnterTransition" );
        ASSERT_TRUE( TRule::RESULT_UNSUPPORTED == k.Compile( groups, reason ) && !reason.IsNULLOrEmpty() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "TransitionRule: an unwired result pin is always or never true by its default" )
    try
    {
        TRule::TGroupVector groups;
        CORE::CString reason;
        CRuleFixture always;
        always.blueprint.nodes[ always.result ].pins[ 0 ].defaultValue = "true";
        ASSERT_TRUE( TRule::RESULT_ALWAYS == always.Compile( groups, reason ) && groups.empty() );
        CRuleFixture never;
        ASSERT_TRUE( TRule::RESULT_NEVER == never.Compile( groups, reason ) );
        CRuleFixture missing;
        ASSERT_TRUE( TRule::RESULT_UNSUPPORTED == TRule::Compile( missing.blueprint, 99, "bCanEnterTransition", groups, reason ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "TransitionRule: logic that is not data is unsupported and the reason names the first node or function" )
    try
    {
        TRule::TGroupVector groups;
        CORE::CString reason;
        CRuleFixture cast;
        const Int32 node = cast.AddNode( "K2Node_DynamicCast" );
        cast.AddPin( node, "bSuccess", true, "bool", "" );
        cast.Link( node, cast.result, "bCanEnterTransition" );
        ASSERT_TRUE( TRule::RESULT_UNSUPPORTED == cast.Compile( groups, reason ) && reason.HasSubstr( "K2Node_DynamicCast" ) >= 0 && groups.empty() );

        CRuleFixture call;
        const Int32 other = call.Call( "IsValid" );
        call.Link( other, call.result, "bCanEnterTransition" );
        ASSERT_TRUE( TRule::RESULT_UNSUPPORTED == call.Compile( groups, reason ) && reason.HasSubstr( "IsValid" ) >= 0 );

        CRuleFixture two;
        two.Variable( "Speed", "real" );
        two.Variable( "Other", "real" );
        const Int32 greater = two.Call( "Greater_DoubleDouble" );
        two.Link( two.Get( "Speed" ), greater, "A" );
        two.Link( two.Get( "Other" ), greater, "B" );
        two.Link( greater, two.result, "bCanEnterTransition" );
        ASSERT_TRUE( TRule::RESULT_UNSUPPORTED == two.Compile( groups, reason ) && reason.HasSubstr( "two variables" ) >= 0 );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "TransitionRule: a rule that expands past the group limit is unsupported" )
    try
    {
        TRule::TGroupVector groups;
        CORE::CString reason;
        // seven ANDed ORs of two variables expand to 2^7 = 128 groups
        for ( UInt32 pairs=6; pairs<=7; ++pairs )
        {
            CRuleFixture f;
            Int32 chain = -1;
            for ( UInt32 p=0; p<pairs; ++p )
            {
                const CORE::CString a = "a" + CORE::UInt32ToString( p );
                const CORE::CString b = "b" + CORE::UInt32ToString( p );
                const Int32 either = f.Logic( "BooleanOR" );
                f.Link( f.Get( a.C_String() ), either, "A" );
                f.Link( f.Get( b.C_String() ), either, "B" );
                if ( chain < 0 )
                    chain = either;
                else
                {
                    const Int32 both = f.Logic( "BooleanAND" );
                    f.Link( chain, both, "A" );
                    f.Link( either, both, "B" );
                    chain = both;
                }
            }
            f.Link( chain, f.result, "bCanEnterTransition" );
            if ( 6 == pairs )
            {
                ASSERT_TRUE( TRule::RESULT_CONDITIONS == f.Compile( groups, reason ) && 64 == groups.size() );
            }
            else
            {
                ASSERT_TRUE( TRule::RESULT_UNSUPPORTED == f.Compile( groups, reason ) && reason.HasSubstr( "64 groups" ) >= 0 );
            }
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
