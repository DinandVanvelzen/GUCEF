/*
 *  gucefPRODMAN: GUCEF module providing product management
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

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CLONEABLES_H
#include "cloneables.h"
#define GUCEF_CORE_CLONEABLES_H
#endif /* GUCEF_CORE_CLONEABLES_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_PATCHER_CVFSDOCUMENTFILE_H
#include "gucefPATCHER_CVfsDocumentFile.h"
#define GUCEF_PATCHER_CVFSDOCUMENTFILE_H
#endif /* GUCEF_PATCHER_CVFSDOCUMENTFILE_H ? */

#ifndef GUCEF_PATCHER_CINSTALLSTATESTORE_H
#include "gucefPATCHER_CInstallStateStore.h"
#define GUCEF_PATCHER_CINSTALLSTATESTORE_H
#endif /* GUCEF_PATCHER_CINSTALLSTATESTORE_H ? */

#ifndef GUCEF_PATCHER_CRELEASEREPOSITORY_H
#include "gucefPATCHER_CReleaseRepository.h"
#define GUCEF_PATCHER_CRELEASEREPOSITORY_H
#endif /* GUCEF_PATCHER_CRELEASEREPOSITORY_H ? */

#ifndef GUCEF_PATCHER_CRELEASEDOCUMENTRULES_H
#include "gucefPATCHER_CReleaseDocumentRules.h"
#define GUCEF_PATCHER_CRELEASEDOCUMENTRULES_H
#endif /* GUCEF_PATCHER_CRELEASEDOCUMENTRULES_H ? */

#ifndef GUCEF_PRODMAN_CPRODUCTDOCUMENTRULES_H
#include "gucefPRODMAN_CProductDocumentRules.h"
#define GUCEF_PRODMAN_CPRODUCTDOCUMENTRULES_H
#endif /* GUCEF_PRODMAN_CPRODUCTDOCUMENTRULES_H ? */

#include "gucefPRODMAN_CInstalledProducts.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PRODMAN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CEvent CInstalledProducts::ChangedEvent = "GUCEF::PRODMAN::CInstalledProducts::ChangedEvent";
const CORE::CString CInstalledProducts::FormatName = "gucef-prodman-installed-v1";
const CORE::CString CInstalledProducts::BackupSuffix = ".bak";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
CInstalledProducts::RegisterEvents( void )
{GUCEF_TRACE;

    ChangedEvent.Initialize();
}

/*-------------------------------------------------------------------------*/

CInstalledProducts::CInstalledProducts( VFS::CVFS& vfs, const CORE::CString& registryVfsPath, CORE::PulseGeneratorPtr pulseGenerator )
    : CORE::CTSGNotifier( pulseGenerator, true, false )
    , m_vfs( &vfs )
    , m_registryPath( PATCHER::CReleaseRepository::NormaliseVfsPath( registryVfsPath ) )
    , m_codecName( "json" )
    , m_autoSave( true )
    , m_dirty( false )
    , m_lastStoreError()
    , m_catalogueSequence( 0 )
    , m_records()
    , m_lock()
{GUCEF_TRACE;

    RegisterEvents();
}

/*-------------------------------------------------------------------------*/

CInstalledProducts::CInstalledProducts( VFS::CVFS& vfs, const CORE::CString& registryVfsPath )
    : CORE::CTSGNotifier( CORE::CCoreGlobal::Instance()->GetPulseGenerator(), true, false )
    , m_vfs( &vfs )
    , m_registryPath( PATCHER::CReleaseRepository::NormaliseVfsPath( registryVfsPath ) )
    , m_codecName( "json" )
    , m_autoSave( true )
    , m_dirty( false )
    , m_lastStoreError()
    , m_catalogueSequence( 0 )
    , m_records()
    , m_lock()
{GUCEF_TRACE;

    RegisterEvents();
}

/*-------------------------------------------------------------------------*/

CInstalledProducts::~CInstalledProducts()
{GUCEF_TRACE;

    SignalUpcomingDestruction();
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CInstalledProducts::GetRegistryPath( void ) const
{GUCEF_TRACE;

    return m_registryPath;
}

/*-------------------------------------------------------------------------*/

void
CInstalledProducts::SetCodec( const CORE::CString& codecName )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_codecName = codecName;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CInstalledProducts::GetCodec( void ) const
{GUCEF_TRACE;

    return m_codecName;
}

/*-------------------------------------------------------------------------*/

void
CInstalledProducts::SetAutoSave( bool autoSave )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_autoSave = autoSave;
}

