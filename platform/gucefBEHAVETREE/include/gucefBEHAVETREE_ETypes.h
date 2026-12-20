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

#ifndef GUCEF_BEHAVETREE_ETYPES_H
#define GUCEF_BEHAVETREE_ETYPES_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_ETYPES_H
#include "gucefCORE_ETypes.h"
#define GUCEF_CORE_ETYPES_H
#endif /* GUCEF_CORE_ETYPES_H ? */

#ifdef __cplusplus

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace BEHAVETREE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

typedef CORE::UInt8 UInt8;
typedef CORE::Int8 Int8;
typedef CORE::UInt16 UInt16;
typedef CORE::Int16 Int16;
typedef CORE::UInt32 UInt32;
typedef CORE::Int32 Int32;
typedef CORE::UInt64 UInt64;
typedef CORE::Int64 Int64;
typedef CORE::Float32 Float32;
typedef CORE::Float64 Float64;

typedef CORE::CString CString;

/*-------------------------------------------------------------------------*/

/**
 *  The value types of a blackboard key.
 */
enum EBlackboardKeyType
{
    BLACKBOARDKEYTYPE_OBJECT = 0 ,  /**< identifier of an object of the game */
    BLACKBOARDKEYTYPE_CLASS      ,  /**< name of a class */
    BLACKBOARDKEYTYPE_ENUM       ,  /**< a value of an enumeration, held as an integer */
    BLACKBOARDKEYTYPE_INT        ,
    BLACKBOARDKEYTYPE_FLOAT      ,
    BLACKBOARDKEYTYPE_BOOL       ,
    BLACKBOARDKEYTYPE_STRING     ,
    BLACKBOARDKEYTYPE_NAME       ,
    BLACKBOARDKEYTYPE_VECTOR     ,
    BLACKBOARDKEYTYPE_ROTATOR    ,
    BLACKBOARDKEYTYPE_COUNT
};
typedef enum EBlackboardKeyType TBlackboardKeyType;

/**
 *  The state of a node of a running behavior tree and the result of a node that finished.
 */
enum EBehaveNodeStatus
{
    BEHAVENODESTATUS_INACTIVE = 0 ,
    BEHAVENODESTATUS_RUNNING      ,
    BEHAVENODESTATUS_SUCCEEDED    ,
    BEHAVENODESTATUS_FAILED
};
typedef enum EBehaveNodeStatus TBehaveNodeStatus;

/**
 *  The state of a movement that an agent was asked to perform.
 */
enum EBehaveMoveStatus
{
    BEHAVEMOVESTATUS_IDLE = 0 ,
    BEHAVEMOVESTATUS_IN_PROGRESS ,
    BEHAVEMOVESTATUS_SUCCEEDED   ,
    BEHAVEMOVESTATUS_FAILED
};
typedef enum EBehaveMoveStatus TBehaveMoveStatus;

enum EBehaviorTreeNodeType
{
    BTNODETYPE_SELECTOR = 0       ,
    BTNODETYPE_SEQUENCE           ,
    BTNODETYPE_SIMPLE_PARALLEL    ,
    BTNODETYPE_WAIT               ,
    BTNODETYPE_MOVE_TO            ,
    BTNODETYPE_MOVE_DIRECTLY_TOWARD ,
    BTNODETYPE_RUN_BEHAVIOR       ,
    BTNODETYPE_EXTERNAL           ,
    BTNODETYPE_PARALLEL           ,
    BTNODETYPE_EXTERNAL_COMPOSITE ,
    BTNODETYPE_START_COOLDOWN     ,
    BTNODETYPE_COUNT
};
typedef enum EBehaviorTreeNodeType TBehaviorTreeNodeType;

enum EBehaviorTreeDecoratorType
{
    BTDECORATORTYPE_BLACKBOARD = 0 ,
    BTDECORATORTYPE_EXTERNAL       ,
    BTDECORATORTYPE_REPEAT         ,  /**< runs the node again when it finished */
    BTDECORATORTYPE_COOLDOWN       ,  /**< holds when enough time passed since the node ran */
    BTDECORATORTYPE_TIME_LIMIT     ,  /**< aborts the node when it runs too long */
    BTDECORATORTYPE_FORCE_RESULT   ,  /**< replaces the result of the node */
    BTDECORATORTYPE_INVERT         ,  /**< turns the result of the node around */
    BTDECORATORTYPE_CHANCE         ,  /**< holds with a probability */
    BTDECORATORTYPE_RUN_LIMIT      ,  /**< holds until the node finished a number of times */
    BTDECORATORTYPE_COUNT
};
typedef enum EBehaviorTreeDecoratorType TBehaviorTreeDecoratorType;

