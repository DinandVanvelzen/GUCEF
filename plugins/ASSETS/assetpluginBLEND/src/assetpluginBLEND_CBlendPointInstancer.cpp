/*
 *  assetpluginBLEND: Instances of the children of a mesh at its vertices and faces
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
//      INCLUDES                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MATH_CTNUMERICTRAITS_H
#include "gucefMATH_CTNumericTraits.h"
#define GUCEF_MATH_CTNUMERICTRAITS_H
#endif /* GUCEF_MATH_CTNUMERICTRAITS_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDINSTANCEORIENTATION_H
#include "assetpluginBLEND_CBlendInstanceOrientation.h"
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDINSTANCEORIENTATION_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDINSTANCEORIENTATION_H ? */

#include "assetpluginBLEND_CBlendPointInstancer.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace BLEND {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                   //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

static const char* const SourceName = "blend";

}

/*-------------------------------------------------------------------------*/

CBlendPointInstancer::CBlendPointInstancer( ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report )
    : m_scene( scene )
    , m_report( report )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

UInt32
CBlendPointInstancer::Build( const CORE::CString& parentName, UInt32 parentNode, CBlendInstanceFlags::EKind kind, Int64 transflag, Float32 faceScale,
                             const CBlendInstanceFlags& flags, const CBlendMeshTopology& topology, const TChildVector& children )
{GUCEF_TRACE;

    const bool isVertices = CBlendInstanceFlags::KIND_VERTICES == kind;
    const UInt32 siteCount = isVertices ? topology.GetVertexCount() : topology.GetFaceCount();
    const bool isRotated = isVertices && flags.IsRotationUsed( transflag );
    const bool isScaled = !isVertices && flags.IsFaceScaleUsed( transflag );
    UInt32 total = 0;
    UInt32 sheared = 0;

    for ( size_t c=0; c<children.size(); ++c )
    {
        const CBlendInstanceChild& child = children[ c ];
        if ( child.GetMesh() < 0 )
            continue;
        ASSETCONVERTER::CAssetInstanceBatch batch;
        batch.name = child.GetName();
        batch.node = parentNode;
        batch.mesh = child.GetMesh();
        for ( UInt32 s=0; s<siteCount; ++s )
        {
            MATH::TFloat32Vector3D position;
            MATH::TFloat32Quaternion rotation;
            MATH::TFloat32Vector3D scale( 1.0f, 1.0f, 1.0f );
            if ( isVertices )
            {
                position = topology.GetPosition( s );
                if ( isRotated )
                    rotation = CBlendInstanceOrientation::VecToQuat( topology.GetVertexNormal( s ), child.GetTrackAxis(), child.GetUpAxis() );
            }
            else
            {
                if ( topology.GetCornerCount( s ) < 3 )
                    continue;
                position = topology.GetFaceCenter( s );
                rotation = CBlendInstanceOrientation::TriToQuat( topology.GetPosition( topology.GetCornerVertex( s, 0 ) ), topology.GetPosition( topology.GetCornerVertex( s, 1 ) ), topology.GetFaceNormal( s ) );
                if ( isScaled )
                {
                    const Float32 size = MATH::CTNumericTraits< Float32 >::Sqrt( topology.GetFaceArea( s ) ) * faceScale;
                    scale = MATH::TFloat32Vector3D( size, size, size );
                }
            }
            const MATH::TFloat32Matrix4D placement = MATH::TFloat32Matrix4D::FromTRS( position, rotation, scale );
            MATH::TFloat32Transform3D transform;
            if ( !MATH::TFloat32Transform3D::FromMatrix( placement * child.GetRelativeMatrix(), transform ) )
            {
                ++sheared;
                transform = MATH::TFloat32Transform3D();
                transform.position = position;
                transform.rotation = rotation;
            }
            const Float32 translation[ 3 ] = { transform.position.x, transform.position.y, transform.position.z };
            const Float32 quaternion[ 4 ] = { transform.rotation.x, transform.rotation.y, transform.rotation.z, transform.rotation.w };
            const Float32 size[ 3 ] = { transform.scale.x, transform.scale.y, transform.scale.z };
            batch.AddInstance( translation, quaternion, size );
        }
        if ( 0 == batch.GetInstanceCount() )
            continue;
        batch.extras.SetAttribute( "parent", parentName );
        batch.extras.SetAttribute( "instancing", isVertices ? "vertices" : "faces" );
        batch.extras.SetAttribute( "alignToNormal", isRotated || !isVertices );
        total += batch.GetInstanceCount();
        m_report.AddInfo( SourceName, parentName, CORE::UInt32ToString( batch.GetInstanceCount() ) + " instance(s) of " + child.GetName() + " at the " + ( isVertices ? "vertices" : "faces" ) + " of the mesh" );
        m_scene.m_instanceBatches.push_back( batch );
    }
    if ( sheared > 0 )
        m_report.AddApproximation( SourceName, parentName, CORE::UInt32ToString( sheared ) + " instance(s) have a shear that a transform of translation, rotation and scale cannot hold: the shear is left out" );
    return total;
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace BLEND */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
