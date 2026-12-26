/*
 *  AssetConverterLib: the meshes of a scene as they were before their reduction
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

#include "AssetConverterLib_CSurfaceTransferSource.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CSurfaceTransferSource::CEntry::CEntry( void )
    : mesh()
    , hidden()
    , needsLayout( false )
    , targetTriangles( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSurfaceTransferSource::CSurfaceTransferSource( void )
    : m_meshes()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSurfaceTransferSource::~CSurfaceTransferSource()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CSurfaceTransferSource::IsEmpty( void ) const
{GUCEF_TRACE;

    return m_meshes.empty();
}

/*-------------------------------------------------------------------------*/

UInt32
CSurfaceTransferSource::GetCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_meshes.size();
}

/*-------------------------------------------------------------------------*/

bool
CSurfaceTransferSource::AddMesh( UInt32 meshIndex, const CAssetMesh& source )
{GUCEF_TRACE;

    if ( m_meshes.find( meshIndex ) != m_meshes.end() )
        return false;
    m_meshes[ meshIndex ].mesh = source;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CSurfaceTransferSource::SetHiddenTriangles( UInt32 meshIndex, const TTrianglesVector& hidden )
{GUCEF_TRACE;

    TMeshMap::iterator i = m_meshes.find( meshIndex );
    if ( i != m_meshes.end() )
        (*i).second.hidden = hidden;
}

/*-------------------------------------------------------------------------*/

const CSurfaceTransferSource::TTrianglesVector*
CSurfaceTransferSource::FindHiddenTriangles( UInt32 meshIndex ) const
{GUCEF_TRACE;

    TMeshMap::const_iterator i = m_meshes.find( meshIndex );
    return i != m_meshes.end() ? &(*i).second.hidden : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CSurfaceTransferSource::SetNeedsLayout( UInt32 meshIndex, UInt32 targetTriangles )
{GUCEF_TRACE;

    TMeshMap::iterator i = m_meshes.find( meshIndex );
    if ( i == m_meshes.end() )
        return;
    (*i).second.needsLayout = true;
    (*i).second.targetTriangles = targetTriangles;
}

/*-------------------------------------------------------------------------*/

bool
CSurfaceTransferSource::NeedsLayout( UInt32 meshIndex, UInt32& targetTriangles ) const
{GUCEF_TRACE;

    TMeshMap::const_iterator i = m_meshes.find( meshIndex );
    if ( i == m_meshes.end() || !(*i).second.needsLayout )
        return false;
    targetTriangles = (*i).second.targetTriangles;
    return true;
}

/*-------------------------------------------------------------------------*/

const CAssetMesh*
CSurfaceTransferSource::FindMesh( UInt32 meshIndex ) const
{GUCEF_TRACE;

    TMeshMap::const_iterator i = m_meshes.find( meshIndex );
    return i != m_meshes.end() ? &(*i).second.mesh : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

CAssetMesh*
CSurfaceTransferSource::FindMesh( UInt32 meshIndex )
{GUCEF_TRACE;

    TMeshMap::iterator i = m_meshes.find( meshIndex );
    return i != m_meshes.end() ? &(*i).second.mesh : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CSurfaceTransferSource::Clear( void )
{GUCEF_TRACE;

    m_meshes.clear();
}

/*-------------------------------------------------------------------------*/

void
CSurfaceTransferSource::RemapMeshes( const TInt32Vector& map )
{GUCEF_TRACE;

    if ( m_meshes.empty() )
        return;
    TMeshMap kept;
    for ( TMeshMap::const_iterator i=m_meshes.begin(); i!=m_meshes.end(); ++i )
        if ( (*i).first < map.size() && map[ (*i).first ] >= 0 )
            kept[ (UInt32) map[ (*i).first ] ] = (*i).second;
    m_meshes.swap( kept );
}

/*-------------------------------------------------------------------------*/

void
CSurfaceTransferSource::RemapMaterials( const TInt32Vector& map )
{GUCEF_TRACE;

    for ( TMeshMap::iterator i=m_meshes.begin(); i!=m_meshes.end(); ++i )
    {
        CAssetMesh::TSubMeshVector& subMeshes = (*i).second.mesh.subMeshes;
        for ( size_t s=0; s<subMeshes.size(); ++s )
        {
            const Int32 material = subMeshes[ s ].m_materialIndex;
            subMeshes[ s ].m_materialIndex = material >= 0 && (size_t) material < map.size() ? map[ material ] : -1;
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CSurfaceTransferSource::ReplaceMaterial( UInt32 from, UInt32 to )
{GUCEF_TRACE;

    for ( TMeshMap::iterator i=m_meshes.begin(); i!=m_meshes.end(); ++i )
    {
        CAssetMesh::TSubMeshVector& subMeshes = (*i).second.mesh.subMeshes;
        for ( size_t s=0; s<subMeshes.size(); ++s )
            if ( subMeshes[ s ].m_materialIndex == (Int32) from )
                subMeshes[ s ].m_materialIndex = (Int32) to;
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
