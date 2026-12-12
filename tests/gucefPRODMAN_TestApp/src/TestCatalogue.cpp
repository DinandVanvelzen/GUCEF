/*
 *  gucefPRODMAN_TestApp: Application for testing gucefPRODMAN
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_PATCHER_CVFSDOCUMENTFILE_H
#include "gucefPATCHER_CVfsDocumentFile.h"
#define GUCEF_PATCHER_CVFSDOCUMENTFILE_H
#endif /* GUCEF_PATCHER_CVFSDOCUMENTFILE_H ? */

#ifndef GUCEF_PRODMAN_CPRODUCTCATALOGUE_H
#include "gucefPRODMAN_CProductCatalogue.h"
#define GUCEF_PRODMAN_CPRODUCTCATALOGUE_H
#endif /* GUCEF_PRODMAN_CPRODUCTCATALOGUE_H ? */

#ifndef GUCEF_PRODMAN_CPRODUCTDOCUMENTRULES_H
#include "gucefPRODMAN_CProductDocumentRules.h"
#define GUCEF_PRODMAN_CPRODUCTDOCUMENTRULES_H
#endif /* GUCEF_PRODMAN_CPRODUCTDOCUMENTRULES_H ? */

#ifndef GUCEF_PRODMAN_TESTAPP_TESTUPDATETARGETFIXTURE_H
#include "TestUpdateTargetFixture.h"
#define GUCEF_PRODMAN_TESTAPP_TESTUPDATETARGETFIXTURE_H
#endif /* GUCEF_PRODMAN_TESTAPP_TESTUPDATETARGETFIXTURE_H ? */

#include "TestCatalogue.h"

/* near and far are macros of the Windows headers, undefine them so they can be used as identifiers */
#ifdef near
#undef near
#endif
#ifdef far
#undef far
#endif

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
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::PRODMAN;