/**
 *  The order in which a selector or a sequence runs its children.
 */
enum EBehaviorTreeChildOrder
{
    BTCHILDORDER_LISTED = 0 ,     /**< the order of the list of children */
    BTCHILDORDER_RANDOM     ,     /**< a new random order each time the node starts */
    BTCHILDORDER_WEIGHTED   ,     /**< a new random order each time the node starts, a child of a higher weight tends to come earlier, a child of weight zero does not run */
    BTCHILDORDER_COUNT
};
typedef enum EBehaviorTreeChildOrder TBehaviorTreeChildOrder;

/**
 *  Which runs of a node a run limit decorator counts.
 */
enum EBehaviorTreeRunCountMode
{
    BTRUNCOUNT_ALL = 0   ,
    BTRUNCOUNT_SUCCEEDED ,
    BTRUNCOUNT_FAILED    ,
    BTRUNCOUNT_COUNT
};
typedef enum EBehaviorTreeRunCountMode TBehaviorTreeRunCountMode;

/**
 *  What a decorator does when its condition changes while the tree runs.
 */
enum EBehaviorTreeFlowAbortMode
{
    BTFLOWABORT_NONE = 0     ,
    BTFLOWABORT_LOWER_PRIORITY ,  /**< restarts the parent from the decorated node when the condition starts to hold while a lower priority sibling runs */
    BTFLOWABORT_SELF         ,  /**< aborts the decorated node when the condition stops to hold while it runs */
    BTFLOWABORT_BOTH         ,
    BTFLOWABORT_COUNT
};
typedef enum EBehaviorTreeFlowAbortMode TBehaviorTreeFlowAbortMode;

/**
 *  The operations of the list that combines the decorators of a node (prefix notation).
 */
enum EBehaviorTreeDecoratorLogic
{
    BTDECORATORLOGIC_TEST = 0 ,   /**< the result of the decorator with the index of the operation's number */
    BTDECORATORLOGIC_AND      ,   /**< all of the next number operands */
    BTDECORATORLOGIC_OR       ,   /**< any of the next number operands */
    BTDECORATORLOGIC_NOT      ,   /**< the negation of the next operand */
    BTDECORATORLOGIC_COUNT
};
typedef enum EBehaviorTreeDecoratorLogic TBehaviorTreeDecoratorLogic;

enum EBehaviorTreeParallelFinishMode
{
    BTPARALLELFINISH_IMMEDIATE = 0 , /**< the background tree is aborted when the main task finishes */
    BTPARALLELFINISH_DELAYED       , /**< the background tree runs until it finishes */
    BTPARALLELFINISH_COUNT
};
typedef enum EBehaviorTreeParallelFinishMode TBehaviorTreeParallelFinishMode;

/**
 *  When a decorator that observes the blackboard reports a change.
 */
enum EBehaviorTreeObserverNotify
{
    BTOBSERVERNOTIFY_ON_RESULT_CHANGE = 0 , /**< when the condition turns true or false */
    BTOBSERVERNOTIFY_ON_VALUE_CHANGE      , /**< when the observed blackboard value changes */
    BTOBSERVERNOTIFY_COUNT
};
typedef enum EBehaviorTreeObserverNotify TBehaviorTreeObserverNotify;

/**
 *  The comparison of a blackboard condition.
 */
enum EBlackboardOperation
{
    BLACKBOARDOPERATION_SET = 0     ,
    BLACKBOARDOPERATION_NOT_SET     ,
    BLACKBOARDOPERATION_EQUAL       ,
    BLACKBOARDOPERATION_NOT_EQUAL   ,
    BLACKBOARDOPERATION_LESS        ,
    BLACKBOARDOPERATION_LESS_OR_EQUAL ,
    BLACKBOARDOPERATION_GREATER     ,
    BLACKBOARDOPERATION_GREATER_OR_EQUAL ,
    BLACKBOARDOPERATION_CONTAINS    ,
    BLACKBOARDOPERATION_NOT_CONTAINS ,
    BLACKBOARDOPERATION_COUNT
};
typedef enum EBlackboardOperation TBlackboardOperation;

