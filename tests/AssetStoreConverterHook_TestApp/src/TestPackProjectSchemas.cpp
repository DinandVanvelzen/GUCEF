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

#ifndef ASSETCONVERTERLIB_CPACKPROJECTLICENCE_H
#include "AssetConverterLib_CPackProjectLicence.h"
#define ASSETCONVERTERLIB_CPACKPROJECTLICENCE_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTLICENCE_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETLICENCE_H
#include "gucefASSETSTORE_CAssetLicence.h"
#define GUCEF_ASSETSTORE_CASSETLICENCE_H
#endif /* GUCEF_ASSETSTORE_CASSETLICENCE_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPUBLISHLAYOUT_H
#include "AssetConverterLib_CPackPublishLayout.h"
#define ASSETCONVERTERLIB_CPACKPUBLISHLAYOUT_H
#endif /* ASSETCONVERTERLIB_CPACKPUBLISHLAYOUT_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPUBLISHTRANSFER_H
#include "AssetConverterLib_CPackPublishTransfer.h"
#define ASSETCONVERTERLIB_CPACKPUBLISHTRANSFER_H
#endif /* ASSETCONVERTERLIB_CPACKPUBLISHTRANSFER_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETPACKPROJECTOPERATIONS_H
#include "gucefASSETSTORE_CAssetPackProjectOperations.h"
#define GUCEF_ASSETSTORE_CASSETPACKPROJECTOPERATIONS_H
#endif /* GUCEF_ASSETSTORE_CASSETPACKPROJECTOPERATIONS_H ? */

#ifndef GUCEF_ASSETSTORE_CPACKSTORAGELAYOUT_H
#include "gucefASSETSTORE_CPackStorageLayout.h"
#define GUCEF_ASSETSTORE_CPACKSTORAGELAYOUT_H
#endif /* GUCEF_ASSETSTORE_CPACKSTORAGELAYOUT_H ? */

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

    GUCEF_TESTFW_TESTCASE( "The areas of a storage location that a publication writes are those of the store" )
    try
    {
        ASSERT_TRUE( ASSETCONVERTER::CPackPublishLayout::ProjectsArea == ASSETSTORE::CPackStorageLayout::ProjectsArea );
        ASSERT_TRUE( ASSETCONVERTER::CPackPublishLayout::GenerationsArea == ASSETSTORE::CPackStorageLayout::GenerationsArea );
        ASSERT_TRUE( ASSETCONVERTER::CPackPublishLayout::StagingArea == ASSETSTORE::CPackStorageLayout::StagingArea );
        ASSERT_TRUE( ASSETCONVERTER::CPackPublishLayout::LicenceFileName == ASSETSTORE::CPackStorageLayout::ProjectLicenceFileName );
        ASSERT_TRUE( ASSETCONVERTER::CPackPublishTransfer::Operation == ASSETSTORE::CAssetPackProjectOperations::Receive );

        // the restrictions that a project can state are flags of the store
        const CORE::CString* const flags[] = { &ASSETSTORE::CAssetLicence::NoMachineLearning, &ASSETSTORE::CAssetLicence::AttributionRequired, &ASSETSTORE::CAssetLicence::NoCommercialUse,
                                               &ASSETSTORE::CAssetLicence::NoRedistribution, &ASSETSTORE::CAssetLicence::EditorialOnly };
        CORE::CString::StringSet known;
        ASSETCONVERTER::CPackProjectLicence::GetKnownRestrictions( known );
        ASSERT_TRUE( sizeof( flags ) / sizeof( flags[ 0 ] ) == known.size() );
        for ( size_t f=0; f<sizeof( flags ) / sizeof( flags[ 0 ] ); ++f )
            ASSERT_TRUE( known.end() != known.find( *flags[ f ] ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
