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

#ifndef GUCEF_BEHAVETREE_CBEHAVEENUMNAMES_H
#define GUCEF_BEHAVETREE_CBEHAVEENUMNAMES_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_BEHAVETREE_MACROS_H
#include "gucefBEHAVETREE_macros.h"
#define GUCEF_BEHAVETREE_MACROS_H
#endif /* GUCEF_BEHAVETREE_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace BEHAVETREE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The names that the values of the enumerations of the module have in documents.
 */
class GUCEF_BEHAVETREE_PUBLIC_CPP CBehaveEnumNames
{
    public:

    /** The text of the value in documents: object, class, enum, int, float, bool, string, name, vector, rotator */
    static CString ToString( const TBlackboardKeyType value );

    /** Reads the text of a value, upper and lower case do not matter. The value is left as it was when the text is not one of the names */
    static bool FromString( const CString& text, TBlackboardKeyType& value );

    /** The text of the value in documents: selector, sequence, simpleParallel, wait, moveTo, moveDirectlyToward, runBehavior, external */
    static CString ToString( const TBehaviorTreeNodeType value );

    /** Reads the text of a value, upper and lower case do not matter. The value is left as it was when the text is not one of the names */
    static bool FromString( const CString& text, TBehaviorTreeNodeType& value );

    /** The text of the value in documents: blackboard, external */
    static CString ToString( const TBehaviorTreeDecoratorType value );

    /** Reads the text of a value, upper and lower case do not matter. The value is left as it was when the text is not one of the names */
    static bool FromString( const CString& text, TBehaviorTreeDecoratorType& value );

    /** "listed", "random", "weighted" */
    static CString ToString( const TBehaviorTreeChildOrder value );

    static bool FromString( const CString& text, TBehaviorTreeChildOrder& value );

    /** "all", "succeeded", "failed" */
    static CString ToString( const TBehaviorTreeRunCountMode value );

    static bool FromString( const CString& text, TBehaviorTreeRunCountMode& value );

    /** The text of the value in documents: none, lowerPriority, self, both */
    static CString ToString( const TBehaviorTreeFlowAbortMode value );

    /** Reads the text of a value, upper and lower case do not matter. The value is left as it was when the text is not one of the names */
    static bool FromString( const CString& text, TBehaviorTreeFlowAbortMode& value );

    /** The text of the value in documents: test, and, or, not */
    static CString ToString( const TBehaviorTreeDecoratorLogic value );

    /** Reads the text of a value, upper and lower case do not matter. The value is left as it was when the text is not one of the names */
    static bool FromString( const CString& text, TBehaviorTreeDecoratorLogic& value );

    /** The text of the value in documents: immediate, delayed */
    static CString ToString( const TBehaviorTreeParallelFinishMode value );

    /** Reads the text of a value, upper and lower case do not matter. The value is left as it was when the text is not one of the names */
    static bool FromString( const CString& text, TBehaviorTreeParallelFinishMode& value );

    /** The text of the value in documents: onResultChange, onValueChange */
    static CString ToString( const TBehaviorTreeObserverNotify value );

    /** Reads the text of a value, upper and lower case do not matter. The value is left as it was when the text is not one of the names */
    static bool FromString( const CString& text, TBehaviorTreeObserverNotify& value );

    /** The text of the value in documents: set, notSet, equal, notEqual, less, lessOrEqual, greater, greaterOrEqual, contains, notContains */
    static CString ToString( const TBlackboardOperation value );

    /** Reads the text of a value, upper and lower case do not matter. The value is left as it was when the text is not one of the names */
    static bool FromString( const CString& text, TBlackboardOperation& value );

    /** The text of the value in documents: donut, simpleGrid, onCircle, pathingGrid, actorsOfClass, currentLocation */
    static CString ToString( const TEnvQueryGeneratorType value );

    /** Reads the text of a value, upper and lower case do not matter. The value is left as it was when the text is not one of the names */
    static bool FromString( const CString& text, TEnvQueryGeneratorType& value );

    /** The text of the value in documents: distance, dot, trace, pathfinding */
    static CString ToString( const TEnvQueryTestType value );

    /** Reads the text of a value, upper and lower case do not matter. The value is left as it was when the text is not one of the names */
    static bool FromString( const CString& text, TEnvQueryTestType& value );

    /** The text of the value in documents: filter, score, filterAndScore */
    static CString ToString( const TEnvQueryTestPurpose value );

    /** Reads the text of a value, upper and lower case do not matter. The value is left as it was when the text is not one of the names */
    static bool FromString( const CString& text, TEnvQueryTestPurpose& value );

    /** The text of the value in documents: minimum, maximum, range, match */
    static CString ToString( const TEnvQueryFilterType value );

    /** Reads the text of a value, upper and lower case do not matter. The value is left as it was when the text is not one of the names */
    static bool FromString( const CString& text, TEnvQueryFilterType& value );

    /** The text of the value in documents: linear, inverseLinear, square, constant */
    static CString ToString( const TEnvQueryScoringEquation value );

    /** Reads the text of a value, upper and lower case do not matter. The value is left as it was when the text is not one of the names */
    static bool FromString( const CString& text, TEnvQueryScoringEquation& value );

    /** The text of the value in documents: allMatching, singleBestItem, singleRandomItem, randomBest5Percent, randomBest25Percent */
    static CString ToString( const TEnvQueryRunMode value );

    /** Reads the text of a value, upper and lower case do not matter. The value is left as it was when the text is not one of the names */
    static bool FromString( const CString& text, TEnvQueryRunMode& value );

    /** The text of the value in documents: querier, location */
    static CString ToString( const TEnvQueryContextType value );

    /** Reads the text of a value, upper and lower case do not matter. The value is left as it was when the text is not one of the names */
    static bool FromString( const CString& text, TEnvQueryContextType& value );

    /** The text of the value in documents: distance3D, distance2D, distanceZ, distanceAbsoluteZ */
    static CString ToString( const TEnvQueryDistanceMode value );

    /** Reads the text of a value, upper and lower case do not matter. The value is left as it was when the text is not one of the names */
    static bool FromString( const CString& text, TEnvQueryDistanceMode& value );

    /** The text of the value in documents: none, specified, filterThreshold */
    static CString ToString( const TEnvQueryClampType value );

    /** Reads the text of a value, upper and lower case do not matter. The value is left as it was when the text is not one of the names */
    static bool FromString( const CString& text, TEnvQueryClampType& value );

    /** The text of the value in documents: exists, length */
    static CString ToString( const TEnvQueryPathMode value );

    /** Reads the text of a value, upper and lower case do not matter. The value is left as it was when the text is not one of the names */
    static bool FromString( const CString& text, TEnvQueryPathMode& value );

    private:

    CBehaveEnumNames( void );    /**< not implemented, only static members */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace BEHAVETREE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_BEHAVETREE_CBEHAVEENUMNAMES_H ? */
