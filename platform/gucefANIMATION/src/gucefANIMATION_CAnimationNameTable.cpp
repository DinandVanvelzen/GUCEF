/*
 *  gucefANIMATION: GUCEF module providing skeletal animation: skeletons, poses, clips and retargeting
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

#ifndef GUCEF_MT_COBJECTSCOPELOCK_H
#include "gucefMT_CObjectScopeLock.h"
#define GUCEF_MT_COBJECTSCOPELOCK_H
#endif /* GUCEF_MT_COBJECTSCOPELOCK_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "gucefANIMATION_CAnimationNameTable.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CAnimationNameTable::CAnimationNameTable( void )
    : m_lock()
    , m_ids()
    , m_count()
{GUCEF_TRACE;

    for ( UInt32 i=0; i<MaxBlocks; ++i )
        m_blocks[ i ] = GUCEF_NULL;
    m_count.Store( 0, MT::MEMORDER_RELEASE );
}

/*-------------------------------------------------------------------------*/

CAnimationNameTable::~CAnimationNameTable()
{GUCEF_TRACE;

    for ( UInt32 i=0; i<MaxBlocks; ++i )
    {
        delete[] m_blocks[ i ];
        m_blocks[ i ] = GUCEF_NULL;
    }
}

/*-------------------------------------------------------------------------*/

UInt32
CAnimationNameTable::GetOrAddId( const CORE::CString& name )
{GUCEF_TRACE;

    if ( name.IsNULLOrEmpty() )
        return InvalidId;

    MT::CObjectScopeLock lock( &m_lock );
    TNameToIdMap::const_iterator existing = m_ids.find( name );
    if ( existing != m_ids.end() )
        return (*existing).second;

    const UInt32 index = m_count.Load( MT::MEMORDER_RELAXED );
    if ( index >= BlockSize * MaxBlocks )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "AnimationNameTable: The table is full, no id for \"" << name << "\"" );
        return InvalidId;
    }
    CORE::CString*& block = m_blocks[ index / BlockSize ];
    if ( GUCEF_NULL == block )
        block = new CORE::CString[ BlockSize ];
    block[ index % BlockSize ] = name;

    const UInt32 id = index + 1;
    m_ids[ name ] = id;
    m_count.Store( id, MT::MEMORDER_RELEASE );      // publishes the block pointer and the name
    return id;
}

/*-------------------------------------------------------------------------*/

UInt32
CAnimationNameTable::FindId( const CORE::CString& name ) const
{GUCEF_TRACE;

    MT::CObjectScopeLock lock( &m_lock );
    TNameToIdMap::const_iterator existing = m_ids.find( name );
    return existing != m_ids.end() ? (*existing).second : InvalidId;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CAnimationNameTable::GetName( UInt32 id ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( InvalidId == id || id > m_count.Load( MT::MEMORDER_ACQUIRE ) )
        return CORE::CString::Empty;
    const UInt32 index = id - 1;
    return m_blocks[ index / BlockSize ][ index % BlockSize ];
}

/*-------------------------------------------------------------------------*/

UInt32
CAnimationNameTable::GetCount( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_count.Load( MT::MEMORDER_ACQUIRE );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
