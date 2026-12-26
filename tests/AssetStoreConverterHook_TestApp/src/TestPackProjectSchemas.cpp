/*
 *  AssetStoreConverterHook_TestApp: Tests of the operations on pack projects are the same in the store and in the converter library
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

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef ASSETCONVERTERLIB_H
#include "AssetConverterLib.h"
#define ASSETCONVERTERLIB_H
#endif /* ASSETCONVERTERLIB_H ? */

#ifndef GUCEF_ASSETSTORE_H
#include "gucefASSETSTORE.h"
#define GUCEF_ASSETSTORE_H
#endif /* GUCEF_ASSETSTORE_H ? */

#include "TestPackProjectSchemas.h"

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

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformPackProjectSchemaTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "AssetStoreConverterHook.PackProjectSchemas" );

    GUCEF_TESTFW_TESTCASE( "The names, the kinds and the schemas of the operations on pack projects are equal in both libraries" )
    try
    {
        CORE::CString::StringVector converterNames;
        CORE::CString::StringVector storeNames;
        ASSETCONVERTER::CPackProjectOperations::GetNames( converterNames );
        ASSETSTORE::CAssetPackProjectOperations::GetNames( storeNames );
        ASSERT_TRUE( !converterNames.empty() && converterNames == storeNames );
        for ( size_t i=0; i<converterNames.size(); ++i )
        {
            const CORE::CString& name = converterNames[ i ];
            ASSERT_TRUE( ASSETCONVERTER::CPackProjectOperations::IsWrite( name ) == ASSETSTORE::CAssetPackProjectOperations::IsWrite( name ) );
            ASSERT_TRUE( ASSETCONVERTER::CPackProjectOperations::IsJob( name ) == ASSETSTORE::CAssetPackProjectOperations::IsJob( name ) );
            CORE::CDataNode converterSchema;
            CORE::CDataNode storeSchema;
            ASSERT_TRUE( ASSETCONVERTER::CPackProjectOperationSchemas::BuildInputSchema( name, converterSchema ) && ASSETSTORE::CAssetPackProjectToolSchemas::BuildInputSchema( name, storeSchema ) );
            ASSERT_TRUE( ASSETCONVERTER::CCanonicalJson::ToJson( converterSchema ) == ASSETCONVERTER::CCanonicalJson::ToJson( storeSchema ) );
            CORE::CDataNode converterResult;
            CORE::CDataNode storeResult;
            ASSERT_TRUE( ASSETCONVERTER::CPackProjectOperationSchemas::BuildOutputSchema( name, converterResult ) && ASSETSTORE::CAssetPackProjectToolSchemas::BuildOutputSchema( name, storeResult ) );
            ASSERT_TRUE( ASSETCONVERTER::CCanonicalJson::ToJson( converterResult ) == ASSETCONVERTER::CCanonicalJson::ToJson( storeResult ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