enum EEnvQueryGeneratorType
{
    ENVQUERYGENERATOR_DONUT = 0   ,
    ENVQUERYGENERATOR_SIMPLE_GRID ,
    ENVQUERYGENERATOR_ON_CIRCLE   ,
    ENVQUERYGENERATOR_PATHING_GRID ,
    ENVQUERYGENERATOR_ACTORS_OF_CLASS ,
    ENVQUERYGENERATOR_CURRENT_LOCATION ,
    ENVQUERYGENERATOR_COUNT
};
typedef enum EEnvQueryGeneratorType TEnvQueryGeneratorType;

enum EEnvQueryTestType
{
    ENVQUERYTEST_DISTANCE = 0 ,
    ENVQUERYTEST_DOT          ,
    ENVQUERYTEST_TRACE        ,
    ENVQUERYTEST_PATHFINDING  ,
    ENVQUERYTEST_COUNT
};
typedef enum EEnvQueryTestType TEnvQueryTestType;

enum EEnvQueryTestPurpose
{
    ENVQUERYPURPOSE_FILTER = 0 ,
    ENVQUERYPURPOSE_SCORE      ,
    ENVQUERYPURPOSE_FILTER_AND_SCORE ,
    ENVQUERYPURPOSE_COUNT
};
typedef enum EEnvQueryTestPurpose TEnvQueryTestPurpose;

enum EEnvQueryFilterType
{
    ENVQUERYFILTER_MINIMUM = 0 ,  /**< keeps the items with a value of at least the minimum */
    ENVQUERYFILTER_MAXIMUM     ,  /**< keeps the items with a value of at most the maximum */
    ENVQUERYFILTER_RANGE       ,  /**< keeps the items with a value between the minimum and the maximum, both included */
    ENVQUERYFILTER_MATCH       ,  /**< for tests that give a boolean: keeps the items that give the match value */
    ENVQUERYFILTER_COUNT
};
typedef enum EEnvQueryFilterType TEnvQueryFilterType;

enum EEnvQueryScoringEquation
{
    ENVQUERYSCORING_LINEAR = 0 ,
    ENVQUERYSCORING_INVERSE_LINEAR ,
    ENVQUERYSCORING_SQUARE     ,
    ENVQUERYSCORING_CONSTANT   ,
    ENVQUERYSCORING_COUNT
};
typedef enum EEnvQueryScoringEquation TEnvQueryScoringEquation;

/**
 *  Which items of the winning option a query returns.
 */
enum EEnvQueryRunMode
{
    ENVQUERYRUN_ALL_MATCHING = 0 ,
    ENVQUERYRUN_SINGLE_BEST_ITEM ,
    ENVQUERYRUN_SINGLE_RANDOM_ITEM ,
    ENVQUERYRUN_RANDOM_BEST_5_PERCENT ,
    ENVQUERYRUN_RANDOM_BEST_25_PERCENT ,
    ENVQUERYRUN_COUNT
};
typedef enum EEnvQueryRunMode TEnvQueryRunMode;

/**
 *  The place a generator or a test takes as its reference.
 */
enum EEnvQueryContextType
{
    ENVQUERYCONTEXT_QUERIER = 0 , /**< the location of the one that runs the query */
    ENVQUERYCONTEXT_LOCATION    , /**< a location of the definition */
    ENVQUERYCONTEXT_COUNT
};
typedef enum EEnvQueryContextType TEnvQueryContextType;

enum EEnvQueryDistanceMode
{
    ENVQUERYDISTANCE_3D = 0 ,
    ENVQUERYDISTANCE_2D     ,
    ENVQUERYDISTANCE_Z      ,
    ENVQUERYDISTANCE_ABSOLUTE_Z ,
    ENVQUERYDISTANCE_COUNT
};
typedef enum EEnvQueryDistanceMode TEnvQueryDistanceMode;

/**
 *  How a score of a test is limited before it is normalized.
 */
enum EEnvQueryClampType
{
    ENVQUERYCLAMP_NONE = 0 ,       /**< the lowest or highest value of the items */
    ENVQUERYCLAMP_SPECIFIED ,      /**< the value of the definition */
    ENVQUERYCLAMP_FILTER_THRESHOLD , /**< the minimum or maximum of the filter */
    ENVQUERYCLAMP_COUNT
};
typedef enum EEnvQueryClampType TEnvQueryClampType;

enum EEnvQueryPathMode
{
    ENVQUERYPATH_EXISTS = 0 ,
    ENVQUERYPATH_LENGTH     ,
    ENVQUERYPATH_COUNT
};
typedef enum EEnvQueryPathMode TEnvQueryPathMode;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace BEHAVETREE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* __cplusplus ? */

#endif /* GUCEF_BEHAVETREE_ETYPES_H ? */
