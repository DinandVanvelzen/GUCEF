/*
 *  gucefPUBSUB_TestApp: GUCEF test application for the PUBSUB module
 *
 *  Copyright (C) 1998 - 2020.  Dinand Vanvelzen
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

#ifndef GUCEF_PUBSUB_H
#include "gucefPUBSUB.h"
#define GUCEF_PUBSUB_H
#endif /* GUCEF_PUBSUB_H ? */

#ifndef GUCEF_CORE_CPLUGINCONTROL_H
#include "CPluginControl.h"
#define GUCEF_CORE_CPLUGINCONTROL_H
#endif /* GUCEF_CORE_CPLUGINCONTROL_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef PUBSUBPLUGIN_AWSSQS_CAWSSQSPUBSUBCLIENTTOPICCONFIG_H
#include "pubsubpluginAWSSQS_CAwsSqsPubSubClientTopicConfig.h"
#define PUBSUBPLUGIN_AWSSQS_CAWSSQSPUBSUBCLIENTTOPICCONFIG_H
#endif /* PUBSUBPLUGIN_AWSSQS_CAWSSQSPUBSUBCLIENTTOPICCONFIG_H ? */

#include "TestPubSubPlugin_AWSSQS.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformPubSubPlugin_AWSSQSTests( void )
{GUCEF_TRACE;

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "COMMENCING pubsubpluginAWSSQS backend TESTS" );

    GUCEF_TESTFW_SUITE_SCOPE( "pubsubpluginAWSSQS" );

    // The topic config has no use for the AWS SDK: it is compiled into this application and tested without the plugin
    GUCEF_TESTFW_TESTCASE( "A copy and an assignment of a topic config keep every setting of the backend" )
        try
        {
            typedef PUBSUBPLUGIN::AWSSQS::CAwsSqsPubSubClientTopicConfig TConfig;

            TConfig source;
            source.topicName = "topicA";
            source.topicNameIsQueueName = !source.topicNameIsQueueName;
            source.tryToUseSendMessageBatch = !source.tryToUseSendMessageBatch;
            source.addPrefixWhenSendingKvPairs = !source.addPrefixWhenSendingKvPairs;
            source.kvPairPrefixToAddOnSend = "kv.";
            source.addPrefixWhenSendingMetaDataKvPairs = !source.addPrefixWhenSendingMetaDataKvPairs;
            source.metaDatakvPairPrefixToAddOnSend = "meta.";

            TConfig assigned;
            assigned = source;
            const TConfig copied( source );
            const TConfig* configs[] = { &assigned, &copied };
            for ( int i=0; i<2; ++i )
            {
                ASSERT_TRUE( source.topicName == configs[ i ]->topicName );
                ASSERT_TRUE( source.topicNameIsQueueName == configs[ i ]->topicNameIsQueueName );
                ASSERT_TRUE( source.tryToUseSendMessageBatch == configs[ i ]->tryToUseSendMessageBatch );
                ASSERT_TRUE( source.addPrefixWhenSendingKvPairs == configs[ i ]->addPrefixWhenSendingKvPairs );
                ASSERT_TRUE( source.kvPairPrefixToAddOnSend == configs[ i ]->kvPairPrefixToAddOnSend );
                ASSERT_TRUE( source.addPrefixWhenSendingMetaDataKvPairs == configs[ i ]->addPrefixWhenSendingMetaDataKvPairs );
                ASSERT_TRUE( source.metaDatakvPairPrefixToAddOnSend == configs[ i ]->metaDatakvPairPrefixToAddOnSend );
            }
        }
        catch ( ... ) { ERRORHERE; }
    GUCEF_TESTFW_TESTCASE_END

    CORE::CPluginControl& pluginControl = CORE::CCoreGlobal::Instance()->GetPluginControl();

    #ifdef GUCEF_DEBUG_MODE
    CORE::CString firstPluginPath  = "$MODULEDIR$/pubsubpluginAWSSQS_d";
    CORE::CString secondPluginPath = "$MODULEDIR$/pubsubpluginAWSSQS";
    #else
    CORE::CString firstPluginPath  = "$MODULEDIR$/pubsubpluginAWSSQS";
    CORE::CString secondPluginPath = "$MODULEDIR$/pubsubpluginAWSSQS_d";
    #endif

    bool pluginLoaded = pluginControl.AddPluginFromDir( firstPluginPath, "pubsubpluginAWSSQS_tests", true );
    if ( !pluginLoaded )
        pluginLoaded = pluginControl.AddPluginFromDir( secondPluginPath, "pubsubpluginAWSSQS_tests", true );

    if ( !pluginLoaded )
    {
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "pubsubpluginAWSSQS binary not available, skipping backend tests" );
        return;
    }

    // Test 1: Verify the plugin registers its client type in the PubSub factory
    GUCEF_TESTFW_TESTCASE( "Test 1: Plugin registers \"AwsSqs\" client type in PubSubClientFactory" )
        try
        {
            PUBSUB::CPubSubClientFactory& factory = PUBSUB::CPubSubGlobal::Instance()->GetPubSubClientFactory();
            ASSERT_TRUE( factory.IsConstructible( "AwsSqs" ) );
        }
        catch ( ... ) { ERRORHERE; }
    GUCEF_TESTFW_TESTCASE_END

    pluginControl.UnloadPluginGroup( "pubsubpluginAWSSQS_tests" );

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "ALL pubsubpluginAWSSQS backend TESTS COMPLETED" );
}

/*-------------------------------------------------------------------------*/
