/*
 *  assetpluginUNREAL: fits a Chaos outfit to the body of the character that wears it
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

#include <math.h>

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALOUTFITRESIZER_H
#include "assetpluginUNREAL_CUnrealOutfitResizer.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALOUTFITRESIZER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALOUTFITRESIZER_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNREAL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const char* CUnrealOutfitResizer::MeasurementGroupName = "OutfitCollection::Measurements";
const Float64 CUnrealOutfitResizer::SameBodyTolerance = 1e-3;

/*-------------------------------------------------------------------------*/

CUnrealOutfitResizer::SPlan::SPlan( void )
    : bodyPart( 0 )
    , sourceBody()
    , partNamesBody( false )
    , resize( false )
    , largestDisplacement( 0.0 )
    , sampleCount( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

/** The name of the object an object path names: "/Game/Path/Name.Name" is "Name" */
static CORE::CString
ObjectNameOf( const CORE::CString& path )
{GUCEF_TRACE;

    CORE::CString name = CORE::ExtractFilename( path );
    const Int32 dot = name.HasChar( '.', true );
    return dot > 0 ? name.SubstrToIndex( (UInt32) dot, true ) : name;
}

/*-------------------------------------------------------------------------*/

/** Whether 'text' ends with 'tail' */
static bool
EndsWithText( const CORE::CString& text, const CORE::CString& tail )
{GUCEF_TRACE;

    if ( tail.IsNULLOrEmpty() || tail.Length() > text.Length() )
        return false;
    const UInt32 offset = text.Length() - tail.Length();
    for ( UInt32 i=0; i<tail.Length(); ++i )
        if ( text[ offset + i ] != tail[ i ] )
            return false;
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CUnrealOutfitResizer::ChoosePart( const CUnrealManagedArrayCollection& outfitCollection, const CORE::CString& bodyName, CORE::CString& sourceBody, bool& partNamesBody )
{GUCEF_TRACE;

    partNamesBody = false;
    sourceBody = CORE::CString::Empty;
    CORE::CString::StringVector meshes;
    if ( !outfitCollection.GetStrings( CUnrealOutfitConverter::BodyPartGroupName, "SkeletalMeshPath", meshes ) &&
         !outfitCollection.GetStrings( CUnrealOutfitConverter::BodyPartGroupName, "SkeletalMesh", meshes ) )
        return 0;
    for ( size_t i=0; i<meshes.size(); ++i )
    {
        const CORE::CString name = ObjectNameOf( meshes[ i ] );
        if ( name.IsNULLOrEmpty() )
            continue;
        // the names of the bodies end alike: SKM_Name_CombinedBody and CombinedBody
        const bool alike = name == bodyName || EndsWithText( bodyName, name ) || EndsWithText( name, bodyName );
        if ( alike )
        {
            sourceBody = meshes[ i ];
            partNamesBody = true;
            return (UInt32) i;
        }
    }
    sourceBody = meshes.empty() ? CORE::CString::Empty : meshes[ 0 ];
    return 0;
}

/*-------------------------------------------------------------------------*/

void
CUnrealOutfitResizer::GetBodyPositionsInFrame( const CUnrealSkeletalMesh& body, UInt32 lod, const CUnrealReferenceSkeleton& frame, TFloatVector& positions )
{GUCEF_TRACE;

    positions.clear();
    if ( lod >= body.GetLods().size() )
        return;
    const CUnrealSkeletalMesh::SLod& source = body.GetLods()[ lod ];

    // per bone of the body: from the bind pose of the body into that of the other skeleton, OtherWorld * BodyWorld^-1
    const CUnrealReferenceSkeleton::TBoneVector& bodyBones = body.GetSkeleton().GetBones();
    GUCEF::vector< MATH::TFloat32Matrix4D > bodyWorlds, frameWorlds;
    CUnrealCharacterAssembler::GetBindWorlds( body.GetSkeleton(), bodyWorlds );
    CUnrealCharacterAssembler::GetBindWorlds( frame, frameWorlds );
    UInt32 differing = 0;
    GUCEF::vector< MATH::TFloat32Matrix4D > rebind( bodyBones.size(), MATH::TFloat32Matrix4D::Identity() );
    for ( size_t b=0; b<bodyBones.size(); ++b )
    {
        const Int32 other = frame.FindBone( bodyBones[ b ].name );
        if ( other < 0 )
            continue;
        rebind[ b ] = frameWorlds[ (size_t) other ] * bodyWorlds[ b ].InverseAffine();
        for ( UInt32 r=0; r<3; ++r )
            for ( UInt32 c=0; c<4; ++c )
                if ( fabsf( rebind[ b ]( r, c ) - ( r == c ? 1.0f : 0.0f ) ) > 1e-4f )
                    ++differing;
    }

    for ( size_t s=0; s<source.sections.size(); ++s )
    {
        const CUnrealSkeletalMesh::SSection& section = source.sections[ s ];
        for ( size_t v=0; v<section.vertices.size(); ++v )
        {
            const CUnrealSkeletalMesh::SVertex& vertex = section.vertices[ v ];
            Float32 out[ 3 ] = { vertex.position[ 0 ], vertex.position[ 1 ], vertex.position[ 2 ] };
            if ( differing > 0 )
            {
                Float32 m[ 3 ][ 4 ] = { { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } };
                Float32 total = 0.0f;
                for ( UInt32 k=0; k<CUnrealSkeletalMesh::MaxInfluences; ++k )
                {
                    if ( 0 == vertex.weights[ k ] || vertex.bones[ k ] >= section.boneMap.size() || section.boneMap[ vertex.bones[ k ] ] >= rebind.size() )
                        continue;
                    const Float32 w = (Float32) vertex.weights[ k ] / 65535.0f;
                    const MATH::TFloat32Matrix4D& matrix = rebind[ section.boneMap[ vertex.bones[ k ] ] ];
                    for ( UInt32 r=0; r<3; ++r )
                        for ( UInt32 c=0; c<4; ++c )
                            m[ r ][ c ] += w * matrix( r, c );
                    total += w;
                }
                if ( total > 0.0f )
                    for ( UInt32 r=0; r<3; ++r )
                        out[ r ] = ( m[ r ][ 0 ] * vertex.position[ 0 ] + m[ r ][ 1 ] * vertex.position[ 1 ] + m[ r ][ 2 ] * vertex.position[ 2 ] + m[ r ][ 3 ] ) / total;
            }
            positions.push_back( out[ 0 ] );
            positions.push_back( out[ 1 ] );
            positions.push_back( out[ 2 ] );
        }
    }
}

/*-------------------------------------------------------------------------*/

bool
CUnrealOutfitResizer::Prepare( const CUnrealManagedArrayCollection& outfitCollection ,
                               bool hasCustomResizing                                ,
                               const CUnrealSkeletalMesh& body                       ,
                               const CUnrealReferenceSkeleton& outfitSkeleton        ,
                               CUnrealOutfitConverter::CResizeField& field           ,
                               SPlan& plan                                           ,
                               CORE::CString& refusal                                )
{GUCEF_TRACE;

    plan = SPlan();
    if ( 0 == CUnrealOutfitConverter::GetBodyPartCount( outfitCollection ) )
    {
        refusal = "the outfit has no body part with a resizing RBF";
        return false;
    }
    if ( hasCustomResizing )
    {
        refusal = "the outfit resizes regions by custom resizing (RenderCustomResizingBlend or SimCustomResizingBlend is not 0), which is not converted: the garment keeps the size of the body it was made on";
        return false;
    }
    if ( body.GetLods().empty() )
    {
        refusal = "the body has no LOD models to resize the outfit to";
        return false;
    }
    plan.bodyPart = ChoosePart( outfitCollection, body.GetName(), plan.sourceBody, plan.partNamesBody );
    TFloatVector target;
    GetBodyPositionsInFrame( body, 0, outfitSkeleton, target );
    if ( !field.Prepare( outfitCollection, plan.bodyPart, target, refusal ) )
        return false;
    plan.sampleCount = field.GetSampleCount();
    plan.largestDisplacement = field.GetLargestSampleDisplacement();
    plan.resize = plan.largestDisplacement > SameBodyTolerance;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CUnrealOutfitResizer::ResizeGarment( const CUnrealOutfitConverter::CResizeField& field, CUnrealSkeletalMesh& garment )
{GUCEF_TRACE;

    for ( size_t l=0; l<garment.GetLods().size(); ++l )
        for ( size_t s=0; s<garment.GetLods()[ l ].sections.size(); ++s )
        {
            CUnrealSkeletalMesh::TVertexVector& vertices = garment.GetLods()[ l ].sections[ s ].vertices;
            for ( size_t v=0; v<vertices.size(); ++v )
                field.MoveVertex( vertices[ v ].position, vertices[ v ].tangentZ, vertices[ v ].tangentX, vertices[ v ].tangentY );
        }
}

/*-------------------------------------------------------------------------*/

void
CUnrealOutfitResizer::DescribeMeasurements( const CUnrealManagedArrayCollection& outfitCollection, CORE::CDataNode& node )
{GUCEF_TRACE;

    CORE::CString::StringVector names;
    const UInt32 count = outfitCollection.GetGroupSize( MeasurementGroupName );
    if ( 0 == count || !outfitCollection.GetStrings( MeasurementGroupName, "Name", names ) || names.size() != count )
        return;
    const CUnrealManagedArrayCollection::TAttributeVector& attributes = outfitCollection.GetAttributes();
    for ( size_t a=0; a<attributes.size(); ++a )
    {
        if ( MeasurementGroupName != attributes[ a ].GetGroup() || 9 != attributes[ a ].GetType() )
            continue;
        TFloatVector values;
        if ( !outfitCollection.GetFloats( MeasurementGroupName, attributes[ a ].GetName(), 1, values ) || values.size() != count )
            continue;
        CORE::CDataNode* size = node.AddChild( attributes[ a ].GetName(), GUCEF_DATATYPE_OBJECT );
        for ( UInt32 m=0; m<count; ++m )
            size->SetAttribute( names[ m ], values[ m ] );
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
