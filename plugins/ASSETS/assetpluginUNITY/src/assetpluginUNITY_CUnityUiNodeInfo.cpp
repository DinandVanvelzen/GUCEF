/*
 *  assetpluginUNITY: a node of a scene as the UI conversion sees it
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

#include "assetpluginUNITY_CUnityUiNodeInfo.h"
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

CUnityUiNodeInfo::CUnityUiNodeInfo( void )
    : node( -1 )
    , parent( -1 )
    , children()
    , name()
    , isActive( true )
    , hasRect( false )
    , rect()
    , components()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CUnityUiNodeInfo::Read( const ASSETCONVERTER::CAssetScene& scene, UInt32 nodeIndex )
{GUCEF_TRACE;

    const ASSETCONVERTER::CAssetNode& source = scene.m_nodes[ nodeIndex ];
    node = (Int32) nodeIndex;
    parent = source.parent;
    children = source.children;
    name = source.name;
    isActive = source.extras.GetAttributeValueOrChildValueByName( "active" ).AsBool( true, true );
    hasRect = rect.Read( source );

    components.clear();
    const CORE::CDataNode* list = source.extras.FindChild( "components" );
    if ( GUCEF_NULL == list )
        return;
    CORE::CDataNode::const_iterator i = list->ConstBegin();
    while ( i != list->ConstEnd() )
    {
        CUnityUiComponent component;
        if ( component.Read( *(*i) ) )
            components.push_back( component );
        ++i;
    }
}

/*-------------------------------------------------------------------------*/

const CUnityUiComponent*
CUnityUiNodeInfo::Find( EUnityUiKind kind ) const
{GUCEF_TRACE;

    for ( size_t c=0; c<components.size(); ++c )
        if ( components[ c ].kind == kind )
            return &components[ c ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CUnityUiNodeInfo::Has( EUnityUiKind kind ) const
{GUCEF_TRACE;

    return GUCEF_NULL != Find( kind );
}

/*-------------------------------------------------------------------------*/

const CUnityUiComponent*
CUnityUiNodeInfo::FindGraphic( void ) const
{GUCEF_TRACE;

    for ( size_t c=0; c<components.size(); ++c )
        if ( CUnityUiScriptTable::IsGraphic( components[ c ].kind ) && components[ c ].IsEnabled() )
            return &components[ c ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CUnityUiNodeInfo::HasUiComponent( void ) const
{GUCEF_TRACE;

    for ( size_t c=0; c<components.size(); ++c )
        if ( CUnityUiScriptTable::IsUiKind( components[ c ].kind ) )
            return true;
    return false;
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
