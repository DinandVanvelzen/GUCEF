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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "gucefGUPPACK_CGupPackUpdateItem.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUPPACK {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CGupPackUpdateItem::CGupPackUpdateItem( void )
    : m_kind( GUPPACK_ITEM_ADD )
    , m_finalPath()
    , m_stagePath()
    , m_backupPath()
    , m_size( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CGupPackUpdateItem::~CGupPackUpdateItem()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

EGupPackUpdateItemKind
CGupPackUpdateItem::GetKind( void ) const
{GUCEF_TRACE;

    return m_kind;
}

/*-------------------------------------------------------------------------*/

void
CGupPackUpdateItem::SetKind( EGupPackUpdateItemKind value )
{GUCEF_TRACE;

    m_kind = value;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CGupPackUpdateItem::GetFinalPath( void ) const
{GUCEF_TRACE;

    return m_finalPath;
}

/*-------------------------------------------------------------------------*/

void
CGupPackUpdateItem::SetFinalPath( const CORE::CString& value )
{GUCEF_TRACE;

    m_finalPath = value;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CGupPackUpdateItem::GetStagePath( void ) const
{GUCEF_TRACE;

    return m_stagePath;
}

/*-------------------------------------------------------------------------*/

void
CGupPackUpdateItem::SetStagePath( const CORE::CString& value )
{GUCEF_TRACE;

    m_stagePath = value;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CGupPackUpdateItem::GetBackupPath( void ) const
{GUCEF_TRACE;

    return m_backupPath;
}

/*-------------------------------------------------------------------------*/

void
CGupPackUpdateItem::SetBackupPath( const CORE::CString& value )
{GUCEF_TRACE;

    m_backupPath = value;
}

/*-------------------------------------------------------------------------*/

UInt64
CGupPackUpdateItem::GetSize( void ) const
{GUCEF_TRACE;

    return m_size;
}

/*-------------------------------------------------------------------------*/

void
CGupPackUpdateItem::SetSize( UInt64 value )
{GUCEF_TRACE;

    m_size = value;
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