/*-------------------------------------------------------------------------*/

bool
CInstalledProducts::IsAutoSave( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_autoSave;
}

/*-------------------------------------------------------------------------*/

bool
CInstalledProducts::ToBytes( CORE::CDynamicBuffer& bytes ) const
{GUCEF_TRACE;

    CORE::CDataNode root;
    root.SetAttribute( "format", FormatName );
    PATCHER::CReleaseDocumentRules::WriteUInt64( root, "catalogueSequence", m_catalogueSequence );
    CORE::CDataNode* list = root.AddChild( "products", GUCEF_DATATYPE_ARRAY );
    if ( GUCEF_NULL == list )
        return false;
    CORE::CDataNodeSerializableSettings settings;
    for ( TRecordMap::const_iterator i = m_records.begin(); i != m_records.end(); ++i )
    {
        CORE::CDataNode* node = list->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL == node || !(*i).second.Serialize( *node, settings ) )
            return false;
    }
    return PATCHER::CVfsDocumentFile::NodeToBytes( root, m_codecName, bytes );
}

/*-------------------------------------------------------------------------*/

bool
CInstalledProducts::FromBytes( const CORE::CDynamicBuffer& bytes, TRecordMap& records, UInt64& catalogueSequence ) const
{GUCEF_TRACE;

    records.clear();
    catalogueSequence = 0;
    CORE::CDataNode root;
    if ( !PATCHER::CVfsDocumentFile::BytesToNode( bytes, m_codecName, root ) )
        return false;
    if ( FormatName != PATCHER::CReleaseDocumentRules::ReadString( root, "format" ) )
        return false;
    if ( !PATCHER::CReleaseDocumentRules::ReadUInt64( root, "catalogueSequence", false, 0, catalogueSequence ) )
        return false;
    const CORE::CDataNode* list = root.FindChild( "products" );
    if ( GUCEF_NULL == list )
        return true;
    if ( list->GetNrOfDirectChildNodes() > CProductDocumentRules::MaxRegisteredInstalls )
        return false;
    CORE::CDataNodeSerializableSettings settings;
    for ( CORE::CDataNode::const_iterator i = list->ConstBegin(); i != list->ConstEnd(); ++i )
    {
        CInstalledProduct record;
        CORE::CString::StringVector problems;
        if ( GUCEF_NULL == (*i) || !record.Deserialize( *(*i), settings ) )
        {
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "InstalledProducts: A record of \"" << m_registryPath << "\" cannot be read and is skipped" );
            continue;
        }
        record.Validate( "record", problems );
        if ( !problems.empty() )
        {
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "InstalledProducts: A record of \"" << m_registryPath << "\" is skipped: " << CProductDocumentRules::JoinProblems( problems, 2 ) );
            continue;
        }
        records[ record.GetProductId() ] = record;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CInstalledProducts::LoadFile( const CORE::CString& path, TRecordMap& records, UInt64& catalogueSequence, bool& isThere ) const
{GUCEF_TRACE;

    isThere = false;
    CORE::CDynamicBuffer bytes;
    const PATCHER::CVfsDocumentFile::TLoadResult loaded = PATCHER::CVfsDocumentFile::LoadBytes( *m_vfs, path, bytes );
    if ( PATCHER::CVfsDocumentFile::LOAD_MISSING == loaded )
        return false;
    isThere = true;
    return PATCHER::CVfsDocumentFile::LOAD_OK == loaded && FromBytes( bytes, records, catalogueSequence );
}

/*-------------------------------------------------------------------------*/

