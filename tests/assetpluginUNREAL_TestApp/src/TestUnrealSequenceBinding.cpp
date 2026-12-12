/*
 *  assetpluginUNREAL_TestApp: Tests of the level sequence binder (placeholder of the sub work package WS22i)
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

#include "AssetConverterLib.h"
#include "assetpluginUNREAL_CUnrealPackage.h"
#include "assetpluginUNREAL_CUnrealObjectPathResolver.h"
#include "assetpluginUNREAL_CUnrealLevelSequenceBinder.h"

#include "TestUnrealSequenceBinding.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETCONVERTER;
using namespace GUCEF::ASSETPLUGIN::UNREAL;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformUnrealSequenceBindingTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetpluginUNREAL.SequenceBinding" );

    GUCEF_TESTFW_TESTCASE( "SequenceBinding (WS22i): the level sequence binder of the scaffolding binds nothing" )
    try
    {
        CUnrealLevelSequenceBinder binder;
        binder.AddWorld( "/Game/Maps/Main" );
        binder.AddActor( "/Game/Maps/Main", "Cam_1", 3 );
        binder.AddComponent( 3, "CameraComponent", 4 );
        CIUnrealSequenceBinder& iface = binder;
        GUCEF::vector< UInt32 > nodes;
        ASSERT_FALSE( iface.BindActor( "/Game/Maps/Main.Main:PersistentLevel.Cam_1", nodes ) );
        ASSERT_TRUE( nodes.empty() );
        UInt32 node = 99;
        ASSERT_FALSE( iface.BindComponent( 3, "CameraComponent", node ) );
        ASSERT_TRUE( 99 == node );
        CORE::CDataNode actorProperties( "properties", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( 0 == binder.ReadBindingOverrides( actorProperties ) );
        CAssetSequence sequence;
        ASSERT_FALSE( CUnrealLevelSequenceBinder::ReadPlaybackSettings( actorProperties, sequence ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
