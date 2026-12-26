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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_LIGHTBAKE_CUVCHARTPACKER_H
#include "gucefLIGHTBAKE_CUvChartPacker.h"
#define GUCEF_LIGHTBAKE_CUVCHARTPACKER_H
#endif /* GUCEF_LIGHTBAKE_CUVCHARTPACKER_H ? */

#include "gucefLIGHTBAKE_CUvAtlas.h"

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

CUvAtlas::CUvAtlas( void )
    : m_meshes()
    , m_pageCount( 0 )
    , m_pageWidth( 0 )
    , m_pageHeight( 0 )
    , m_chartCount( 0 )
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

bool
CUvAtlas::Generate( const CBakeScene& scene, const CBakeSettings& settings, const MT::CTAtomic< bool >* cancelFlag )
{GUCEF_TRACE;

    m_meshes.clear();
    m_meshes.resize( scene.GetMeshCount() );
    m_pageCount = 0;
    m_pageWidth = 0;
    m_pageHeight = 0;
    m_chartCount = 0;

    if ( !scene.IsValid() )
        return false;

    CUvChartPacker packer;
    packer.SetPageSize( settings.GetMaxPageSize() );
    packer.SetPadding( settings.GetPadding() * 2 );     // the texels of the settings are around every chart
    packer.SetTexelsPerUnit( settings.GetTexelsPerMetre() );

    GUCEF::vector< UInt32 > addedMeshes;
    CUvChartPacker::TVector3Vector positions;
    CUvChartPacker::TVector3Vector normals;
    CUvChartPacker::TVector2Vector uvs;
    CUvChartPacker::TUInt32Vector indices;
    const CUvChartPacker::TFloatVector weights;
    for ( UInt32 m=0; m<scene.GetMeshCount(); ++m )
    {
        const CBakeMesh& mesh = scene.GetMesh( m );
        if ( !mesh.IsLightmapped() || 0 == mesh.GetTriangleCount() )
            continue;

        positions.clear();
        normals.clear();
        uvs.clear();
        indices.clear();
        const bool hasUvs = mesh.HasLightmapUv() && !mesh.IsLightmapUvGenerated();
        for ( UInt32 v=0; v<mesh.GetVertexCount(); ++v )
        {
            positions.push_back( mesh.GetPosition( v ) );
            if ( mesh.HasNormals() )
                normals.push_back( mesh.GetNormal( v ) );
            if ( hasUvs )
                uvs.push_back( mesh.GetLightmapUv( v ) );
        }
        for ( UInt32 t=0; t<mesh.GetTriangleCount(); ++t )
        {
            indices.push_back( mesh.GetIndex( t, 0 ) );
            indices.push_back( mesh.GetIndex( t, 1 ) );
            indices.push_back( mesh.GetIndex( t, 2 ) );
        }
        if ( !packer.AddMesh( positions, normals, uvs, indices, weights ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "UvAtlas: mesh " << m << " was rejected" );
            return false;
        }
        addedMeshes.push_back( m );
    }

    CORE::CString problem;
    if ( !packer.Generate( cancelFlag, problem ) )
    {
        if ( GUCEF_NULL == cancelFlag || !cancelFlag->Load() )
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "UvAtlas: " << problem );
        return false;
    }

    m_pageCount = packer.GetPageCount();
    m_pageWidth = packer.GetPageWidth();
    m_pageHeight = packer.GetPageHeight();
    m_chartCount = packer.GetChartCount();
    for ( size_t i=0; i<addedMeshes.size(); ++i )
        m_meshes[ addedMeshes[ i ] ] = packer.GetMesh( (UInt32) i );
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
