/*
 *  pluginglueOGRENEXT_TestApp: helpers that make material graphs for the tests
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

#include <OgreResourceGroupManager.h>

#ifndef GUCEF_CORE_CLOGMANAGER_H
#include "CLogManager.h"
#define GUCEF_CORE_CLOGMANAGER_H
#endif /* GUCEF_CORE_CLOGMANAGER_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "TestOgreNextGraphSupport.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GRAPHTEST {

CGraphTestMaterials::CGraphTestMaterials( CMaterialTestPbs& hlms )
    : m_hlms( hlms )
    , m_bindings()
    , m_names()
{GUCEF_TRACE;

}

CGraphTestMaterials::~CGraphTestMaterials()
{GUCEF_TRACE;

    for ( size_t i=0; i<m_bindings.size(); ++i )
        delete m_bindings[ i ];
}

TBinding*
CGraphTestMaterials::Add( const TGraph& graph, Ogre::TextureGpu* known, const char* resourceGroup )
{GUCEF_TRACE;

    TBinding::TTextureMap textures;
    if ( GUCEF_NULL != known )
        textures[ "Known" ] = known;
    return Add( graph, "pluginglueOGRENEXT_TestApp/Graph" + CORE::ToString( (UInt32) m_names.size() ), textures, GUCEF_NULL != resourceGroup ? resourceGroup : Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME.c_str() );
}

/*-------------------------------------------------------------------------*/

TBinding*
CGraphTestMaterials::Add( const TGraph& graph, const CORE::CString& name, const TBinding::TTextureMap& textures, const char* resourceGroup )
{GUCEF_TRACE;

    m_names.push_back( name );
    TBinding* binding = new TBinding( m_hlms, *MakeMaterialTestDatablock( m_names.back().C_String(), Ogre::Vector3( 1.0f, 1.0f, 1.0f ) ) );
    m_bindings.push_back( binding );
    CORE::CString problem;
    if ( binding->Create( graph, textures, resourceGroup, problem ) )
        return binding;
    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Material graph tests: " << problem );
    return GUCEF_NULL;
}

const char*
CGraphTestMaterials::GetName( void ) const
{GUCEF_TRACE;

    return m_names.back().C_String();
}

/*-------------------------------------------------------------------------*/

Int32
Op( TGraph& graph, const char* op, Int32 a, Int32 b, Int32 c, Int32 d, const CORE::CDataNode* attributes )
{GUCEF_TRACE;

    const Int32 all[ 4 ] = { a, b, c, d };
    GUCEF::vector< Int32 > in;
    GUCEF::vector< UInt32 > widths;
    for ( UInt32 i=0; i<4 && all[ i ] >= 0; ++i )
    {
        in.push_back( all[ i ] );
        widths.push_back( graph.nodes[ all[ i ] ].width );
    }
    return graph.AddNode( op, in, TGraph::WidthOf( op, widths, GUCEF_NULL != attributes ? *attributes : CORE::CDataNode() ), attributes );
}

Int32
Input( TGraph& graph, const char* op, const char* attribute, const char* value )
{GUCEF_TRACE;

    CORE::CDataNode attributes;
    if ( GUCEF_NULL != attribute )
        attributes.SetAttribute( attribute, value );
    return Op( graph, op, -1, -1, -1, -1, &attributes );
}

Int32
Swizzle( TGraph& graph, Int32 node, const char* mask )
{GUCEF_TRACE;

    CORE::CDataNode attributes;
    attributes.SetAttribute( "mask", mask );
    return Op( graph, "swizzle", node, -1, -1, -1, &attributes );
}

Int32
Constant( TGraph& graph, Float32 a )
{GUCEF_TRACE;

    return graph.AddConstant( &a, 1 );
}

Int32
Constant( TGraph& graph, Float32 a, Float32 b, Float32 c )
{GUCEF_TRACE;

    const Float32 values[ 3 ] = { a, b, c };
    return graph.AddConstant( values, 3 );
}

}

/*-------------------------------------------------------------------------*/
