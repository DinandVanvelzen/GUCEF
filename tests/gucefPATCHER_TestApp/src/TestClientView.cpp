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

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_CDATETIME_H
#include "gucefCORE_CDateTime.h"
#define GUCEF_CORE_CDATETIME_H
#endif /* GUCEF_CORE_CDATETIME_H ? */

#ifndef GUCEF_CORE_CPULSEGENERATOR_H
#include "gucefCORE_CPulseGenerator.h"
#define GUCEF_CORE_CPULSEGENERATOR_H
#endif /* GUCEF_CORE_CPULSEGENERATOR_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_PATCHER_CCHANNELPOINTER_H
#include "gucefPATCHER_CChannelPointer.h"
#define GUCEF_PATCHER_CCHANNELPOINTER_H
#endif /* GUCEF_PATCHER_CCHANNELPOINTER_H ? */

#ifndef GUCEF_PATCHER_CKEYSTATEMENTSTORE_H
#include "gucefPATCHER_CKeyStatementStore.h"
#define GUCEF_PATCHER_CKEYSTATEMENTSTORE_H
#endif /* GUCEF_PATCHER_CKEYSTATEMENTSTORE_H ? */

#ifndef GUCEF_PATCHER_CKEYSTATEMENTRESOLVER_H
#include "gucefPATCHER_CKeyStatementResolver.h"
#define GUCEF_PATCHER_CKEYSTATEMENTRESOLVER_H
#endif /* GUCEF_PATCHER_CKEYSTATEMENTRESOLVER_H ? */

#ifndef GUCEF_PATCHER_CRELEASEBLOBIO_H
#include "gucefPATCHER_CReleaseBlobIO.h"
#define GUCEF_PATCHER_CRELEASEBLOBIO_H
#endif /* GUCEF_PATCHER_CRELEASEBLOBIO_H ? */

#ifndef GUCEF_PATCHER_CREPOSITORYLAYOUT_H
#include "gucefPATCHER_CRepositoryLayout.h"
#define GUCEF_PATCHER_CREPOSITORYLAYOUT_H
#endif /* GUCEF_PATCHER_CREPOSITORYLAYOUT_H ? */

#include "TestPatcherUtils.h"
#include "TestPublisherFixture.h"
#include "TestClientView.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace PatcherTest {

using namespace GUCEF;
using namespace GUCEF::PATCHER;

/*-------------------------------------------------------------------------*/

CClientView::CClientView( const CORE::CString& name )
    : m_view( "View" + name )
    , m_manifest()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const CReleaseManifest&
CClientView::GetManifest( void ) const
{GUCEF_TRACE;

    return m_manifest;
}

/*-------------------------------------------------------------------------*/

