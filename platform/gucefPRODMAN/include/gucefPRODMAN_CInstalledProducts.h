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

#ifndef GUCEF_PRODMAN_CINSTALLEDPRODUCTS_H
#define GUCEF_PRODMAN_CINSTALLEDPRODUCTS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_CORE_CTSGNOTIFIER_H
#include "CTSGNotifier.h"
#define GUCEF_CORE_CTSGNOTIFIER_H
#endif /* GUCEF_CORE_CTSGNOTIFIER_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_PRODMAN_CINSTALLEDPRODUCT_H
#include "gucefPRODMAN_CInstalledProduct.h"
#define GUCEF_PRODMAN_CINSTALLEDPRODUCT_H
#endif /* GUCEF_PRODMAN_CINSTALLEDPRODUCT_H ? */

#ifndef GUCEF_PRODMAN_CPRODUCTCATALOGUE_H
#include "gucefPRODMAN_CProductCatalogue.h"
#define GUCEF_PRODMAN_CPRODUCTCATALOGUE_H
#endif /* GUCEF_PRODMAN_CPRODUCTCATALOGUE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PRODMAN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The registry of installed products (gucefPRODMAN design section 3.2): per product the install root, channel,
 *  installed sequence and version, store ownership, last check, state and last error (CInstalledProduct), and the
 *  highest catalogue sequence accepted (the anti-rollback key of the catalogue). It is the only mutable state of the
 *  launcher besides its settings.
 *
 *  Stored as JSON (the data store codec is a setting) at a path of the VFS, normally in the appdata mount. The
 *  registry is per user for the Launcher and per machine for the update service: the same class with another path.
 *
 *  Atomic: every store goes through CVFS::StoreAsFileAtomically (a temporary file beside the target, synced, renamed
 *  over it), so a reader sees the old registry or the new one and a crash leaves at most a temporary file. A store keeps
 *  the sound registry it replaces as "<path>.bak".
 *
 *  Self-healing: Load() falls back to the previous copy when the registry is corrupt or gone, and the registry can be
 *  rebuilt from the installs themselves: every install root holds the install state of gucefPATCHER
 *  (".patch/state.json", PATCHER::CInstallStateStore), which names product, channel, sequence and version. See
 *  ReconstructFromRoots() and ScanInstallRoots(); LoadOrReconstruct() does the whole sequence. A reconstructed record
 *  lacks what only the registry knew (update policy, pause, store ownership): it takes the defaults, the next store
 *  detection and check fill it in.
 *
 *  Threading: every function is safe from any thread. ChangedEvent is mailed to the pulse generator given, so
 *  observers run on the owner's pulse; the data of the event is the product id (empty for a change of the registry as
 *  a whole). A change is stored at once when auto save is on (the default); a failed store is logged, reported by
 *  GetLastStoreError() and tried again with the next change, the memory stays the truth meanwhile.
 */
class GUCEF_PRODMAN_PUBLIC_CPP CInstalledProducts : public CORE::CTSGNotifier
{
    public:

    static const CORE::CEvent ChangedEvent;         /**< CORE::TCloneableString: the product id, empty for the registry as a whole */

    static void RegisterEvents( void );

    static const CORE::CString FormatName;          /**< "gucef-prodman-installed-v1" */
    static const CORE::CString BackupSuffix;        /**< ".bak" */

    /** Where Load() found the registry */
    enum TLoadSource
    {
        LOADED_NONE = 0     ,   /**< a file is there but neither it nor its previous copy can be used: the registry is empty */
        LOADED_MAIN         ,
        LOADED_BACKUP       ,   /**< the registry was corrupt or gone: the previous copy was used */
        LOADED_FRESH            /**< no registry and no previous copy: a first run, the registry is empty */
    };

    /** @param vfs the VFS the registry file is in; @param registryVfsPath the path of the file, in a writeable mount of a file system */
    CInstalledProducts( VFS::CVFS& vfs, const CORE::CString& registryVfsPath, CORE::PulseGeneratorPtr pulseGenerator );

    /** The same on the pulse generator of the core */
    CInstalledProducts( VFS::CVFS& vfs, const CORE::CString& registryVfsPath );

    virtual ~CInstalledProducts();

    const CORE::CString& GetRegistryPath( void ) const;

    /** The data store codec of the file; "json" by default */
    void SetCodec( const CORE::CString& codecName );

