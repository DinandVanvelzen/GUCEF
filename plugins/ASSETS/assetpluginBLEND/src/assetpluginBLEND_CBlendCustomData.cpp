/*
 *  assetpluginBLEND: The custom data layers of a mesh domain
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

#include "assetpluginBLEND_CBlendCustomData.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace BLEND {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CBlendCustomData::CBlendCustomData( void )
    : m_layers()
    , m_none()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CBlendCustomData::Read( const CBlendStructView& customData )
{GUCEF_TRACE;

    m_layers.clear();
    if ( !customData.IsValid() || !customData.Has( "layers" ) || !customData.Has( "totlayer" ) )
        return false;

    const Int64 count = customData.GetInt( "totlayer" );
    UInt64 arrayOffset = 0, available = 0;
    if ( count <= 0 || !customData.GetData( "layers", arrayOffset, available ) )
        return true;

    const CBlendStructView first( customData.GetFile(), arrayOffset, customData.FindField( "layers" )->GetStructIndex() );
    if ( !first.IsValid() )
        return false;
    for ( Int64 i=0; i<count; ++i )
    {
        const CBlendStructView layer = first.Element( (UInt32) i );
        if ( !layer.IsValid() )
            break;
        UInt64 dataOffset = 0, dataBytes = 0;
        if ( !layer.GetData( "data", dataOffset, dataBytes ) )
        {
            dataOffset = 0;
            dataBytes = 0;
        }
        m_layers.push_back( CBlendCustomDataLayer( (Int32) layer.GetInt( "type", -1 ), layer.GetString( "name" ), dataOffset, dataBytes ) );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CBlendCustomData::GetLayerCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_layers.size();
}

/*-------------------------------------------------------------------------*/

const CBlendCustomDataLayer&
CBlendCustomData::GetLayer( UInt32 index ) const
{GUCEF_TRACE;

    return index < m_layers.size() ? m_layers[ index ] : m_none;
}

/*-------------------------------------------------------------------------*/

const CBlendCustomDataLayer*
CBlendCustomData::FindLayer( Int32 type, const CORE::CString& name ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<m_layers.size(); ++i )
        if ( m_layers[ i ].GetType() == type && m_layers[ i ].HasData() && ( name.IsNULLOrEmpty() || m_layers[ i ].GetName() == name ) )
            return &m_layers[ i ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

UInt32
CBlendCustomData::FindLayers( Int32 type, GUCEF::vector< const CBlendCustomDataLayer* >& layers ) const
{GUCEF_TRACE;

    UInt32 found = 0;
    for ( size_t i=0; i<m_layers.size(); ++i )
        if ( m_layers[ i ].GetType() == type && m_layers[ i ].HasData() )
        {
            layers.push_back( &m_layers[ i ] );
            ++found;
        }
    return found;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace BLEND */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
