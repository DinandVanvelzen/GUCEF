/*
 *  assetpluginUSD: GUCEF asset converter plugin: USD import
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

#include "assetpluginUSD_CUsdLayerStack.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace USD {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CUsdLayerStack::CUsdLayerStack( void )
    : m_identifier()
    , m_layers()
    , m_layerIdentifiers()
    , m_offsets()
    , m_scales()
    , m_relocateSources()
    , m_relocateTargets()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CUsdLayerStack::Clear( void )
{GUCEF_TRACE;

    m_identifier.Clear();
    m_layers.clear();
    m_layerIdentifiers.clear();
    m_offsets.clear();
    m_scales.clear();
    m_relocateSources.clear();
    m_relocateTargets.clear();
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CUsdLayerStack::GetIdentifier( void ) const
{GUCEF_TRACE;

    return m_identifier;
}

/*-------------------------------------------------------------------------*/

void
CUsdLayerStack::SetIdentifier( const CORE::CString& identifier )
{GUCEF_TRACE;

    m_identifier = identifier;
}

/*-------------------------------------------------------------------------*/

UInt32
CUsdLayerStack::GetLayerCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_layers.size();
}

/*-------------------------------------------------------------------------*/

const CUsdLayer&
CUsdLayerStack::GetLayer( UInt32 index ) const
{GUCEF_TRACE;

    return *m_layers[ index ];
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CUsdLayerStack::GetLayerIdentifier( UInt32 index ) const
{GUCEF_TRACE;

    return m_layerIdentifiers[ index ];
}

/*-------------------------------------------------------------------------*/

Float64
CUsdLayerStack::GetLayerOffset( UInt32 index ) const
{GUCEF_TRACE;

    return m_offsets[ index ];
}

/*-------------------------------------------------------------------------*/

Float64
CUsdLayerStack::GetLayerScale( UInt32 index ) const
{GUCEF_TRACE;

    return m_scales[ index ];
}

/*-------------------------------------------------------------------------*/

void
CUsdLayerStack::AddLayer( const CUsdLayer* layer, const CORE::CString& identifier, Float64 offset, Float64 scale )
{GUCEF_TRACE;

    m_layers.push_back( layer );
    m_layerIdentifiers.push_back( identifier );
    m_offsets.push_back( offset );
    m_scales.push_back( scale );
}

/*-------------------------------------------------------------------------*/

bool
CUsdLayerStack::HasLayer( const CORE::CString& identifier ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<m_layerIdentifiers.size(); ++i )
        if ( m_layerIdentifiers[ i ] == identifier )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

UInt32
CUsdLayerStack::GetRelocateCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_relocateSources.size();
}

/*-------------------------------------------------------------------------*/

const CUsdPath&
CUsdLayerStack::GetRelocateSource( UInt32 index ) const
{GUCEF_TRACE;

    return m_relocateSources[ index ];
}

/*-------------------------------------------------------------------------*/

const CUsdPath&
CUsdLayerStack::GetRelocateTarget( UInt32 index ) const
{GUCEF_TRACE;

    return m_relocateTargets[ index ];
}

/*-------------------------------------------------------------------------*/

void
CUsdLayerStack::AddRelocate( const CUsdPath& source, const CUsdPath& target )
{GUCEF_TRACE;

    m_relocateSources.push_back( source );
    m_relocateTargets.push_back( target );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace USD */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
