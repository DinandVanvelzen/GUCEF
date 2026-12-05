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

#ifndef GUCEF_PRODMAN_TESTAPP_TESTPRODUCTRIG_H
#include "TestProductRig.h"
#define GUCEF_PRODMAN_TESTAPP_TESTPRODUCTRIG_H
#endif /* GUCEF_PRODMAN_TESTAPP_TESTPRODUCTRIG_H ? */

#include "TestCatalogueSigning.h"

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
using namespace UpdateTest;
using namespace ProductTest;

namespace {

typedef CProductDocumentLoader TLoader;
typedef PATCHER::CSignedDocument TDoc;

const UInt64 Now = 1764500000000ULL;

CProductCatalogue
SampleCatalogue( UInt64 sequence = 3 )
{
    CProductDefinition game;
    game.SetId( "mygame" );
    game.SetName( "My Game" );
    game.AddChannel( CProductCatalogueChannel( "live", "Live", true ) );
    CProductDefinition dlc;
    dlc.SetId( "mygame-dlc" );
    dlc.SetName( "My Game DLC" );
    dlc.SetType( CProductDefinition::PRODUCTTYPE_EXPANSION );
    dlc.SetParent( "mygame" );
    dlc.AddChannel( CProductCatalogueChannel( "live", "Live", true ) );
    CProductCatalogue catalogue;
    catalogue.SetName( "Example" );
    catalogue.SetSequence( sequence );
    catalogue.SetCreatedUtc( 1764000000000ULL );
    catalogue.AddProduct( game );
    catalogue.AddProduct( dlc );
    return catalogue;
}

/*-------------------------------------------------------------------------*/

/** A catalogue or pack signed as the kind by the key */
void
SignedBytes( const CORE::CIDataNodeSerializable& document, TDoc::TDocumentKind kind, const CTestKey& key, CORE::CDynamicBuffer& bytes, CORE::CDynamicBuffer& signature )
{
    DocumentBytes( document, bytes );
    SignBytes( bytes, kind, key, signature );
}

/*-------------------------------------------------------------------------*/

void
TestSignatures( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Test: A catalogue signed by a trusted key verifies and is read" )
        try
        {
            CTestKey key( 11 );
            CORE::CDynamicBuffer bytes;
            CORE::CDynamicBuffer signature;
            const CProductCatalogue catalogue = SampleCatalogue();
            SignedBytes( catalogue, TDoc::DOCUMENTKIND_CATALOGUE, key, bytes, signature );
            ASSERT_TRUE( bytes.GetDataSize() > 0 && signature.GetDataSize() > 0 );

            CProductCatalogue loaded;
            CORE::CString detail;
            ASSERT_TRUE( TLoader::LOAD_OK == loaded.LoadFromBytes( bytes, &signature, key.MakeKeySet(), Now, detail ) );
            ASSERT_TRUE( loaded == catalogue && detail.IsNULLOrEmpty() );
            ASSERT_TRUE( 2 == loaded.GetProductCount() );

            // a key whose period holds the time, and a second key in the set
            CTestKey other( 12 );
            PATCHER::CTrustedKeySet two = other.MakeKeySet();
            two.AddKey( key.GetPublicKeyHex(), Now - 1000, Now + 1000 );
            CProductCatalogue second;
            ASSERT_TRUE( TLoader::LOAD_OK == second.LoadFromBytes( bytes, &signature, two, Now, detail ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A catalogue that is unsigned, tampered with, signed by an unknown key or outside the period of its key is refused" )
        try
        {
            CTestKey key( 21 );
            CTestKey stranger( 22 );
            CORE::CDynamicBuffer bytes;
            CORE::CDynamicBuffer signature;
            const CProductCatalogue catalogue = SampleCatalogue();
            SignedBytes( catalogue, TDoc::DOCUMENTKIND_CATALOGUE, key, bytes, signature );
            CORE::CString detail;

            CProductCatalogue loaded;
            ASSERT_TRUE( TLoader::LOAD_NOT_SIGNED == loaded.LoadFromBytes( bytes, GUCEF_NULL, key.MakeKeySet(), Now, detail ) );
            ASSERT_TRUE( detail.HasSubstr( "no signature", true ) >= 0 );
            CORE::CDynamicBuffer empty;
            ASSERT_TRUE( TLoader::LOAD_NOT_SIGNED == loaded.LoadFromBytes( bytes, &empty, key.MakeKeySet(), Now, detail ) );
            CORE::CDynamicBuffer garbage;
            garbage.Append( "not a signature file", 20 );
            ASSERT_TRUE( TLoader::LOAD_NOT_SIGNED == loaded.LoadFromBytes( bytes, &garbage, key.MakeKeySet(), Now, detail ) );
            ASSERT_TRUE( detail.HasSubstr( "malformed", true ) >= 0 );
            ASSERT_TRUE( loaded.GetProductCount() == 0 );       // nothing of a refused document is taken

            // one byte of the document changed
            CORE::CDynamicBuffer tampered( bytes );
            UInt8* data = static_cast< UInt8* >( tampered.GetBufferPtr() );
            data[ tampered.GetDataSize() / 2 ] ^= 0x01;
            ASSERT_TRUE( TLoader::LOAD_NOT_VERIFIED == loaded.LoadFromBytes( tampered, &signature, key.MakeKeySet(), Now, detail ) );
            ASSERT_TRUE( detail.HasSubstr( "bad signature", true ) >= 0 );

            // a signature over another catalogue
            CORE::CDynamicBuffer otherBytes;
            CORE::CDynamicBuffer otherSignature;
            SignedBytes( SampleCatalogue( 4 ), TDoc::DOCUMENTKIND_CATALOGUE, key, otherBytes, otherSignature );
            ASSERT_TRUE( TLoader::LOAD_NOT_VERIFIED == loaded.LoadFromBytes( bytes, &otherSignature, key.MakeKeySet(), Now, detail ) );

            // a key that is not trusted
            ASSERT_TRUE( TLoader::LOAD_NOT_VERIFIED == loaded.LoadFromBytes( bytes, &signature, stranger.MakeKeySet(), Now, detail ) );
            ASSERT_TRUE( detail.HasSubstr( "unknown key", true ) >= 0 );
            ASSERT_TRUE( TLoader::LOAD_NOT_VERIFIED == loaded.LoadFromBytes( bytes, &signature, PATCHER::CTrustedKeySet(), Now, detail ) );

            // the period of the key: not yet, and no longer
            ASSERT_TRUE( TLoader::LOAD_NOT_VERIFIED == loaded.LoadFromBytes( bytes, &signature, key.MakeKeySet( Now + 5000, 0 ), Now, detail ) );
            ASSERT_TRUE( detail.HasSubstr( "not valid at this time", true ) >= 0 );
            ASSERT_TRUE( TLoader::LOAD_NOT_VERIFIED == loaded.LoadFromBytes( bytes, &signature, key.MakeKeySet( 0, Now - 5000 ), Now, detail ) );
            ASSERT_TRUE( TLoader::LOAD_OK == loaded.LoadFromBytes( bytes, &signature, key.MakeKeySet( Now - 5000, Now + 5000 ), Now, detail ) );

            // a key that was taken out of the set
            PATCHER::CTrustedKeySet withKey = key.MakeKeySet();
            ASSERT_TRUE( withKey.RemoveKey( key.GetKeyId() ) );
            CProductCatalogue notLoaded;
            ASSERT_TRUE( TLoader::LOAD_NOT_VERIFIED == notLoaded.LoadFromBytes( bytes, &signature, withKey, Now, detail ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A signature over one kind of document never verifies as another: catalogue, content pack, manifest and key statement are apart" )
        try
        {
            CTestKey key( 31 );
            CORE::CString detail;
            const TDoc::TDocumentKind others[] = { TDoc::DOCUMENTKIND_MANIFEST, TDoc::DOCUMENTKIND_POINTER, TDoc::DOCUMENTKIND_KEYSTATEMENT, TDoc::DOCUMENTKIND_CONTENT };
            for ( size_t i=0; i<sizeof( others ) / sizeof( others[ 0 ] ); ++i )
            {
                CORE::CDynamicBuffer bytes;
                CORE::CDynamicBuffer signature;
                SignedBytes( SampleCatalogue(), others[ i ], key, bytes, signature );
                CProductCatalogue loaded;
                ASSERT_TRUE( TLoader::LOAD_NOT_VERIFIED == loaded.LoadFromBytes( bytes, &signature, key.MakeKeySet(), Now, detail ) );
            }

            // the pack: signed as the pack it loads, as a catalogue it does not
            CORE::CDynamicBuffer packBytes;
            CORE::CDynamicBuffer packSignature;
            const CContentPack pack = MakeSamplePack();
            SignedBytes( pack, TDoc::DOCUMENTKIND_CONTENT, key, packBytes, packSignature );
            CContentPack loadedPack;
            ASSERT_TRUE( TLoader::LOAD_OK == loadedPack.LoadFromBytes( packBytes, &packSignature, key.MakeKeySet(), Now, detail ) );
            ASSERT_TRUE( loadedPack == pack );

            CORE::CDynamicBuffer asCatalogue;
            CORE::CDynamicBuffer asCatalogueSignature;
            SignedBytes( pack, TDoc::DOCUMENTKIND_CATALOGUE, key, asCatalogue, asCatalogueSignature );
            CContentPack refusedPack;
            ASSERT_TRUE( TLoader::LOAD_NOT_VERIFIED == refusedPack.LoadFromBytes( asCatalogue, &asCatalogueSignature, key.MakeKeySet(), Now, detail ) );

            // the other way: a catalogue signed correctly is no pack, and the kind names are stable
            CORE::CDynamicBuffer catalogueBytes;
            CORE::CDynamicBuffer catalogueSignature;
            SignedBytes( SampleCatalogue(), TDoc::DOCUMENTKIND_CATALOGUE, key, catalogueBytes, catalogueSignature );
            ASSERT_TRUE( TLoader::LOAD_NOT_VERIFIED == refusedPack.LoadFromBytes( catalogueBytes, &catalogueSignature, key.MakeKeySet(), Now, detail ) );
            TDoc::TDocumentKind kind = TDoc::DOCUMENTKIND_MANIFEST;
            ASSERT_TRUE( TDoc::DocumentKindFromString( "content", kind ) && TDoc::DOCUMENTKIND_CONTENT == kind );
            ASSERT_TRUE( CORE::CString( "content" ) == TDoc::DocumentKindToString( TDoc::DOCUMENTKIND_CONTENT ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A document that is signed but unreadable, invalid, expired or too large is refused with its own status" )
        try
        {
            CTestKey key( 41 );
            CORE::CString detail;

            // signed text that is no document
            CORE::CDynamicBuffer junk;
            junk.Append( "this is not json {{{", 20 );
            CORE::CDynamicBuffer junkSignature;
            ASSERT_TRUE( SignBytes( junk, TDoc::DOCUMENTKIND_CATALOGUE, key, junkSignature ) );
            CProductCatalogue loaded;
            ASSERT_TRUE( TLoader::LOAD_CORRUPT == loaded.LoadFromBytes( junk, &junkSignature, key.MakeKeySet(), Now, detail ) );

            // valid json that is not a catalogue
            CORE::CDynamicBuffer other;
            other.Append( "{ \"format\": \"something-else\" }", 29 );
            CORE::CDynamicBuffer otherSignature;
            ASSERT_TRUE( SignBytes( other, TDoc::DOCUMENTKIND_CATALOGUE, key, otherSignature ) );
            ASSERT_TRUE( TLoader::LOAD_CORRUPT == loaded.LoadFromBytes( other, &otherSignature, key.MakeKeySet(), Now, detail ) );

            // a catalogue that breaks a rule: the publisher signed it, the reader still refuses it
            CProductCatalogue broken = SampleCatalogue();
            CProductDefinition orphan;
            orphan.SetId( "orphan" );
            orphan.SetName( "Orphan" );
            orphan.SetType( CProductDefinition::PRODUCTTYPE_EXPANSION );
            orphan.SetParent( "nobody" );
            orphan.AddChannel( CProductCatalogueChannel( "live", "Live", true ) );
            broken.AddProduct( orphan );
            CORE::CDynamicBuffer bytes;
            CORE::CDynamicBuffer signature;
            SignedBytes( broken, TDoc::DOCUMENTKIND_CATALOGUE, key, bytes, signature );
            ASSERT_TRUE( TLoader::LOAD_INVALID == loaded.LoadFromBytes( bytes, &signature, key.MakeKeySet(), Now, detail ) );
            ASSERT_TRUE( detail.HasSubstr( "\"nobody\" is not in the catalogue", true ) >= 0 );
            ASSERT_TRUE( 0 == loaded.GetProductCount() );

            // expired
            CProductCatalogue expiring = SampleCatalogue();
            expiring.SetExpiresUtc( Now );
            SignedBytes( expiring, TDoc::DOCUMENTKIND_CATALOGUE, key, bytes, signature );
            ASSERT_TRUE( TLoader::LOAD_OK == loaded.LoadFromBytes( bytes, &signature, key.MakeKeySet(), Now - 1, detail ) );
            CProductCatalogue late;
            ASSERT_TRUE( TLoader::LOAD_NOT_VERIFIED == late.LoadFromBytes( bytes, &signature, key.MakeKeySet(), Now, detail ) );
            ASSERT_TRUE( detail.HasSubstr( "expired", true ) >= 0 );

            // larger than any real catalogue
            CORE::CDynamicBuffer huge;
            huge.SetBufferSize( TLoader::MaxDocumentBytes + 16 );
            huge.SetDataSize( TLoader::MaxDocumentBytes + 1 );
            memset( huge.GetBufferPtr(), ' ', TLoader::MaxDocumentBytes + 1 );
            ASSERT_TRUE( TLoader::LOAD_TOO_LARGE == late.LoadFromBytes( huge, &signature, key.MakeKeySet(), Now, detail ) );

            // a pack of a newer schema than this code reads
            CContentPack future = MakeSamplePack();
            future.SetSchemaVersion( CContentPack::CurrentSchemaVersion + 1 );
            SignedBytes( future, TDoc::DOCUMENTKIND_CONTENT, key, bytes, signature );
            CContentPack futurePack;
            ASSERT_TRUE( TLoader::LOAD_NOT_VERIFIED == futurePack.LoadFromBytes( bytes, &signature, key.MakeKeySet(), Now, detail ) );
            ASSERT_TRUE( detail.HasSubstr( "schema version", true ) >= 0 );

            ASSERT_TRUE( CORE::CString( "not signed" ) == TLoader::LoadStatusToString( TLoader::LOAD_NOT_SIGNED ) );
            ASSERT_TRUE( CORE::CString( "invalid" ) == TLoader::LoadStatusToString( TLoader::LOAD_INVALID ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestLoadingFromTheVfs( void )
{GUCEF_TRACE;

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();

    GUCEF_TESTFW_TESTCASE( "Test: A catalogue is loaded from a VFS path with its signature beside it, and every refusal says why" )
        try
        {
            CScratchDir dir( "CatSignVfs" );
            ASSERT_TRUE( dir.IsMounted() );
            CTestKey key( 51 );
            const CORE::CString path = dir.GetRoot() + "/catalogue.json";
            CORE::CString detail;

            CProductCatalogue loaded;
            ASSERT_TRUE( TLoader::LOAD_NOT_FOUND == loaded.LoadFromVfs( vfs, path, key.MakeKeySet(), Now, detail ) );

            const CProductCatalogue catalogue = SampleCatalogue();
            ASSERT_TRUE( WriteSignedDocument( path, catalogue, TDoc::DOCUMENTKIND_CATALOGUE, GUCEF_NULL ) );
            ASSERT_TRUE( TLoader::LOAD_NOT_SIGNED == loaded.LoadFromVfs( vfs, path, key.MakeKeySet(), Now, detail ) );

            ASSERT_TRUE( WriteSignedDocument( path, catalogue, TDoc::DOCUMENTKIND_CATALOGUE, &key ) );
            ASSERT_TRUE( dir.FileExists( "catalogue.json.sig" ) );
            ASSERT_TRUE( TLoader::LOAD_OK == loaded.LoadFromVfs( vfs, path, key.MakeKeySet(), Now, detail ) );
            ASSERT_TRUE( loaded == catalogue );

            // a document that was changed on disk after it was signed
            CORE::CString text;
            ASSERT_TRUE( dir.ReadFile( "catalogue.json", text ) );
            ASSERT_TRUE( dir.WriteFile( "catalogue.json", text + " " ) );
            CProductCatalogue changed;
            ASSERT_TRUE( TLoader::LOAD_NOT_VERIFIED == changed.LoadFromVfs( vfs, path, key.MakeKeySet(), Now, detail ) );

            // a signature file that is not one
            ASSERT_TRUE( WriteSignedDocument( path, catalogue, TDoc::DOCUMENTKIND_CATALOGUE, &key ) );
            ASSERT_TRUE( dir.WriteFile( "catalogue.json.sig", "nonsense" ) );
            ASSERT_TRUE( TLoader::LOAD_NOT_SIGNED == changed.LoadFromVfs( vfs, path, key.MakeKeySet(), Now, detail ) );

            // a path in a directory below the mount
            ASSERT_TRUE( vfs.CreateDir( dir.GetRoot() + "/pub" ) );
            ASSERT_TRUE( WriteSignedDocument( dir.GetRoot() + "/pub/catalogue.json", catalogue, TDoc::DOCUMENTKIND_CATALOGUE, &key ) );
            CProductCatalogue below;
            ASSERT_TRUE( TLoader::LOAD_OK == below.LoadFromVfs( vfs, dir.GetRoot() + "/pub/catalogue.json", key.MakeKeySet(), Now, detail ) );

            // a pack the same way
            const CContentPack pack = MakeSamplePack();
            ASSERT_TRUE( WriteSignedDocument( dir.GetRoot() + "/launcher-content.json", pack, TDoc::DOCUMENTKIND_CONTENT, &key ) );
            CContentPack loadedPack;
            ASSERT_TRUE( TLoader::LOAD_OK == loadedPack.LoadFromVfs( vfs, dir.GetRoot() + "/launcher-content.json", key.MakeKeySet(), Now, detail ) );
            ASSERT_TRUE( loadedPack == pack );
            // a catalogue is no pack, with or without a usable signature file
            ASSERT_TRUE( WriteSignedDocument( path, catalogue, TDoc::DOCUMENTKIND_CATALOGUE, &key ) );
            ASSERT_TRUE( TLoader::LOAD_NOT_VERIFIED == loadedPack.LoadFromVfs( vfs, path, key.MakeKeySet(), Now, detail ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A catalogue is loaded from a URI, the signature at the same address with .sig, and an address nothing serves is unreadable" )
        try
        {
            CScratchDir dir( "CatSignUri" );
            ASSERT_TRUE( dir.IsMounted() );
            CTestKey key( 61 );
            const CProductCatalogue catalogue = SampleCatalogue();
            ASSERT_TRUE( WriteSignedDocument( dir.GetRoot() + "/catalogue.json", catalogue, TDoc::DOCUMENTKIND_CATALOGUE, &key ) );
            CORE::CString detail;

            // the VFS as a URI scheme
            CProductCatalogue viaVfs;
            ASSERT_TRUE( TLoader::LOAD_OK == viaVfs.LoadFromUri( "vfs:///" + dir.GetRoot() + "/catalogue.json", key.MakeKeySet(), Now, detail ) );
            ASSERT_TRUE( viaVfs == catalogue );

            // a file URI
            #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )
            const CORE::CString fileUri = "file:///" + dir.DiskPath( "catalogue.json" ).ReplaceChar( '\\', '/' );
            #else
            const CORE::CString fileUri = "file://" + dir.DiskPath( "catalogue.json" );
            #endif
            CProductCatalogue viaFile;
            ASSERT_TRUE( TLoader::LOAD_OK == viaFile.LoadFromUri( fileUri, key.MakeKeySet(), Now, detail ) );
            ASSERT_TRUE( viaFile == catalogue );

            // refusals
            CProductCatalogue refused;
            ASSERT_TRUE( TLoader::LOAD_NOT_VERIFIED == refused.LoadFromUri( fileUri, CTestKey( 62 ).MakeKeySet(), Now, detail ) );
            ASSERT_TRUE( TLoader::LOAD_NOT_FOUND == refused.LoadFromUri( "vfs:///" + dir.GetRoot() + "/missing.json", key.MakeKeySet(), Now, detail ) );
            ASSERT_TRUE( TLoader::LOAD_UNREADABLE == refused.LoadFromUri( "nosuchscheme://example.org/catalogue.json", key.MakeKeySet(), Now, detail ) );
            ASSERT_TRUE( detail.HasSubstr( "no accessor", true ) >= 0 );
            ASSERT_TRUE( dir.WriteFile( "bare.json", "{}" ) );
            ASSERT_TRUE( TLoader::LOAD_NOT_SIGNED == refused.LoadFromUri( "vfs:///" + dir.GetRoot() + "/bare.json", key.MakeKeySet(), Now, detail ) );

            // a pack from a URI
            ASSERT_TRUE( WriteSignedDocument( dir.GetRoot() + "/launcher-content.json", MakeSamplePack(), TDoc::DOCUMENTKIND_CONTENT, &key ) );
            CContentPack pack;
            ASSERT_TRUE( TLoader::LOAD_OK == pack.LoadFromUri( "vfs:///" + dir.GetRoot() + "/launcher-content.json", key.MakeKeySet(), Now, detail ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: The signed catalogue provider reads a VFS path or a URI by what the location looks like" )
        try
        {
            CScratchDir dir( "CatSignProv" );
            ASSERT_TRUE( dir.IsMounted() );
            CTestKey key( 71 );
            ASSERT_TRUE( WriteSignedDocument( dir.GetRoot() + "/catalogue.json", SampleCatalogue(), TDoc::DOCUMENTKIND_CATALOGUE, &key ) );
            CSignedCatalogueProvider provider( vfs );
            ASSERT_TRUE( CORE::CString( "signed" ) == provider.GetProviderId() );
            CProductCatalogue catalogue;
            CORE::CString detail;
            ASSERT_TRUE( TLoader::LOAD_OK == provider.RetrieveCatalogue( dir.GetRoot() + "/catalogue.json", key.MakeKeySet(), Now, catalogue, detail ) );
            ASSERT_TRUE( 2 == catalogue.GetProductCount() );
            CProductCatalogue viaUri;
            ASSERT_TRUE( TLoader::LOAD_OK == provider.RetrieveCatalogue( "vfs:///" + dir.GetRoot() + "/catalogue.json", key.MakeKeySet(), Now, viaUri, detail ) );
            CProductCatalogue refused;
            ASSERT_TRUE( TLoader::LOAD_NOT_VERIFIED == provider.RetrieveCatalogue( dir.GetRoot() + "/catalogue.json", CTestKey( 72 ).MakeKeySet(), Now, refused, detail ) );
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
PerformCatalogueSigningTests( void )
{GUCEF_TRACE;

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "COMMENCING Catalogue Signing TESTS" );

    GUCEF_TESTFW_SUITE_SCOPE( "CatalogueSigning" );

    if ( !PrepareProductCodecs() )
        return;
    TestSignatures();
    TestLoadingFromTheVfs();
}

/*-------------------------------------------------------------------------*/
