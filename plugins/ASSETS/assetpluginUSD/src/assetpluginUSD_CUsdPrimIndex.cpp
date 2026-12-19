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

#include "assetpluginUSD_CUsdPrimIndex.h"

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

CUsdPrimIndex::CUsdPrimIndex( void )
    : m_path()
    , m_nodes()
    , m_siteNodes()
    , m_siteLayers()
    , m_isInstance( false )
    , m_isInstanceProxy( false )
    , m_sourcePath()
    , m_instanceKey()
    , m_warnings()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const CUsdPath&
CUsdPrimIndex::GetPath( void ) const
{GUCEF_TRACE;

    return m_path;
}

/*-------------------------------------------------------------------------*/

void
CUsdPrimIndex::SetPath( const CUsdPath& path )
{GUCEF_TRACE;

    m_path = path;
}

/*-------------------------------------------------------------------------*/

UInt32
CUsdPrimIndex::GetNodeCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_nodes.size();
}

/*-------------------------------------------------------------------------*/

const CUsdPrimNode&
CUsdPrimIndex::GetNode( UInt32 index ) const
{GUCEF_TRACE;

    return m_nodes[ index ];
}

/*-------------------------------------------------------------------------*/

void
CUsdPrimIndex::AddNode( const CUsdPrimNode& node )
{GUCEF_TRACE;

    m_nodes.push_back( node );
}

/*-------------------------------------------------------------------------*/

void
CUsdPrimIndex::BuildSites( void )
{GUCEF_TRACE;

    m_siteNodes.clear();
    m_siteLayers.clear();
    for ( size_t n=0; n<m_nodes.size(); ++n )
    {
        const CUsdLayerStack* stack = m_nodes[ n ].GetLayerStack();
        if ( GUCEF_NULL == stack )
            continue;
        for ( UInt32 l=0; l<stack->GetLayerCount(); ++l )
            if ( stack->GetLayer( l ).HasSpec( m_nodes[ n ].GetPath() ) )
            {
                m_siteNodes.push_back( (UInt32) n );
                m_siteLayers.push_back( l );
            }
    }
}

/*-------------------------------------------------------------------------*/

UInt32
CUsdPrimIndex::GetSiteCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_siteNodes.size();
}

/*-------------------------------------------------------------------------*/

const CUsdLayer&
CUsdPrimIndex::GetSiteLayer( UInt32 site ) const
{GUCEF_TRACE;

    return m_nodes[ m_siteNodes[ site ] ].GetLayerStack()->GetLayer( m_siteLayers[ site ] );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CUsdPrimIndex::GetSiteLayerIdentifier( UInt32 site ) const
{GUCEF_TRACE;

    return m_nodes[ m_siteNodes[ site ] ].GetLayerStack()->GetLayerIdentifier( m_siteLayers[ site ] );
}

/*-------------------------------------------------------------------------*/

const CUsdPath&
CUsdPrimIndex::GetSitePath( UInt32 site ) const
{GUCEF_TRACE;

    return m_nodes[ m_siteNodes[ site ] ].GetPath();
}

/*-------------------------------------------------------------------------*/

const CUsdPrimNode&
CUsdPrimIndex::GetSiteNode( UInt32 site ) const
{GUCEF_TRACE;

    return m_nodes[ m_siteNodes[ site ] ];
}

/*-------------------------------------------------------------------------*/

const CUsdSpec&
CUsdPrimIndex::GetSiteSpec( UInt32 site ) const
{GUCEF_TRACE;

    return *GetSiteLayer( site ).FindSpec( GetSitePath( site ) );
}

/*-------------------------------------------------------------------------*/

Float64
CUsdPrimIndex::GetSiteOffset( UInt32 site ) const
{GUCEF_TRACE;

    const CUsdPrimNode& node = m_nodes[ m_siteNodes[ site ] ];
    const CUsdLayerStack* stack = node.GetLayerStack();
    return node.GetScale() * stack->GetLayerOffset( m_siteLayers[ site ] ) + node.GetOffset();
}

/*-------------------------------------------------------------------------*/

Float64
CUsdPrimIndex::GetSiteScale( UInt32 site ) const
{GUCEF_TRACE;

    const CUsdPrimNode& node = m_nodes[ m_siteNodes[ site ] ];
    return node.GetScale() * node.GetLayerStack()->GetLayerScale( m_siteLayers[ site ] );
}

/*-------------------------------------------------------------------------*/

bool
CUsdPrimIndex::HasSpecs( void ) const
{GUCEF_TRACE;

    return !m_siteNodes.empty();
}

/*-------------------------------------------------------------------------*/

bool
CUsdPrimIndex::IsInstance( void ) const
{GUCEF_TRACE;

    return m_isInstance;
}

/*-------------------------------------------------------------------------*/

void
CUsdPrimIndex::SetIsInstance( bool isInstance )
{GUCEF_TRACE;

    m_isInstance = isInstance;
}

/*-------------------------------------------------------------------------*/

bool
CUsdPrimIndex::IsInstanceProxy( void ) const
{GUCEF_TRACE;

    return m_isInstanceProxy;
}

/*-------------------------------------------------------------------------*/

void
CUsdPrimIndex::SetIsInstanceProxy( bool isProxy )
{GUCEF_TRACE;

    m_isInstanceProxy = isProxy;
}

/*-------------------------------------------------------------------------*/

const CUsdPath&
CUsdPrimIndex::GetSourcePath( void ) const
{GUCEF_TRACE;

    return m_sourcePath;
}

/*-------------------------------------------------------------------------*/

void
CUsdPrimIndex::SetSourcePath( const CUsdPath& path )
{GUCEF_TRACE;

    m_sourcePath = path;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CUsdPrimIndex::GetInstanceKey( void ) const
{GUCEF_TRACE;

    return m_instanceKey;
}

/*-------------------------------------------------------------------------*/

void
CUsdPrimIndex::SetInstanceKey( const CORE::CString& key )
{GUCEF_TRACE;

    m_instanceKey = key;
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector&
CUsdPrimIndex::GetWarnings( void ) const
{GUCEF_TRACE;

    return m_warnings;
}

/*-------------------------------------------------------------------------*/

void
CUsdPrimIndex::AddWarning( const CORE::CString& warning )
{GUCEF_TRACE;

    m_warnings.push_back( warning );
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
