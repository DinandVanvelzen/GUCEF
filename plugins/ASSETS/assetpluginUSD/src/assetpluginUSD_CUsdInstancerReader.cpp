/*
 *  assetpluginUSD: GUCEF asset converter plugin: USD import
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

#include <math.h>

#include "assetpluginUSD_CUsdInstancerReader.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace USD {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CUsdInstancerReader::CUsdInstancerReader( CUsdImportContext& context, CUsdGeomReader& geom )
    : m_context( &context )
    , m_geom( &geom )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CUsdInstancerReader::Transform( const MATH::TFloat64Matrix4D& matrix, ASSETCONVERTER::CAssetSubMesh& sub )
{GUCEF_TRACE;

    for ( size_t v=0; v+2<sub.m_positions.size(); v+=3 )
    {
        Float32* p = &sub.m_positions[ v ];
        const Float64 x = p[ 0 ], y = p[ 1 ], z = p[ 2 ];
        for ( UInt32 r=0; r<3; ++r )
            p[ r ] = (Float32) ( matrix( r, 0 ) * x + matrix( r, 1 ) * y + matrix( r, 2 ) * z + matrix( r, 3 ) );
    }
    for ( size_t v=0; v+2<sub.m_normals.size(); v+=3 )
    {
        Float32* n = &sub.m_normals[ v ];
        const Float64 x = n[ 0 ], y = n[ 1 ], z = n[ 2 ];
        Float64 out[ 3 ];
        for ( UInt32 r=0; r<3; ++r )
            out[ r ] = matrix( r, 0 ) * x + matrix( r, 1 ) * y + matrix( r, 2 ) * z;
        const Float64 length = sqrt( out[ 0 ] * out[ 0 ] + out[ 1 ] * out[ 1 ] + out[ 2 ] * out[ 2 ] );
        for ( UInt32 r=0; r<3; ++r )
            n[ r ] = length > 0.0 ? (Float32) ( out[ r ] / length ) : (Float32) out[ r ];
    }
    if ( matrix.GetDeterminant() < 0.0 )
        sub.ReverseWinding();
}

/*-------------------------------------------------------------------------*/

void
CUsdInstancerReader::CollectMeshes( const CUsdPrim& prim, const MATH::TFloat64Matrix4D& parentMatrix, ASSETCONVERTER::CAssetMesh& merged, UInt32 depth )
{GUCEF_TRACE;

    if ( depth > 64 || !prim.IsActive() || prim.IsAbstract() )
        return;
    MATH::TFloat64Matrix4D local;
    bool resetsStack = false;
    CUsdXformReader::ReadLocalMatrix( prim, 0.0, local, resetsStack );
    const MATH::TFloat64Matrix4D matrix = parentMatrix * local;
    const CORE::CString type = prim.GetTypeName();
    if ( "Mesh" == type )
    {
        ASSETCONVERTER::CAssetMesh mesh;
        GUCEF::vector< GUCEF::vector< UInt32 > > pointIndices;
        if ( m_geom->ReadMesh( prim, mesh, pointIndices ) )
        {
            for ( size_t s=0; s<mesh.subMeshes.size(); ++s )
            {
                Transform( matrix, mesh.subMeshes[ s ] );
                merged.subMeshes.push_back( mesh.subMeshes[ s ] );
            }
        }
        return;
    }
    if ( "PointInstancer" == type )
    {
        m_context->Skipped( prim.GetPath().GetText(), "An instancer inside a prototype is not converted" );
        return;
    }
    CORE::CString::StringVector children;
    prim.GetChildNames( children );
    for ( size_t c=0; c<children.size(); ++c )
    {
        CUsdPrim child;
        if ( prim.GetChild( children[ c ], child ) )
            CollectMeshes( child, matrix, merged, depth + 1 );
    }
}

/*-------------------------------------------------------------------------*/

Int32
CUsdInstancerReader::ReadPrototypeMesh( const CUsdPrim& prototype, const CORE::CString& key )
{GUCEF_TRACE;

    const Int32 known = m_context->Lookup( CUsdImportContext::CACHE_MESH, key );
    if ( known >= 0 )
        return known;
    ASSETCONVERTER::CAssetMesh merged;
    merged.name = prototype.GetName();
    CollectMeshes( prototype, MATH::TFloat64Matrix4D::Identity(), merged, 0 );
    if ( merged.subMeshes.empty() )
        return -1;
    ASSETCONVERTER::CAssetScene& scene = m_context->GetScene();
    scene.m_meshes.push_back( merged );
    const Int32 index = (Int32) scene.m_meshes.size() - 1;
    m_context->Remember( CUsdImportContext::CACHE_MESH, key, index );
    return index;
}

