/*
 *  assetpluginUNREAL_TestApp: Tests of the BSP model reader and converter (placeholders of the sub work packages WS22b and WS22b2)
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
#include "assetpluginUNREAL_CUnrealModel.h"
#include "assetpluginUNREAL_CUnrealModelReader.h"
#include "assetpluginUNREAL_CUnrealModelConverter.h"

#include "TestUnrealModel.h"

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

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformUnrealModelTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetpluginUNREAL.Model" );

    GUCEF_TESTFW_TESTCASE( "Model (WS22b): the model reader of the scaffolding fails with 'not implemented yet' and leaves the model empty" )
    try
    {
        CUnrealPackage package;
        CUnrealModelReader reader;
        CUnrealModel model;
        ASSERT_TRUE( model.IsEmpty() );
        ASSERT_TRUE( 0 == model.GetTriangleCount() );
        ASSERT_FALSE( reader.Read( package, 0, model ) );
        ASSERT_TRUE( reader.GetError().HasSubstr( "not implemented yet" ) >= 0 );
        ASSERT_TRUE( model.IsEmpty() && model.components.empty() );
        CUnrealModel::SComponent component;
        ASSERT_FALSE( reader.ReadComponent( package, 0, component ) );
        ASSERT_TRUE( reader.GetError().HasSubstr( "not implemented yet" ) >= 0 );
        ASSERT_TRUE( -1 == CUnrealModelReader::FindLevelModel( package, 0 ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Model (WS22b2): the model converter of the scaffolding reports the model as skipped and adds nothing to the scene" )
    try
    {
        CUnrealObjectPathResolver resolver;
        CAssetScene scene;
        CConversionReport report;
        report.SelectAsset( "Content/Maps/Level.umap" );
        CUnrealSceneAssetCache cache( resolver, GUCEF_NULL, CORE::CString::Empty, scene, report );
        CUnrealModel model;
        model.name = "Level";
        const size_t nodeCount = scene.nodes.size();
        ASSERT_FALSE( CUnrealModelConverter::AddToScene( model, 0, cache, scene, report ) );
        ASSERT_TRUE( nodeCount == scene.nodes.size() && scene.meshes.empty() );
        ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_SKIPPED, "BSP brush geometry: the conversion is not implemented yet" ) );
        ASSERT_TRUE( 0 == CountReportItems( report, REPORTITEM_ERROR, "" ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
