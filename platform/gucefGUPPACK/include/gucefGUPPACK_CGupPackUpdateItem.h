/*
 *  gucefGUPPACK: GUCEF library for the guppack asset package format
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

#ifndef GUCEF_GUPPACK_CGUPPACKUPDATEITEM_H
#define GUCEF_GUPPACK_CGUPPACKUPDATEITEM_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GUPPACK_ETYPES_H
#include "gucefGUPPACK_ETypes.h"
#define GUCEF_GUPPACK_ETYPES_H
#endif /* GUCEF_GUPPACK_ETYPES_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUPPACK {

/** What the switch of an update does with one file */
enum EGupPackUpdateItemKind
{
    GUPPACK_ITEM_ADD = 0,               /**< the file did not exist: it is moved into place */
    GUPPACK_ITEM_REPLACE_ATOMIC,        /**< the only file of the update: a rename over the old one, which is gone then */
    GUPPACK_ITEM_REPLACE,               /**< the old file is moved to the backup, then the new one is moved into place */
    GUPPACK_ITEM_REMOVE                 /**< the old file is moved to the backup and nothing takes its place */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  One file that the switch of an update moves: a new file that is installed, a file that is replaced (the old one is kept
 *  until the update is committed) or a file that is removed. A record of the journal of the update.
 */
class GUCEF_GUPPACK_EXPORT_CPP CGupPackUpdateItem
{
    public:

    CGupPackUpdateItem( void );

    ~CGupPackUpdateItem();

    /** what the switch does with the file */
    EGupPackUpdateItemKind GetKind( void ) const;
    void SetKind( EGupPackUpdateItemKind value );

    /** where the file is when the update is done */
    const CORE::CString& GetFinalPath( void ) const;
    void SetFinalPath( const CORE::CString& value );

    /** where the new file is made before the switch; empty for a file that is removed */
    const CORE::CString& GetStagePath( void ) const;
    void SetStagePath( const CORE::CString& value );

    /** where the old file waits until the update is committed; empty for a file that is added or replaced atomically */
    const CORE::CString& GetBackupPath( void ) const;
    void SetBackupPath( const CORE::CString& value );

    /** the size that the new file has, which a recovery checks before it completes the switch */
    UInt64 GetSize( void ) const;
    void SetSize( UInt64 value );

    private:

    EGupPackUpdateItemKind m_kind;
    CORE::CString m_finalPath;
    CORE::CString m_stagePath;
    CORE::CString m_backupPath;
    UInt64 m_size;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUPPACK_CGUPPACKUPDATEITEM_H ? */
