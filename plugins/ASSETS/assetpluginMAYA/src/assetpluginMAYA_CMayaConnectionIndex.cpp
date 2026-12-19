/*
 *  assetpluginMAYA: CMayaConnectionIndex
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

#ifndef GUCEF_ASSETPLUGIN_MAYA_CMAYAPLUG_H
#include "assetpluginMAYA_CMayaPlug.h"
#define GUCEF_ASSETPLUGIN_MAYA_CMAYAPLUG_H
#endif /* GUCEF_ASSETPLUGIN_MAYA_CMAYAPLUG_H ? */

#include "assetpluginMAYA_CMayaConnectionIndex.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace MAYA {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CMayaConnectionIndex::CMayaConnectionIndex( const CMayaScene& scene )
    : m_connections()
    , m_from( scene.GetNodeCount() )
    , m_into( scene.GetNodeCount() )
    , m_none()
    , m_leftOut( 0 )
{GUCEF_TRACE;

    for ( UInt32 c=0; c<scene.GetConnectionCount(); ++c )
    {
        CMayaPlug source;
        CMayaPlug destination;
        if ( !source.Parse( scene.GetConnectionSource( c ), true ) || !destination.Parse( scene.GetConnectionDestination( c ), true ) )
        {
            ++m_leftOut;
            continue;
        }
        const Int32 sourceNode = scene.FindNode( source.GetNodeName() );
        const Int32 destinationNode = scene.FindNode( destination.GetNodeName() );
        if ( sourceNode < 0 || destinationNode < 0 )
        {
            ++m_leftOut;
            continue;
        }
        const UInt32 index = (UInt32) m_connections.size();
        m_connections.push_back( CMayaConnection( sourceNode, source.GetKey(), source.HasIndex() ? (Int32) source.GetFirstIndex() : -1,
                                                  destinationNode, destination.GetKey(), destination.HasIndex() ? (Int32) destination.GetFirstIndex() : -1 ) );
        m_from[ (size_t) sourceNode ].push_back( index );
        m_into[ (size_t) destinationNode ].push_back( index );
    }
}

/*-------------------------------------------------------------------------*/

CMayaConnectionIndex::~CMayaConnectionIndex()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

UInt32 CMayaConnectionIndex::GetCount( void ) const {GUCEF_TRACE; return (UInt32) m_connections.size(); }
const CMayaConnection& CMayaConnectionIndex::Get( UInt32 index ) const {GUCEF_TRACE; return m_connections[ index ]; }
UInt32 CMayaConnectionIndex::GetLeftOutCount( void ) const {GUCEF_TRACE; return m_leftOut; }

/*-------------------------------------------------------------------------*/

const CMayaConnectionIndex::TIndexVector&
CMayaConnectionIndex::GetFrom( UInt32 node ) const
{GUCEF_TRACE;

    return node < m_from.size() ? m_from[ node ] : m_none;
}

/*-------------------------------------------------------------------------*/

const CMayaConnectionIndex::TIndexVector&
CMayaConnectionIndex::GetInto( UInt32 node ) const
{GUCEF_TRACE;

    return node < m_into.size() ? m_into[ node ] : m_none;
}

/*-------------------------------------------------------------------------*/

Int32
CMayaConnectionIndex::FindInto( UInt32 node, const char* key, Int32 index ) const
{GUCEF_TRACE;

    const TIndexVector& into = GetInto( node );
    for ( size_t c=0; c<into.size(); ++c )
    {
        const CMayaConnection& connection = m_connections[ into[ c ] ];
        if ( connection.GetDestinationKey() == key && ( index < 0 || connection.GetDestinationIndex() == index ) )
            return (Int32) into[ c ];
    }
    return -1;
}

/*-------------------------------------------------------------------------*/

Int32
CMayaConnectionIndex::FindSource( UInt32 node, const char* key, Int32 index ) const
{GUCEF_TRACE;

    const Int32 connection = FindInto( node, key, index );
    return connection >= 0 ? m_connections[ (size_t) connection ].GetSourceNode() : -1;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace MAYA */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