bool
CInstalledProducts::Load( TLoadSource& source )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    TRecordMap records;
    UInt64 sequence = 0;
    bool mainThere = false;
    bool backupThere = false;
    source = LOADED_NONE;
    if ( LoadFile( m_registryPath, records, sequence, mainThere ) )
        source = LOADED_MAIN;
    else
    if ( LoadFile( m_registryPath + BackupSuffix, records, sequence, backupThere ) )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, "InstalledProducts: The registry \"" << m_registryPath << "\" is " << ( mainThere ? "corrupt" : "gone" ) << ", the previous copy is used" );
        source = LOADED_BACKUP;
    }
    else
    if ( !mainThere && !backupThere )
        source = LOADED_FRESH;

    if ( LOADED_NONE == source )
    {
        m_records.clear();
        m_catalogueSequence = 0;
        m_lastStoreError = "the registry \"" + m_registryPath + "\" and its previous copy cannot be used";
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "InstalledProducts: " << m_lastStoreError );
        return false;
    }
    m_records = records;
    m_catalogueSequence = LOADED_FRESH == source ? 0 : sequence;
    m_lastStoreError.Clear();
    m_dirty = LOADED_BACKUP == source;
    lock.EarlyUnlock();
    Changed( CORE::CString::Empty );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CInstalledProducts::SaveLocked( void )
{GUCEF_TRACE;

    CORE::CDynamicBuffer bytes;
    if ( !ToBytes( bytes ) )
    {
        m_lastStoreError = "the registry cannot be written with the codec \"" + m_codecName + "\"";
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "InstalledProducts: " << m_lastStoreError );
        return false;
    }

    // the sound registry that is replaced becomes the previous copy; a corrupt one must not replace a good previous copy
    CORE::CDynamicBuffer current;
    if ( PATCHER::CVfsDocumentFile::LOAD_OK == PATCHER::CVfsDocumentFile::LoadBytes( *m_vfs, m_registryPath, current ) )
    {
        TRecordMap records;
        UInt64 sequence = 0;
        if ( FromBytes( current, records, sequence ) && !PATCHER::CVfsDocumentFile::StoreBytesAtomically( *m_vfs, m_registryPath + BackupSuffix, current ) )
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "InstalledProducts: The previous copy of \"" << m_registryPath << "\" cannot be kept" );
    }
    if ( !PATCHER::CVfsDocumentFile::StoreBytesAtomically( *m_vfs, m_registryPath, bytes ) )
    {
        m_lastStoreError = "the registry \"" + m_registryPath + "\" cannot be stored";
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "InstalledProducts: " << m_lastStoreError );
        return false;
    }
    PATCHER::CVfsDocumentFile::RemoveTempFiles( *m_vfs, m_registryPath );
    PATCHER::CVfsDocumentFile::RemoveTempFiles( *m_vfs, m_registryPath + BackupSuffix );
    m_lastStoreError.Clear();
    m_dirty = false;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CInstalledProducts::Save( void )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return SaveLocked();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CInstalledProducts::GetLastStoreError( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_lastStoreError;
}

/*-------------------------------------------------------------------------*/

bool
CInstalledProducts::IsDirty( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_dirty;
}

/*-------------------------------------------------------------------------*/

void
CInstalledProducts::Changed( const CORE::CString& productId )
{GUCEF_TRACE;

    CORE::TCloneableString data( productId );
    NotifyObserversFromThread( ChangedEvent, &data );
}

/*-------------------------------------------------------------------------*/

UInt32
CInstalledProducts::GetCount( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return (UInt32) m_records.size();
}

/*-------------------------------------------------------------------------*/

bool
CInstalledProducts::Contains( const CORE::CString& productId ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_records.find( productId ) != m_records.end();
}

/*-------------------------------------------------------------------------*/

