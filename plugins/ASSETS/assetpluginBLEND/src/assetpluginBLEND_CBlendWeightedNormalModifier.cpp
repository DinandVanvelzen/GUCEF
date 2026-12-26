/*
 *  assetpluginBLEND: The Blender weighted normal modifier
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
//      INCLUDES                                                    //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <math.h>

#ifndef GUCEF_MATH_VECTORS_H
#include "gucefMATH_vectors.h"
#define GUCEF_MATH_VECTORS_H
#endif /* GUCEF_MATH_VECTORS_H ? */

#include <string.h>

#include "assetpluginBLEND_CBlendWeightedNormalModifier.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                   //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace BLEND {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

static const char* const SourceName = "blend";

}

/*-------------------------------------------------------------------------*/

bool
CBlendWeightedNormalModifier::Apply( const CBlendStructView& modifier, ASSETCONVERTER::CAssetMesh& mesh, CBlendModifierContext& context )
{GUCEF_TRACE;

    ASSETCONVERTER::CConversionReport& report = context.GetReport();
    const CORE::CString& name = context.GetName();
    CBlendMeshEditor::TFaceMaps& faces = context.GetFaces();
    (void) report; (void) name; (void) faces;

    if ( 0 != modifier.GetInt( "mode" ) )
    {
        report.AddSkipped( SourceName, name, "the weighted normal modifier does not weight by face area: not evaluated" );
        return false;
    }
    if ( 50 != modifier.GetInt( "weight", 50 ) )
        report.AddApproximation( SourceName, name, "the weighted normal modifier has a weight other than 50: the weight is not applied" );
    CBlendMeshEditor::FitFaceMaps( mesh, faces );

    for ( size_t s=0; s<mesh.subMeshes.size(); ++s )
    {
        ASSETCONVERTER::CAssetSubMesh& sub = mesh.subMeshes[ s ];
        const UInt32 vertexCount = sub.GetVertexCount();
        if ( sub.m_normals.size() != (size_t) vertexCount * 3 )
            continue;

        // the vertices at one position and with one normal share a group
        CBlendMeshEditor::TFloatVector unused;
        CBlendMeshEditor::TUInt32Vector welded;
        CBlendMeshEditor::ComputeSurfaceNormals( sub, unused, &welded );
        GUCEF::map< UInt64, GUCEF::vector< UInt32 > > byPosition;
        for ( UInt32 v=0; v<vertexCount; ++v )
            byPosition[ welded[ v ] ].push_back( v );
        CBlendMeshEditor::TUInt32Vector group( vertexCount, 0 );
        UInt32 groupCount = 0;
        for ( GUCEF::map< UInt64, GUCEF::vector< UInt32 > >::const_iterator p = byPosition.begin(); p != byPosition.end(); ++p )
        {
            GUCEF::vector< UInt32 > representatives;
            for ( size_t i=0; i<(*p).second.size(); ++i )
            {
                const UInt32 v = (*p).second[ i ];
                size_t found = representatives.size();
                for ( size_t r=0; r<representatives.size() && found == representatives.size(); ++r )
                    if ( 0 == memcmp( &sub.m_normals[ (size_t) v * 3 ], &sub.m_normals[ (size_t) ( (*p).second[ representatives[ r ] ] ) * 3 ], 12 ) )
                        found = r;
                if ( found == representatives.size() )
                    representatives.push_back( (UInt32) i );
                group[ v ] = groupCount + (UInt32) found;
            }
            groupCount += (UInt32) representatives.size();
        }

        // the area vector of every face (the triangles of a face are summed, so the cut into triangles does not matter)
        const CBlendMeshEditor::TUInt32Vector& faceNumbers = faces[ s ];
        GUCEF::map< UInt32, MATH::TFloat32Vector3D > faceVectors;
        for ( size_t t=0; t+2<sub.m_indices.size(); t+=3 )
        {
            const UInt32 corners[ 3 ] = { sub.m_indices[ t ], sub.m_indices[ t + 1 ], sub.m_indices[ t + 2 ] };
            const MATH::TFloat32Vector3D p0( sub.m_positions[ (size_t) corners[ 0 ] * 3 ], sub.m_positions[ (size_t) corners[ 0 ] * 3 + 1 ], sub.m_positions[ (size_t) corners[ 0 ] * 3 + 2 ] );
            const MATH::TFloat32Vector3D p1( sub.m_positions[ (size_t) corners[ 1 ] * 3 ], sub.m_positions[ (size_t) corners[ 1 ] * 3 + 1 ], sub.m_positions[ (size_t) corners[ 1 ] * 3 + 2 ] );
            const MATH::TFloat32Vector3D p2( sub.m_positions[ (size_t) corners[ 2 ] * 3 ], sub.m_positions[ (size_t) corners[ 2 ] * 3 + 1 ], sub.m_positions[ (size_t) corners[ 2 ] * 3 + 2 ] );
            faceVectors[ faceNumbers[ t / 3 ] ] += ( p1 - p0 ).Cross( p2 - p0 );
        }

        // every face counts once for every group of vertices that it touches
        CBlendMeshEditor::TFloatVector sums( (size_t) groupCount * 3, 0.0f );
        GUCEF::map< UInt64, UInt8 > counted;
        for ( size_t t=0; t+2<sub.m_indices.size(); t+=3 )
            for ( UInt32 c=0; c<3; ++c )
            {
                const UInt32 g = group[ sub.m_indices[ t + c ] ];
                const UInt64 key = ( (UInt64) g << 32 ) | faceNumbers[ t / 3 ];
                if ( counted.find( key ) != counted.end() )
                    continue;
                counted[ key ] = 1;
                const MATH::TFloat32Vector3D& n = faceVectors[ faceNumbers[ t / 3 ] ];
                sums[ (size_t) g * 3 ] += n.x;
                sums[ (size_t) g * 3 + 1 ] += n.y;
                sums[ (size_t) g * 3 + 2 ] += n.z;
            }
        for ( UInt32 v=0; v<vertexCount; ++v )
        {
            const MATH::TFloat32Vector3D n( sums[ (size_t) group[ v ] * 3 ], sums[ (size_t) group[ v ] * 3 + 1 ], sums[ (size_t) group[ v ] * 3 + 2 ] );
            const Float32 length = n.GetLength();
            if ( length > 0.0f )
            {
                sub.m_normals[ (size_t) v * 3 ] = n.x / length; sub.m_normals[ (size_t) v * 3 + 1 ] = n.y / length; sub.m_normals[ (size_t) v * 3 + 2 ] = n.z / length;
            }
        }
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                   //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace BLEND */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
