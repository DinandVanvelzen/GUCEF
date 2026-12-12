/*
 *  assetpluginUNREAL_TestApp: Tests of the IK rig and retargeter readers and converter (placeholders of the sub work package WS17f)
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
#include "assetpluginUNREAL_CUnrealIkRigReader.h"
#include "assetpluginUNREAL_CUnrealRetargeterReader.h"
#include "assetpluginUNREAL_CUnrealRigConverter.h"

#include "TestUnrealRigs.h"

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

/** The items of the report of the given kind whose message holds the text; an empty text matches every item */
static UInt32
CountReportItems( const CConversionReport& report, TReportItemKind kind, const CORE::CString& text )
{GUCEF_TRACE;

    UInt32 count = 0;
    const CConversionReport::TEntryVector& entries = report.GetEntries();
    for ( size_t e=0; e<entries.size(); ++e )
        for ( size_t i=0; i<entries[ e ].items.size(); ++i )
            if ( entries[ e ].items[ i ].kind == kind && ( text.IsNULLOrEmpty() || entries[ e ].items[ i ].message.HasSubstr( text ) >= 0 ) )
                ++count;
    return count;
}

/*-------------------------------------------------------------------------*/

void
PerformUnrealRigTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetpluginUNREAL.Rigs" );

    GUCEF_TESTFW_TESTCASE( "Rigs (WS17f): the IK rig reader of the scaffolding fails with 'not implemented yet' and leaves the document empty" )
    try
    {
        CUnrealPackage package;
        CUnrealIkRigReader reader;
        CAssetRigDocument document;
        ASSERT_FALSE( reader.Read( package, 0, document ) );
        ASSERT_TRUE( reader.GetError().HasSubstr( "not implemented yet" ) >= 0 );
        ASSERT_TRUE( reader.GetNotes().empty() && document.kind.IsNULLOrEmpty() && document.name.IsNULLOrEmpty() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Rigs (WS17f): the retargeter reader of the scaffolding fails with 'not implemented yet' and leaves the document empty" )
    try
    {
        CUnrealPackage package;
        CUnrealRetargeterReader reader;
        CAssetRigDocument document;
        ASSERT_FALSE( reader.Read( package, 0, document ) );
        ASSERT_TRUE( reader.GetError().HasSubstr( "not implemented yet" ) >= 0 );
        ASSERT_TRUE( reader.GetNotes().empty() && document.kind.IsNULLOrEmpty() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Rigs (WS17f): the rig converter of the scaffolding reports a document as skipped and adds nothing to the scene" )
    try
    {
        CUnrealObjectPathResolver resolver;
        CAssetRigDocument document;
        document.kind = CAssetRigDocument::KindIkRig;
        document.name = "IK_Test";
        CAssetScene scene;
        CConversionReport report;
        report.SelectAsset( "Content/IK_Test.uasset" );
        ASSERT_FALSE( CUnrealRigConverter::AddToScene( document, resolver, scene, report ) );
        ASSERT_TRUE( scene.rigDocuments.empty() );
        ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_SKIPPED, "Class ikrig: the conversion of this asset kind is not implemented yet" ) );
        ASSERT_TRUE( 0 == CountReportItems( report, REPORTITEM_ERROR, "" ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