bool
CInstalledProducts::Find( const CORE::CString& productId, CInstalledProduct& record ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    TRecordMap::const_iterator i = m_records.find( productId );
    if ( i == m_records.end() )
        return false;
    record = (*i).second;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CInstalledProducts::GetAll( GUCEF::vector< CInstalledProduct >& records ) const
{GUCEF_TRACE;

    records.clear();
    MT::CScopeMutex lock( m_lock );
    for ( TRecordMap::const_iterator i = m_records.begin(); i != m_records.end(); ++i )
        records.push_back( (*i).second );
}

/*-------------------------------------------------------------------------*/

void
CInstalledProducts::GetProductIds( CORE::CString::StringVector& productIds ) const
{GUCEF_TRACE;

    productIds.clear();
    MT::CScopeMutex lock( m_lock );
    for ( TRecordMap::const_iterator i = m_records.begin(); i != m_records.end(); ++i )
        productIds.push_back( (*i).first );
}

/*-------------------------------------------------------------------------*/

bool
CInstalledProducts::Set( const CInstalledProduct& record )
{GUCEF_TRACE;

    CORE::CString::StringVector problems;
    record.Validate( "record", problems );
    if ( !problems.empty() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "InstalledProducts: A record is refused: " << CProductDocumentRules::JoinProblems( problems, 2 ) );
        return false;
    }
    {
        MT::CScopeMutex lock( m_lock );
        if ( m_records.size() >= CProductDocumentRules::MaxRegisteredInstalls && m_records.find( record.GetProductId() ) == m_records.end() )
            return false;
        TRecordMap::iterator existing = m_records.find( record.GetProductId() );
        if ( existing != m_records.end() && (*existing).second == record )
            return true;
        m_records[ record.GetProductId() ] = record;
        m_dirty = true;
        if ( m_autoSave )
            SaveLocked();
    }
    Changed( record.GetProductId() );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CInstalledProducts::Remove( const CORE::CString& productId )
{GUCEF_TRACE;

    {
        MT::CScopeMutex lock( m_lock );
        if ( 0 == m_records.erase( productId ) )
            return false;
        m_dirty = true;
        if ( m_autoSave )
            SaveLocked();
    }
    Changed( productId );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CInstalledProducts::Clear( void )
{GUCEF_TRACE;

    {
        MT::CScopeMutex lock( m_lock );
        m_records.clear();
        m_dirty = true;
        if ( m_autoSave )
            SaveLocked();
    }
    Changed( CORE::CString::Empty );
}

/*-------------------------------------------------------------------------*/

bool
CInstalledProducts::SetState( const CORE::CString& productId, const CORE::CString& stateName, const CORE::CString& lastError )
{GUCEF_TRACE;

    {
        MT::CScopeMutex lock( m_lock );
        TRecordMap::iterator i = m_records.find( productId );
        if ( i == m_records.end() )
            return false;
        if ( (*i).second.GetState() == stateName && (*i).second.GetLastError() == lastError )
            return true;
        (*i).second.SetState( stateName );
        (*i).second.SetLastError( lastError );
        m_dirty = true;
        if ( m_autoSave )
            SaveLocked();
    }
    Changed( productId );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CInstalledProducts::RecordCheck( const CORE::CString& productId, UInt64 checkedUtcMs )
{GUCEF_TRACE;

    {
        MT::CScopeMutex lock( m_lock );
        TRecordMap::iterator i = m_records.find( productId );
        if ( i == m_records.end() )
            return false;
        (*i).second.SetLastCheckUtc( checkedUtcMs );
        m_dirty = true;
        if ( m_autoSave )
            SaveLocked();
    }
    Changed( productId );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CInstalledProducts::SetPaused( const CORE::CString& productId, bool paused )
{GUCEF_TRACE;

    {
        MT::CScopeMutex lock( m_lock );
        TRecordMap::iterator i = m_records.find( productId );
        if ( i == m_records.end() )
            return false;
        if ( (*i).second.GetPaused() == paused )
            return true;
        (*i).second.SetPaused( paused );
        m_dirty = true;
        if ( m_autoSave )
            SaveLocked();
    }
    Changed( productId );
    return true;
}

/*-------------------------------------------------------------------------*/

UInt64
CInstalledProducts::GetCatalogueSequence( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_catalogueSequence;
}

/*-------------------------------------------------------------------------*/

bool
CInstalledProducts::RecordCatalogueSequence( UInt64 sequence )
{GUCEF_TRACE;

    {
        MT::CScopeMutex lock( m_lock );
        if ( sequence < m_catalogueSequence )
            return false;
        if ( sequence == m_catalogueSequence )
            return true;
        m_catalogueSequence = sequence;
        m_dirty = true;
        if ( m_autoSave )
            SaveLocked();
    }
    Changed( CORE::CString::Empty );
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CInstalledProducts::ReconstructFromRoots( const CORE::CString::StringVector& installRoots, const CProductCatalogue* catalogue, CORE::CString::StringVector* recovered )
{GUCEF_TRACE;

    UInt32 count = 0;
    if ( GUCEF_NULL != recovered )
        recovered->clear();
    for ( size_t r=0; r<installRoots.size(); ++r )
    {
        const CORE::CString root = PATCHER::CReleaseRepository::NormaliseVfsPath( installRoots[ r ] );
        PATCHER::CInstallStateStore store( root, m_codecName );
        PATCHER::CInstallState state;
        PATCHER::CInstallStateStore::TLoadSource stateSource = PATCHER::CInstallStateStore::LOADED_NONE;
        if ( !store.Load( state, stateSource ) )
        {
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "InstalledProducts: The install state at \"" << root << "\" cannot be read, the install is not recovered" );
            continue;
        }
        if ( PATCHER::CInstallStateStore::LOADED_FRESH_INSTALL == stateSource || !state.HasInstalledRelease() || state.IsExternal() )
            continue;
        if ( GUCEF_NULL != catalogue && !catalogue->HasProduct( state.product ) )
        {
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "InstalledProducts: The install at \"" << root << "\" is of the product \"" << state.product << "\", which the catalogue does not list" );
            continue;
        }

        CInstalledProduct record;
        if ( !Find( state.product, record ) )
        {
            record.SetProductId( state.product );
            record.SetInstallRoot( root );
            record.SetState( "ready" );
        }
        record.SetChannel( state.channel );
        record.SetInstalledSequence( state.sequence );
        record.SetInstalledVersion( state.version );
        if ( Set( record ) )
        {
            ++count;
            if ( GUCEF_NULL != recovered )
                recovered->push_back( state.product );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "InstalledProducts: Recovered \"" << state.product << "\" sequence " << state.sequence << " from the install at \"" << root << "\"" );
        }
    }
    return count;
}

/*-------------------------------------------------------------------------*/

UInt32
CInstalledProducts::ScanInstallRoots( const CORE::CString& baseVfsPath, CORE::CString::StringVector& installRoots ) const
{GUCEF_TRACE;

    installRoots.clear();
    const CORE::CString base = PATCHER::CReleaseRepository::NormaliseVfsPath( baseVfsPath );
    CORE::CString::StringVector candidates;
    candidates.push_back( base );
    CORE::CString::StringVector listed;
    if ( m_vfs->GetDirList( listed, base, false, false, CORE::CString::Empty ) )
    {
        CORE::CString::StringVector names;
        PATCHER::CReleaseRepository::MakeRelativeList( listed, base, names );
        for ( size_t i=0; i<names.size(); ++i )
            if ( !names[ i ].IsNULLOrEmpty() )
                candidates.push_back( PATCHER::CReleaseRepository::JoinVfsPath( base, names[ i ] ) );
    }
    for ( size_t i=0; i<candidates.size(); ++i )
    {
        PATCHER::CInstallStateStore store( candidates[ i ], m_codecName );
        if ( m_vfs->FileExists( store.GetStatePath() ) || m_vfs->FileExists( store.GetBackupPath() ) )
            installRoots.push_back( candidates[ i ] );
    }
    return (UInt32) installRoots.size();
}

/*-------------------------------------------------------------------------*/

bool
CInstalledProducts::LoadOrReconstruct( const CORE::CString::StringVector& scanBases, const CProductCatalogue* catalogue, TLoadSource& source, UInt32& recovered )
{GUCEF_TRACE;

    recovered = 0;
    const bool loaded = Load( source );
    // a registry that came from the previous copy may lack the newest install, one that is gone lacks all of them
    if ( !loaded || LOADED_BACKUP == source || LOADED_FRESH == source )
    {
        CORE::CString::StringVector roots;
        for ( size_t i=0; i<scanBases.size(); ++i )
        {
            CORE::CString::StringVector found;
            ScanInstallRoots( scanBases[ i ], found );
            for ( size_t f=0; f<found.size(); ++f )
                if ( !CProductDocumentRules::Contains( roots, found[ f ] ) )
                    roots.push_back( found[ f ] );
        }
        recovered = ReconstructFromRoots( roots, catalogue );
        if ( recovered > 0 || !loaded )
            Save();
    }
    return loaded || recovered > 0;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CInstalledProducts::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::PRODMAN::CInstalledProducts";
    return classTypeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
