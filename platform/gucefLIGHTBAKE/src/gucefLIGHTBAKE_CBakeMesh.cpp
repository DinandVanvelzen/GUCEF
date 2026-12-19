/*
 *  gucefLIGHTBAKE: GUCEF module providing baked lighting: UV atlas generation, path traced lightmaps, light probes and reflection probes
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

#include "gucefLIGHTBAKE_CBakeMesh.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace LIGHTBAKE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CBakeMesh::CBakeMesh( void )
    : m_name()
    , m_positions()
    , m_normals()
    , m_surfaceUvs()
    , m_lightmapUvs()
    , m_indices()
    , m_triangleMaterials()
    , m_hasNormals( false )
    , m_hasLightmapUv( false )
    , m_isLightmapUvGenerated( false )
    , m_castsShadow( true )
    , m_isLightmapped( true )
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

UInt32
CBakeMesh::AddVertex( const TVector3& position, const TVector3& normal, const TVector2& surfaceUv, const TVector2& lightmapUv )
{GUCEF_TRACE;

    m_positions.push_back( position );
    m_normals.push_back( normal );
    m_surfaceUvs.push_back( surfaceUv );
    m_lightmapUvs.push_back( lightmapUv );
    return (UInt32) ( m_positions.size() - 1 );
}

/*-------------------------------------------------------------------------*/

UInt32
CBakeMesh::AddVertex( const TVector3& position )
{GUCEF_TRACE;

    return AddVertex( position, TVector3( 0.0f, 0.0f, 0.0f ), TVector2( 0.0f, 0.0f ), TVector2( 0.0f, 0.0f ) );
}

/*-------------------------------------------------------------------------*/

void
CBakeMesh::AddTriangle( UInt32 a, UInt32 b, UInt32 c, UInt32 materialIndex )
{GUCEF_TRACE;

    m_indices.push_back( a );
    m_indices.push_back( b );
    m_indices.push_back( c );
    m_triangleMaterials.push_back( materialIndex );
}

/*-------------------------------------------------------------------------*/

bool
CBakeMesh::IsValid( void ) const
{GUCEF_TRACE;

    const size_t vertexCount = m_positions.size();
    if ( m_normals.size() != vertexCount || m_surfaceUvs.size() != vertexCount || m_lightmapUvs.size() != vertexCount )
        return false;
    if ( m_indices.size() != m_triangleMaterials.size() * 3 )
        return false;
    for ( size_t i=0; i<m_indices.size(); ++i )
    {
        if ( m_indices[ i ] >= vertexCount )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace LIGHTBAKE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