bool
CClientView::Prepare( const CReleaseRepository& repository   ,
                      const CORE::CString& product           ,
                      const CORE::CString& channel           ,
                      const CTrustedKeySet& keys             ,
                      bool useStatements                     ,
                      CORE::CString& error                   )
{GUCEF_TRACE;

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    if ( !m_view.IsMounted() )
    {
        error = "the view cannot be mounted";
        return false;
    }

    CTrustedKeySet trusted( keys );
    if ( useStatements )
    {
        CKeyStatementStore statements( repository );
        CKeyStatementResolver::SReport report;
        CKeyStatementResolver::Resolve( statements, trusted, 0, report );
    }
    const UInt64 now = CORE::CDateTime::NowUTCDateTime().ToUnixEpochBasedTicksInMillisecs();

    CORE::CString pointerPath;
    CRepositoryLayout::GetPointerPath( product, channel, pointerPath );
    CSignedDocument signedPointer;
    bool hasSignature = false;
    if ( !repository.ReadSignedDocument( pointerPath, signedPointer, hasSignature, error ) )
        return false;
    CSignedDocument::TVerifyResult verified = signedPointer.Verify( CSignedDocument::DOCUMENTKIND_POINTER, trusted, now );
    if ( CSignedDocument::VERIFY_OK != verified )
    {
        error = "the pointer is refused: " + CORE::CString( CSignedDocument::VerifyResultToString( verified ) );
        return false;
    }
    CChannelPointer pointer;
    if ( !CReleaseRepository::DocumentFromBytes( signedPointer.GetDocument(), "json", pointer ) || !pointer.IsValid() )
    {
        error = "the pointer is not valid";
        return false;
    }

    CORE::CString manifestPath;
    CRepositoryLayout::GetManifestPath( product, pointer.manifestName, manifestPath );
    CSignedDocument signedManifest;
    if ( !repository.ReadSignedDocument( manifestPath, signedManifest, hasSignature, error ) )
        return false;
    verified = signedManifest.Verify( CSignedDocument::DOCUMENTKIND_MANIFEST, trusted, now );
    if ( CSignedDocument::VERIFY_OK != verified )
    {
        error = "the manifest is refused: " + CORE::CString( CSignedDocument::VerifyResultToString( verified ) );
        return false;
    }
    if ( !CReleaseRepository::DocumentFromBytes( signedManifest.GetDocument(), "json", m_manifest ) || !m_manifest.IsValid() ||
         !pointer.IsConsistentWith( m_manifest, CReleaseRepository::Sha256Hex( signedManifest.GetDocument() ) ) )
    {
        error = "the manifest is not valid or the pointer does not agree with it";
        return false;
    }

    // the files, from the blobs of the repository
    for ( size_t c=0; c<m_manifest.components.size(); ++c )
    {
        for ( size_t f=0; f<m_manifest.components[ c ].files.size(); ++f )
        {
            const CReleaseFileEntry& entry = m_manifest.components[ c ].files[ f ];
            CORE::CString blobPath;
            CRepositoryLayout::GetBlobPath( entry.blob, entry.encoding, blobPath );
            const CORE::CString parent = CReleaseDocumentRules::GetParentPath( entry.path );
            if ( !parent.IsNULLOrEmpty() && !m_view.Dir().DirExists( parent ) && !m_view.Dir().MakeDir( parent ) )
            {
                error = "the directory of " + entry.path + " cannot be made";
                return false;
            }
            const CORE::CString target = m_view.Dir().VfsPath( entry.path );
            const CORE::CString source = repository.GetVfsPath( blobPath );
            bool ok = false;
            if ( entry.encoding == CReleaseFileEntry::EncodingZlib )
            {
                CORE::CString decodeError;
                ok = CReleaseBlobIO::ZlibDecodeFile( vfs, source, target, 64 * 1024, decodeError );
            }
            else
                ok = vfs.CopyFileContent( source, target, true );
            if ( !ok )
            {
                error = "the file " + entry.path + " cannot be made from its blob";
                return false;
            }
        }
    }

    // the delta files of the packs, where the release view serves them
    for ( size_t c=0; c<m_manifest.components.size(); ++c )
    {
        for ( size_t p=0; p<m_manifest.components[ c ].packs.size(); ++p )
        {
            const TReleasePackDeltaVector& deltas = m_manifest.components[ c ].packs[ p ].deltas;
            for ( size_t d=0; d<deltas.size(); ++d )
            {
                const CReleaseFileEntry& entry = deltas[ d ].file;
                const CORE::CString parent = CReleaseDocumentRules::GetParentPath( entry.path );
                if ( !parent.IsNULLOrEmpty() && !m_view.Dir().DirExists( parent ) && !m_view.Dir().MakeDir( parent ) )
                {
                    error = "the directory of " + entry.path + " cannot be made";
                    return false;
                }
                CORE::CString blobPath;
                CRepositoryLayout::GetBlobPath( entry.blob, entry.encoding, blobPath );
                if ( !vfs.CopyFileContent( repository.GetVfsPath( blobPath ), m_view.Dir().VfsPath( entry.path ), true ) )
                {
                    error = "the delta file " + entry.path + " cannot be made from its blob";
                    return false;
                }
            }
        }
    }

    const CORE::CString documents = m_view.Dir().VfsPath( CProductUpdater::ReleaseDocumentDir );
    if ( !vfs.DirExists( documents ) && !vfs.CreateDir( documents ) )
    {
        error = "the document directory of the view cannot be made";
        return false;
    }
    if ( !vfs.StoreAsFileAtomically( documents + '/' + CProductUpdater::ManifestFileName, signedManifest.GetDocument(), true ) ||
         !vfs.StoreAsFileAtomically( documents + '/' + CProductUpdater::PointerFileName, signedPointer.GetDocument(), true ) )
    {
        error = "the documents of the view cannot be written";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CClientView::UpdateInstall( CScratchInstall& install, CProductUpdater::SJobResult& result )
{GUCEF_TRACE;

    CORE::PulseGeneratorPtr pulse( CORE::CPulseGenerator::CreateSharedObj() );
    CProductUpdater updater( pulse );
    CProductUpdaterSettings settings;
    settings.installRoot = install.GetRoot();
    settings.applyMode = CApplyJournal::MODE_IN_PLACE;
    settings.cpuThreadPoolName = "patcher.test.cpu";
    settings.ioThreadPoolName = "patcher.test.io";
    settings.jobThreadPoolName = "patcher.test.job";
    settings.freeSpaceMarginBytes = 0;
    settings.sources.push_back( m_view.GetPrefix() );
    updater.SetSettings( settings );
    const bool ok = updater.Update( result );
    for ( UInt32 i=0; i<100000 && updater.HasMail(); ++i )
        pulse->ForceDirectPulse();
    return ok;
}

/*-------------------------------------------------------------------------*/

bool
CClientView::UpdateInstall( CScratchInstall& install, CProductUpdater::SJobResult& result, const CContentUpdateRegistry* registry, const CPackDeltaSettings& packDelta )
{GUCEF_TRACE;

    CORE::PulseGeneratorPtr pulse( CORE::CPulseGenerator::CreateSharedObj() );
    CProductUpdater updater( pulse );
    CProductUpdaterSettings settings;
    settings.installRoot = install.GetRoot();
    settings.applyMode = CApplyJournal::MODE_IN_PLACE;
    settings.cpuThreadPoolName = "patcher.test.cpu";
    settings.ioThreadPoolName = "patcher.test.io";
    settings.jobThreadPoolName = "patcher.test.job";
    settings.freeSpaceMarginBytes = 0;
    settings.sources.push_back( m_view.GetPrefix() );
    settings.packDelta = packDelta;
    updater.SetSettings( settings );
    updater.SetContentUpdateRegistry( registry );
    const bool ok = updater.Update( result );
    for ( UInt32 i=0; i<100000 && updater.HasMail(); ++i )
        pulse->ForceDirectPulse();
    return ok;
}

/*-------------------------------------------------------------------------*/

bool
CClientView::RepairInstall( CScratchInstall& install, CProductUpdater::SJobResult& result, const CContentUpdateRegistry* registry, const CPackDeltaSettings& packDelta )
{GUCEF_TRACE;

    CORE::PulseGeneratorPtr pulse( CORE::CPulseGenerator::CreateSharedObj() );
    CProductUpdater updater( pulse );
    CProductUpdaterSettings settings;
    settings.installRoot = install.GetRoot();
    settings.applyMode = CApplyJournal::MODE_IN_PLACE;
    settings.cpuThreadPoolName = "patcher.test.cpu";
    settings.ioThreadPoolName = "patcher.test.io";
    settings.jobThreadPoolName = "patcher.test.job";
    settings.freeSpaceMarginBytes = 0;
    settings.sources.push_back( m_view.GetPrefix() );
    settings.packDelta = packDelta;
    updater.SetSettings( settings );
    updater.SetContentUpdateRegistry( registry );
    const bool ok = updater.Repair( result );
    for ( UInt32 i=0; i<100000 && updater.HasMail(); ++i )
        pulse->ForceDirectPulse();
    return ok;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CClientView::GetDeltaDiskPath( const CORE::CString& blob )
{GUCEF_TRACE;

    return m_view.Dir().DiskPath( CReleasePackDelta::MakeViewPath( blob ) );
}

/*-------------------------------------------------------------------------*/

bool
CClientView::InstallHoldsRelease( const CScratchInstall& install, CORE::CString& error ) const
{GUCEF_TRACE;

    for ( size_t c=0; c<m_manifest.components.size(); ++c )
    {
        for ( size_t f=0; f<m_manifest.components[ c ].files.size(); ++f )
        {
            const CReleaseFileEntry& entry = m_manifest.components[ c ].files[ f ];
            const CORE::CString diskPath = install.DiskPath( entry.path );
            if ( !CORE::FileExists( diskPath ) )
            {
                error = entry.path + " is not in the install";
                return false;
            }
            if ( CORE::FileSize( diskPath ) != entry.size || Sha256OfFile( diskPath ) != entry.sha256 )
            {
                error = entry.path + " has other content than the release";
                return false;
            }
        }
    }
    return true;
}

} /* namespace PatcherTest */

/*-------------------------------------------------------------------------*/