/*-------------------------------------------------------------------------*/

bool
CUsdInstancerReader::Read( const CUsdPrim& instancer, UInt32 node )
{GUCEF_TRACE;

    const CORE::CString subject = instancer.GetPath().GetText();
    CORE::CString::StringVector prototypes;
    instancer.GetRelationshipTargets( "prototypes", prototypes );
    GUCEF::vector< Int64 > protoIndices;
    GUCEF::vector< Float64 > positions;
    if ( prototypes.empty() || !CUsdAttributeReader::GetIntegers( instancer, "protoIndices", protoIndices ) || !CUsdAttributeReader::GetNumbers( instancer, "positions", positions ) )
    {
        m_context->Skipped( subject, "The instancer has no prototypes or no instances" );
        return false;
    }
    GUCEF::vector< Float64 > orientations;
    GUCEF::vector< Float64 > scales;
    GUCEF::vector< Int64 > ids;
    GUCEF::vector< Int64 > invisible;
    CUsdAttributeReader::GetNumbers( instancer, "orientations", orientations );
    CUsdAttributeReader::GetNumbers( instancer, "scales", scales );
    CUsdAttributeReader::GetIntegers( instancer, "ids", ids );
    CUsdAttributeReader::GetIntegers( instancer, "invisibleIds", invisible );
    const size_t count = positions.size() / 3 < protoIndices.size() ? positions.size() / 3 : protoIndices.size();
    if ( count < protoIndices.size() )
        m_context->Warning( subject, "The instancer has more prototype indices than positions: the instances without a position are left out" );
    const bool hasOrientations = orientations.size() >= count * 4;
    const bool hasScales = scales.size() >= count * 3;

    ASSETCONVERTER::CAssetScene& scene = m_context->GetScene();
    for ( size_t p=0; p<prototypes.size(); ++p )
    {
        ASSETCONVERTER::CAssetInstanceBatch batch;
        for ( size_t i=0; i<count; ++i )
        {
            if ( protoIndices[ i ] != (Int64) p )
                continue;
            const Int64 id = i < ids.size() ? ids[ i ] : (Int64) i;
            bool hidden = false;
            for ( size_t k=0; k<invisible.size(); ++k )
                if ( invisible[ k ] == id )
                    hidden = true;
            if ( hidden )
                continue;
            const Float32 translation[ 3 ] = { (Float32) positions[ i * 3 ], (Float32) positions[ i * 3 + 1 ], (Float32) positions[ i * 3 + 2 ] };
            Float32 rotation[ 4 ] = { 0.0f, 0.0f, 0.0f, 1.0f };
            if ( hasOrientations )
            {
                // real part first in the file
                const Float64 w = orientations[ i * 4 ], x = orientations[ i * 4 + 1 ], y = orientations[ i * 4 + 2 ], z = orientations[ i * 4 + 3 ];
                const Float64 length = sqrt( x * x + y * y + z * z + w * w );
                if ( length > 0.0 )
                {
                    rotation[ 0 ] = (Float32) ( x / length ); rotation[ 1 ] = (Float32) ( y / length );
                    rotation[ 2 ] = (Float32) ( z / length ); rotation[ 3 ] = (Float32) ( w / length );
                }
            }
            Float32 scale[ 3 ] = { 1.0f, 1.0f, 1.0f };
            if ( hasScales )
                for ( UInt32 c=0; c<3; ++c )
                    scale[ c ] = (Float32) scales[ i * 3 + c ];
            batch.AddInstance( translation, rotation, scale );
        }
        if ( 0 == batch.GetInstanceCount() )
            continue;
        CUsdPrim prototype;
        if ( !m_context->GetStage().GetPrim( CUsdPath( prototypes[ p ] ), prototype ) )
        {
            m_context->Warning( subject, "The prototype " + prototypes[ p ] + " does not exist" );
            continue;
        }
        const Int32 mesh = ReadPrototypeMesh( prototype, "prototype|" + prototypes[ p ] );
        if ( mesh < 0 )
        {
            m_context->Skipped( prototypes[ p ], "The prototype holds no mesh: its instances are left out" );
            continue;
        }
        batch.name = instancer.GetName() + "_" + prototype.GetName();
        batch.node = node;
        batch.mesh = mesh;
        scene.m_instanceBatches.push_back( batch );
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace USD */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
