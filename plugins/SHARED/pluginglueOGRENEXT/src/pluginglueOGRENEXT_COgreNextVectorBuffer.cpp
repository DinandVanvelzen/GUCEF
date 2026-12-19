/*
 *  pluginglueOGRENEXT: Support library of the OgreNext plugin set: OgreNext Root setup, log, plugin loading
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

#include <Vao/OgreVaoManager.h>
#include <Vao/OgreReadOnlyBufferPacked.h>

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "pluginglueOGRENEXT_COgreNextVectorBuffer.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const UInt32 FloatsPerValue = 4;
const UInt32 BytesPerValue = FloatsPerValue * sizeof( Float32 );

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

COgreNextVectorBuffer::COgreNextVectorBuffer( UInt32 defaultSize, UInt32 initialCapacity )
    : m_vaoManager( GUCEF_NULL )
    , m_buffer( GUCEF_NULL )
    , m_defaultSize( defaultSize > 0 ? defaultSize : 1 )
    , m_end( m_defaultSize )
    , m_usedSize( 0 )
    , m_changedStart( 0 )
    , m_changedEnd( m_defaultSize )
    , m_values()
    , m_freeRanges()
{GUCEF_TRACE;

    m_values.resize( ( initialCapacity > m_defaultSize ? initialCapacity : m_defaultSize ) * FloatsPerValue, 0.0f );
}

/*-------------------------------------------------------------------------*/

COgreNextVectorBuffer::~COgreNextVectorBuffer()
{GUCEF_TRACE;

    DestroyBuffer();
}

/*-------------------------------------------------------------------------*/

void
COgreNextVectorBuffer::DestroyBuffer( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_buffer && GUCEF_NULL != m_vaoManager )
        m_vaoManager->destroyReadOnlyBuffer( m_buffer );
    m_buffer = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
COgreNextVectorBuffer::SetVaoManager( Ogre::VaoManager* vaoManager )
{GUCEF_TRACE;

    if ( vaoManager == m_vaoManager )
        return;
    DestroyBuffer();
    m_vaoManager = vaoManager;
    MarkChanged( 0, m_end );
}

/*-------------------------------------------------------------------------*/

void
COgreNextVectorBuffer::MarkChanged( UInt32 offset, UInt32 size )
{GUCEF_TRACE;

    if ( m_changedStart == m_changedEnd )
    {
        m_changedStart = offset;
        m_changedEnd = offset + size;
        return;
    }
    if ( offset < m_changedStart )
        m_changedStart = offset;
    if ( offset + size > m_changedEnd )
        m_changedEnd = offset + size;
}

/*-------------------------------------------------------------------------*/

void
COgreNextVectorBuffer::SetDefaults( const Float32* values )
{GUCEF_TRACE;

    Write( 0, values, m_defaultSize );
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextVectorBuffer::Allocate( UInt32 size )
{GUCEF_TRACE;

    if ( 0 == size )
        return 0;

    UInt32 offset = 0;
    TFreeRangeMap::iterator i = m_freeRanges.find( size );
    if ( i != m_freeRanges.end() && !(*i).second.empty() )
    {
        offset = (*i).second.back();
        (*i).second.pop_back();
    }
    else
    {
        const size_t needed = (size_t) m_end + size;
        size_t capacity = m_values.size() / FloatsPerValue;
        if ( needed > capacity )
        {
            const size_t maximum = GUCEF_NULL != m_vaoManager ? m_vaoManager->getReadOnlyBufferMaxSize() / BytesPerValue : needed * 2;
            while ( capacity < needed )
                capacity *= 2;
            if ( capacity > maximum )
                capacity = maximum;
            if ( capacity < needed )
            {
                GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextVectorBuffer: no room for " << size << " values behind the " << m_end << " in use, the render system takes at most " << (UInt64) maximum );
                return 0;
            }
            m_values.resize( capacity * FloatsPerValue, 0.0f );
        }
        offset = m_end;
        m_end += size;
    }
    for ( UInt32 f=offset*FloatsPerValue; f<( offset+size )*FloatsPerValue; ++f )
        m_values[ f ] = 0.0f;
    m_usedSize += size;
    MarkChanged( offset, size );
    return offset;
}

/*-------------------------------------------------------------------------*/

void
COgreNextVectorBuffer::Free( UInt32 offset, UInt32 size )
{GUCEF_TRACE;

    if ( offset < m_defaultSize || 0 == size || offset + size > m_end )
        return;
    m_freeRanges[ size ].push_back( offset );
    m_usedSize -= size;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextVectorBuffer::Write( UInt32 offset, const Float32* values, UInt32 size )
{GUCEF_TRACE;

    if ( GUCEF_NULL == values || 0 == size || offset + size > m_end )
        return false;
    memcpy( &m_values[ offset * FloatsPerValue ], values, size * BytesPerValue );
    MarkChanged( offset, size );
    return true;
}

/*-------------------------------------------------------------------------*/

const Float32*
COgreNextVectorBuffer::GetValues( UInt32 offset ) const
{GUCEF_TRACE;

    return offset < m_end ? &m_values[ offset * FloatsPerValue ] : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
COgreNextVectorBuffer::Upload( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_vaoManager )
        return;
    const UInt32 capacity = GetCapacity();
    if ( GUCEF_NULL == m_buffer || m_buffer->getNumElements() * m_buffer->getBytesPerElement() != (size_t) capacity * BytesPerValue )
    {
        DestroyBuffer();
        m_buffer = m_vaoManager->createReadOnlyBuffer( Ogre::PFG_RGBA32_FLOAT, (size_t) capacity * BytesPerValue, Ogre::BT_DEFAULT, &m_values[ 0 ], false );
        m_changedStart = m_changedEnd = 0;
        return;
    }
    if ( m_changedStart == m_changedEnd )
        return;
    const size_t elementsPerValue = BytesPerValue / m_buffer->getBytesPerElement();
    m_buffer->upload( &m_values[ m_changedStart * FloatsPerValue ], m_changedStart * elementsPerValue, ( m_changedEnd - m_changedStart ) * elementsPerValue );
    m_changedStart = m_changedEnd = 0;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextVectorBuffer::HasChanges( void ) const
{GUCEF_TRACE;

    return m_changedStart != m_changedEnd;
}

/*-------------------------------------------------------------------------*/

Ogre::ReadOnlyBufferPacked*
COgreNextVectorBuffer::GetBuffer( void ) const
{GUCEF_TRACE;

    return m_buffer;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextVectorBuffer::GetCapacity( void ) const
{GUCEF_TRACE;

    return (UInt32) ( m_values.size() / FloatsPerValue );
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextVectorBuffer::GetUsedSize( void ) const
{GUCEF_TRACE;

    return m_usedSize;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRENEXT */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
