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

#include <string.h>

#include "gucefGUPPACK_CGupPackRootEntry.h"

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

CGupPackRootEntry::CGupPackRootEntry( void )
    : m_path()
    , m_directory( false )
    , m_size( 0 )
    , m_modificationTimeMs( 0 )
    , m_attributes( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CGupPackRootEntry::CGupPackRootEntry( const CGupPackRootEntry& src )
    : m_path( src.m_path )
    , m_directory( src.m_directory )
    , m_size( src.m_size )
    , m_modificationTimeMs( src.m_modificationTimeMs )
    , m_attributes( src.m_attributes )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CGupPackRootEntry&
CGupPackRootEntry::operator=( const CGupPackRootEntry& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        m_path = src.m_path;
        m_directory = src.m_directory;
        m_size = src.m_size;
        m_modificationTimeMs = src.m_modificationTimeMs;
        m_attributes = src.m_attributes;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

CGupPackRootEntry::~CGupPackRootEntry()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CGupPackRootEntry::GetPath( void ) const
{GUCEF_TRACE;

    return m_path;
}

/*-------------------------------------------------------------------------*/

void
CGupPackRootEntry::SetPath( const CORE::CString& value )
{GUCEF_TRACE;

    m_path = value;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackRootEntry::GetDirectory( void ) const
{GUCEF_TRACE;

    return m_directory;
}

/*-------------------------------------------------------------------------*/

void
CGupPackRootEntry::SetDirectory( bool value )
{GUCEF_TRACE;

    m_directory = value;
}

/*-------------------------------------------------------------------------*/

UInt64
CGupPackRootEntry::GetSize( void ) const
{GUCEF_TRACE;

    return m_size;
}

/*-------------------------------------------------------------------------*/

void
CGupPackRootEntry::SetSize( UInt64 value )
{GUCEF_TRACE;

    m_size = value;
}

/*-------------------------------------------------------------------------*/

UInt64
CGupPackRootEntry::GetModificationTimeMs( void ) const
{GUCEF_TRACE;

    return m_modificationTimeMs;
}

/*-------------------------------------------------------------------------*/

void
CGupPackRootEntry::SetModificationTimeMs( UInt64 value )
{GUCEF_TRACE;

    m_modificationTimeMs = value;
}

/*-------------------------------------------------------------------------*/

UInt32
CGupPackRootEntry::GetAttributes( void ) const
{GUCEF_TRACE;

    return m_attributes;
}

/*-------------------------------------------------------------------------*/

void
CGupPackRootEntry::SetAttributes( UInt32 value )
{GUCEF_TRACE;

    m_attributes = value;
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
