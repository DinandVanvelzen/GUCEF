/*
 *  GUCEF module providing artificial intelligence: blackboards, behavior trees and environment queries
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

#ifndef GUCEF_BEHAVETREE_MACROS_H
#include "gucefBEHAVETREE_macros.h"
#define GUCEF_BEHAVETREE_MACROS_H
#endif /* GUCEF_BEHAVETREE_MACROS_H ? */


#include "gucefBEHAVETREE_CBehaveEnumNames.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace BEHAVETREE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

static CString
NameOf( const char* const* names, const UInt32 count, const UInt32 index )
{GUCEF_TRACE;

    return index < count ? CString( names[ index ] ) : CString();
}

/*-------------------------------------------------------------------------*/

static bool
IndexOf( const char* const* names, const UInt32 count, const CString& text, UInt32& index )
{GUCEF_TRACE;

    const CString lowerText = text.Lowercase();
    for ( UInt32 i=0; i<count; ++i )
    {
        if ( CString( names[ i ] ).Lowercase() == lowerText )
        {
            index = i;
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

static const char* const g_blackboardKeyTypeNames[] = { "object", "class", "enum", "int", "float", "bool", "string", "name", "vector", "rotator" };

CString
CBehaveEnumNames::ToString( const TBlackboardKeyType value )
{GUCEF_TRACE;

    return NameOf( g_blackboardKeyTypeNames, BLACKBOARDKEYTYPE_COUNT, (UInt32) value );
}

/*-------------------------------------------------------------------------*/

bool
CBehaveEnumNames::FromString( const CString& text, TBlackboardKeyType& value )
{GUCEF_TRACE;

    UInt32 index = 0;
    if ( !IndexOf( g_blackboardKeyTypeNames, BLACKBOARDKEYTYPE_COUNT, text, index ) )
        return false;
    value = (TBlackboardKeyType) index;
    return true;
}

/*-------------------------------------------------------------------------*/

static const char* const g_behaviorTreeNodeTypeNames[] = { "selector", "sequence", "simpleParallel", "wait", "moveTo", "moveDirectlyToward", "runBehavior", "external", "parallel", "externalComposite", "startCooldown" };

CString
CBehaveEnumNames::ToString( const TBehaviorTreeNodeType value )
{GUCEF_TRACE;

    return NameOf( g_behaviorTreeNodeTypeNames, BTNODETYPE_COUNT, (UInt32) value );
}

/*-------------------------------------------------------------------------*/

bool
CBehaveEnumNames::FromString( const CString& text, TBehaviorTreeNodeType& value )
{GUCEF_TRACE;

    UInt32 index = 0;
    if ( !IndexOf( g_behaviorTreeNodeTypeNames, BTNODETYPE_COUNT, text, index ) )
        return false;
    value = (TBehaviorTreeNodeType) index;
    return true;
}

/*-------------------------------------------------------------------------*/

static const char* const g_behaviorTreeDecoratorTypeNames[] = { "blackboard", "external", "repeat", "cooldown", "timeLimit", "forceResult", "invert", "chance", "runLimit" };

CString
CBehaveEnumNames::ToString( const TBehaviorTreeDecoratorType value )
{GUCEF_TRACE;

    return NameOf( g_behaviorTreeDecoratorTypeNames, BTDECORATORTYPE_COUNT, (UInt32) value );
}

/*-------------------------------------------------------------------------*/

bool
CBehaveEnumNames::FromString( const CString& text, TBehaviorTreeDecoratorType& value )
{GUCEF_TRACE;

    UInt32 index = 0;
    if ( !IndexOf( g_behaviorTreeDecoratorTypeNames, BTDECORATORTYPE_COUNT, text, index ) )
        return false;
    value = (TBehaviorTreeDecoratorType) index;
    return true;
}

/*-------------------------------------------------------------------------*/

static const char* const g_behaviorTreeChildOrderNames[] = { "listed", "random", "weighted" };

CString
CBehaveEnumNames::ToString( const TBehaviorTreeChildOrder value )
{GUCEF_TRACE;

    return NameOf( g_behaviorTreeChildOrderNames, BTCHILDORDER_COUNT, (UInt32) value );
}

/*-------------------------------------------------------------------------*/

bool
CBehaveEnumNames::FromString( const CString& text, TBehaviorTreeChildOrder& value )
{GUCEF_TRACE;

    UInt32 index = 0;
    if ( !IndexOf( g_behaviorTreeChildOrderNames, BTCHILDORDER_COUNT, text, index ) )
        return false;
    value = (TBehaviorTreeChildOrder) index;
    return true;
}

/*-------------------------------------------------------------------------*/

static const char* const g_behaviorTreeRunCountModeNames[] = { "all", "succeeded", "failed" };

CString
CBehaveEnumNames::ToString( const TBehaviorTreeRunCountMode value )
{GUCEF_TRACE;

    return NameOf( g_behaviorTreeRunCountModeNames, BTRUNCOUNT_COUNT, (UInt32) value );
}

/*-------------------------------------------------------------------------*/

bool
CBehaveEnumNames::FromString( const CString& text, TBehaviorTreeRunCountMode& value )
{GUCEF_TRACE;

    UInt32 index = 0;
    if ( !IndexOf( g_behaviorTreeRunCountModeNames, BTRUNCOUNT_COUNT, text, index ) )
        return false;
    value = (TBehaviorTreeRunCountMode) index;
    return true;
}

/*-------------------------------------------------------------------------*/

static const char* const g_behaviorTreeFlowAbortModeNames[] = { "none", "lowerPriority", "self", "both" };

CString
CBehaveEnumNames::ToString( const TBehaviorTreeFlowAbortMode value )
{GUCEF_TRACE;

    return NameOf( g_behaviorTreeFlowAbortModeNames, BTFLOWABORT_COUNT, (UInt32) value );
}

/*-------------------------------------------------------------------------*/

bool
CBehaveEnumNames::FromString( const CString& text, TBehaviorTreeFlowAbortMode& value )
{GUCEF_TRACE;

    UInt32 index = 0;
    if ( !IndexOf( g_behaviorTreeFlowAbortModeNames, BTFLOWABORT_COUNT, text, index ) )
        return false;
    value = (TBehaviorTreeFlowAbortMode) index;
    return true;
}

/*-------------------------------------------------------------------------*/

static const char* const g_behaviorTreeDecoratorLogicNames[] = { "test", "and", "or", "not" };

CString
CBehaveEnumNames::ToString( const TBehaviorTreeDecoratorLogic value )
{GUCEF_TRACE;

    return NameOf( g_behaviorTreeDecoratorLogicNames, BTDECORATORLOGIC_COUNT, (UInt32) value );
}

/*-------------------------------------------------------------------------*/

bool
CBehaveEnumNames::FromString( const CString& text, TBehaviorTreeDecoratorLogic& value )
{GUCEF_TRACE;

    UInt32 index = 0;
    if ( !IndexOf( g_behaviorTreeDecoratorLogicNames, BTDECORATORLOGIC_COUNT, text, index ) )
        return false;
    value = (TBehaviorTreeDecoratorLogic) index;
    return true;
}

/*-------------------------------------------------------------------------*/

static const char* const g_behaviorTreeParallelFinishModeNames[] = { "immediate", "delayed" };

CString
CBehaveEnumNames::ToString( const TBehaviorTreeParallelFinishMode value )
{GUCEF_TRACE;

    return NameOf( g_behaviorTreeParallelFinishModeNames, BTPARALLELFINISH_COUNT, (UInt32) value );
}

/*-------------------------------------------------------------------------*/

bool
CBehaveEnumNames::FromString( const CString& text, TBehaviorTreeParallelFinishMode& value )
{GUCEF_TRACE;

    UInt32 index = 0;
    if ( !IndexOf( g_behaviorTreeParallelFinishModeNames, BTPARALLELFINISH_COUNT, text, index ) )
        return false;
    value = (TBehaviorTreeParallelFinishMode) index;
    return true;
}

/*-------------------------------------------------------------------------*/

static const char* const g_behaviorTreeObserverNotifyNames[] = { "onResultChange", "onValueChange" };

CString
CBehaveEnumNames::ToString( const TBehaviorTreeObserverNotify value )
{GUCEF_TRACE;

    return NameOf( g_behaviorTreeObserverNotifyNames, BTOBSERVERNOTIFY_COUNT, (UInt32) value );
}

/*-------------------------------------------------------------------------*/

bool
CBehaveEnumNames::FromString( const CString& text, TBehaviorTreeObserverNotify& value )
{GUCEF_TRACE;

    UInt32 index = 0;
    if ( !IndexOf( g_behaviorTreeObserverNotifyNames, BTOBSERVERNOTIFY_COUNT, text, index ) )
        return false;
    value = (TBehaviorTreeObserverNotify) index;
    return true;
}

/*-------------------------------------------------------------------------*/

static const char* const g_blackboardOperationNames[] = { "set", "notSet", "equal", "notEqual", "less", "lessOrEqual", "greater", "greaterOrEqual", "contains", "notContains" };

CString
CBehaveEnumNames::ToString( const TBlackboardOperation value )
{GUCEF_TRACE;

    return NameOf( g_blackboardOperationNames, BLACKBOARDOPERATION_COUNT, (UInt32) value );
}

/*-------------------------------------------------------------------------*/

bool
CBehaveEnumNames::FromString( const CString& text, TBlackboardOperation& value )
{GUCEF_TRACE;

    UInt32 index = 0;
    if ( !IndexOf( g_blackboardOperationNames, BLACKBOARDOPERATION_COUNT, text, index ) )
        return false;
    value = (TBlackboardOperation) index;
    return true;
}

/*-------------------------------------------------------------------------*/

static const char* const g_envQueryGeneratorTypeNames[] = { "donut", "simpleGrid", "onCircle", "pathingGrid", "actorsOfClass", "currentLocation" };

CString
CBehaveEnumNames::ToString( const TEnvQueryGeneratorType value )
{GUCEF_TRACE;

    return NameOf( g_envQueryGeneratorTypeNames, ENVQUERYGENERATOR_COUNT, (UInt32) value );
}

/*-------------------------------------------------------------------------*/

bool
CBehaveEnumNames::FromString( const CString& text, TEnvQueryGeneratorType& value )
{GUCEF_TRACE;

    UInt32 index = 0;
    if ( !IndexOf( g_envQueryGeneratorTypeNames, ENVQUERYGENERATOR_COUNT, text, index ) )
        return false;
    value = (TEnvQueryGeneratorType) index;
    return true;
}

/*-------------------------------------------------------------------------*/

static const char* const g_envQueryTestTypeNames[] = { "distance", "dot", "trace", "pathfinding" };

CString
CBehaveEnumNames::ToString( const TEnvQueryTestType value )
{GUCEF_TRACE;

    return NameOf( g_envQueryTestTypeNames, ENVQUERYTEST_COUNT, (UInt32) value );
}

/*-------------------------------------------------------------------------*/

bool
CBehaveEnumNames::FromString( const CString& text, TEnvQueryTestType& value )
{GUCEF_TRACE;

    UInt32 index = 0;
    if ( !IndexOf( g_envQueryTestTypeNames, ENVQUERYTEST_COUNT, text, index ) )
        return false;
    value = (TEnvQueryTestType) index;
    return true;
}

/*-------------------------------------------------------------------------*/

static const char* const g_envQueryTestPurposeNames[] = { "filter", "score", "filterAndScore" };

CString
CBehaveEnumNames::ToString( const TEnvQueryTestPurpose value )
{GUCEF_TRACE;

    return NameOf( g_envQueryTestPurposeNames, ENVQUERYPURPOSE_COUNT, (UInt32) value );
}

/*-------------------------------------------------------------------------*/

bool
CBehaveEnumNames::FromString( const CString& text, TEnvQueryTestPurpose& value )
{GUCEF_TRACE;

    UInt32 index = 0;
    if ( !IndexOf( g_envQueryTestPurposeNames, ENVQUERYPURPOSE_COUNT, text, index ) )
        return false;
    value = (TEnvQueryTestPurpose) index;
    return true;
}

/*-------------------------------------------------------------------------*/

static const char* const g_envQueryFilterTypeNames[] = { "minimum", "maximum", "range", "match" };

CString
CBehaveEnumNames::ToString( const TEnvQueryFilterType value )
{GUCEF_TRACE;

    return NameOf( g_envQueryFilterTypeNames, ENVQUERYFILTER_COUNT, (UInt32) value );
}

/*-------------------------------------------------------------------------*/

bool
CBehaveEnumNames::FromString( const CString& text, TEnvQueryFilterType& value )
{GUCEF_TRACE;

    UInt32 index = 0;
    if ( !IndexOf( g_envQueryFilterTypeNames, ENVQUERYFILTER_COUNT, text, index ) )
        return false;
    value = (TEnvQueryFilterType) index;
    return true;
}

/*-------------------------------------------------------------------------*/

static const char* const g_envQueryScoringEquationNames[] = { "linear", "inverseLinear", "square", "constant" };

CString
CBehaveEnumNames::ToString( const TEnvQueryScoringEquation value )
{GUCEF_TRACE;

    return NameOf( g_envQueryScoringEquationNames, ENVQUERYSCORING_COUNT, (UInt32) value );
}

/*-------------------------------------------------------------------------*/

bool
CBehaveEnumNames::FromString( const CString& text, TEnvQueryScoringEquation& value )
{GUCEF_TRACE;

    UInt32 index = 0;
    if ( !IndexOf( g_envQueryScoringEquationNames, ENVQUERYSCORING_COUNT, text, index ) )
        return false;
    value = (TEnvQueryScoringEquation) index;
    return true;
}

/*-------------------------------------------------------------------------*/

static const char* const g_envQueryRunModeNames[] = { "allMatching", "singleBestItem", "singleRandomItem", "randomBest5Percent", "randomBest25Percent" };

CString
CBehaveEnumNames::ToString( const TEnvQueryRunMode value )
{GUCEF_TRACE;

    return NameOf( g_envQueryRunModeNames, ENVQUERYRUN_COUNT, (UInt32) value );
}

/*-------------------------------------------------------------------------*/

bool
CBehaveEnumNames::FromString( const CString& text, TEnvQueryRunMode& value )
{GUCEF_TRACE;

    UInt32 index = 0;
    if ( !IndexOf( g_envQueryRunModeNames, ENVQUERYRUN_COUNT, text, index ) )
        return false;
    value = (TEnvQueryRunMode) index;
    return true;
}

/*-------------------------------------------------------------------------*/

static const char* const g_envQueryContextTypeNames[] = { "querier", "location" };

CString
CBehaveEnumNames::ToString( const TEnvQueryContextType value )
{GUCEF_TRACE;

    return NameOf( g_envQueryContextTypeNames, ENVQUERYCONTEXT_COUNT, (UInt32) value );
}

/*-------------------------------------------------------------------------*/

bool
CBehaveEnumNames::FromString( const CString& text, TEnvQueryContextType& value )
{GUCEF_TRACE;

    UInt32 index = 0;
    if ( !IndexOf( g_envQueryContextTypeNames, ENVQUERYCONTEXT_COUNT, text, index ) )
        return false;
    value = (TEnvQueryContextType) index;
    return true;
}

/*-------------------------------------------------------------------------*/

static const char* const g_envQueryDistanceModeNames[] = { "distance3D", "distance2D", "distanceZ", "distanceAbsoluteZ" };

CString
CBehaveEnumNames::ToString( const TEnvQueryDistanceMode value )
{GUCEF_TRACE;

    return NameOf( g_envQueryDistanceModeNames, ENVQUERYDISTANCE_COUNT, (UInt32) value );
}

/*-------------------------------------------------------------------------*/

bool
CBehaveEnumNames::FromString( const CString& text, TEnvQueryDistanceMode& value )
{GUCEF_TRACE;

    UInt32 index = 0;
    if ( !IndexOf( g_envQueryDistanceModeNames, ENVQUERYDISTANCE_COUNT, text, index ) )
        return false;
    value = (TEnvQueryDistanceMode) index;
    return true;
}

/*-------------------------------------------------------------------------*/

static const char* const g_envQueryClampTypeNames[] = { "none", "specified", "filterThreshold" };

CString
CBehaveEnumNames::ToString( const TEnvQueryClampType value )
{GUCEF_TRACE;

    return NameOf( g_envQueryClampTypeNames, ENVQUERYCLAMP_COUNT, (UInt32) value );
}

/*-------------------------------------------------------------------------*/

bool
CBehaveEnumNames::FromString( const CString& text, TEnvQueryClampType& value )
{GUCEF_TRACE;

    UInt32 index = 0;
    if ( !IndexOf( g_envQueryClampTypeNames, ENVQUERYCLAMP_COUNT, text, index ) )
        return false;
    value = (TEnvQueryClampType) index;
    return true;
}

/*-------------------------------------------------------------------------*/

static const char* const g_envQueryPathModeNames[] = { "exists", "length" };

CString
CBehaveEnumNames::ToString( const TEnvQueryPathMode value )
{GUCEF_TRACE;

    return NameOf( g_envQueryPathModeNames, ENVQUERYPATH_COUNT, (UInt32) value );
}

/*-------------------------------------------------------------------------*/

bool
CBehaveEnumNames::FromString( const CString& text, TEnvQueryPathMode& value )
{GUCEF_TRACE;

    UInt32 index = 0;
    if ( !IndexOf( g_envQueryPathModeNames, ENVQUERYPATH_COUNT, text, index ) )
        return false;
    value = (TEnvQueryPathMode) index;
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace BEHAVETREE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
