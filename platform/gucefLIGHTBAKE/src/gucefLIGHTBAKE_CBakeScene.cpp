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

#include "gucefLIGHTBAKE_CBakeScene.h"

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

CBakeScene::CBakeScene( void )
    : m_materials()
    , m_meshes()
    , m_lights()
    , m_sky()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

UInt32
CBakeScene::AddMaterial( const CBakeMaterial& material )
{GUCEF_TRACE;

    m_materials.push_back( material );
    return (UInt32) ( m_materials.size() - 1 );
}

/*-------------------------------------------------------------------------*/

UInt32
CBakeScene::AddMesh( const CBakeMesh& mesh )
{GUCEF_TRACE;

    m_meshes.push_back( mesh );
    return (UInt32) ( m_meshes.size() - 1 );
}

/*-------------------------------------------------------------------------*/

UInt32
CBakeScene::AddLight( const CBakeLight& light )
{GUCEF_TRACE;

    m_lights.push_back( light );
    return (UInt32) ( m_lights.size() - 1 );
}

/*-------------------------------------------------------------------------*/

bool
CBakeScene::IsValid( void ) const
{GUCEF_TRACE;

    for ( size_t m=0; m<m_meshes.size(); ++m )
    {
        const CBakeMesh& mesh = m_meshes[ m ];
        if ( !mesh.IsValid() )
            return false;
        for ( UInt32 t=0; t<mesh.GetTriangleCount(); ++t )
        {
            if ( mesh.GetTriangleMaterial( t ) >= m_materials.size() )
                return false;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CBakeScene::GetBounds( TVector3& minCorner, TVector3& maxCorner ) const
{GUCEF_TRACE;

    bool found = false;
    for ( size_t m=0; m<m_meshes.size(); ++m )
    {
        const CBakeMesh& mesh = m_meshes[ m ];
        for ( UInt32 v=0; v<mesh.GetVertexCount(); ++v )
        {
            const TVector3& p = mesh.GetPosition( v );
            if ( !found )
            {
                minCorner = p;
                maxCorner = p;
                found = true;
            }
            else
            {
                minCorner = minCorner.Min( p );
                maxCorner = maxCorner.Max( p );
            }
        }
    }
    return found;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace LIGHTBAKE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
