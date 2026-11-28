/*
 *  vfspluginGUPPACK: GUCEF VFS plugin for the guppack asset package format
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

#include "vfspluginGUPPACK_CGupPackMemoryStateStore.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VFSPLUGIN {
namespace GUPPACK {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

static CORE::CString
KeyText( const UInt8* key16 )
{
    static const char* hex = "0123456789abcdef";
    char text[ 33 ];
    for ( UInt32 i = 0; i < 16; ++i )
    {
        text[ i * 2 ] = hex[ key16[ i ] >> 4 ];
        text[ i * 2 + 1 ] = hex[ key16[ i ] & 0x0F ];
    }
    text[ 32 ] = '\0';
    return CORE::CString( text );
}

/*-------------------------------------------------------------------------*/

CGupPackMemoryStateStore::CGupPackMemoryStateStore( void )
    : IGupPackStateStore()
    , m_lock()
    , m_records()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CGupPackMemoryStateStore::~CGupPackMemoryStateStore()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CGupPackMemoryStateStore::GetHighWater( const UInt8* key16, UInt64& value )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    TRecordMap::const_iterator i = m_records.find( KeyText( key16 ) );
    if ( i == m_records.end() )
        return false;
    value = (*i).second;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackMemoryStateStore::RaiseHighWater( const UInt8* key16, UInt64 value )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    UInt64& record = m_records[ KeyText( key16 ) ];
    if ( value > record )
        record = value;
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace VFSPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
