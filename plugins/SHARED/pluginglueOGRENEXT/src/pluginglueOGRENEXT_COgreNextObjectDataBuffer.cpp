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

#include "pluginglueOGRENEXT_COgreNextObjectDataBuffer.h"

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
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

COgreNextObjectDataBuffer::COgreNextObjectDataBuffer( void )
    : m_buffer( COgreNextObjectData::VectorCount, COgreNextObjectData::VectorCount * DefaultCapacity )
{GUCEF_TRACE;

    m_buffer.SetDefaults( COgreNextObjectData().GetValues() );
}

/*-------------------------------------------------------------------------*/

COgreNextObjectDataBuffer::~COgreNextObjectDataBuffer()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextObjectDataBuffer::Create( const COgreNextObjectData& data )
{GUCEF_TRACE;

    const UInt32 offset = m_buffer.Allocate( COgreNextObjectData::VectorCount );
    if ( 0 != offset )
        m_buffer.Write( offset, data.GetValues(), COgreNextObjectData::VectorCount );
    return offset / COgreNextObjectData::VectorCount;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextObjectDataBuffer::Update( UInt32 index, const COgreNextObjectData& data )
{GUCEF_TRACE;

    return 0 != index && m_buffer.Write( index * COgreNextObjectData::VectorCount, data.GetValues(), COgreNextObjectData::VectorCount );
}

/*-------------------------------------------------------------------------*/

void
COgreNextObjectDataBuffer::Release( UInt32 index )
{GUCEF_TRACE;

    m_buffer.Free( index * COgreNextObjectData::VectorCount, COgreNextObjectData::VectorCount );
}

/*-------------------------------------------------------------------------*/

bool
COgreNextObjectDataBuffer::Get( UInt32 index, COgreNextObjectData& data ) const
{GUCEF_TRACE;

    const Float32* values = m_buffer.GetValues( index * COgreNextObjectData::VectorCount );
    if ( GUCEF_NULL == values )
        return false;
    data.SetValues( values );
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextObjectDataBuffer::GetCount( void ) const
{GUCEF_TRACE;

    return m_buffer.GetUsedSize() / COgreNextObjectData::VectorCount;
}

/*-------------------------------------------------------------------------*/

void
COgreNextObjectDataBuffer::Assign( Ogre::Renderable& renderable, UInt32 index )
{GUCEF_TRACE;

    if ( 0 == index )
        renderable.removeCustomParameter( ObjectDataParameter );
    else
        renderable.setCustomParameter( ObjectDataParameter, Ogre::Vector4( (Ogre::Real) index, 0.0f, 0.0f, 0.0f ) );
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextObjectDataBuffer::GetIndex( const Ogre::Renderable& renderable )
{GUCEF_TRACE;

    const Ogre::Renderable::CustomParameterMap& parameters = renderable.getCustomParameters();
    if ( parameters.empty() )
        return 0;
    const Ogre::Renderable::CustomParameterMap::const_iterator i = parameters.find( ObjectDataParameter );
    return i != parameters.end() ? (UInt32) (*i).second.x : 0;
}

/*-------------------------------------------------------------------------*/

COgreNextVectorBuffer&
COgreNextObjectDataBuffer::GetVectorBuffer( void )
{GUCEF_TRACE;

    return m_buffer;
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
