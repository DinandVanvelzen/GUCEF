/*
 *  assetpluginUNITY: the nodes of a scene and the references between their UI components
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

#include "assetpluginUNITY_CUnityUiTree.h"
/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNITY {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CUnityUiTree::CUnityUiTree( void )
    : m_nodes()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CUnityUiTree::Build( const ASSETCONVERTER::CAssetScene& scene )
{GUCEF_TRACE;

    m_nodes.clear();
    m_nodes.resize( scene.m_nodes.size() );
    for ( size_t n=0; n<scene.m_nodes.size(); ++n )
        m_nodes[ n ].Read( scene, (UInt32) n );
}

/*-------------------------------------------------------------------------*/

UInt32
CUnityUiTree::GetCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_nodes.size();
}

/*-------------------------------------------------------------------------*/

const CUnityUiNodeInfo&
CUnityUiTree::Get( UInt32 node ) const
{GUCEF_TRACE;

    return m_nodes[ node ];
}

/*-------------------------------------------------------------------------*/

Int32
CUnityUiTree::FindBelow( UInt32 node, Int64 fileId, bool components, const CUnityUiComponent*& component ) const
{GUCEF_TRACE;

    // depth first, the node itself before its children
    const CUnityUiNodeInfo& info = m_nodes[ node ];
    if ( !components && info.hasRect && info.rect.fileId == fileId )
        return (Int32) node;
    if ( components )
    {
        for ( size_t c=0; c<info.components.size(); ++c )
        {
            if ( info.components[ c ].fileId == fileId )
            {
                component = &info.components[ c ];
                return (Int32) node;
            }
        }
    }
    for ( size_t c=0; c<info.children.size(); ++c )
    {
        const Int32 found = FindBelow( info.children[ c ], fileId, components, component );
        if ( found >= 0 )
            return found;
    }
    return -1;
}

/*-------------------------------------------------------------------------*/

Int32
CUnityUiTree::FindRectTransform( UInt32 from, Int64 fileId ) const
{GUCEF_TRACE;

    if ( 0 == fileId || from >= m_nodes.size() )
        return -1;
    const CUnityUiComponent* unused = GUCEF_NULL;
    Int32 at = (Int32) from;
    while ( at >= 0 )
    {
        const Int32 found = FindBelow( (UInt32) at, fileId, false, unused );
        if ( found >= 0 )
            return found;
        at = m_nodes[ at ].parent;
    }
    return -1;
}

/*-------------------------------------------------------------------------*/

const CUnityUiComponent*
CUnityUiTree::FindComponent( UInt32 from, Int64 fileId, Int32* node ) const
{GUCEF_TRACE;

    if ( 0 == fileId || from >= m_nodes.size() )
        return GUCEF_NULL;
    Int32 at = (Int32) from;
    while ( at >= 0 )
    {
        const CUnityUiComponent* component = GUCEF_NULL;
        const Int32 found = FindBelow( (UInt32) at, fileId, true, component );
        if ( found >= 0 )
        {
            if ( GUCEF_NULL != node )
                *node = found;
            return component;
        }
        at = m_nodes[ at ].parent;
    }
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CUnityUiTree::ResolveComponent( UInt32 from, const CUnityReference& reference, const CUnityUiComponent*& component, Int32& node ) const
{GUCEF_TRACE;

    component = GUCEF_NULL;
    node = -1;
    if ( reference.IsNull() || !reference.IsLocal() )
        return false;
    component = FindComponent( from, reference.fileId, &node );
    return GUCEF_NULL != component;
}

/*-------------------------------------------------------------------------*/

Int32
CUnityUiTree::ResolveRectTransform( UInt32 from, const CUnityReference& reference ) const
{GUCEF_TRACE;

    if ( reference.IsNull() || !reference.IsLocal() )
        return -1;
    return FindRectTransform( from, reference.fileId );
}

/*-------------------------------------------------------------------------*/

bool
CUnityUiTree::IsInSubtree( UInt32 node, UInt32 ancestor ) const
{GUCEF_TRACE;

    Int32 at = (Int32) node;
    while ( at >= 0 )
    {
        if ( (UInt32) at == ancestor )
            return true;
        at = m_nodes[ at ].parent;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CUnityUiTree::GetPath( UInt32 node ) const
{GUCEF_TRACE;

    CORE::CString path;
    Int32 at = (Int32) node;
    while ( at >= 0 )
    {
        path = path.IsNULLOrEmpty() ? m_nodes[ at ].name : m_nodes[ at ].name + "/" + path;
        at = m_nodes[ at ].parent;
    }
    return path;
}

/*-------------------------------------------------------------------------*/

bool
CUnityUiTree::IsUnderCanvas( UInt32 node ) const
{GUCEF_TRACE;

    Int32 at = (Int32) node;
    while ( at >= 0 )
    {
        if ( m_nodes[ at ].Has( UNITYUI_CANVAS ) )
            return true;
        at = m_nodes[ at ].parent;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

void
CUnityUiTree::GetRootCanvases( GUCEF::vector< UInt32 >& nodes ) const
{GUCEF_TRACE;

    nodes.clear();
    for ( size_t n=0; n<m_nodes.size(); ++n )
    {
        if ( !m_nodes[ n ].Has( UNITYUI_CANVAS ) )
            continue;
        if ( m_nodes[ n ].parent >= 0 && IsUnderCanvas( (UInt32) m_nodes[ n ].parent ) )
            continue;
        nodes.push_back( (UInt32) n );
    }
}

/*-------------------------------------------------------------------------*/

void
CUnityUiTree::GetDetachedRoots( GUCEF::vector< UInt32 >& nodes ) const
{GUCEF_TRACE;

    nodes.clear();
    for ( size_t n=0; n<m_nodes.size(); ++n )
    {
        const CUnityUiNodeInfo& info = m_nodes[ n ];
        if ( !info.hasRect || IsUnderCanvas( (UInt32) n ) )
            continue;
        // the top of a hierarchy of RectTransforms: its parent has none
        if ( info.parent >= 0 && m_nodes[ info.parent ].hasRect )
            continue;
        // it has to hold some UI: itself or below it
        bool holdsUi = false;
        GUCEF::vector< UInt32 > pending;
        pending.push_back( (UInt32) n );
        while ( !pending.empty() && !holdsUi )
        {
            const UInt32 at = pending.back();
            pending.pop_back();
            if ( m_nodes[ at ].HasUiComponent() )
                holdsUi = true;
            for ( size_t c=0; c<m_nodes[ at ].children.size(); ++c )
                pending.push_back( m_nodes[ at ].children[ c ] );
        }
        if ( holdsUi )
            nodes.push_back( (UInt32) n );
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNITY */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
