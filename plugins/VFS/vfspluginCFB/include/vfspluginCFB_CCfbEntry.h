/*
 *  vfspluginCFB: Generic GUCEF VFS plugin for Microsoft Compound File Binary containers
 *  Copyright (C) 2002 - 2026.  Dinand Vanvelzen
 *
 *  This library is free software; you can redistribute it and/or
 *  modify it under the terms of the GNU Lesser General Public
 *  License as published by the Free Software Foundation; either
 *  version 2.1 of the License, or (at your option) any later version.
 *
 *  This library is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 *  Lesser General Public License for more details.
 *
 *  You should have received a copy of the GNU Lesser General Public
 *  License along with this library; if not, write to the Free Software
 *  Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA 02111-1307 USA
 */

#ifndef GUCEF_VFSPLUGIN_CFB_CCFBENTRY_H
#define GUCEF_VFSPLUGIN_CFB_CCFBENTRY_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CDATETIME_H
#include "gucefCORE_CDateTime.h"
#define GUCEF_CORE_CDATETIME_H
#endif /* GUCEF_CORE_CDATETIME_H ? */

#ifndef GUCEF_VFSPLUGIN_CFB_MACROS_H
#include "vfspluginCFB_macros.h"
#define GUCEF_VFSPLUGIN_CFB_MACROS_H
#endif /* GUCEF_VFSPLUGIN_CFB_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VFSPLUGIN {
namespace CFB {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  One directory entry of a compound file after the directory tree has been flattened to paths.
 *  Entries are identified by their index in the directory stream: index 0 is the root storage.
 */
class CCfbEntry
{
    public:

    /** Object types of [MS-CFB] 2.6.1 */
    enum EObjectType
    {
        OBJECT_UNALLOCATED = 0,
        OBJECT_STORAGE = 1,
        OBJECT_STREAM = 2,
        OBJECT_ROOT_STORAGE = 5
    };

    CCfbEntry( void )
        : name()
        , objectType( OBJECT_UNALLOCATED )
        , leftSiblingId( 0xFFFFFFFF )
        , rightSiblingId( 0xFFFFFFFF )
        , childId( 0xFFFFFFFF )
        , parentIndex( 0xFFFFFFFF )
        , startSector( 0xFFFFFFFE )
        , size( 0 )
        , isInMiniStream( false )
        , isInTree( false )
        , modifiedTime()
        , children()
        , sectorChain()
    {
    }

    /** Name as stored, in UTF-8, with '/' and '\' replaced by %2F and %5C. Empty for the root storage */
    CORE::CString name;

    EObjectType objectType;
    UInt32 leftSiblingId;
    UInt32 rightSiblingId;
    UInt32 childId;
    UInt32 parentIndex;
    UInt32 startSector;
    UInt64 size;

    /** true for streams below the mini stream cutoff: their sector chain is in mini sectors */
    bool isInMiniStream;

    /** true if the entry is reachable from the root storage */
    bool isInTree;

    CORE::CDateTime modifiedTime;

    /** indexes of the entries in a storage, in the order of the in-order walk of its sibling tree */
    GUCEF::vector< UInt32 > children;

    /** the sectors of the stream data (mini sectors if isInMiniStream) in stream order */
    GUCEF::vector< UInt32 > sectorChain;

    bool IsStorage( void ) const { return OBJECT_STORAGE == objectType || OBJECT_ROOT_STORAGE == objectType; }
    bool IsStream( void ) const { return OBJECT_STREAM == objectType; }
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace CFB */
}; /* namespace VFSPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VFSPLUGIN_CFB_CCFBENTRY_H ? */
