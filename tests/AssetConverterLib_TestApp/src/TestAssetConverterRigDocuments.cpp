/*
 *  AssetConverterLib_TestApp: Tests of the rig documents of the intermediate model (placeholders of the sub work packages WS17g and WS17n1)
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

#include "AssetConverterLib_CAssetScene.h"
#include "AssetConverterLib_CAssetRigDocument.h"
#include "AssetConverterLib_CAssetRigDocumentExporter.h"
#include "AssetConverterLib_CAssetSyncMarker.h"
#include "AssetConverterLib_CConversionReport.h"

#include "TestAssetConverterRigDocuments.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETCONVERTER;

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
PerformAssetConverterRigDocumentTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "AssetConverterLib.RigDocuments" );

    GUCEF_TESTFW_TESTCASE( "RigDocuments (WS17g): a rig document starts empty, the three kinds are known and a scene starts without rig documents" )
    try
    {
        CAssetRigDocument document;
        ASSERT_TRUE( document.kind.IsNULLOrEmpty() && document.name.IsNULLOrEmpty() && document.references.empty() );
        ASSERT_TRUE( CAssetRigDocument::IsKnownKind( "ikrig" ) && CAssetRigDocument::IsKnownKind( "retargeter" ) && CAssetRigDocument::IsKnownKind( "rigprogram" ) );
        ASSERT_FALSE( CAssetRigDocument::IsKnownKind( "animgraph" ) );
        CAssetScene scene;
        ASSERT_TRUE( scene.rigDocuments.empty() );
        ASSERT_FALSE( CAssetRigDocumentExporter::AppliesTo( scene ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RigDocuments (WS17g): the rig document exporter of the scaffolding reports the documents as skipped and writes nothing" )
    try
    {
        CAssetScene scene;
        CAssetRigDocument document;
        document.kind = CAssetRigDocument::KindRetargeter;
        document.name = "RTG_Test";
        scene.rigDocuments.push_back( document );
        ASSERT_TRUE( CAssetRigDocumentExporter::AppliesTo( scene ) );
        CConversionReport report;
        report.SelectAsset( "Content/RTG_Test.uasset" );
        ASSERT_FALSE( CAssetRigDocumentExporter::Export( scene, "vfs/intermediate", "Content/RTG_Test.uasset", report ) );
        const CConversionReport::TEntryVector& entries = report.GetEntries();
        UInt32 skipped = 0;
        for ( size_t e=0; e<entries.size(); ++e )
            for ( size_t i=0; i<entries[ e ].items.size(); ++i )
                if ( REPORTITEM_SKIPPED == entries[ e ].items[ i ].kind && entries[ e ].items[ i ].message.HasSubstr( "not implemented yet" ) >= 0 )
                    ++skipped;
        ASSERT_TRUE( 1 == skipped );
        CAssetScene empty;
        ASSERT_TRUE( CAssetRigDocumentExporter::Export( empty, "vfs/intermediate", "Content/Nothing.uasset", report ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RigDocuments (WS17n1): a sync marker carries its name and time" )
    try
    {
        CAssetSyncMarker none;
        ASSERT_TRUE( none.name.IsNULLOrEmpty() && 0.0f == none.time );
        CAssetSyncMarker::TSyncMarkerVector markers;
        markers.push_back( CAssetSyncMarker( "LeftFootDown", 0.25f ) );
        ASSERT_TRUE( 1 == markers.size() && "LeftFootDown" == markers[ 0 ].name && 0.25f == markers[ 0 ].time );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
