/*
 *  assetpluginUNREAL_TestApp: Tests of the Control Rig reader, compiler and converter (placeholders of the sub work packages WS17a and WS17j)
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
#include "assetpluginUNREAL_CUnrealRigVMModel.h"
#include "assetpluginUNREAL_CUnrealRigVMLinkReader.h"
#include "assetpluginUNREAL_CUnrealRigVMModelReader.h"
#include "assetpluginUNREAL_CUnrealRigProgramCompiler.h"
#include "assetpluginUNREAL_CUnrealControlRigConverter.h"

#include "TestUnrealControlRig.h"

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
PerformUnrealControlRigTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetpluginUNREAL.ControlRig" );

    GUCEF_TESTFW_TESTCASE( "ControlRig (WS17a): the RigVMLink reader of the scaffolding reads nothing and leaves the pin paths empty" )
    try
    {
        CUnrealPackage package;
        CORE::CString source = "Node.Pin";
        CORE::CString target = "Other.Pin";
        ASSERT_FALSE( CUnrealRigVMLinkReader::Read( package, 0, source, target ) );
        ASSERT_TRUE( source.IsNULLOrEmpty() && target.IsNULLOrEmpty() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ControlRig (WS17j): the RigVM model reader of the scaffolding fails with 'not implemented yet' and leaves the model empty" )
    try
    {
        CUnrealPackage package;
        CUnrealRigVMModelReader reader;
        CUnrealRigVMModel model;
        ASSERT_FALSE( reader.Read( package, 0, model ) );
        ASSERT_TRUE( reader.GetError().HasSubstr( "not implemented yet" ) >= 0 );
        ASSERT_TRUE( model.graphs.empty() && model.nodes.empty() && model.links.empty() && model.variables.empty() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ControlRig (WS17j): the rig program compiler of the scaffolding fails with 'not implemented yet' and writes no program" )
    try
    {
        CUnrealRigVMModel model;
        CAssetRigDocument program;
        CORE::CString::StringVector unsupported;
        unsupported.push_back( "Unit" );
        CORE::CString error;
        ASSERT_FALSE( CUnrealRigProgramCompiler::Compile( model, program, unsupported, error ) );
        ASSERT_TRUE( error.HasSubstr( "not implemented yet" ) >= 0 );
        ASSERT_TRUE( unsupported.empty() && program.kind.IsNULLOrEmpty() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ControlRig (WS17j): the Control Rig converter of the scaffolding reports the rig as skipped and adds nothing to the scene" )
    try
    {
        CUnrealPackage package;
        CUnrealObjectPathResolver resolver;
        CUnrealRigVMModel model;
        model.name = "CR_Test";
        CAssetScene scene;
        CConversionReport report;
        report.SelectAsset( "Content/CR_Test.uasset" );
        ASSERT_FALSE( CUnrealControlRigConverter::AddToScene( package, model, resolver, scene, report ) );
        ASSERT_TRUE( scene.rigDocuments.empty() );
        ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_SKIPPED, "Class ControlRigBlueprint: the conversion of this asset kind is not implemented yet" ) );
        ASSERT_TRUE( 0 == CountReportItems( report, REPORTITEM_ERROR, "" ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
