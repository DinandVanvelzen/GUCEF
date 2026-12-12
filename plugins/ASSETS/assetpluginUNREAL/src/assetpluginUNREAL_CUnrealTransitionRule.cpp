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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALTRANSITIONRULE_H
#include "assetpluginUNREAL_CUnrealTransitionRule.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALTRANSITIONRULE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALTRANSITIONRULE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H
#include "assetpluginUNREAL_CUnrealObjectProperties.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H ? */

#include <stdlib.h>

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
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CUnrealTransitionRule::SAtom::SAtom( void )
    : parameter()
    , op()
    , value( 0.0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUnrealTransitionRule::SGroup::SGroup( void )
    : atoms()
    , hasExitTime( false )
    , exitTime( 0.0 )
    , hasExitRemaining( false )
    , exitRemaining( 0.0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

namespace {

static const UInt32 MAX_RULE_DEPTH = 64;

typedef CUnrealTransitionRule::SGroup TGroup;
typedef CUnrealTransitionRule::SAtom TAtom;
typedef GUCEF::vector< TGroup > TDnf;

enum EOperandKind
{
    OPERAND_NONE = 0, OPERAND_CONST, OPERAND_PARAM, OPERAND_EXIT_TIME_FROM_END_FRACTION, OPERAND_EXIT_CURRENT_TIME_FRACTION,
    OPERAND_EXIT_TIME_FROM_END
};

struct SOperand
{
    EOperandKind kind;
    CORE::CString name;
    Float64 value;

    SOperand( void ) : kind( OPERAND_NONE ), name(), value( 0.0 ) {}
};

static bool
SameAtom( const TAtom& a, const TAtom& b )
{GUCEF_TRACE;

    return a.parameter == b.parameter && a.op == b.op && a.value == b.value;
}

/** The AND of two groups */
static TGroup
MergeGroups( const TGroup& a, const TGroup& b )
{GUCEF_TRACE;

    TGroup merged = a;
    for ( size_t i=0; i<b.atoms.size(); ++i )
    {
        bool known = false;
        for ( size_t k=0; k<merged.atoms.size() && !known; ++k )
            known = SameAtom( merged.atoms[ k ], b.atoms[ i ] );
        if ( !known )
            merged.atoms.push_back( b.atoms[ i ] );
    }
    if ( b.hasExitTime )
    {
        merged.exitTime = merged.hasExitTime && merged.exitTime > b.exitTime ? merged.exitTime : b.exitTime;
        merged.hasExitTime = true;
    }
    if ( b.hasExitRemaining )
    {
        merged.exitRemaining = merged.hasExitRemaining && merged.exitRemaining < b.exitRemaining ? merged.exitRemaining : b.exitRemaining;
        merged.hasExitRemaining = true;
    }
    return merged;
}

/** The walk over the node map: the state of one Compile() */
class CRuleCompiler
{
    public:

    CRuleCompiler( const CUnrealAnimBlueprint& blueprint, UInt32 maxGroups )
        : m_blueprint( blueprint )
        , m_maxGroups( maxGroups )
        , m_reason()
        , m_failed( false )
    {GUCEF_TRACE;
    }

    bool Failed( void ) const { return m_failed; }
    const CORE::CString& Reason( void ) const { return m_reason; }

    void Fail( const CORE::CString& reason )
    {GUCEF_TRACE;

        if ( !m_failed )
        {
            m_failed = true;
            m_reason = reason;
        }
    }

    static CORE::CString EnumValue( const CORE::CString& text )
    {GUCEF_TRACE;

        const Int32 colons = text.HasSubstr( "::", true );
        return colons >= 0 ? text.SubstrToIndex( (UInt32) colons + 2, false ) : text;
    }

    /** The name of a function without the type suffix of its overload: "Greater_DoubleDouble" is "Greater" */
    static CORE::CString FunctionBase( const CORE::CString& name )
    {GUCEF_TRACE;

        const Int32 underscore = name.HasChar( '_', false );
        if ( underscore > 0 )
            return name.SubstrToIndex( (UInt32) underscore, true );
        return name;
    }

    const CUnrealAnimBlueprint::SPoseNode* NodeOf( Int32 packageIndex ) const
    {GUCEF_TRACE;

        if ( packageIndex <= 0 )
            return GUCEF_NULL;
        CUnrealAnimBlueprint::TNodeMap::const_iterator it = m_blueprint.nodes.find( packageIndex - 1 );
        return it == m_blueprint.nodes.end() ? GUCEF_NULL : &it->second;
    }

    static const CUnrealEdGraphPin* InputPin( const CUnrealAnimBlueprint::SPoseNode& node, const CORE::CString& name )
    {GUCEF_TRACE;

        for ( size_t p=0; p<node.pins.size(); ++p )
            if ( CUnrealEdGraphPin::DIRECTION_INPUT == node.pins[ p ].direction && node.pins[ p ].name == name )
                return &node.pins[ p ];
        return GUCEF_NULL;
    }

    CORE::CString FunctionName( const CUnrealAnimBlueprint::SPoseNode& node ) const
    {GUCEF_TRACE;

        return CUnrealObjectProperties( node.node ).GetString( "FunctionReference/MemberName" );
    }

    bool IsCallClass( const CORE::CString& className ) const
    {GUCEF_TRACE;

        return "K2Node_CallFunction" == className || "K2Node_PromotableOperator" == className ||
               "K2Node_CommutativeAssociativeBinaryOperator" == className || "K2Node_AnimGetter" == className ||
               "K2Node_CallFunctionOnMember" == className;
    }

    static void True( TDnf& out ) { out.clear(); out.push_back( TGroup() ); }
    static void False( TDnf& out ) { out.clear(); }

    /** 'result' = 'result' AND 'other' */
    void And( TDnf& result, const TDnf& other )
    {GUCEF_TRACE;

        TDnf product;
        if ( !CUnrealTransitionRule::And( result, other, m_maxGroups, product ) )
        {
            Fail( "the rule expands to more than " + CORE::UInt32ToString( m_maxGroups ) + " groups" );
            result.clear();
            return;
        }
        result = product;
    }

    /** 'result' = 'result' OR 'other' */
    void Or( TDnf& result, const TDnf& other )
    {GUCEF_TRACE;

        result.insert( result.end(), other.begin(), other.end() );
        if ( result.size() > m_maxGroups )
        {
            Fail( "the rule expands to more than " + CORE::UInt32ToString( m_maxGroups ) + " groups" );
            result.clear();
        }
    }

    static CORE::CString InvertOp( const CORE::CString& op )
    {GUCEF_TRACE;

        if ( "<" == op ) return ">=";
        if ( "<=" == op ) return ">";
        if ( ">" == op ) return "<=";
        if ( ">=" == op ) return "<";
        if ( "==" == op ) return "!=";
        return "==";
    }

    static CORE::CString FlipOp( const CORE::CString& op )
    {GUCEF_TRACE;

        if ( "<" == op ) return ">";
        if ( "<=" == op ) return ">=";
        if ( ">" == op ) return "<";
        if ( ">=" == op ) return "<=";
        return op;
    }

    static bool CompareConstants( Float64 a, const CORE::CString& op, Float64 b )
    {GUCEF_TRACE;

        if ( "<" == op ) return a < b;
        if ( "<=" == op ) return a <= b;
        if ( ">" == op ) return a > b;
        if ( ">=" == op ) return a >= b;
        if ( "==" == op ) return a == b;
        return a != b;
    }

    /** The comparison operator a function name stands for, empty for none */
    static CORE::CString ComparisonOp( const CORE::CString& base )
    {GUCEF_TRACE;

        if ( "Greater" == base ) return ">";
        if ( "GreaterEqual" == base ) return ">=";
        if ( "Less" == base ) return "<";
        if ( "LessEqual" == base ) return "<=";
        if ( "EqualEqual" == base ) return "==";
        if ( "NotEqual" == base ) return "!=";
        return CORE::CString::Empty;
    }

    static Float64 ParseValue( const CORE::CString& text )
    {GUCEF_TRACE;

        if ( text.Equals( "true", false ) ) return 1.0;
        if ( text.Equals( "false", false ) ) return 0.0;
        return atof( text.C_String() );
    }

    /** The numeric operand that is wired to, or holds the default of, the input pin of a node */
    SOperand EvalOperand( const CUnrealAnimBlueprint::SPoseNode& node, const CORE::CString& pinName, UInt32 depth )
    {GUCEF_TRACE;

        SOperand operand;
        const CUnrealEdGraphPin* pin = InputPin( node, pinName );
        if ( GUCEF_NULL == pin )
        {
            Fail( "the node " + node.className + " has no input pin " + pinName );
            return operand;
        }
        if ( pin->linkedTo.empty() )
        {
            operand.kind = OPERAND_CONST;
            operand.value = ParseValue( pin->defaultValue.IsNULLOrEmpty() ? pin->autogeneratedDefaultValue : pin->defaultValue );
            return operand;
        }
        return EvalOperandNode( NodeOf( pin->linkedTo[ 0 ].owningNode ), depth + 1 );
    }

    SOperand EvalOperandNode( const CUnrealAnimBlueprint::SPoseNode* node, UInt32 depth )
    {GUCEF_TRACE;

        SOperand operand;
        if ( GUCEF_NULL == node )
        {
            Fail( "a wire of the rule leads to a node that is not read" );
            return operand;
        }
        if ( depth > MAX_RULE_DEPTH )
        {
            Fail( "the rule graph is nested deeper than " + CORE::UInt32ToString( MAX_RULE_DEPTH ) + " nodes" );
            return operand;
        }
        const CORE::CString& className = node->className;
        const CUnrealObjectProperties values( node->node );
        if ( "K2Node_Knot" == className )
        {
            for ( size_t p=0; p<node->pins.size(); ++p )
                if ( CUnrealEdGraphPin::DIRECTION_INPUT == node->pins[ p ].direction )
                    return EvalOperand( *node, node->pins[ p ].name, depth );
            Fail( "K2Node_Knot without input" );
            return operand;
        }
        if ( "K2Node_VariableGet" == className )
        {
            operand.kind = OPERAND_PARAM;
            operand.name = values.GetString( "VariableReference/MemberName" );
            if ( operand.name.IsNULLOrEmpty() )
                Fail( "K2Node_VariableGet without a variable name" );
            return operand;
        }
        if ( "K2Node_TransitionRuleGetter" == className || "K2Node_AnimGetter" == className )
        {
            CORE::CString getter = EnumValue( values.GetString( "GetterType" ) );
            if ( getter.IsNULLOrEmpty() )
                getter = FunctionName( *node );
            if ( getter.IsNULLOrEmpty() )
                getter = EnumValue( values.GetString( "GetterFunction" ) );
            if ( getter.HasSubstr( "TimeFromEndFraction" ) >= 0 || getter.HasSubstr( "AnimTimeRemainingFraction" ) >= 0 )
                operand.kind = OPERAND_EXIT_TIME_FROM_END_FRACTION;
            else
            if ( getter.HasSubstr( "CurrentTimeFraction" ) >= 0 || getter.HasSubstr( "PlayerTimeFraction" ) >= 0 )
                operand.kind = OPERAND_EXIT_CURRENT_TIME_FRACTION;
            else
            if ( getter.HasSubstr( "TimeFromEnd" ) >= 0 || getter.HasSubstr( "AnimTimeRemaining" ) >= 0 )
                operand.kind = OPERAND_EXIT_TIME_FROM_END;
            else
                Fail( "the getter " + ( getter.IsNULLOrEmpty() ? className : getter ) );
            return operand;
        }
        if ( IsCallClass( className ) )
        {
            const CORE::CString function = FunctionName( *node );
            // a conversion of a number to another number type passes the number through
            if ( function.HasSubstr( "Conv_" ) == 0 )
            {
                for ( size_t p=0; p<node->pins.size(); ++p )
                    if ( CUnrealEdGraphPin::DIRECTION_INPUT == node->pins[ p ].direction )
                        return EvalOperand( *node, node->pins[ p ].name, depth );
            }
            Fail( function.IsNULLOrEmpty() ? className : function );
            return operand;
        }
        Fail( className );
        return operand;
    }

    /** Adds the group of a comparison of two operands, negated when asked, to the DNF */
    void Compare( SOperand a, CORE::CString op, SOperand b, bool negate, TDnf& out )
    {GUCEF_TRACE;

        if ( m_failed )
            return;
        if ( negate )
            op = InvertOp( op );
        if ( OPERAND_CONST == a.kind && OPERAND_CONST != b.kind )
        {
            SOperand swap = a; a = b; b = swap;
            op = FlipOp( op );
        }
        if ( OPERAND_CONST == a.kind && OPERAND_CONST == b.kind )
        {
            if ( CompareConstants( a.value, op, b.value ) )
                True( out );
            else
                False( out );
            return;
        }
        if ( OPERAND_CONST != b.kind )
        {
            Fail( OPERAND_PARAM == a.kind && OPERAND_PARAM == b.kind ? CORE::CString( "a comparison of two variables" ) : CORE::CString( "a comparison of two getters" ) );
            return;
        }
        TGroup group;
        if ( OPERAND_PARAM == a.kind )
        {
            TAtom atom;
            atom.parameter = a.name;
            atom.op = op;
            atom.value = b.value;
            group.atoms.push_back( atom );
        }
        else
        if ( OPERAND_EXIT_TIME_FROM_END_FRACTION == a.kind && ( "<" == op || "<=" == op ) )
        {
            group.hasExitTime = true;
            group.exitTime = 1.0 - b.value;
        }
        else
        if ( OPERAND_EXIT_CURRENT_TIME_FRACTION == a.kind && ( ">" == op || ">=" == op ) )
        {
            group.hasExitTime = true;
            group.exitTime = b.value;
        }
        else
        if ( OPERAND_EXIT_TIME_FROM_END == a.kind && ( "<" == op || "<=" == op ) )
        {
            group.hasExitRemaining = true;
            group.exitRemaining = b.value;
        }
        else
        {
            Fail( "an exit rule that is not a time left below a limit or a time reached above a limit" );
            return;
        }
        out.clear();
        out.push_back( group );
    }

    /** The condition that is wired to, or holds the default of, the input pin of a node, as DNF */
    void EvalBool( const CUnrealAnimBlueprint::SPoseNode& node, const CORE::CString& pinName, bool negate, TDnf& out, UInt32 depth )
    {GUCEF_TRACE;

        out.clear();
        const CUnrealEdGraphPin* pin = InputPin( node, pinName );
        if ( GUCEF_NULL == pin )
        {
            Fail( "the node " + node.className + " has no input pin " + pinName );
            return;
        }
        if ( pin->linkedTo.empty() )
        {
            const CORE::CString& text = pin->defaultValue.IsNULLOrEmpty() ? pin->autogeneratedDefaultValue : pin->defaultValue;
            const bool value = text.Equals( "true", false ) || ( !text.IsNULLOrEmpty() && ParseValue( text ) != 0.0 );
            if ( value != negate )
                True( out );
            return;
        }
        EvalBoolNode( NodeOf( pin->linkedTo[ 0 ].owningNode ), negate, out, depth + 1 );
    }

    void EvalBoolNode( const CUnrealAnimBlueprint::SPoseNode* node, bool negate, TDnf& out, UInt32 depth )
    {GUCEF_TRACE;

        out.clear();
        if ( GUCEF_NULL == node )
        {
            Fail( "a wire of the rule leads to a node that is not read" );
            return;
        }
        if ( depth > MAX_RULE_DEPTH )
        {
            Fail( "the rule graph is nested deeper than " + CORE::UInt32ToString( MAX_RULE_DEPTH ) + " nodes" );
            return;
        }
        const CORE::CString& className = node->className;
        if ( "K2Node_Knot" == className )
        {
            for ( size_t p=0; p<node->pins.size(); ++p )
                if ( CUnrealEdGraphPin::DIRECTION_INPUT == node->pins[ p ].direction )
                {
                    EvalBool( *node, node->pins[ p ].name, negate, out, depth );
                    return;
                }
            Fail( "K2Node_Knot without input" );
            return;
        }
        if ( "K2Node_VariableGet" == className )
        {
            SOperand variable = EvalOperandNode( node, depth );
            SOperand one;
            one.kind = OPERAND_CONST;
            one.value = negate ? 0.0 : 1.0;
            Compare( variable, "==", one, false, out );
            return;
        }
        if ( !IsCallClass( className ) )
        {
            Fail( className );
            return;
        }
        const CORE::CString function = FunctionName( *node );
        const CORE::CString base = FunctionBase( function );
        const CORE::CString op = ComparisonOp( base );
        if ( !op.IsNULLOrEmpty() )
        {
            const SOperand a = EvalOperand( *node, "A", depth );
            const SOperand b = EvalOperand( *node, "B", depth );
            Compare( a, op, b, negate, out );
            return;
        }
        if ( "Not" == base )
        {
            EvalBool( *node, "A", !negate, out, depth );
            return;
        }
        const bool isAnd = "BooleanAND" == function || "BooleanNAND" == function;
        const bool isOr = "BooleanOR" == function || "BooleanNOR" == function;
        if ( isAnd || isOr )
        {
            const bool inverted = "BooleanNAND" == function || "BooleanNOR" == function;
            const bool effectiveNegate = negate != inverted;
            // De Morgan: a negated AND is an OR of the negated operands
            const bool asAnd = isAnd != effectiveNegate;
            TDnf result;
            if ( asAnd )
                True( result );
            bool first = true;
            for ( size_t p=0; p<node->pins.size() && !m_failed; ++p )
            {
                const CUnrealEdGraphPin& pin = node->pins[ p ];
                if ( CUnrealEdGraphPin::DIRECTION_INPUT != pin.direction || "bool" != pin.category )
                    continue;
                TDnf operand;
                EvalBool( *node, pin.name, effectiveNegate, operand, depth );
                if ( asAnd )
                    And( result, operand );
                else
                    Or( result, operand );
                first = false;
            }
            if ( first )
                Fail( function + " without inputs" );
            out = result;
            return;
        }
        Fail( function.IsNULLOrEmpty() ? className : function );
    }

    const CUnrealAnimBlueprint& m_blueprint;
    UInt32 m_maxGroups;
    CORE::CString m_reason;
    bool m_failed;
};

}

/*-------------------------------------------------------------------------*/

bool
CUnrealTransitionRule::And( const TGroupVector& a, const TGroupVector& b, UInt32 maxGroups, TGroupVector& out )
{GUCEF_TRACE;

    out.clear();
    if ( (UInt64) a.size() * (UInt64) b.size() > (UInt64) maxGroups )
        return false;
    for ( size_t i=0; i<a.size(); ++i )
        for ( size_t k=0; k<b.size(); ++k )
            out.push_back( MergeGroups( a[ i ], b[ k ] ) );
    return true;
}

/*-------------------------------------------------------------------------*/

CUnrealTransitionRule::EResult
CUnrealTransitionRule::Compile( const CUnrealAnimBlueprint& blueprint, Int32 resultNode, const CORE::CString& resultPinName,
                                TGroupVector& groups, CORE::CString& reason, UInt32 maxGroups )
{GUCEF_TRACE;

    groups.clear();
    reason = CORE::CString::Empty;
    CUnrealAnimBlueprint::TNodeMap::const_iterator result = blueprint.nodes.find( resultNode );
    if ( resultNode < 0 || result == blueprint.nodes.end() )
    {
        reason = "the rule graph holds no result node";
        return RESULT_UNSUPPORTED;
    }
    CRuleCompiler compiler( blueprint, maxGroups );
    TDnf dnf;
    compiler.EvalBool( result->second, resultPinName, false, dnf, 0 );
    if ( compiler.Failed() )
    {
        reason = compiler.Reason();
        return RESULT_UNSUPPORTED;
    }
    if ( dnf.empty() )
        return RESULT_NEVER;
    for ( size_t g=0; g<dnf.size(); ++g )
        if ( dnf[ g ].atoms.empty() && !dnf[ g ].hasExitTime && !dnf[ g ].hasExitRemaining )
            return RESULT_ALWAYS;
    groups = dnf;
    return RESULT_CONDITIONS;
}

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
