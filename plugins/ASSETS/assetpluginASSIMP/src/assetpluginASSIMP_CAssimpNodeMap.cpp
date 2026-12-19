/*
 *  assetpluginASSIMP: CAssimpNodeMap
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

#include "assetpluginASSIMP_CAssimpNodeMap.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace ASSIMP {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CAssimpNodeMap::CAssimpNodeMap( void )
    : m_byNode()
    , m_byName()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAssimpNodeMap::~CAssimpNodeMap()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CAssimpNodeMap::Add( const aiNode* node, UInt32 index )
{GUCEF_TRACE;

    if ( GUCEF_NULL == node )
        return;
    m_byNode[ node ] = index;
    const CORE::CString name( node->mName.C_Str() );
    if ( m_byName.find( name ) == m_byName.end() )
        m_byName[ name ] = index;
}

/*-------------------------------------------------------------------------*/

Int32
CAssimpNodeMap::FindByNode( const aiNode* node ) const
{GUCEF_TRACE;

    TNodeIndexMap::const_iterator found = m_byNode.find( node );
    return found != m_byNode.end() ? (Int32) (*found).second : -1;
}

/*-------------------------------------------------------------------------*/

Int32
CAssimpNodeMap::FindByName( const CORE::CString& name ) const
{GUCEF_TRACE;

    TNameIndexMap::const_iterator found = m_byName.find( name );
    return found != m_byName.end() ? (Int32) (*found).second : -1;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSIMP */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
