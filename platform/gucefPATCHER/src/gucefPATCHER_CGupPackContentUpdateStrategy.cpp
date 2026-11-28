/*
 *  gucefPATCHER: GUCEF module providing a release distribution and update engine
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

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_SECUREMEMORY_H
#include "gucefCORE_SecureMemory.h"
#define GUCEF_CORE_SECUREMEMORY_H
#endif /* GUCEF_CORE_SECUREMEMORY_H ? */

#ifndef GUCEF_CORE_GUCEFLOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_GUCEFLOGGING_H
#endif /* GUCEF_CORE_GUCEFLOGGING_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKLOADER_H
#include "gucefGUPPACK_CGupPackLoader.h"
#define GUCEF_GUPPACK_CGUPPACKLOADER_H
#endif /* GUCEF_GUPPACK_CGUPPACKLOADER_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKREADER_H
#include "gucefGUPPACK_CGupPackReader.h"
#define GUCEF_GUPPACK_CGUPPACKREADER_H
#endif /* GUCEF_GUPPACK_CGUPPACKREADER_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKNATIVEFILEACCESS_H
#include "gucefGUPPACK_CGupPackNativeFileAccess.h"
#define GUCEF_GUPPACK_CGUPPACKNATIVEFILEACCESS_H
#endif /* GUCEF_GUPPACK_CGUPPACKNATIVEFILEACCESS_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKFILEVOLUMEOPENER_H
#include "gucefGUPPACK_CGupPackFileVolumeOpener.h"
#define GUCEF_GUPPACK_CGUPPACKFILEVOLUMEOPENER_H
#endif /* GUCEF_GUPPACK_CGUPPACKFILEVOLUMEOPENER_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKPACKVERSION_H
#include "gucefGUPPACK_CGupPackPackVersion.h"
#define GUCEF_GUPPACK_CGUPPACKPACKVERSION_H
#endif /* GUCEF_GUPPACK_CGUPPACKPACKVERSION_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKDELTAAPPLIER_H
#include "gucefGUPPACK_CGupPackDeltaApplier.h"
#define GUCEF_GUPPACK_CGUPPACKDELTAAPPLIER_H
#endif /* GUCEF_GUPPACK_CGUPPACKDELTAAPPLIER_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKDELTAGENERATOR_H
#include "gucefGUPPACK_CGupPackDeltaGenerator.h"
#define GUCEF_GUPPACK_CGUPPACKDELTAGENERATOR_H
#endif /* GUCEF_GUPPACK_CGUPPACKDELTAGENERATOR_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKPACKROOTSOURCE_H
#include "gucefGUPPACK_CGupPackPackRootSource.h"
#define GUCEF_GUPPACK_CGUPPACKPACKROOTSOURCE_H
#endif /* GUCEF_GUPPACK_CGUPPACKPACKROOTSOURCE_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKSINGLEFILESINK_H
#include "gucefGUPPACK_CGupPackSingleFileSink.h"
#define GUCEF_GUPPACK_CGUPPACKSINGLEFILESINK_H
#endif /* GUCEF_GUPPACK_CGUPPACKSINGLEFILESINK_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKDELTASETTINGS_H
#include "gucefGUPPACK_CGupPackDeltaSettings.h"
#define GUCEF_GUPPACK_CGUPPACKDELTASETTINGS_H
#endif /* GUCEF_GUPPACK_CGUPPACKDELTASETTINGS_H ? */

#ifndef GUCEF_PATCHER_CRELEASESIGNINGKEY_H
#include "gucefPATCHER_CReleaseSigningKey.h"
#define GUCEF_PATCHER_CRELEASESIGNINGKEY_H
#endif /* GUCEF_PATCHER_CRELEASESIGNINGKEY_H ? */

