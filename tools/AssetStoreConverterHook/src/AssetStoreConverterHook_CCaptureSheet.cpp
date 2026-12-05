/*
 *  AssetStoreConverterHook: a contact sheet with what was captured on it
 *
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

#include <string.h>

#include "AssetStoreConverterHook_CCaptureSheet.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETSTORECONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CCaptureSheet::CCaptureSheet( void )
    : png()
    , info( GUCEF_DATATYPE_OBJECT )
    , owners()
{GUCEF_TRACE;

    info.SetName( "info" );
}

/*-------------------------------------------------------------------------*/

void
CCaptureSheet::Clear( void )
{GUCEF_TRACE;

    png.Clear( true );
    info.Clear();
    info.SetName( "info" );
    info.SetNodeType( GUCEF_DATATYPE_OBJECT );
    owners.clear();
}

/*-------------------------------------------------------------------------*/

bool
CCaptureSheet::IsPng( const CORE::CDynamicBuffer& buffer )
{GUCEF_TRACE;

    static const UInt8 signature[ 8 ] = { 0x89, 'P', 'N', 'G', 0x0D, 0x0A, 0x1A, 0x0A };
    return buffer.GetDataSize() > sizeof( signature ) && 0 == memcmp( buffer.GetConstBufferPtr(), signature, sizeof( signature ) );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORECONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
