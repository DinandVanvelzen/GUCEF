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

#include <stdarg.h>
#include <stdio.h>

#include "xatlas.h"

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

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

namespace {

/** Forwards the messages of xatlas to the GUCEF log */
int
XatlasPrint( const char* format, ... )
{
    char buffer[ 512 ];
    va_list arguments;
    va_start( arguments, format );
    const int length = vsnprintf( buffer, sizeof( buffer ), format, arguments );
    va_end( arguments );
    GUCEF_LOG( CORE::LOGLEVEL_EVERYTHING, "xatlas: " << buffer );
    return length;
}

/*-------------------------------------------------------------------------*/

bool
XatlasProgress( xatlas::ProgressCategory, int, void* userData )
{
    const MT::CTAtomic< bool >* cancelFlag = static_cast< const MT::CTAtomic< bool >* >( userData );
    return GUCEF_NULL == cancelFlag || !cancelFlag->Load();
}

/*-------------------------------------------------------------------------*/

/** Owns an xatlas atlas for the duration of a generation */
class CXatlasScope
{
    public:

    CXatlasScope( void ) : m_atlas( xatlas::Create() ) {}
    ~CXatlasScope() { xatlas::Destroy( m_atlas ); }
    xatlas::Atlas* Get( void ) const { return m_atlas; }

    private:

    CXatlasScope( const CXatlasScope& );
    CXatlasScope& operator=( const CXatlasScope& );

    xatlas::Atlas* m_atlas;
};

}

/*-------------------------------------------------------------------------*/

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

    CXatlasScope scope;
    xatlas::Atlas* atlas = scope.Get();
    xatlas::SetPrint( &XatlasPrint, false );
    xatlas::SetProgressCallback( atlas, &XatlasProgress, const_cast< MT::CTAtomic< bool >* >( cancelFlag ) );

    // the flat vertex and index data of the meshes handed to xatlas, which copies it in AddMesh
    GUCEF::vector< UInt32 > addedMeshes;
    bool useInputUvs = false;
    for ( UInt32 m=0; m<scene.GetMeshCount(); ++m )
    {
        const CBakeMesh& mesh = scene.GetMesh( m );
        if ( !mesh.IsLightmapped() || 0 == mesh.GetTriangleCount() )
            continue;

        GUCEF::vector< Float32 > positions;
        GUCEF::vector< Float32 > normals;
        GUCEF::vector< Float32 > uvs;
        GUCEF::vector< UInt32 > indices;
        positions.reserve( (size_t) mesh.GetVertexCount() * 3 );
        for ( UInt32 v=0; v<mesh.GetVertexCount(); ++v )
        {
            const TVector3& p = mesh.GetPosition( v );
            positions.push_back( p.x ); positions.push_back( p.y ); positions.push_back( p.z );
            const TVector3& n = mesh.GetNormal( v );
            normals.push_back( n.x ); normals.push_back( n.y ); normals.push_back( n.z );
            const TVector2& uv = mesh.GetLightmapUv( v );
            uvs.push_back( uv.x ); uvs.push_back( uv.y );
        }
        for ( UInt32 t=0; t<mesh.GetTriangleCount(); ++t )
        {
            indices.push_back( mesh.GetIndex( t, 0 ) );
            indices.push_back( mesh.GetIndex( t, 1 ) );
            indices.push_back( mesh.GetIndex( t, 2 ) );
        }

        xatlas::MeshDecl declaration;
        declaration.vertexPositionData = &positions[ 0 ];
        declaration.vertexPositionStride = sizeof( Float32 ) * 3;
        declaration.vertexCount = mesh.GetVertexCount();
        if ( mesh.HasNormals() )
        {
            declaration.vertexNormalData = &normals[ 0 ];
            declaration.vertexNormalStride = sizeof( Float32 ) * 3;
        }
        if ( mesh.HasLightmapUv() && !mesh.IsLightmapUvGenerated() )
        {
            declaration.vertexUvData = &uvs[ 0 ];
            declaration.vertexUvStride = sizeof( Float32 ) * 2;
            useInputUvs = true;
        }
        declaration.indexData = &indices[ 0 ];
        declaration.indexCount = (UInt32) indices.size();
        declaration.indexFormat = xatlas::IndexFormat::UInt32;

        const xatlas::AddMeshError error = xatlas::AddMesh( atlas, declaration );
        if ( xatlas::AddMeshError::Success != error )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "UvAtlas: mesh " << m << " was rejected by xatlas: " << xatlas::StringForEnum( error ) );
            return false;
        }
        addedMeshes.push_back( m );
    }
    if ( addedMeshes.empty() )
        return true;     // nothing is lightmapped: an atlas without pages
    xatlas::AddMeshJoin( atlas );

    xatlas::ChartOptions chartOptions;
    chartOptions.useInputMeshUvs = useInputUvs;

    xatlas::PackOptions packOptions;
    packOptions.texelsPerUnit = settings.GetTexelsPerMetre();
    packOptions.resolution = settings.GetMaxPageSize();
    packOptions.maxChartSize = settings.GetMaxPageSize();
    packOptions.padding = settings.GetPadding();
    packOptions.bilinear = true;
    packOptions.bruteForce = false;
    packOptions.createImage = false;

    xatlas::Generate( atlas, chartOptions, packOptions );

    if ( ( GUCEF_NULL != cancelFlag && cancelFlag->Load() ) || 0 == atlas->width || 0 == atlas->height || 0 == atlas->atlasCount )
        return false;

    m_pageCount = atlas->atlasCount;
    m_pageWidth = atlas->width;
    m_pageHeight = atlas->height;
    m_chartCount = atlas->chartCount;

    const Float32 inverseWidth = 1.0f / (Float32) atlas->width;
    const Float32 inverseHeight = 1.0f / (Float32) atlas->height;
    for ( UInt32 i=0; i<atlas->meshCount; ++i )
    {
        const xatlas::Mesh& output = atlas->meshes[ i ];
        CUvAtlasMesh& result = m_meshes[ addedMeshes[ i ] ];
        result.m_sourceVertices.resize( output.vertexCount );
        result.m_uvs.resize( output.vertexCount );
        for ( UInt32 v=0; v<output.vertexCount; ++v )
        {
            result.m_sourceVertices[ v ] = output.vertexArray[ v ].xref;
            result.m_uvs[ v ] = TVector2( output.vertexArray[ v ].uv[ 0 ] * inverseWidth, output.vertexArray[ v ].uv[ 1 ] * inverseHeight );
        }
        result.m_triangles.assign( output.indexArray, output.indexArray + output.indexCount );
        result.m_pages.resize( output.indexCount / 3 );
        for ( UInt32 t=0; t<output.indexCount / 3; ++t )
        {
            const Int32 page = output.vertexArray[ output.indexArray[ (size_t) t * 3 ] ].atlasIndex;
            result.m_pages[ t ] = page < 0 ? 0 : (UInt32) page;
        }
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
