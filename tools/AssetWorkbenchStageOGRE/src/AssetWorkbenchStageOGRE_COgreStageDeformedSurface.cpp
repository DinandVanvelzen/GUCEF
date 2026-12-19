/*
 *  AssetWorkbenchStageOGRE: a copy of sub meshes of a model with vertices that are given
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

#include <OgreEntity.h>

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef ASSETWORKBENCHSTAGEOGRE_COGRESTAGEMODEL_H
#include "AssetWorkbenchStageOGRE_COgreStageModel.h"
#define ASSETWORKBENCHSTAGEOGRE_COGRESTAGEMODEL_H
#endif /* ASSETWORKBENCHSTAGEOGRE_COGRESTAGEMODEL_H ? */

#include "AssetWorkbenchStageOGRE_COgreStageDeformedSurface.h"

#ifndef GUCEF_PLUGINGLUE_OGRE_COGRERENDERCONTEXTSCOPE_H
#include "pluginglueOGRE_COgreRenderContextScope.h"
#define GUCEF_PLUGINGLUE_OGRE_COGRERENDERCONTEXTSCOPE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_COGRERENDERCONTEXTSCOPE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCHSTAGEOGRE {

using namespace ASSETWORKBENCH;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

COgreStageDeformedSurface::COgreStageDeformedSurface( COgreStageModel& model )
    : CIStageDeformedSurface()
    , m_model( model )
    , m_renderable()
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

}

/*-------------------------------------------------------------------------*/

COgreStageDeformedSurface::~COgreStageDeformedSurface()
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

    m_renderable.Destroy();
}

/*-------------------------------------------------------------------------*/

bool
COgreStageDeformedSurface::Attach( const TUInt32Vector& subMeshes, CORE::CString& problem )
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

    Detach();
    if ( GUCEF_NULL == m_model.GetEntity() )
    {
        problem = "no model is shown";
        return false;
    }
    if ( !m_renderable.Create( *m_model.GetEntity(), subMeshes, problem ) )
        return false;
    // sub meshes that share the vertex data of the mesh are one run of vertices in the copy, and one each for the caller
    UInt32 count = 0;
    for ( size_t s=0; s<subMeshes.size(); ++s )
    {
        SSubMeshGeometry geometry;
        if ( m_model.ReadSubMesh( subMeshes[ s ], geometry ) )
            count += geometry.vertexCount;
    }
    if ( count != m_renderable.GetVertexCount() )
    {
        problem = "the sub meshes share vertices: they have " + CORE::UInt32ToString( count ) + " vertices and " + CORE::UInt32ToString( m_renderable.GetVertexCount() ) + " in the mesh";
        Detach();
        return false;
    }
    m_model.OnSurfaceChanged();
    return true;
}

/*-------------------------------------------------------------------------*/

void
COgreStageDeformedSurface::Detach( void )
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

    if ( !m_renderable.IsCreated() )
        return;
    m_renderable.Destroy();
    m_model.OnSurfaceChanged();
}

/*-------------------------------------------------------------------------*/

bool
COgreStageDeformedSurface::IsAttached( void ) const
{GUCEF_TRACE;

    return m_renderable.IsCreated();
}

/*-------------------------------------------------------------------------*/

UInt32
COgreStageDeformedSurface::GetVertexCount( void ) const
{GUCEF_TRACE;

    return m_renderable.IsCreated() ? m_renderable.GetVertexCount() : 0;
}

/*-------------------------------------------------------------------------*/

bool
COgreStageDeformedSurface::Write( const TFloat32Vector& positions, const TFloat32Vector& normals )
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

    return m_renderable.IsCreated() && m_renderable.Write( positions, normals );
}

/*-------------------------------------------------------------------------*/

bool
COgreStageDeformedSurface::Read( TFloat32Vector& positions, TFloat32Vector& normals ) const
{GUCEF_TRACE;

    return m_renderable.IsCreated() && m_renderable.Read( positions, normals );
}

/*-------------------------------------------------------------------------*/

Ogre::Entity*
COgreStageDeformedSurface::GetEntity( void ) const
{GUCEF_TRACE;

    return m_renderable.IsCreated() ? m_renderable.GetEntity() : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

const COgreStageDeformedSurface::TUInt32Vector&
COgreStageDeformedSurface::GetSubMeshes( void ) const
{GUCEF_TRACE;

    return m_renderable.GetSubMeshes();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCHSTAGEOGRE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
