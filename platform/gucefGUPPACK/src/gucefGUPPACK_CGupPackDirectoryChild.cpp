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


#include "gucefGUPPACK_CGupPackDirectoryChild.h"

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

CGupPackDirectoryChild::CGupPackDirectoryChild( void )
    : m_name()
    , m_isDirectory( false )
    , m_entryId( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CGupPackDirectoryChild::CGupPackDirectoryChild( const CORE::CString& name, bool isDirectory, UInt32 entryId )
    : m_name( name )
    , m_isDirectory( isDirectory )
    , m_entryId( entryId )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CGupPackDirectoryChild::GetName( void ) const
{GUCEF_TRACE;

    return m_name;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackDirectoryChild::IsDirectory( void ) const
{GUCEF_TRACE;

    return m_isDirectory;
}

/*-------------------------------------------------------------------------*/

UInt32
CGupPackDirectoryChild::GetEntryId( void ) const
{GUCEF_TRACE;

    return m_entryId;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