namespace {

CORE::CString::StringVector
Ids( const char* a = GUCEF_NULL, const char* b = GUCEF_NULL, const char* c = GUCEF_NULL, const char* d = GUCEF_NULL, const char* e = GUCEF_NULL )
{
    CORE::CString::StringVector ids;
    const char* all[] = { a, b, c, d, e };
    for ( size_t i=0; i<5; ++i )
        if ( GUCEF_NULL != all[ i ] )
            ids.push_back( all[ i ] );
    return ids;
}

/*-------------------------------------------------------------------------*/

CProductDefinition
Plain( const char* id, const char* parent = GUCEF_NULL )
{
    CProductDefinition product;
    product.SetId( id );
    product.SetName( CORE::CString( "Product " ) + id );
    if ( GUCEF_NULL != parent )
    {
        product.SetType( CProductDefinition::PRODUCTTYPE_EXPANSION );
        product.SetParent( parent );
    }
    product.AddChannel( CProductCatalogueChannel( "live", "Live", true ) );
    return product;
}

/*-------------------------------------------------------------------------*/

CProductCatalogue
Wrap( const CProductDefinition& a, const CProductDefinition& b = CProductDefinition(), const CProductDefinition& c = CProductDefinition() )
{
    CProductCatalogue catalogue;
    catalogue.SetSequence( 3 );
    catalogue.SetCreatedUtc( 1764000000000ULL );
    catalogue.AddProduct( a );
    if ( !b.GetId().IsNULLOrEmpty() )
        catalogue.AddProduct( b );
    if ( !c.GetId().IsNULLOrEmpty() )
        catalogue.AddProduct( c );
    return catalogue;
}

/** A product that uses every field of the catalogue */
CProductDefinition
FullProduct( void )
{
    CProductDefinition product = Plain( "mygame" );
    product.SetDescription( "A game with a long description\nover two lines" );
    product.SetInfoUrl( "https://example.org/mygame" );
    CProductCatalogueChannel beta( "beta", "Beta", false );
    beta.SetPointerPath( "mygame/channels/beta.json" );
    product.AddChannel( beta );
    CProductCatalogueComponent base;
    base.SetName( "base" );
    base.SetOwnership( "store" );
    base.SetDescription( "The game" );
    product.AddComponent( base );
    CProductCatalogueComponent art;
    art.SetName( "art" );
    art.SetOwnership( "launcher" );
    art.SetOptional( true );
    product.AddComponent( art );

    CLaunchDescriptor launch;
    launch.executable = "bin/game";
    launch.arguments.push_back( "--fullscreen" );
    launch.environment[ "MODE" ] = "prod";
    CLaunchDescriptor::SOverride windows;
    windows.executable = "bin/game.exe";
    launch.platforms[ "windows" ] = windows;
    CLaunchDescriptor::SOverride linuxArm;
    linuxArm.hasArguments = true;
    linuxArm.arguments.push_back( "--arm" );
    launch.platforms[ "linux-arm64" ] = linuxArm;
    product.SetLaunch( launch );

    CProductStoreEntry store;
    store.SetStoreId( "somestore" );
    store.SetApplicationId( "12345" );
    store.SetPageUrl( "https://shop.example/12345" );
    product.AddStore( store );
    CProductStoreEntry direct;
    direct.SetStoreId( "direct" );
    direct.SetPageUrl( "https://example.org/buy" );
    product.AddStore( direct );

    CProductContentRef content;
    content.SetPackProduct( "mygame-content" );
    content.SetArtMount( "art/launcher" );
    product.SetContent( content );

    CProductRequirements requirements;
    requirements.SetPlatforms( Ids( "windows", "linux-arm64", "macos" ) );
    requirements.SetMinimumLauncherVersion( "1.2" );
    requirements.SetMinimumServiceVersion( "1.0.3" );
    product.SetRequires( requirements );

    CProductEntitlementHint hint;
    hint.SetKey( "mygame-key" );
    hint.SetRequired( true );
    hint.SetPurchasable( true );
    product.SetEntitlement( hint );

    CProductRepositoryRef far;
    far.SetId( "far" );
    far.SetSource( "repos/far/mygame" );
    far.SetUri( "https://far.example/releases" );
    far.SetPriority( 5 );
    product.AddRepository( far );
    CProductRepositoryRef near;
    near.SetId( "near" );
    near.SetSource( "repos/near/mygame" );
    near.SetPriority( 1 );
    product.AddRepository( near );
    return product;
}

/*-------------------------------------------------------------------------*/

bool
HasProblemWith( const CProductCatalogue& catalogue, const char* text )
{
    CORE::CString::StringVector problems;
    catalogue.Validate( problems );
    for ( size_t i=0; i<problems.size(); ++i )
        if ( problems[ i ].HasSubstr( text, true ) >= 0 )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

void
TestRoundTrip( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Test: A catalogue with every field survives the JSON form and reads back equal" )
        try
        {
            CProductCatalogue catalogue = Wrap( FullProduct(), Plain( "mygame-dlc", "mygame" ), Plain( "tool" ) );
            catalogue.SetName( "Example Publisher" );
            catalogue.SetExpiresUtc( 1864000000000ULL );
            CORE::CString reason;
            ASSERT_TRUE( catalogue.IsValid( reason ) );

            CORE::CDynamicBuffer bytes;
            ASSERT_TRUE( PATCHER::CVfsDocumentFile::ToBytes( catalogue, "json", bytes ) );
            ASSERT_TRUE( bytes.GetDataSize() > 100 );
            CProductCatalogue back;
            ASSERT_TRUE( PATCHER::CVfsDocumentFile::FromBytes( bytes, "json", back ) );
            ASSERT_TRUE( catalogue == back );
            ASSERT_TRUE( back.IsValid( reason ) );

            const CProductDefinition* game = back.FindProduct( "mygame" );
            ASSERT_TRUE( GUCEF_NULL != game );
            ASSERT_TRUE( game->GetDescription() == "A game with a long description\nover two lines" );
            ASSERT_TRUE( 2 == game->GetChannels().size() && "beta" == game->GetChannels()[ 1 ].GetName() );
            ASSERT_TRUE( game->GetChannels()[ 1 ].GetPointerPath() == "mygame/channels/beta.json" );
            ASSERT_TRUE( 2 == game->GetComponents().size() && game->GetComponents()[ 0 ].IsStoreOwned() && game->GetComponents()[ 1 ].GetOptional() );
            ASSERT_TRUE( 2 == game->GetStores().size() && "12345" == game->FindStore( "somestore" )->GetApplicationId() );
            ASSERT_TRUE( "mygame-content" == game->GetContent().GetPackProduct() && "launcher-content.json" == game->GetContent().GetPackPath() );
            ASSERT_TRUE( 3 == game->GetRequires().GetPlatforms().size() && "1.0.3" == game->GetRequires().GetMinimumServiceVersion() );
            ASSERT_TRUE( game->GetEntitlement().GetRequired() && game->GetEntitlement().GetPurchasable() && "mygame-key" == game->GetEntitlementKey() );
            ASSERT_TRUE( 2 == game->GetRepositories().size() );
            ASSERT_TRUE( 3 == back.GetProductCount() && 3 == back.GetSequence() && 1864000000000ULL == back.GetExpiresUtc() );
            ASSERT_TRUE( "Example Publisher" == back.GetName() );

            // numbers are text in the document, so no codec rounds them
            CORE::CDataNode node;
            CORE::CDataNodeSerializableSettings settings;
            ASSERT_TRUE( catalogue.Serialize( node, settings ) );
            ASSERT_TRUE( "1864000000000" == node.GetAttributeValueOrChildValueByName( "expiresUtc" ).AsString() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: Launch descriptors with entries per platform are kept and resolve for a platform" )
        try
        {
            CProductCatalogue catalogue = Wrap( FullProduct() );
            CORE::CDynamicBuffer bytes;
            ASSERT_TRUE( PATCHER::CVfsDocumentFile::ToBytes( catalogue, "json", bytes ) );
            CProductCatalogue back;
            ASSERT_TRUE( PATCHER::CVfsDocumentFile::FromBytes( bytes, "json", back ) );
            const CLaunchDescriptor& launch = back.FindProduct( "mygame" )->GetLaunch();
            ASSERT_TRUE( 2 == launch.platforms.size() );
            CLaunchDescriptor::SPlan plan;
            CORE::CString error;
            ASSERT_TRUE( launch.Resolve( "windows", "x64", plan, error ) );
            ASSERT_TRUE( "bin/game.exe" == plan.executable && 1 == plan.arguments.size() );
            ASSERT_TRUE( launch.Resolve( "linux", "arm64", plan, error ) );
            ASSERT_TRUE( "bin/game" == plan.executable && 1 == plan.arguments.size() && "--arm" == plan.arguments[ 0 ] );
            ASSERT_TRUE( "prod" == plan.environment[ "MODE" ] );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A document that is not a catalogue, or that holds a number that is not one, is refused by the reader" )
        try
        {
            CProductCatalogue catalogue = Wrap( Plain( "a" ) );
            CORE::CDataNode node;
            CORE::CDataNodeSerializableSettings settings;
            ASSERT_TRUE( catalogue.Serialize( node, settings ) );
            CProductCatalogue read;
            ASSERT_TRUE( read.Deserialize( node, settings ) );

            CORE::CDataNode wrongFormat( node );
            wrongFormat.SetAttribute( "format", "gucef-patcher-manifest-v1" );
            ASSERT_FALSE( read.Deserialize( wrongFormat, settings ) );

            CORE::CDataNode badNumber( node );
            badNumber.SetAttribute( "sequence", "12x" );
            ASSERT_FALSE( read.Deserialize( badNumber, settings ) );

            CORE::CDataNode negative( node );
            negative.SetAttribute( "createdUtc", "-5" );
            ASSERT_FALSE( read.Deserialize( negative, settings ) );

            CORE::CDataNode noSequence( node );
            noSequence.DelAttribute( "sequence" );
            ASSERT_FALSE( read.Deserialize( noSequence, settings ) );

            CORE::CDataNode badType( node );
            CORE::CDataNode* products = badType.FindChild( "products" );
            ASSERT_TRUE( GUCEF_NULL != products && products->GetNrOfDirectChildNodes() > 0 );
            (*products->Begin())->SetAttribute( "type", "dlc" );
            ASSERT_FALSE( read.Deserialize( badType, settings ) );

            // a string where the products are an array
            CORE::CDataNode scalarProducts( node );
            scalarProducts.DelChild( "products" );
            scalarProducts.SetAttribute( "products", "nothing" );
            ASSERT_FALSE( read.Deserialize( scalarProducts, settings ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestValidation( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Test: Validation refuses duplicate ids, unknown parents, cycles in the parent chain and wrong parent rules" )
        try
        {
            CORE::CString reason;
            ASSERT_TRUE( Wrap( Plain( "a" ), Plain( "b", "a" ), Plain( "c", "b" ) ).IsValid( reason ) );

            CProductCatalogue withDuplicate;
            withDuplicate.SetSequence( 1 );
            withDuplicate.SetCreatedUtc( 1764000000000ULL );
            ASSERT_TRUE( withDuplicate.AddProduct( Plain( "a" ) ) );
            ASSERT_FALSE( withDuplicate.AddProduct( Plain( "a" ) ) );     // the catalogue itself refuses a second one

            // a document that holds two (the reader keeps both) is refused by validation
            CORE::CDataNode node;
            CORE::CDataNodeSerializableSettings settings;
            ASSERT_TRUE( Wrap( Plain( "a" ), Plain( "b" ) ).Serialize( node, settings ) );
            CORE::CDataNode* products = node.FindChild( "products" );
            CORE::CDataNode::iterator second = products->Begin();
            ++second;
            (*second)->SetAttribute( "id", "a" );
            CProductCatalogue read;
            ASSERT_TRUE( read.Deserialize( node, settings ) );
            ASSERT_FALSE( read.IsValid( reason ) );
            ASSERT_TRUE( HasProblemWith( read, "used twice" ) );

            CProductCatalogue unknownParent = Wrap( Plain( "a" ), Plain( "b", "missing" ) );
            ASSERT_FALSE( unknownParent.IsValid( reason ) );
            ASSERT_TRUE( HasProblemWith( unknownParent, "\"missing\" is not in the catalogue" ) );

            CProductCatalogue cycle = Wrap( Plain( "a", "c" ), Plain( "b", "a" ), Plain( "c", "b" ) );
            ASSERT_FALSE( cycle.IsValid( reason ) );
            ASSERT_TRUE( HasProblemWith( cycle, "form a cycle" ) );
            ASSERT_TRUE( HasProblemWith( cycle, "->" ) );
            CORE::CString::StringVector problems;
            cycle.Validate( problems );
            UInt32 cycles = 0;
            for ( size_t i=0; i<problems.size(); ++i )
                if ( problems[ i ].HasSubstr( "form a cycle", true ) >= 0 )
                    ++cycles;
            ASSERT_TRUE( 1 == cycles );     // the loop is reported once, not once per member

            CProductCatalogue selfParent = Wrap( Plain( "a", "a" ) );
            ASSERT_FALSE( selfParent.IsValid( reason ) );
            ASSERT_TRUE( HasProblemWith( selfParent, "its own parent" ) );

            CProductDefinition independentWithParent = Plain( "b", "a" );
            independentWithParent.SetType( CProductDefinition::PRODUCTTYPE_INDEPENDENT );
            CProductCatalogue badIndependent = Wrap( Plain( "a" ), independentWithParent );
            ASSERT_FALSE( badIndependent.IsValid( reason ) );
            ASSERT_TRUE( HasProblemWith( badIndependent, "an independent product has no parent" ) );

            CProductDefinition childWithoutParent = Plain( "b" );
            childWithoutParent.SetType( CProductDefinition::PRODUCTTYPE_MODIFICATION );
            CProductCatalogue badChild = Wrap( Plain( "a" ), childWithoutParent );
            ASSERT_FALSE( badChild.IsValid( reason ) );
            ASSERT_TRUE( HasProblemWith( badChild, "needs a parent" ) );

            // a chain deeper than the limit
            CProductCatalogue deep;
            deep.SetSequence( 1 );
            deep.SetCreatedUtc( 1764000000000ULL );
            deep.AddProduct( Plain( "p0" ) );
            for ( UInt32 i=1; i<=CProductDocumentRules::MaxParentDepth + 2; ++i )
            {
                const CORE::CString id = "p" + CORE::ToString( i );
                const CORE::CString parent = "p" + CORE::ToString( i - 1 );
                deep.AddProduct( Plain( id.C_String(), parent.C_String() ) );
            }
            ASSERT_FALSE( deep.IsValid( reason ) );
            ASSERT_TRUE( HasProblemWith( deep, "deeper than" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: Validation refuses identifiers, channels, components, stores, links and requirements that break the rules" )
        try
        {
            CORE::CString reason;

            CProductDefinition badId = Plain( "has space" );
            ASSERT_FALSE( Wrap( badId ).IsValid( reason ) );
            ASSERT_TRUE( HasProblemWith( Wrap( badId ), "is not an identifier" ) );

            CProductDefinition noName = Plain( "a" );
            noName.SetName( "" );
            ASSERT_TRUE( HasProblemWith( Wrap( noName ), "name is empty" ) );

            CProductDefinition noChannel = Plain( "a" );
            noChannel.SetChannels( CProductDefinition::TChannelVector() );
            ASSERT_TRUE( HasProblemWith( Wrap( noChannel ), "has no channel" ) );

            CProductDefinition twoDefaults = Plain( "a" );
            twoDefaults.AddChannel( CProductCatalogueChannel( "beta", "Beta", true ) );
            ASSERT_TRUE( HasProblemWith( Wrap( twoDefaults ), "more than one channel is the default" ) );

            CProductDefinition duplicateChannel = Plain( "a" );
            duplicateChannel.AddChannel( CProductCatalogueChannel( "live", "Again", false ) );
            ASSERT_TRUE( HasProblemWith( Wrap( duplicateChannel ), "channel \"live\" is listed twice" ) );

            CProductDefinition badChannelPath = Plain( "a" );
            CProductCatalogueChannel escaping( "beta", "Beta", false );
            escaping.SetPointerPath( "../outside.json" );
            badChannelPath.AddChannel( escaping );
            ASSERT_TRUE( HasProblemWith( Wrap( badChannelPath ), "pointer path" ) );

            CProductDefinition badOwnership = Plain( "a" );
            CProductCatalogueComponent component;
            component.SetName( "base" );
            component.SetOwnership( "steam" );
            badOwnership.AddComponent( component );
            ASSERT_TRUE( HasProblemWith( Wrap( badOwnership ), "not \"store\" or \"launcher\"" ) );

            CProductDefinition duplicateComponent = Plain( "a" );
            component.SetOwnership( "launcher" );
            duplicateComponent.AddComponent( component );
            duplicateComponent.AddComponent( component );
            ASSERT_TRUE( HasProblemWith( Wrap( duplicateComponent ), "component \"base\" is listed twice" ) );

            CProductDefinition badUrl = Plain( "a" );
            badUrl.SetInfoUrl( "javascript:alert(1)" );
            ASSERT_TRUE( HasProblemWith( Wrap( badUrl ), "info URL" ) );
            badUrl.SetInfoUrl( "ftp://example.org/a" );
            ASSERT_TRUE( HasProblemWith( Wrap( badUrl ), "info URL" ) );
            badUrl.SetInfoUrl( "https://example.org/has space" );
            ASSERT_TRUE( HasProblemWith( Wrap( badUrl ), "info URL" ) );

            CProductDefinition badStore = Plain( "a" );
            CProductStoreEntry store;
            store.SetStoreId( "a store" );
            badStore.AddStore( store );
            ASSERT_TRUE( HasProblemWith( Wrap( badStore ), "store id" ) );

            CProductDefinition twoStores = Plain( "a" );
            store.SetStoreId( "somestore" );
            twoStores.AddStore( store );
            twoStores.AddStore( store );
            ASSERT_TRUE( HasProblemWith( Wrap( twoStores ), "store \"somestore\" is listed twice" ) );

            CProductDefinition badRepository = Plain( "a" );
            CProductRepositoryRef repository;
            repository.SetId( "main" );
            repository.SetSource( "/absolute/path" );
            badRepository.AddRepository( repository );
            ASSERT_TRUE( HasProblemWith( Wrap( badRepository ), "not a relative VFS path" ) );

            CProductDefinition badRequirements = Plain( "a" );
            CProductRequirements requirements;
            requirements.SetPlatforms( Ids( "Windows 10" ) );
            requirements.SetMinimumLauncherVersion( "one" );
            badRequirements.SetRequires( requirements );
            ASSERT_TRUE( HasProblemWith( Wrap( badRequirements ), "not a platform key" ) );
            ASSERT_TRUE( HasProblemWith( Wrap( badRequirements ), "not a version" ) );

            CProductDefinition purchasableForFree = Plain( "a" );
            CProductEntitlementHint hint;
            hint.SetPurchasable( true );
            purchasableForFree.SetEntitlement( hint );
            ASSERT_TRUE( HasProblemWith( Wrap( purchasableForFree ), "cannot be purchasable" ) );

            CProductDefinition badLaunch = Plain( "a" );
            CLaunchDescriptor launch;
            launch.executable = "../escape";
            badLaunch.SetLaunch( launch );
            ASSERT_TRUE( HasProblemWith( Wrap( badLaunch ), "launch plan is not valid" ) );

            CProductDefinition badContent = Plain( "a" );
            CProductContentRef content;
            content.SetArtMount( "/abs" );
            badContent.SetContent( content );
            ASSERT_TRUE( HasProblemWith( Wrap( badContent ), "art mount" ) );

            CProductCatalogue noSequence = Wrap( Plain( "a" ) );
            noSequence.SetSequence( 0 );
            ASSERT_TRUE( HasProblemWith( noSequence, "sequence is 0" ) );
            CProductCatalogue noTime = Wrap( Plain( "a" ) );
            noTime.SetCreatedUtc( 0 );
            ASSERT_TRUE( HasProblemWith( noTime, "creation time" ) );
            CProductCatalogue badExpiry = Wrap( Plain( "a" ) );
            badExpiry.SetExpiresUtc( 1764000000000ULL - 1 );
            ASSERT_TRUE( HasProblemWith( badExpiry, "expiry is not after" ) );
            ASSERT_TRUE( badExpiry.IsExpiredAt( 1764000000000ULL ) );
            badExpiry.SetExpiresUtc( 0 );
            ASSERT_FALSE( badExpiry.IsExpiredAt( 1864000000000ULL ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestQueries( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Test: Parent and child queries give roots, children, descendants, ancestors and the install order" )
        try
        {
            CProductCatalogue catalogue;
            catalogue.SetSequence( 1 );
            catalogue.SetCreatedUtc( 1764000000000ULL );
            catalogue.AddProduct( Plain( "game" ) );
            catalogue.AddProduct( Plain( "dlc1", "game" ) );
            catalogue.AddProduct( Plain( "tool" ) );
            catalogue.AddProduct( Plain( "dlc2", "game" ) );
            catalogue.AddProduct( Plain( "dlc1-skin", "dlc1" ) );
            CORE::CString reason;
            ASSERT_TRUE( catalogue.IsValid( reason ) );

            CORE::CString::StringVector ids;
            catalogue.GetRootProducts( ids );
            ASSERT_TRUE( ids == Ids( "game", "tool" ) );
            catalogue.GetChildren( "game", ids );
            ASSERT_TRUE( ids == Ids( "dlc1", "dlc2" ) );
            catalogue.GetChildren( "tool", ids );
            ASSERT_TRUE( ids.empty() );
            catalogue.GetDescendants( "game", ids );
            ASSERT_TRUE( ids == Ids( "dlc1", "dlc1-skin", "dlc2" ) );    // each parent before its children
            catalogue.GetAncestors( "dlc1-skin", ids );
            ASSERT_TRUE( ids == Ids( "dlc1", "game" ) );
            ASSERT_TRUE( "game" == catalogue.GetRootOf( "dlc1-skin" ) && "tool" == catalogue.GetRootOf( "tool" ) && catalogue.GetRootOf( "nothing" ).IsNULLOrEmpty() );
            ASSERT_TRUE( catalogue.IsDescendantOf( "dlc1-skin", "game" ) && !catalogue.IsDescendantOf( "game", "dlc1" ) && !catalogue.IsDescendantOf( "tool", "game" ) );
            catalogue.GetInstallOrder( "dlc1-skin", ids );
            ASSERT_TRUE( ids == Ids( "game", "dlc1", "dlc1-skin" ) );
            catalogue.GetInstallOrder( "tool", ids );
            ASSERT_TRUE( ids == Ids( "tool" ) );
            catalogue.GetInstallOrder( "nothing", ids );
            ASSERT_TRUE( ids.empty() );
            ASSERT_TRUE( catalogue.HasProduct( "dlc2" ) && !catalogue.HasProduct( "dlc3" ) );

            // queries are safe on a catalogue with a cycle (a hostile document)
            CProductCatalogue cycle = Wrap( Plain( "a", "b" ), Plain( "b", "a" ) );
            cycle.GetAncestors( "a", ids );
            ASSERT_TRUE( ids.size() <= 2 );
            cycle.GetDescendants( "a", ids );
            ASSERT_TRUE( ids.size() <= 2 );

            ASSERT_TRUE( catalogue.RemoveProduct( "dlc1" ) );
            ASSERT_FALSE( catalogue.RemoveProduct( "dlc1" ) );
            ASSERT_FALSE( catalogue.IsValid( reason ) );    // dlc1-skin lost its parent
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: The launch plan of a child is the one of its nearest ancestor that has one" )
        try
        {
            CLaunchDescriptor launch;
            launch.executable = "bin/game";
            CProductDefinition game = Plain( "game" );
            game.SetLaunch( launch );
            CLaunchDescriptor modLaunch;
            modLaunch.executable = "bin/mod";
            CProductDefinition mod = Plain( "mod", "game" );
            mod.SetType( CProductDefinition::PRODUCTTYPE_MODIFICATION );
            mod.SetLaunch( modLaunch );
            CProductCatalogue catalogue;
            catalogue.SetSequence( 1 );
            catalogue.SetCreatedUtc( 1764000000000ULL );
            catalogue.AddProduct( game );
            catalogue.AddProduct( Plain( "dlc", "game" ) );
            catalogue.AddProduct( mod );
            catalogue.AddProduct( Plain( "dlc-skin", "dlc" ) );
            catalogue.AddProduct( Plain( "tool" ) );

            ASSERT_TRUE( "game" == catalogue.FindLaunchProduct( "game" )->GetId() );
            ASSERT_TRUE( "game" == catalogue.FindLaunchProduct( "dlc" )->GetId() );
            ASSERT_TRUE( "game" == catalogue.FindLaunchProduct( "dlc-skin" )->GetId() );
            ASSERT_TRUE( "mod" == catalogue.FindLaunchProduct( "mod" )->GetId() );
            ASSERT_TRUE( GUCEF_NULL == catalogue.FindLaunchProduct( "tool" ) );
            ASSERT_TRUE( GUCEF_NULL == catalogue.FindLaunchProduct( "nothing" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestProductParts( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Test: Channels resolve their pointer, repositories are ordered by priority, ownership lists and summaries are made" )
        try
        {
            const CProductDefinition game = FullProduct();
            CORE::CString path;
            ASSERT_TRUE( game.FindChannel( "live" )->ResolvePointerPath( "mygame", path ) );
            ASSERT_TRUE( "mygame/channels/live.json" == path );
            ASSERT_TRUE( game.FindChannel( "beta" )->ResolvePointerPath( "mygame", path ) );
            ASSERT_TRUE( "mygame/channels/beta.json" == path );
            ASSERT_TRUE( GUCEF_NULL == game.FindChannel( "nothing" ) );
            ASSERT_TRUE( "live" == game.GetDefaultChannel()->GetName() );
            ASSERT_TRUE( "Live" == game.FindChannel( "live" )->GetDisplayLabel() );
            CProductCatalogueChannel unlabeled( "ptr" );
            ASSERT_TRUE( "ptr" == unlabeled.GetDisplayLabel() );
            ASSERT_FALSE( CProductCatalogueChannel( "bad name" ).ResolvePointerPath( "mygame", path ) );

            CORE::CString::StringVector sources;
            game.GetSourcePrefixes( sources );
            ASSERT_TRUE( sources == Ids( "repos/near/mygame", "repos/far/mygame" ) );

            CORE::CString::StringVector names;
            game.GetStoreOwnedComponentNames( names );
            ASSERT_TRUE( names == Ids( "base" ) );
            game.GetLauncherOwnedComponentNames( names );
            ASSERT_TRUE( names == Ids( "art" ) );
            ASSERT_TRUE( GUCEF_NULL != game.FindComponent( "art" ) && GUCEF_NULL == game.FindComponent( "nothing" ) );
            ASSERT_TRUE( GUCEF_NULL != game.FindRepository( "far" ) && GUCEF_NULL == game.FindRepository( "nothing" ) );
            ASSERT_TRUE( "mygame-key" == game.GetEntitlementKey() );
            ASSERT_TRUE( "mygame" == Plain( "mygame" ).GetEntitlementKey() );

            CProductDefinition dlc = Plain( "dlc", "mygame" );
            dlc.SetType( CProductDefinition::PRODUCTTYPE_ADDON );
            const CProductInfo info = dlc.ToProductInfo();
            ASSERT_TRUE( "mygame" == info.GetParentName() && "Product dlc" == info.GetName() );
            ASSERT_TRUE( CProductInfo::PRODUCTTYPE_PLUGIN == info.GetProductType() );
            ASSERT_TRUE( CProductInfo::PRODUCTTYPE_INDEPENDANT == game.ToProductInfo().GetProductType() );
            // the copy keeps the parent
            CProductInfo copy( info );
            ASSERT_TRUE( "mygame" == copy.GetParentName() );
            CProductInfo assigned;
            assigned = info;
            ASSERT_TRUE( "mygame" == assigned.GetParentName() );

            CProductDefinition::TProductType type = CProductDefinition::PRODUCTTYPE_INDEPENDENT;
            ASSERT_TRUE( CProductDefinition::TryParseProductType( "add-on", type ) && CProductDefinition::PRODUCTTYPE_ADDON == type );
            ASSERT_FALSE( CProductDefinition::TryParseProductType( "dlc", type ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: The requirements of a product are judged for platform, launcher and service" )
        try
        {
            CProductRequirements requirements;
            CORE::CString reason;
            ASSERT_TRUE( requirements.IsMetBy( "linux", "x64", "", "", reason ) );
            requirements.SetPlatforms( Ids( "windows", "linux-arm64" ) );
            ASSERT_TRUE( requirements.IsMetBy( "Windows", "x64", "", "", reason ) );
            ASSERT_TRUE( requirements.IsMetBy( "linux", "arm64", "", "", reason ) );
            ASSERT_FALSE( requirements.IsMetBy( "linux", "x64", "", "", reason ) );
            ASSERT_TRUE( reason.HasSubstr( "not available for linux-x64", true ) >= 0 );
            ASSERT_FALSE( requirements.IsMetBy( "macos", "arm64", "", "", reason ) );

            requirements.SetPlatforms( CORE::CString::StringVector() );
            requirements.SetMinimumLauncherVersion( "1.2" );
            requirements.SetMinimumServiceVersion( "2" );
            ASSERT_TRUE( requirements.IsMetBy( "linux", "x64", "1.2.0.0", "2.0", reason ) );
            ASSERT_TRUE( requirements.IsMetBy( "linux", "x64", "1.10", "3", reason ) );     // numbers, not text: 1.10 is above 1.2
            ASSERT_FALSE( requirements.IsMetBy( "linux", "x64", "1.1.9", "2", reason ) );
            ASSERT_TRUE( reason.HasSubstr( "launcher", true ) >= 0 );
            ASSERT_FALSE( requirements.IsMetBy( "linux", "x64", "1.2", "1.9", reason ) );
            ASSERT_TRUE( reason.HasSubstr( "update service", true ) >= 0 );
            ASSERT_TRUE( requirements.IsMetBy( "linux", "x64", "", "", reason ) );    // a program that does not say its version meets any minimum

            ASSERT_TRUE( 0 == CProductDocumentRules::CompareVersions( "1.2", "1.2.0.0" ) );
            ASSERT_TRUE( CProductDocumentRules::CompareVersions( "1.2", "1.10" ) < 0 );
            ASSERT_TRUE( CProductDocumentRules::CompareVersions( "2", "1.99.99.99" ) > 0 );
            ASSERT_TRUE( CProductDocumentRules::IsVersion( "1.2.3.4", false ) && !CProductDocumentRules::IsVersion( "1.2.3.4.5", false ) && !CProductDocumentRules::IsVersion( "1..2", false ) && !CProductDocumentRules::IsVersion( "v1", false ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: The rules of the documents judge text, links, colours, language tags and paths" )
        try
        {
            ASSERT_TRUE( CProductDocumentRules::IsIdentifier( "a.b_c-1" ) && !CProductDocumentRules::IsIdentifier( "" ) && !CProductDocumentRules::IsIdentifier( "a b" ) && !CProductDocumentRules::IsIdentifier( "a/b" ) );
            ASSERT_TRUE( CProductDocumentRules::IsWebUrl( "https://example.org/a?b=c", false ) && CProductDocumentRules::IsWebUrl( "HTTP://example.org", false ) );
            ASSERT_FALSE( CProductDocumentRules::IsWebUrl( "https://", false ) );
            ASSERT_FALSE( CProductDocumentRules::IsWebUrl( "file:///etc/passwd", false ) );
            ASSERT_TRUE( CProductDocumentRules::IsWebUrl( "", true ) && !CProductDocumentRules::IsWebUrl( "", false ) );
            ASSERT_TRUE( CProductDocumentRules::IsColour( "#3366CC", false ) && CProductDocumentRules::IsColour( "#3366cc80", false ) && !CProductDocumentRules::IsColour( "3366CC", false ) && !CProductDocumentRules::IsColour( "#33", false ) && !CProductDocumentRules::IsColour( "#GGGGGG", false ) );
            ASSERT_TRUE( CProductDocumentRules::IsLanguageTag( "en" ) && CProductDocumentRules::IsLanguageTag( "pt-BR" ) && !CProductDocumentRules::IsLanguageTag( "" ) && !CProductDocumentRules::IsLanguageTag( "1en" ) && !CProductDocumentRules::IsLanguageTag( "en-" ) && !CProductDocumentRules::IsLanguageTag( "en_US" ) );
            ASSERT_TRUE( CProductDocumentRules::IsRelativePath( "art/a.png", false ) && !CProductDocumentRules::IsRelativePath( "../a", false ) && !CProductDocumentRules::IsRelativePath( "/a", false ) && !CProductDocumentRules::IsRelativePath( "C:/a", false ) );
            ASSERT_TRUE( CProductDocumentRules::IsPlatformKey( "linux" ) && CProductDocumentRules::IsPlatformKey( "windows-x64" ) && !CProductDocumentRules::IsPlatformKey( "Linux" ) && !CProductDocumentRules::IsPlatformKey( "linux-" ) && !CProductDocumentRules::IsPlatformKey( "a-b-c" ) );
            ASSERT_TRUE( CProductDocumentRules::IsMultilineText( "a\nb\tc", 100, false ) && !CProductDocumentRules::IsText( "a\nb", 100, false ) );
            // the length is the bytes: "e" with an accent is two
            ASSERT_TRUE( 2 == CProductDocumentRules::ByteLength( "\xC3\xA9" ) );
            ASSERT_FALSE( CProductDocumentRules::IsText( "\xC3\xA9\xC3\xA9", 3, false ) );
            ASSERT_TRUE( CProductDocumentRules::IsText( "\xC3\xA9\xC3\xA9", 4, false ) );
            ASSERT_TRUE( CProductDocumentRules::JoinProblems( CORE::CString::StringVector(), 3 ).IsNULLOrEmpty() );
            CORE::CString::StringVector many;
            for ( UInt32 i=0; i<5; ++i )
                many.push_back( "p" + CORE::ToString( i ) );
            ASSERT_TRUE( CProductDocumentRules::JoinProblems( many, 2 ) == "p0; p1; and 3 more" );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformCatalogueTests( void )
{GUCEF_TRACE;

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "COMMENCING Catalogue TESTS" );

    GUCEF_TESTFW_SUITE_SCOPE( "Catalogue" );

    if ( !UpdateTest::PrepareProductCodecs() )
        return;
    TestRoundTrip();
    TestValidation();
    TestQueries();
    TestProductParts();
}

/*-------------------------------------------------------------------------*/
