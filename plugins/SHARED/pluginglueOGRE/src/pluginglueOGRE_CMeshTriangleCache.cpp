/*
 *  pluginglueOGRE: the triangles of meshes on the CPU, loaded once per mesh name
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CMESHTRIANGLECACHE_H
#include "pluginglueOGRE_CMeshTriangleCache.h"
#define GUCEF_PLUGINGLUE_OGRE_CMESHTRIANGLECACHE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CMESHTRIANGLECACHE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CMeshTriangleCache::CMeshTriangleCache( void )
    : m_meshes()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CMeshTriangleCache::~CMeshTriangleCache()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CMeshTriangleCache::GetTriangles( const CORE::CString& meshName, const CORE::CString& resourceGroup, const TSubMeshVector*& submeshes, CORE::CString& problem )
{GUCEF_TRACE;

    submeshes = GUCEF_NULL;
    problem = "CMeshTriangleCache::GetTriangles: not implemented yet (WS21f)";
    return false;
}

/*-------------------------------------------------------------------------*/

void
CMeshTriangleCache::Clear( void )
{GUCEF_TRACE;

    m_meshes.clear();
}

/*-------------------------------------------------------------------------*/

UInt32
CMeshTriangleCache::GetCachedMeshCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_meshes.size();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
