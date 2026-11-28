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


#ifndef GUCEF_PATCHER_CINSTALLSTATESTORE_H
#define GUCEF_PATCHER_CINSTALLSTATESTORE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PATCHER_CINSTALLSTATE_H
#include "gucefPATCHER_CInstallState.h"
#define GUCEF_PATCHER_CINSTALLSTATE_H
#endif /* GUCEF_PATCHER_CINSTALLSTATE_H ? */

#ifndef GUCEF_PATCHER_CVFSDOCUMENTFILE_H
#include "gucefPATCHER_CVfsDocumentFile.h"
#define GUCEF_PATCHER_CVFSDOCUMENTFILE_H
#endif /* GUCEF_PATCHER_CVFSDOCUMENTFILE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PATCHER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Where the install state of an install is kept: <install root>/.patch/state.json, through the VFS. A save replaces
 *  the file atomically and first keeps the state it replaces, when that one is sound, as state.json.bak. A load falls
 *  back to that copy when the main file is corrupt or missing, and says which one it used. No file at all is a fresh
 *  install: an empty state, which is no error.
 *
 *  The install root is a path of the VFS in a writeable mount whose archive renames atomically.
 */
class GUCEF_PATCHER_EXPORT_CPP CInstallStateStore
{
    public:

    static const CORE::CString StateFileName;       /**< "state.json" */
    static const CORE::CString BackupSuffix;        /**< ".bak" */
    static const CORE::CString DefaultCodec;        /**< "json" */

    enum TLoadSource
    {
        LOADED_NONE = 0         ,   /**< nothing could be used: a file is there but neither copy can be read */
        LOADED_MAIN             ,   /**< from state.json */
        LOADED_BACKUP           ,   /**< from state.json.bak: the main file is corrupt or missing */
        LOADED_FRESH_INSTALL        /**< neither file is there: an empty state */
    };

    CInstallStateStore( void );

    explicit CInstallStateStore( const CORE::CString& installRoot, const CORE::CString& codecName = DefaultCodec );

    virtual ~CInstallStateStore();

    void SetInstallRoot( const CORE::CString& installRoot );

    const CORE::CString& GetInstallRoot( void ) const;

    /** The data store codec of the files; "json" by default */
    void SetCodec( const CORE::CString& codecName );

    const CORE::CString& GetCodec( void ) const;

    /** <install root>/.patch/state.json */
    CORE::CString GetStatePath( void ) const;

    /** <install root>/.patch/state.json.bak */
    CORE::CString GetBackupPath( void ) const;

    /**
     *  Loads the state. A state that the codec or CInstallState refuses, or that does not validate, is corrupt.
     *  False only when a file is there and neither copy is sound; the state is then empty
     */
    bool Load( CInstallState& state, TLoadSource& source ) const;

    /** Saves the state atomically, keeping the sound state it replaces as the backup copy. False for an invalid state */
    bool Save( const CInstallState& state );

    /** Save() of bytes made by ToBytes() */
    bool SaveBytes( const CORE::CDynamicBuffer& stateBytes );

    /** The bytes Save() would store */
    bool ToBytes( const CInstallState& state, CORE::CDynamicBuffer& bytes ) const;

    /** The SHA-256 of the bytes of the main file; false when it is not there */
    bool GetStoredSha256( CORE::CString& sha256Hex ) const;

    static const char* LoadSourceToString( TLoadSource source );

    private:

    bool LoadSound( const CORE::CString& path, CInstallState& state, CVfsDocumentFile::TLoadResult& result ) const;

    CORE::CString m_installRoot;
    CORE::CString m_codecName;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PATCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PATCHER_CINSTALLSTATESTORE_H ? */
