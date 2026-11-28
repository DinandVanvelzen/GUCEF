/*
 *  gucefPATCHER_TestApp: Application for testing gucefPATCHER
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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_PATCHER_CVFSDOCUMENTFILE_H
#include "gucefPATCHER_CVfsDocumentFile.h"
#define GUCEF_PATCHER_CVFSDOCUMENTFILE_H
#endif /* GUCEF_PATCHER_CVFSDOCUMENTFILE_H ? */

#ifndef GUCEF_PATCHER_CINSTALLSTATESTORE_H
#include "gucefPATCHER_CInstallStateStore.h"
#define GUCEF_PATCHER_CINSTALLSTATESTORE_H
#endif /* GUCEF_PATCHER_CINSTALLSTATESTORE_H ? */

#include "TestPatcherUtils.h"
#include "TestScratchInstall.h"
#include "TestInstallStateStore.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::PATCHER;
using namespace PatcherTest;

typedef CInstallStateStore TS;

/*-------------------------------------------------------------------------*/

static CInstallState
StateOf( UInt64 sequence )
{
    CInstallState state;
    state.product = "product.one";
    state.channel = "stable";
    state.sequence = sequence;
    state.version = "1.0." + CORE::ToString( sequence );
    state.manifestSha256 = Sha256Hex( "manifest " + CORE::ToString( sequence ) );
    state.RecordAcceptedSequence( "product.one", "stable", sequence );
    state.SetFile( MakeRecord( "bin/app", Sha256Hex( "app " + CORE::ToString( sequence ) ), "core", true, 5 ) );
    return state;
}

/*-------------------------------------------------------------------------*/

