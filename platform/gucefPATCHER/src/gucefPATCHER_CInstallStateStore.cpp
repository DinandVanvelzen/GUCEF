/*
 *  gucefPATCHER: GUCEF module providing release distribution and update services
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

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#include "gucefPATCHER_CInstallStateStore.h"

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

const CORE::CString CInstallStateStore::StateFileName = "state.json";
const CORE::CString CInstallStateStore::BackupSuffix = ".bak";
const CORE::CString CInstallStateStore::DefaultCodec = "json";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CInstallStateStore::CInstallStateStore( void )
    : m_installRoot()
    , m_codecName( DefaultCodec )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CInstallStateStore::CInstallStateStore( const CORE::CString& installRoot, const CORE::CString& codecName )
    : m_installRoot( installRoot )
    , m_codecName( codecName )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CInstallStateStore::~CInstallStateStore()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CInstallStateStore::SetInstallRoot( const CORE::CString& installRoot )
{GUCEF_TRACE;

    m_installRoot = installRoot;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CInstallStateStore::GetInstallRoot( void ) const
{GUCEF_TRACE;

    return m_installRoot;
}

/*-------------------------------------------------------------------------*/

void
CInstallStateStore::SetCodec( const CORE::CString& codecName )
{GUCEF_TRACE;

    m_codecName = codecName;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CInstallStateStore::GetCodec( void ) const
{GUCEF_TRACE;

    return m_codecName;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CInstallStateStore::GetStatePath( void ) const
{GUCEF_TRACE;

    CORE::CString root = m_installRoot;
    while ( root.Length() > 0 && '/' == root[ root.Length()-1 ] )
        root = root.CutChars( 1, false );
    return root + '/' + CReleaseDocumentRules::ReservedTopLevelSegment + '/' + StateFileName;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CInstallStateStore::GetBackupPath( void ) const
{GUCEF_TRACE;

    return GetStatePath() + BackupSuffix;
}

/*-------------------------------------------------------------------------*/

bool
CInstallStateStore::LoadSound( const CORE::CString& path, CInstallState& state, CVfsDocumentFile::TLoadResult& result ) const
{GUCEF_TRACE;

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    CInstallState loaded;
    result = CVfsDocumentFile::Load( vfs, path, m_codecName, loaded );
    if ( CVfsDocumentFile::LOAD_OK != result )
        return false;
    if ( !loaded.IsValid() )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "InstallStateStore: The install state \"" << path << "\" does not validate" );
        result = CVfsDocumentFile::LOAD_CORRUPT;
        return false;
    }
    state = loaded;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CInstallStateStore::Load( CInstallState& state, TLoadSource& source ) const
{GUCEF_TRACE;

    state = CInstallState();
    source = LOADED_NONE;

    CVfsDocumentFile::TLoadResult mainResult = CVfsDocumentFile::LOAD_MISSING;
    if ( LoadSound( GetStatePath(), state, mainResult ) )
    {
        source = LOADED_MAIN;
        return true;
    }

    CVfsDocumentFile::TLoadResult backupResult = CVfsDocumentFile::LOAD_MISSING;
    if ( LoadSound( GetBackupPath(), state, backupResult ) )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, "InstallStateStore: The install state \"" << GetStatePath() << "\" is " <<
            CVfsDocumentFile::LoadResultToString( mainResult ) << ", using the previous copy \"" << GetBackupPath() << "\"" );
        source = LOADED_BACKUP;
        return true;
    }

    state = CInstallState();
    if ( CVfsDocumentFile::LOAD_MISSING == mainResult && CVfsDocumentFile::LOAD_MISSING == backupResult )
    {
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "InstallStateStore: No install state at \"" << GetStatePath() << "\": a fresh install" );
        source = LOADED_FRESH_INSTALL;
        return true;
    }

    GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "InstallStateStore: The install state \"" << GetStatePath() << "\" is " <<
        CVfsDocumentFile::LoadResultToString( mainResult ) << " and its previous copy is " << CVfsDocumentFile::LoadResultToString( backupResult ) );
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CInstallStateStore::ToBytes( const CInstallState& state, CORE::CDynamicBuffer& bytes ) const
{GUCEF_TRACE;

    if ( !state.IsValid() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "InstallStateStore: Refusing to store an install state that does not validate" );
        return false;
    }
    return CVfsDocumentFile::ToBytes( state, m_codecName, bytes );
}

/*-------------------------------------------------------------------------*/

bool
CInstallStateStore::Save( const CInstallState& state )
{GUCEF_TRACE;

    CORE::CDynamicBuffer bytes;
    if ( !ToBytes( state, bytes ) )
        return false;
    return SaveBytes( bytes );
}

/*-------------------------------------------------------------------------*/

bool
CInstallStateStore::SaveBytes( const CORE::CDynamicBuffer& stateBytes )
{GUCEF_TRACE;

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();

    // the state that is replaced becomes the previous copy, but only a sound one: a corrupt main file must not
    // replace a good previous copy
    CORE::CDynamicBuffer currentBytes;
    if ( CVfsDocumentFile::LOAD_OK == CVfsDocumentFile::LoadBytes( vfs, GetStatePath(), currentBytes ) )
    {
        CInstallState current;
        if ( CVfsDocumentFile::FromBytes( currentBytes, m_codecName, current ) && current.IsValid() )
        {
            if ( !CVfsDocumentFile::StoreBytesAtomically( vfs, GetBackupPath(), currentBytes ) )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "InstallStateStore: Failed to keep the previous copy \"" << GetBackupPath() << "\"" );
                return false;
            }
        }
    }

    if ( !CVfsDocumentFile::StoreBytesAtomically( vfs, GetStatePath(), stateBytes ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "InstallStateStore: Failed to store the install state \"" << GetStatePath() << "\"" );
        return false;
    }

    // what an earlier store that was cut short left beside the files
    CVfsDocumentFile::RemoveTempFiles( vfs, GetStatePath() );
    CVfsDocumentFile::RemoveTempFiles( vfs, GetBackupPath() );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CInstallStateStore::GetStoredSha256( CORE::CString& sha256Hex ) const
{GUCEF_TRACE;

    sha256Hex.Clear();
    CORE::CDynamicBuffer bytes;
    if ( CVfsDocumentFile::LOAD_OK != CVfsDocumentFile::LoadBytes( VFS::CVfsGlobal::Instance()->GetVfs(), GetStatePath(), bytes ) )
        return false;
    sha256Hex = CVfsDocumentFile::Sha256Hex( bytes );
    return true;
}

/*-------------------------------------------------------------------------*/

const char*
CInstallStateStore::LoadSourceToString( TLoadSource source )
{GUCEF_TRACE;

    switch ( source )
    {
        case LOADED_NONE:           return "none";
        case LOADED_MAIN:           return "main";
        case LOADED_BACKUP:         return "backup";
        case LOADED_FRESH_INSTALL:  return "freshInstall";
        default:                    return "unknown";
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PATCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
