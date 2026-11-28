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

#include "gucefGUPPACK_CGupPackLayerEntry.h"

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

CGupPackLayerEntry::CGupPackLayerEntry( void )
    : m_path()
    , m_directory( false )
    , m_layer( 0 )
    , m_index( 0 )
    , m_size( 0 )
    , m_hasModificationTime( false )
    , m_modificationTimeMs( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CGupPackLayerEntry::~CGupPackLayerEntry()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CGupPackLayerEntry::GetPath( void ) const
{GUCEF_TRACE;

    return m_path;
}

/*-------------------------------------------------------------------------*/

void
CGupPackLayerEntry::SetPath( const CORE::CString& value )
{GUCEF_TRACE;

    m_path = value;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackLayerEntry::GetDirectory( void ) const
{GUCEF_TRACE;

    return m_directory;
}

/*-------------------------------------------------------------------------*/

void
CGupPackLayerEntry::SetDirectory( bool value )
{GUCEF_TRACE;

    m_directory = value;
}

/*-------------------------------------------------------------------------*/

UInt32
CGupPackLayerEntry::GetLayer( void ) const
{GUCEF_TRACE;

    return m_layer;
}

/*-------------------------------------------------------------------------*/

void
CGupPackLayerEntry::SetLayer( UInt32 value )
{GUCEF_TRACE;

    m_layer = value;
}

/*-------------------------------------------------------------------------*/

UInt32
CGupPackLayerEntry::GetIndex( void ) const
{GUCEF_TRACE;

    return m_index;
}

/*-------------------------------------------------------------------------*/

void
CGupPackLayerEntry::SetIndex( UInt32 value )
{GUCEF_TRACE;

    m_index = value;
}

/*-------------------------------------------------------------------------*/

UInt64
CGupPackLayerEntry::GetSize( void ) const
{GUCEF_TRACE;

    return m_size;
}

/*-------------------------------------------------------------------------*/

void
CGupPackLayerEntry::SetSize( UInt64 value )
{GUCEF_TRACE;

    m_size = value;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackLayerEntry::GetHasModificationTime( void ) const
{GUCEF_TRACE;

    return m_hasModificationTime;
}

/*-------------------------------------------------------------------------*/

void
CGupPackLayerEntry::SetHasModificationTime( bool value )
{GUCEF_TRACE;

    m_hasModificationTime = value;
}

/*-------------------------------------------------------------------------*/

UInt64
CGupPackLayerEntry::GetModificationTimeMs( void ) const
{GUCEF_TRACE;

    return m_modificationTimeMs;
}

/*-------------------------------------------------------------------------*/

void
CGupPackLayerEntry::SetModificationTimeMs( UInt64 value )
{GUCEF_TRACE;

    m_modificationTimeMs = value;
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