    const CORE::CString& GetCodec( void ) const;

    /** Whether every change is stored at once; default true */
    void SetAutoSave( bool autoSave );

    bool IsAutoSave( void ) const;

    /**
     *  Reads the registry: the file, else the previous copy, else nothing (a first run). The records held are replaced.
     *  False only for LOADED_NONE
     */
    bool Load( TLoadSource& source );

    /** Stores the registry atomically, keeping the sound one it replaces as the previous copy */
    bool Save( void );

    /** The reason the latest store or load failed; empty when it worked */
    CORE::CString GetLastStoreError( void ) const;

    /** Whether the memory holds changes that no store has written yet (a failed store, or auto save off) */
    bool IsDirty( void ) const;

    UInt32 GetCount( void ) const;

    bool Contains( const CORE::CString& productId ) const;

    bool Find( const CORE::CString& productId, CInstalledProduct& record ) const;

    /** The records in the order of their product ids */
    void GetAll( GUCEF::vector< CInstalledProduct >& records ) const;

    void GetProductIds( CORE::CString::StringVector& productIds ) const;

    /** Adds or replaces the record of its product; false for a record that does not validate */
    bool Set( const CInstalledProduct& record );

    /** Removes the record; false when there is none */
    bool Remove( const CORE::CString& productId );

    void Clear( void );

    /** Sets the state and the last error of the record of the product; false when there is none. An unchanged state raises no event and stores nothing */
    bool SetState( const CORE::CString& productId, const CORE::CString& stateName, const CORE::CString& lastError );

    bool RecordCheck( const CORE::CString& productId, UInt64 checkedUtcMs );

    bool SetPaused( const CORE::CString& productId, bool paused );

    /** The highest catalogue sequence that was accepted, 0 for none */
    UInt64 GetCatalogueSequence( void ) const;

    /** Records an accepted catalogue sequence; it only rises. False for a lower one */
    bool RecordCatalogueSequence( UInt64 sequence );

    /**
     *  Makes records from the install state of install roots (VFS paths): every root with an installed release gives
     *  its product, channel, sequence and version. Roots without install state, with an unreadable one, with an
     *  external install or with a product the catalogue does not know (when a catalogue is given) are skipped. A product
     *  that has a record keeps it and gets the facts of the install state.
     *
     *  @param recovered receives the product ids that were recovered, may be GUCEF_NULL
     *  @return the number of products recovered
     */
    UInt32 ReconstructFromRoots( const CORE::CString::StringVector& installRoots, const CProductCatalogue* catalogue, CORE::CString::StringVector* recovered = GUCEF_NULL );

    /**
     *  The install roots below a directory of the VFS: the directory itself and each directory directly below it that holds
     *  an install state ".patch/state.json" or its previous copy
     */
    UInt32 ScanInstallRoots( const CORE::CString& baseVfsPath, CORE::CString::StringVector& installRoots ) const;

    /**
     *  Load(), and when no registry could be used (neither file) ReconstructFromRoots() over the install roots found
     *  below the base directories, then a Save(). The whole self-healing sequence of a start. False only when nothing at
     *  all could be loaded or recovered while files were there
     */
    bool LoadOrReconstruct( const CORE::CString::StringVector& scanBases, const CProductCatalogue* catalogue, TLoadSource& source, UInt32& recovered );

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    typedef GUCEF::map< CORE::CString, CInstalledProduct > TRecordMap;

    bool ToBytes( CORE::CDynamicBuffer& bytes ) const;
    bool FromBytes( const CORE::CDynamicBuffer& bytes, TRecordMap& records, UInt64& catalogueSequence ) const;
    bool LoadFile( const CORE::CString& path, TRecordMap& records, UInt64& catalogueSequence, bool& isThere ) const;
    bool SaveLocked( void );
    void Changed( const CORE::CString& productId );

    CInstalledProducts( const CInstalledProducts& src );                /**< not implemented */
    CInstalledProducts& operator=( const CInstalledProducts& src );     /**< not implemented */

    VFS::CVFS* m_vfs;
    CORE::CString m_registryPath;
    CORE::CString m_codecName;
    bool m_autoSave;
    bool m_dirty;
    CORE::CString m_lastStoreError;
    UInt64 m_catalogueSequence;
    TRecordMap m_records;
    mutable MT::CMutex m_lock;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PRODMAN_CINSTALLEDPRODUCTS_H ? */
