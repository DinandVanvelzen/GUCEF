/*
 *  assetcookerOGRE_TestApp: Tests of the cook of instance batches into plain DotScene nodes (placeholder of the sub work package WS22f)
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
#include "AssetConverterLib_CAssetScene.h"
#include "AssetConverterLib_CConversionReport.h"
#include "assetcookerOGRE_CInstanceExpansionCook.h"

#include "TestCookExpansion.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETCONVERTER;
using namespace GUCEF::ASSETCOOKER::OGRE;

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
PerformCookExpansionTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetcookerOGRE.Expansion" );

    GUCEF_TESTFW_TESTCASE( "Expansion (WS22f): the instance expansion cook has the default settings and its Cook() of the scaffolding fails" )
    try
    {
        CAssetScene scene;
        CConversionReport report;
        COutputNames names( "res", CORE::CString::Empty, "Content/Test.uasset", GUCEF_NULL );
        CInstanceExpansionCook cook( scene, names, "res", report );
        const CInstanceExpansionCook::SSettings& settings = cook.GetSettings();
        ASSERT_TRUE( CInstanceExpansionCook::OUTPUT_BATCHES == settings.output );
        ASSERT_TRUE( CInstanceExpansionCook::METHOD_ENTITIES == settings.method );
        ASSERT_TRUE( 64.0f == settings.cellSize );
        ASSERT_TRUE( 16384 == settings.chunkInstances && 512 == settings.managerBatchSize );
        ASSERT_TRUE( settings.technique == "HWInstancingBasic" );
        ASSERT_TRUE( cook.IsBatchFileWanted() );
        ASSERT_FALSE( cook.IsExpansionWanted() );
        ASSERT_TRUE( cook.GetFiles().empty() && cook.GetManifestFile().IsNULLOrEmpty() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