#ifndef GUCEF_DRN_CDRNCRYPTO_H
#include "gucefDRN_CDRNCrypto.h"
#define GUCEF_DRN_CDRNCRYPTO_H
#endif /* GUCEF_DRN_CDRNCRYPTO_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKUPDATESETTINGS_H
#include "gucefGUPPACK_CGupPackUpdateSettings.h"
#define GUCEF_GUPPACK_CGUPPACKUPDATESETTINGS_H
#endif /* GUCEF_GUPPACK_CGUPPACKUPDATESETTINGS_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKTRUSTPOLICY_H
#include "gucefGUPPACK_CGupPackTrustPolicy.h"
#define GUCEF_GUPPACK_CGUPPACKTRUSTPOLICY_H
#endif /* GUCEF_GUPPACK_CGUPPACKTRUSTPOLICY_H ? */

#include "gucefPATCHER_CGupPackContentUpdateStrategy.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PATCHER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CGupPackContentUpdateStrategy::KindName = "guppack";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static bool
OpenPack( const CORE::CString& nativePath, const GUPPACK::CGupPackTrustPolicy& policy, GUPPACK::TGupPackReaderPtr& reader, CORE::CString& error )
{GUCEF_TRACE;

    CORE::IOAccessPtr file = GUPPACK::CGupPackNativeFileAccess::Make()->OpenForRead( nativePath );
    if ( file.IsNULL() )
    {
        error = "the pack \"" + nativePath + "\" cannot be opened";
        return false;
    }
    reader = GUPPACK::TGupPackReaderPtr( GUCEF_NEW GUPPACK::CGupPackReader() );
    if ( !reader->Load( file, GUPPACK::SGupPackLimits(), &policy, GUPPACK::TGupPackVolumeOpenerPtr( GUCEF_NEW GUPPACK::CGupPackFileVolumeOpener( nativePath ) ) ) )
    {
        error = "the pack \"" + nativePath + "\" is not accepted: " + reader->GetErrorMessage();
        reader = GUPPACK::TGupPackReaderPtr();
        return false;
    }
    if ( reader->GetIndex().IsSplit() )
    {
        error = "the pack \"" + nativePath + "\" is in volumes";
        reader = GUPPACK::TGupPackReaderPtr();
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

static CORE::CString
VersionToText( const GUPPACK::CGupPackVersionId& id )
{GUCEF_TRACE;

    return DRN::CDRNCrypto::ToHex( id.GetDigest(), 32 );
}

/*-------------------------------------------------------------------------*/

static bool
MakePolicy( const CGupPackContentUpdateSettings& settings, GUPPACK::CGupPackTrustPolicy& policy, CORE::CString& error )
{GUCEF_TRACE;

    if ( !settings.IsValid( error ) )
        return false;
    policy = GUPPACK::CGupPackTrustPolicy();
    policy.SetRequiredProfile( settings.requiredProfile );
    for ( size_t i=0; i<settings.trustedPackKeys.size(); ++i )
    {
        UInt8 key[ 32 ];
        CGupPackContentUpdateSettings::ParseKey( settings.trustedPackKeys[ i ], key );
        policy.AddTrustAnchor( key, settings.channel );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

static bool
MakeUpdateSettings( const CGupPackContentUpdateSettings& settings, GUPPACK::CGupPackUpdateSettings& updateSettings, CContentUpdateOutcome& outcome )
{GUCEF_TRACE;

    GUPPACK::CGupPackTrustPolicy policy;
    CORE::CString error;
    if ( !MakePolicy( settings, policy, error ) )
        return outcome.Fail( CContentUpdateOutcome::FAILURE_OTHER, error );
    updateSettings.SetPolicy( policy );
    updateSettings.SetUseWorkers( settings.useWorkers );
    return true;
}

/*-------------------------------------------------------------------------*/

static CContentUpdateOutcome::TFailure
FailureOf( GUPPACK::EGupPackUpdateFailure failure )
{GUCEF_TRACE;

    switch ( failure )
    {
        case GUPPACK::GUPPACK_UPDATE_OK:                     return CContentUpdateOutcome::FAILURE_NONE;
        case GUPPACK::GUPPACK_UPDATE_BASE_UNKNOWN:
        case GUPPACK::GUPPACK_UPDATE_BASE_UNRELATED:
        case GUPPACK::GUPPACK_UPDATE_BASE_WRONG_GENERATION:
        case GUPPACK::GUPPACK_UPDATE_BASE_WRONG_DIGEST:      return CContentUpdateOutcome::FAILURE_BASE_MISMATCH;
        case GUPPACK::GUPPACK_UPDATE_DELTA_REFUSED:
        case GUPPACK::GUPPACK_UPDATE_BLOCK_MISSING:
        case GUPPACK::GUPPACK_UPDATE_NEEDS_KEY:              return CContentUpdateOutcome::FAILURE_DELTA_REFUSED;
        case GUPPACK::GUPPACK_UPDATE_VERIFY_FAILED:          return CContentUpdateOutcome::FAILURE_RESULT_REFUSED;
        case GUPPACK::GUPPACK_UPDATE_IO_ERROR:
        case GUPPACK::GUPPACK_UPDATE_RECOVERY_FAILED:        return CContentUpdateOutcome::FAILURE_IO;
        case GUPPACK::GUPPACK_UPDATE_CANCELLED:              return CContentUpdateOutcome::FAILURE_CANCELLED;
        default:                                    return CContentUpdateOutcome::FAILURE_OTHER;
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CGupPackContentUpdateStrategy::CGupPackContentUpdateStrategy( const CGupPackContentUpdateSettings& settings )
    : IContentUpdateStrategy()
    , m_settings( settings )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CGupPackContentUpdateStrategy::~CGupPackContentUpdateStrategy()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CGupPackContentUpdateStrategy::GetKind( void ) const
{GUCEF_TRACE;

    return KindName;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackContentUpdateStrategy::MakeNativePath( VFS::CVFS& vfs, const CORE::CString& vfsPath, bool forWriting, CORE::CString& nativePath, CContentUpdateOutcome& outcome ) const
{GUCEF_TRACE;

    if ( !vfs.GetNativePath( vfsPath, nativePath, forWriting ) || nativePath.IsNULLOrEmpty() )
        return outcome.Fail( CContentUpdateOutcome::FAILURE_NOT_NATIVE, "the path \"" + vfsPath + "\" is not on a mount that is a directory of the file system" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackContentUpdateStrategy::Identify( VFS::CVFS& vfs, const CORE::CString& vfsPath, CORE::CString& version, CContentUpdateOutcome& outcome )
{GUCEF_TRACE;

    outcome.Clear();
    CORE::CString nativePath;
    if ( !MakeNativePath( vfs, vfsPath, false, nativePath, outcome ) )
        return false;
    GUPPACK::CGupPackTrustPolicy policy;
    CORE::CString error;
    if ( !MakePolicy( m_settings, policy, error ) )
        return outcome.Fail( CContentUpdateOutcome::FAILURE_OTHER, error );
    GUPPACK::TGupPackReaderPtr reader;
    if ( !OpenPack( nativePath, policy, reader, error ) )
        return outcome.Fail( CContentUpdateOutcome::FAILURE_NOT_CONTENT, error );
    GUPPACK::CGupPackVersionId id;
    if ( !GUPPACK::CGupPackPackVersion::Resolve( reader, nativePath, m_settings.useWorkers, id, error ) )
        return outcome.Fail( CContentUpdateOutcome::FAILURE_NOT_CONTENT, error );
    version = VersionToText( id );
    outcome.success = true;
    outcome.fromVersion = version;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackContentUpdateStrategy::ApplyDelta( VFS::CVFS& vfs                           ,
                                           const CORE::CString& installedVfsPath    ,
                                           const CORE::CString& deltaVfsPath        ,
                                           const CORE::CString& outputVfsPath       ,
                                           CContentUpdateOutcome& outcome  )
{GUCEF_TRACE;

    outcome.Clear();
    CORE::CString installed, delta, output;
    if ( !MakeNativePath( vfs, installedVfsPath, false, installed, outcome ) || !MakeNativePath( vfs, deltaVfsPath, false, delta, outcome ) ||
         !MakeNativePath( vfs, outputVfsPath, true, output, outcome ) )
        return false;
    GUPPACK::CGupPackUpdateSettings settings;
    if ( !MakeUpdateSettings( m_settings, settings, outcome ) )
        return false;

    CORE::CString error;
    GUPPACK::TGupPackDeltaReaderPtr reader = GUPPACK::CGupPackDeltaApplier::LoadDelta( delta, settings, error );
    if ( reader.IsNULL() )
        return outcome.Fail( CContentUpdateOutcome::FAILURE_DELTA_REFUSED, error );
    outcome.fromVersion = VersionToText( reader->GetBaseVersion() );
    outcome.toVersion = VersionToText( reader->GetResultVersion() );

    GUPPACK::CGupPackUpdateOutcome updated;
    if ( !GUPPACK::CGupPackDeltaApplier::ApplyToPack( reader, installed, output, settings, updated ) )
    {
        // nothing is left at the output: the work files of the library and a partial output go
        vfs.DeleteFile( outputVfsPath, true );
        return outcome.Fail( FailureOf( updated.GetFailure() ), updated.GetReason() );
    }
    CORE::CResourceMetaData metaData;
    outcome.success = true;
    outcome.failure = CContentUpdateOutcome::FAILURE_NONE;
    if ( vfs.GetFileMetaData( outputVfsPath, metaData ) && metaData.hasResourceSizeInBytes )
        outcome.resultBytes = metaData.resourceSizeInBytes;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackContentUpdateStrategy::Recover( VFS::CVFS& vfs, const CORE::CString& installedVfsPath, CContentUpdateOutcome& outcome )
{GUCEF_TRACE;

    outcome.Clear();
    CORE::CString nativePath;
    if ( !MakeNativePath( vfs, installedVfsPath, true, nativePath, outcome ) )
    {
        // a path that is not a file system path has no journal of the library either
        outcome.Clear();
        outcome.success = true;
        return true;
    }
    GUPPACK::CGupPackUpdateSettings settings;
    if ( !MakeUpdateSettings( m_settings, settings, outcome ) )
        return false;
    GUPPACK::CGupPackUpdateOutcome recovered;
    if ( !GUPPACK::CGupPackDeltaApplier::Recover( nativePath, settings, recovered ) )
        return outcome.Fail( CContentUpdateOutcome::FAILURE_IO, recovered.GetReason() );
    outcome.Clear();
    outcome.success = true;
    switch ( recovered.GetRecovery() )
    {
        case GUPPACK::GUPPACK_RECOVERY_ROLLED_BACK:     outcome.detail = "an update of the pack that was cut was taken back"; break;
        case GUPPACK::GUPPACK_RECOVERY_ROLLED_FORWARD:  outcome.detail = "an update of the pack that was cut was completed"; break;
        case GUPPACK::GUPPACK_RECOVERY_FINISHED:        outcome.detail = "an update of the pack that was cut was finished"; break;
        default: break;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackContentUpdateStrategy::GenerateDelta( VFS::CVFS& vfs                        ,
                                              const CORE::CString& baseVfsPath      ,
                                              const CORE::CString& newVfsPath       ,
                                              const CORE::CString& deltaVfsPath     ,
                                              CContentUpdateOutcome& outcome )
{GUCEF_TRACE;

    outcome.Clear();
    CORE::CString baseNative, newNative, deltaNative;
    if ( !MakeNativePath( vfs, baseVfsPath, false, baseNative, outcome ) || !MakeNativePath( vfs, newVfsPath, false, newNative, outcome ) ||
         !MakeNativePath( vfs, deltaVfsPath, true, deltaNative, outcome ) )
        return false;
    GUPPACK::CGupPackTrustPolicy policy;
    CORE::CString error;
    if ( !MakePolicy( m_settings, policy, error ) )
        return outcome.Fail( CContentUpdateOutcome::FAILURE_OTHER, error );
    GUPPACK::TGupPackReaderPtr baseReader, newReader;
    if ( !OpenPack( baseNative, policy, baseReader, error ) || !OpenPack( newNative, policy, newReader, error ) )
        return outcome.Fail( CContentUpdateOutcome::FAILURE_NOT_CONTENT, error );

    GUPPACK::CGupPackVersionId baseId, newId;
    if ( !GUPPACK::CGupPackPackVersion::Resolve( baseReader, baseNative, m_settings.useWorkers, baseId, error ) ||
         !GUPPACK::CGupPackPackVersion::Resolve( newReader, newNative, m_settings.useWorkers, newId, error ) )
        return outcome.Fail( CContentUpdateOutcome::FAILURE_NOT_CONTENT, error );

    GUPPACK::CGupPackDeltaSettings settings;
    settings.SetInheritFromBase( true );
    settings.SetEmbedResultIndex( true );
    settings.SetUseWorkers( m_settings.useWorkers );
    settings.SetCreatorTool( m_settings.creatorTool );
    if ( !m_settings.signingKeyFile.IsNULLOrEmpty() )
    {
        UInt8 seed[ 32 ];
        CORE::CString publicKeyHex;
        if ( !CReleaseSigningKey::ReadPrivateKeyFile( m_settings.signingKeyFile, seed, publicKeyHex, error ) )
            return outcome.Fail( CContentUpdateOutcome::FAILURE_OTHER, "the signing key of the packs cannot be read: " + error );
        settings.GetBuilder().GetSecurity().SetSign( true );
        settings.GetBuilder().GetSecurity().SetSigningSeed( seed );
        settings.GetBuilder().GetSecurity().SetChannel( m_settings.channel );
        settings.GetBuilder().GetSecurity().SetClaimedProfile( m_settings.requiredProfile );
        CORE::SecureWipe( seed, sizeof( seed ) );
    }

    GUPPACK::CGupPackPackRootSource baseRoot( baseReader, "base" );
    GUPPACK::CGupPackPackRootSource newRoot( newReader, "result" );
    GUPPACK::CGupPackSingleFileSink sink( deltaNative );
    GUPPACK::CGupPackDeltaGenerator generator;
    GUPPACK::CGupPackDeltaStatistics statistics;
    if ( !generator.Generate( baseRoot, newRoot, settings, sink, statistics ) )
    {
        vfs.DeleteFile( deltaVfsPath, true );
        return outcome.Fail( CContentUpdateOutcome::FAILURE_OTHER, generator.GetErrorMessage() );
    }
    CORE::CResourceMetaData metaData;
    outcome.success = true;
    outcome.failure = CContentUpdateOutcome::FAILURE_NONE;
    outcome.fromVersion = VersionToText( baseId );
    outcome.toVersion = VersionToText( newId );
    if ( vfs.GetFileMetaData( deltaVfsPath, metaData ) && metaData.hasResourceSizeInBytes )
        outcome.deltaBytes = metaData.resourceSizeInBytes;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackContentUpdateStrategy::EvaluateMaintenance( VFS::CVFS& vfs, const CORE::CString& installedVfsPath, bool& wanted, CContentUpdateOutcome& outcome )
{GUCEF_TRACE;

    // a pack that the engine updated is one pack: the update writes a whole new pack, so there are no layers to merge
    // (GUPPACK::CGupPackCompactionPolicy judges a chain of layers, which a product that keeps layers beside the pack has)
    wanted = false;
    outcome.Clear();
    outcome.success = true;
    outcome.detail = "the pack has no layers";
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PATCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
