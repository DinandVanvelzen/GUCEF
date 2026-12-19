/*
 *  assetpluginBLEND: The Blender mirror modifier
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

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDMESHCUTTER_H
#include "assetpluginBLEND_CBlendMeshCutter.h"
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDMESHCUTTER_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDMESHCUTTER_H ? */

#include "assetpluginBLEND_CBlendMirrorModifier.h"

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

/** MirrorModifierData.flag */
static const Int64 MirrorFlipU = 1 << 1;
static const Int64 MirrorFlipV = 1 << 2;
static const Int64 MirrorAxisFirst = 1 << 3;
static const Int64 MirrorVertexGroups = 1 << 6;
static const Int64 MirrorBisectFirst = 1 << 8;
static const Int64 MirrorBisectFlipFirst = 1 << 11;

/*-------------------------------------------------------------------------*/

bool
CBlendMirrorModifier::Apply( const CBlendStructView& modifier, ASSETCONVERTER::CAssetMesh& mesh, CBlendModifierContext& context )
{GUCEF_TRACE;

    ASSETCONVERTER::CConversionReport& report = context.GetReport();
    const CORE::CString& name = context.GetName();
    CBlendMeshEditor::TFaceMaps& faces = context.GetFaces();

    // the mirror happens in the space of the mirror object: M takes a point of the mesh to that space
    MATH::TFloat32Matrix4D toMirrorSpace;
    if ( 0 != modifier.GetPointer( "mirror_ob" ) )
    {
        MATH::TFloat32Matrix4D own, mirrorObject;
        if ( !context.GetObjectMatrix( own ) || !context.GetPointedMatrix( modifier.Deref( "mirror_ob" ), mirrorObject ) )
        {
            report.AddSkipped( SourceName, name, "the mirror modifier mirrors about another object whose matrix is not known: not evaluated" );
            return false;
        }
        toMirrorSpace = mirrorObject.InverseAffine() * own;
    }
    const MATH::TFloat32Matrix4D fromMirrorSpace = toMirrorSpace.InverseAffine();

    const Int64 flag = modifier.GetInt( "flag" );
    CBlendMeshEditor::FitFaceMaps( mesh, faces );
    for ( UInt32 axis=0; axis<3; ++axis )
    {
        if ( 0 == ( flag & ( MirrorAxisFirst << axis ) ) )
            continue;

        // the bisect keeps the side of the plane that is not mirrored away: the positive side, the negative one when flipped
        if ( 0 != ( flag & ( MirrorBisectFirst << axis ) ) )
        {
            const Float32 sign = 0 != ( flag & ( MirrorBisectFlipFirst << axis ) ) ? -1.0f : 1.0f;
            Float32 normal[ 3 ] = { toMirrorSpace( axis, 0 ), toMirrorSpace( axis, 1 ), toMirrorSpace( axis, 2 ) };
            Float32 offset = toMirrorSpace( axis, 3 );
            const Float32 length = sqrtf( normal[ 0 ] * normal[ 0 ] + normal[ 1 ] * normal[ 1 ] + normal[ 2 ] * normal[ 2 ] );
            if ( length > 0.0f )
            {
                for ( UInt32 c=0; c<3; ++c )
                    normal[ c ] = normal[ c ] * sign / length;
                offset = offset * sign / length;
                const Float32 threshold = (Float32) modifier.GetFloat( "bisect_threshold", 0.001 ) / length;
                for ( size_t s=0; s<mesh.subMeshes.size(); ++s )
                    CBlendMeshCutter::KeepPositiveSide( mesh.subMeshes[ s ], faces[ s ], context.HasOrigins() ? &context.GetOrigins( (UInt32) s ) : GUCEF_NULL, normal, offset, threshold );
            }
        }

        // v' = M^-1 S M v with S the reflection of the axis
        MATH::TFloat32Matrix4D reflection;
        reflection( axis, axis ) = -1.0f;
        const MATH::TFloat32Matrix4D mirror = fromMirrorSpace * reflection * toMirrorSpace;
        const bool isFlipped = 0 != ( flag & MirrorVertexGroups );
        for ( size_t s=0; s<mesh.subMeshes.size(); ++s )
        {
            const ASSETCONVERTER::CAssetSubMesh original = mesh.subMeshes[ s ];
            const CBlendMeshEditor::TUInt32Vector originalFaces = faces[ s ];

            // the joints of the other side for the copy
            CBlendMeshEditor::TUInt32Vector jointMap;
            if ( isFlipped && original.IsSkinned() && GUCEF_NULL != context.GetEnvironment() )
            {
                const UInt32 range = CBlendMeshEditor::GetJointRange( original );
                for ( UInt32 j=0; j<range; ++j )
                {
                    const Int32 other = context.GetEnvironment()->GetFlippedJoint( context.GetObject(), j );
                    jointMap.push_back( other >= 0 ? (UInt32) other : j );
                }
            }
            CBlendMeshEditor::AppendTransformedCopy( mesh.subMeshes[ s ], faces[ s ], original, originalFaces, mirror, 0 != ( flag & MirrorFlipU ), 0 != ( flag & MirrorFlipV ), jointMap.empty() ? GUCEF_NULL : &jointMap );
            if ( context.HasOrigins() )
            {
                CBlendModifierContext::TUInt32Vector& origins = context.GetOrigins( (UInt32) s );
                const size_t count = origins.size();
                for ( size_t v=0; v<count; ++v )
                    origins.push_back( isFlipped ? origins[ v ] ^ CBlendModifierContext::OriginMirrored : origins[ v ] );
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