void
PerformInstallStateStoreTests( void )
{
    GUCEF_TESTFW_SUITE_SCOPE( "InstallStateStore" );

    const char* codecs[] = { BinaryCodec, JsonCodec };
    for ( UInt32 c=0; c<2; ++c )
    {
        CORE::CString caseName = CORE::CString( "save, load and the previous copy through " ) + codecs[ c ];
        GUCEF_TESTFW_TESTCASE( caseName.C_String() )
        GUCEF_TESTFW_SKIP_IF( !IsCodecAvailable( codecs[ c ] ), "the data store codec is not available" );
        try
        {
            CScratchInstall install( "StateStore" );
            ASSERT_TRUE( install.IsMounted() );
            TS store( install.GetRoot(), codecs[ c ] );
            ASSERT_TRUE( store.GetStatePath() == install.VfsPath( ".patch/state.json" ) );
            ASSERT_TRUE( store.GetBackupPath() == install.VfsPath( ".patch/state.json.bak" ) );

            // nothing stored: a fresh install, no error
            CInstallState state = StateOf( 99 );
            TS::TLoadSource source = TS::LOADED_NONE;
            ASSERT_TRUE( store.Load( state, source ) );
            ASSERT_TRUE( TS::LOADED_FRESH_INSTALL == source );
            ASSERT_TRUE( state == CInstallState() );

            // the first save has no previous copy
            ASSERT_TRUE( store.Save( StateOf( 1 ) ) );
            ASSERT_TRUE( install.FileExists( ".patch/state.json" ) );
            ASSERT_FALSE( install.FileExists( ".patch/state.json.bak" ) );
            ASSERT_FALSE( install.FileExists( ".patch/state.json.tmp" ) );
            ASSERT_TRUE( store.Load( state, source ) && TS::LOADED_MAIN == source && state == StateOf( 1 ) );

            // the second keeps the first
            ASSERT_TRUE( store.Save( StateOf( 2 ) ) );
            ASSERT_TRUE( store.Load( state, source ) && TS::LOADED_MAIN == source && state == StateOf( 2 ) );
            CORE::CString mainSha;
            ASSERT_TRUE( store.GetStoredSha256( mainSha ) && CORE::IsLowerHexDigest( mainSha, 64 ) );
            CORE::CDynamicBuffer stateBytes;
            ASSERT_TRUE( store.ToBytes( StateOf( 2 ), stateBytes ) );
            ASSERT_TRUE( CVfsDocumentFile::Sha256Hex( stateBytes ) == mainSha );

            // a corrupt main file: the previous copy is used and said so
            ASSERT_TRUE( install.WriteFile( ".patch/state.json", "{ corrupt" ) );
            ASSERT_TRUE( store.Load( state, source ) );
            ASSERT_TRUE( TS::LOADED_BACKUP == source && state == StateOf( 1 ) );

            // a save over a corrupt main file does not replace the sound previous copy with it
            ASSERT_TRUE( store.Save( StateOf( 3 ) ) );
            ASSERT_TRUE( store.Load( state, source ) && TS::LOADED_MAIN == source && state == StateOf( 3 ) );
            ASSERT_TRUE( CORE::DeleteFile( install.DiskPath( ".patch/state.json" ) ) );
            ASSERT_TRUE( store.Load( state, source ) && TS::LOADED_BACKUP == source && state == StateOf( 1 ) );
            ASSERT_FALSE( store.GetStoredSha256( mainSha ) );

            // a main file that parses but does not validate is corrupt too
            CInstallState invalid = StateOf( 4 );
            invalid.manifestSha256 = "not a digest";
            ASSERT_FALSE( store.Save( invalid ) );
            CORE::CDynamicBuffer invalidBytes;
            ASSERT_TRUE( ToBytes( invalid, codecs[ c ], invalidBytes ) );
            ASSERT_TRUE( install.WriteFile( ".patch/state.json", CORE::CString( invalidBytes.AsConstTypePtr< char >(), invalidBytes.GetDataSize() ) ) );
            ASSERT_TRUE( store.Load( state, source ) && TS::LOADED_BACKUP == source && state == StateOf( 1 ) );

            // both corrupt: an error, not a fresh install
            ASSERT_TRUE( install.WriteFile( ".patch/state.json.bak", "also corrupt" ) );
            ASSERT_FALSE( store.Load( state, source ) );
            ASSERT_TRUE( TS::LOADED_NONE == source && state == CInstallState() );

            // a lone corrupt main file is an error as well
            ASSERT_TRUE( CORE::DeleteFile( install.DiskPath( ".patch/state.json.bak" ) ) );
            ASSERT_FALSE( store.Load( state, source ) );

            // the main file missing and the previous copy sound
            ASSERT_TRUE( CORE::DeleteFile( install.DiskPath( ".patch/state.json" ) ) );
            ASSERT_TRUE( store.Save( StateOf( 5 ) ) );
            ASSERT_TRUE( store.Save( StateOf( 6 ) ) );
            ASSERT_TRUE( CORE::DeleteFile( install.DiskPath( ".patch/state.json" ) ) );
            ASSERT_TRUE( store.Load( state, source ) && TS::LOADED_BACKUP == source && state == StateOf( 5 ) );

            // a temporary file left by a cut store changes nothing
            ASSERT_TRUE( install.WriteFile( ".patch/state.json.tmp", "half" ) );
            ASSERT_TRUE( store.Save( StateOf( 7 ) ) );
            ASSERT_TRUE( store.Load( state, source ) && TS::LOADED_MAIN == source && state == StateOf( 7 ) );
            ASSERT_FALSE( install.FileExists( ".patch/state.json.tmp" ) );

            // and one with the name the file system archive gives its temporary file
            ASSERT_TRUE( install.WriteFile( ".patch/state.json.tmp0badc0de", "half" ) );
            ASSERT_TRUE( install.WriteFile( ".patch/state.json.bak.tmp0badc0de", "half" ) );
            ASSERT_TRUE( install.WriteFile( ".patch/other.json.tmp0badc0de", "not ours" ) );
            ASSERT_TRUE( store.Save( StateOf( 8 ) ) );
            ASSERT_TRUE( store.Load( state, source ) && TS::LOADED_MAIN == source && state == StateOf( 8 ) );
            ASSERT_FALSE( install.FileExists( ".patch/state.json.tmp0badc0de" ) );
            ASSERT_FALSE( install.FileExists( ".patch/state.json.bak.tmp0badc0de" ) );
            ASSERT_TRUE( install.FileExists( ".patch/other.json.tmp0badc0de" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
        GUCEF_TESTFW_TESTCASE_END;
    }

    GUCEF_TESTFW_TESTCASE( "VfsDocumentFile: bytes are stored through the atomic store of the VFS, replacing the file, leaving no temporary file" )
    try
    {
        CScratchInstall install( "DocumentFileAtomic" );
        ASSERT_TRUE( install.IsMounted() );
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        const CORE::CString path = install.VfsPath( "docs/deep/state.bin" );

        CORE::CDynamicBuffer first;
        first.CopyFrom( 5, "first" );
        CORE::CDynamicBuffer second;
        second.CopyFrom( 11, "second text" );

        // the directory of the file is made when it is not there
        ASSERT_TRUE( CVfsDocumentFile::StoreBytesAtomically( vfs, path, first ) );
        CORE::CString content;
        ASSERT_TRUE( install.ReadFile( "docs/deep/state.bin", content ) && content == "first" );

        // an existing file is replaced as a whole
        ASSERT_TRUE( CVfsDocumentFile::StoreBytesAtomically( vfs, path, second ) );
        ASSERT_TRUE( install.ReadFile( "docs/deep/state.bin", content ) && content == "second text" );
        CORE::CDynamicBuffer loaded;
        ASSERT_TRUE( CVfsDocumentFile::LOAD_OK == CVfsDocumentFile::LoadBytes( vfs, path, loaded ) && 11 == loaded.GetDataSize() );

        // an empty document is stored too
        CORE::CDynamicBuffer empty;
        ASSERT_TRUE( CVfsDocumentFile::StoreBytesAtomically( vfs, path, empty ) );
        ASSERT_TRUE( install.ReadFile( "docs/deep/state.bin", content ) && content.IsNULLOrEmpty() );
        ASSERT_TRUE( CVfsDocumentFile::StoreBytesAtomically( vfs, path, second ) );

        // nothing but the file is beside it
        VFS::CVFS::TStringVector listed;
        ASSERT_TRUE( vfs.GetFileList( listed, install.VfsPath( "docs/deep" ), false, false, CORE::CString::EmptyStringSet ) );
        ASSERT_TRUE( 1 == listed.size() );

        // the temporary files of a cut store, and only those of this file, are removed
        ASSERT_TRUE( install.WriteFile( "docs/deep/state.bin.tmp", "a" ) );
        ASSERT_TRUE( install.WriteFile( "docs/deep/state.bin.tmp12345678", "b" ) );
        ASSERT_TRUE( install.WriteFile( "docs/deep/state.bin2", "kept" ) );
        ASSERT_TRUE( install.WriteFile( "docs/deep/other.bin.tmp12345678", "kept" ) );
        ASSERT_TRUE( 2 == CVfsDocumentFile::RemoveTempFiles( vfs, path ) );
        ASSERT_FALSE( install.FileExists( "docs/deep/state.bin.tmp" ) || install.FileExists( "docs/deep/state.bin.tmp12345678" ) );
        ASSERT_TRUE( install.FileExists( "docs/deep/state.bin" ) && install.FileExists( "docs/deep/state.bin2" ) && install.FileExists( "docs/deep/other.bin.tmp12345678" ) );
        ASSERT_TRUE( 0 == CVfsDocumentFile::RemoveTempFiles( vfs, path ) );

        // a path no writeable mount serves is refused
        ASSERT_FALSE( CVfsDocumentFile::StoreBytesAtomically( vfs, "/patchtest_not_mounted/state.bin", first ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "a store without a writeable mount fails and a codec that is not there fails" )
    try
    {
        TS nowhere( "patchtest_not_mounted", BinaryCodec );
        ASSERT_FALSE( nowhere.Save( StateOf( 1 ) ) );
        CInstallState state;
        TS::TLoadSource source = TS::LOADED_NONE;
        ASSERT_TRUE( nowhere.Load( state, source ) && TS::LOADED_FRESH_INSTALL == source );

        CScratchInstall install( "StateStoreCodec" );
        ASSERT_TRUE( install.IsMounted() );
        TS noCodec( install.GetRoot(), "no-such-codec" );
        ASSERT_FALSE( noCodec.Save( StateOf( 1 ) ) );
        ASSERT_FALSE( install.FileExists( ".patch/state.json" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;
}

/*-------------------------------------------------------------------------*/
