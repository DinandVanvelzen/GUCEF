/*
 *  gucefBEHAVETREE_TestApp: tests of the gucefBEHAVETREE module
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

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_MATH_H
#include "gucefMATH.h"
#define GUCEF_MATH_H
#endif /* GUCEF_MATH_H ? */

#ifndef GUCEFBEHAVETREE_H
#include "gucefBEHAVETREE.h"
#define GUCEFBEHAVETREE_H
#endif /* GUCEFBEHAVETREE_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_BEHAVETREE_CMODULE_H
#include "gucefBEHAVETREE_CModule.h"
#define GUCEF_BEHAVETREE_CMODULE_H
#endif /* GUCEF_BEHAVETREE_CMODULE_H ? */


#include "TestBehaveModule.h"
#include "TestBehaveSupport.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF
{

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Every value below the count has a name that reads back to the value, in upper case as well */
template< typename T >
static void
CheckEnumNames( const T count )
{GUCEF_TRACE;

    for ( int i=0; i<(int) count; ++i )
    {
        const CORE::CString name = BEHAVETREE::CBehaveEnumNames::ToString( (T) i );
        ASSERT_TRUE( !name.IsNULLOrEmpty() );
        T value = (T) 0;
        ASSERT_TRUE( BEHAVETREE::CBehaveEnumNames::FromString( name, value ) );
        ASSERT_TRUE( (int) value == i );
        ASSERT_TRUE( BEHAVETREE::CBehaveEnumNames::FromString( name.Uppercase(), value ) );
        ASSERT_TRUE( (int) value == i );
    }
    ASSERT_TRUE( BEHAVETREE::CBehaveEnumNames::ToString( count ).IsNULLOrEmpty() );
}

/*-------------------------------------------------------------------------*/

void
PerformBehaveModuleTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefBEHAVETREE.Module" );

    GUCEF_TESTFW_TESTCASE( "Module: the exported load and unload entry points work from another module" )
    try
    {
        // the shared library initialisation of the platform calls Load when it supports that, the test does not depend on it
        ASSERT_TRUE( BEHAVETREE::CModule::Load() );
        ASSERT_TRUE( BEHAVETREE::BehaveModuleLoadProbe() );
        ASSERT_TRUE( BEHAVETREE::CModule::Unload() );
        ASSERT_FALSE( BEHAVETREE::BehaveModuleLoadProbe() );
        ASSERT_TRUE( BEHAVETREE::CModule::Load() );
        ASSERT_TRUE( BEHAVETREE::BehaveModuleLoadProbe() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Enum names: every value has a name that reads back, case does not matter" )
    try
    {
        CheckEnumNames< BEHAVETREE::TBlackboardKeyType >( BEHAVETREE::BLACKBOARDKEYTYPE_COUNT );
        CheckEnumNames< BEHAVETREE::TBehaviorTreeNodeType >( BEHAVETREE::BTNODETYPE_COUNT );
        CheckEnumNames< BEHAVETREE::TBehaviorTreeDecoratorType >( BEHAVETREE::BTDECORATORTYPE_COUNT );
        CheckEnumNames< BEHAVETREE::TBehaviorTreeFlowAbortMode >( BEHAVETREE::BTFLOWABORT_COUNT );
        CheckEnumNames< BEHAVETREE::TBehaviorTreeDecoratorLogic >( BEHAVETREE::BTDECORATORLOGIC_COUNT );
        CheckEnumNames< BEHAVETREE::TBehaviorTreeParallelFinishMode >( BEHAVETREE::BTPARALLELFINISH_COUNT );
        CheckEnumNames< BEHAVETREE::TBehaviorTreeObserverNotify >( BEHAVETREE::BTOBSERVERNOTIFY_COUNT );
        CheckEnumNames< BEHAVETREE::TBlackboardOperation >( BEHAVETREE::BLACKBOARDOPERATION_COUNT );
        CheckEnumNames< BEHAVETREE::TEnvQueryGeneratorType >( BEHAVETREE::ENVQUERYGENERATOR_COUNT );
        CheckEnumNames< BEHAVETREE::TEnvQueryTestType >( BEHAVETREE::ENVQUERYTEST_COUNT );
        CheckEnumNames< BEHAVETREE::TEnvQueryTestPurpose >( BEHAVETREE::ENVQUERYPURPOSE_COUNT );
        CheckEnumNames< BEHAVETREE::TEnvQueryFilterType >( BEHAVETREE::ENVQUERYFILTER_COUNT );
        CheckEnumNames< BEHAVETREE::TEnvQueryScoringEquation >( BEHAVETREE::ENVQUERYSCORING_COUNT );
        CheckEnumNames< BEHAVETREE::TEnvQueryRunMode >( BEHAVETREE::ENVQUERYRUN_COUNT );
        CheckEnumNames< BEHAVETREE::TEnvQueryContextType >( BEHAVETREE::ENVQUERYCONTEXT_COUNT );
        CheckEnumNames< BEHAVETREE::TEnvQueryDistanceMode >( BEHAVETREE::ENVQUERYDISTANCE_COUNT );
        CheckEnumNames< BEHAVETREE::TEnvQueryClampType >( BEHAVETREE::ENVQUERYCLAMP_COUNT );
        CheckEnumNames< BEHAVETREE::TEnvQueryPathMode >( BEHAVETREE::ENVQUERYPATH_COUNT );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Enum names: a text that is no name is refused and leaves the value as it was" )
    try
    {
        BEHAVETREE::TBlackboardKeyType keyType = BEHAVETREE::BLACKBOARDKEYTYPE_FLOAT;
        ASSERT_FALSE( BEHAVETREE::CBehaveEnumNames::FromString( "nothing", keyType ) );
        ASSERT_TRUE( BEHAVETREE::BLACKBOARDKEYTYPE_FLOAT == keyType );
        ASSERT_TRUE( BEHAVETREE::CBehaveEnumNames::ToString( keyType ) == "float" );
        ASSERT_TRUE( BEHAVETREE::CBehaveEnumNames::FromString( "ROTATOR", keyType ) );
        ASSERT_TRUE( BEHAVETREE::BLACKBOARDKEYTYPE_ROTATOR == keyType );
        ASSERT_TRUE( BEHAVETREE::CBehaveEnumNames::ToString( BEHAVETREE::BTNODETYPE_SIMPLE_PARALLEL ) == "simpleParallel" );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

} /* namespace GUCEF */

/*-------------------------------------------------------------------------*/


void
PerformBehaveModuleTests( void )
{
    GUCEF::PerformBehaveModuleTests();
}
