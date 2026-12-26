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

#ifndef ASSETCONVERTERLIB_CASSETMORPHTARGET_H
#include "AssetConverterLib_CAssetMorphTarget.h"
#define ASSETCONVERTERLIB_CASSETMORPHTARGET_H
#endif /* ASSETCONVERTERLIB_CASSETMORPHTARGET_H ? */

#include <math.h>

#include "assetpluginUSD_CUsdSkelReader.h"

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

/** The index of every name */
static void
IndexNames( const CORE::CString::StringVector& names, GUCEF::map< CORE::CString, UInt32 >& index )
{GUCEF_TRACE;

    for ( size_t n=0; n<names.size(); ++n )
        index[ names[ n ] ] = (UInt32) n;
}

/*-------------------------------------------------------------------------*/

CUsdSkelReader::CUsdSkelReader( CUsdImportContext& context )
    : m_context( &context )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CUsdSkelReader::FindSkeleton( const CUsdPrim& prim, CUsdPrim& skeleton ) const
{GUCEF_TRACE;

    CUsdPrim current = prim;
    for ( ;; )
    {
        CORE::CString::StringVector targets;
        current.GetRelationshipTargets( "skel:skeleton", targets );
        if ( !targets.empty() )
            return m_context->GetStage().GetPrim( CUsdPath( targets[ 0 ] ), skeleton ) && skeleton.GetTypeName() == "Skeleton";
        CUsdPrim parent;
        if ( !current.GetParent( parent ) )
            return false;
        current = parent;
    }
}

/*-------------------------------------------------------------------------*/

Int32
CUsdSkelReader::ReadSkeleton( const CUsdPrim& skeleton, UInt32 skeletonNode )
{GUCEF_TRACE;

    const CORE::CString key = skeleton.GetPath().GetText();
    const Int32 known = m_context->Lookup( CUsdImportContext::CACHE_SKIN, key );
    if ( known >= 0 )
        return known;

    CORE::CString::StringVector joints;
    if ( !CUsdAttributeReader::GetTexts( skeleton, "joints", joints ) || joints.empty() )
    {
        m_context->Skipped( key, "The skeleton has no joints" );
        return -1;
    }
    const size_t count = joints.size();
    GUCEF::vector< Float64 > bindNumbers;
    GUCEF::vector< Float64 > restNumbers;
    const bool hasBind = CUsdAttributeReader::GetNumbers( skeleton, "bindTransforms", bindNumbers ) && bindNumbers.size() == count * 16;
    const bool hasRest = CUsdAttributeReader::GetNumbers( skeleton, "restTransforms", restNumbers ) && restNumbers.size() == count * 16;
    if ( !hasBind )
        m_context->Approximated( key, "The skeleton has no bind transforms: the inverse bind matrices are made from the rest transforms" );

    GUCEF::map< CORE::CString, UInt32 > jointIndex;
    IndexNames( joints, jointIndex );
    ASSETCONVERTER::CAssetScene& scene = m_context->GetScene();
    ASSETCONVERTER::CAssetSkin skin;
    skin.name = skeleton.GetName();
    skin.skeletonRoot = (Int32) skeletonNode;
    GUCEF::vector< MATH::TFloat64Matrix4D > bindWorld( count );
    GUCEF::vector< MATH::TFloat64Matrix4D > restLocal( count );
    GUCEF::vector< UInt32 > nodes;
    for ( size_t j=0; j<count; ++j )
    {
        Int32 parent = -1;
        CORE::CString name = joints[ j ];
        const Int32 slash = name.HasChar( '/', false );
        if ( slash >= 0 )
        {
            const CORE::CString parentPath = name.SubstrFromRange( 0, (UInt32) slash );
            name = name.SubstrFromRange( (UInt32) slash + 1, name.Length() );
            GUCEF::map< CORE::CString, UInt32 >::const_iterator found = jointIndex.find( parentPath );
            if ( found != jointIndex.end() && found->second < j )
                parent = (Int32) found->second;
            else
                m_context->Warning( key, "The parent of the joint " + joints[ j ] + " is not a joint before it: the joint is attached to the skeleton" );
        }
        if ( hasBind )
            bindWorld[ j ] = CUsdXformReader::MatrixFromNumbers( &bindNumbers[ j * 16 ] );
        if ( hasRest )
            restLocal[ j ] = CUsdXformReader::MatrixFromNumbers( &restNumbers[ j * 16 ] );
        if ( hasBind && !hasRest )
        {
            MATH::TFloat64Matrix4D parentInverse;
            if ( parent >= 0 && bindWorld[ (size_t) parent ].TryInverse( parentInverse, 1.0e-12 ) )
                restLocal[ j ] = parentInverse * bindWorld[ j ];
            else
                restLocal[ j ] = bindWorld[ j ];
        }
        else if ( !hasBind && hasRest )
        {
            bindWorld[ j ] = parent >= 0 ? bindWorld[ (size_t) parent ] * restLocal[ j ] : restLocal[ j ];
        }
        const UInt32 node = scene.AddNode( name, parent >= 0 ? (Int32) nodes[ (size_t) parent ] : (Int32) skeletonNode );
        MATH::TFloat32Transform3D transform;
        CUsdXformReader::ToTransform( restLocal[ j ], transform );
        scene.m_nodes[ node ].transform = transform;
        nodes.push_back( node );
        skin.joints.push_back( node );
        MATH::TFloat64Matrix4D inverse;
        if ( !bindWorld[ j ].TryInverse( inverse, 1.0e-12 ) )
            inverse = MATH::TFloat64Matrix4D::Identity();
        skin.inverseBindMatrices.push_back( MATH::TFloat32Matrix4D( inverse ) );
    }
    scene.m_skins.push_back( skin );
    const Int32 index = (Int32) scene.m_skins.size() - 1;
    m_context->Remember( CUsdImportContext::CACHE_SKIN, key, index );
    return index;
}

/*-------------------------------------------------------------------------*/

bool
CUsdSkelReader::ReadGeomBind( const CUsdPrim& meshPrim, MATH::TFloat64Matrix4D& matrix )
{GUCEF_TRACE;

    GUCEF::vector< Float64 > numbers;
    if ( !CUsdAttributeReader::GetNumbers( meshPrim, "primvars:skel:geomBindTransform", numbers ) && !CUsdAttributeReader::GetNumbers( meshPrim, "skel:geomBindTransform", numbers ) )
        return false;
    if ( numbers.size() < 16 )
        return false;
    matrix = CUsdXformReader::MatrixFromNumbers( &numbers[ 0 ] );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUsdSkelReader::SkinMesh( const CUsdPrim& meshPrim, const CUsdPrim& skeleton, Int32 skin, ASSETCONVERTER::CAssetMesh& mesh, const GUCEF::vector< GUCEF::vector< UInt32 > >& pointIndices )
{GUCEF_TRACE;

    const CORE::CString subject = meshPrim.GetPath().GetText();
    GUCEF::vector< Int64 > indices;
    GUCEF::vector< Float64 > weights;
    if ( skin < 0 || !CUsdAttributeReader::GetIntegers( meshPrim, "primvars:skel:jointIndices", indices ) || !CUsdAttributeReader::GetNumbers( meshPrim, "primvars:skel:jointWeights", weights ) || indices.size() != weights.size() || indices.empty() )
    {
        m_context->Skipped( subject, "The mesh is bound to a skeleton but has no usable joint indices and weights: the mesh is not skinned" );
        return false;
    }
    Int64 elementSize = 1;
    CUsdValue meta;
    if ( meshPrim.GetPropertyMetadata( "primvars:skel:jointIndices", "elementSize", meta ) && meta.GetNumberCount() > 0 )
        elementSize = meta.GetInt( 0 );
    if ( elementSize < 1 )
        elementSize = 1;
    if ( elementSize > 256 )
    {
        m_context->Skipped( subject, "The mesh has " + CORE::Int64ToString( elementSize ) + " joint influences per vertex, more than the 256 that are read: the mesh is not skinned" );
        return false;
    }
    bool constant = false;
    if ( meshPrim.GetPropertyMetadata( "primvars:skel:jointIndices", "interpolation", meta ) )
        constant = meta.GetString() == "constant";

    // the joints the indices of the mesh count in: the joints of the mesh when it names a subset, else those of the skeleton
    CORE::CString::StringVector skeletonJoints;
    CUsdAttributeReader::GetTexts( skeleton, "joints", skeletonJoints );
    CORE::CString::StringVector meshJoints;
    if ( !CUsdAttributeReader::GetTexts( meshPrim, "skel:joints", meshJoints ) || meshJoints.empty() )
        meshJoints = skeletonJoints;
    GUCEF::map< CORE::CString, UInt32 > skeletonIndex;
    IndexNames( skeletonJoints, skeletonIndex );
    GUCEF::vector< Int32 > jointMap;
    for ( size_t j=0; j<meshJoints.size(); ++j )
    {
        GUCEF::map< CORE::CString, UInt32 >::const_iterator found = skeletonIndex.find( meshJoints[ j ] );
        jointMap.push_back( found != skeletonIndex.end() ? (Int32) found->second : -1 );
    }

    MATH::TFloat64Matrix4D bind;
    const bool hasBind = ReadGeomBind( meshPrim, bind );
    const UInt32 stride = (UInt32) elementSize;
    for ( size_t s=0; s<mesh.subMeshes.size() && s<pointIndices.size(); ++s )
    {
        ASSETCONVERTER::CAssetSubMesh& sub = mesh.subMeshes[ s ];
        const GUCEF::vector< UInt32 >& source = pointIndices[ s ];
        sub.m_influencesPerVertex = stride;
        sub.m_joints.clear();
        sub.m_weights.clear();
        for ( size_t v=0; v<source.size(); ++v )
        {
            const size_t base = ( constant ? 0 : (size_t) source[ v ] ) * stride;
            Float64 sum = 0.0;
            const size_t first = sub.m_weights.size();
            for ( UInt32 k=0; k<stride; ++k )
            {
                UInt32 joint = 0;
                Float64 weight = 0.0;
                if ( base + k < indices.size() && indices[ base + k ] >= 0 && indices[ base + k ] < (Int64) jointMap.size() && jointMap[ (size_t) indices[ base + k ] ] >= 0 )
                {
                    joint = (UInt32) jointMap[ (size_t) indices[ base + k ] ];
                    weight = weights[ base + k ];
                }
                sub.m_joints.push_back( joint );
                sub.m_weights.push_back( (Float32) weight );
                sum += weight;
            }
            if ( sum > 0.0 )
                for ( UInt32 k=0; k<stride; ++k )
                    sub.m_weights[ first + k ] = (Float32) ( sub.m_weights[ first + k ] / sum );
        }
        if ( hasBind )
        {
            for ( size_t v=0; v+2<sub.m_positions.size(); v+=3 )
            {
                Float32* p = &sub.m_positions[ v ];
                const Float64 x = p[ 0 ], y = p[ 1 ], z = p[ 2 ];
                for ( UInt32 r=0; r<3; ++r )
                    p[ r ] = (Float32) ( bind( r, 0 ) * x + bind( r, 1 ) * y + bind( r, 2 ) * z + bind( r, 3 ) );
            }
            for ( size_t v=0; v+2<sub.m_normals.size(); v+=3 )
            {
                Float32* n = &sub.m_normals[ v ];
                const Float64 x = n[ 0 ], y = n[ 1 ], z = n[ 2 ];
                Float64 out[ 3 ];
                for ( UInt32 r=0; r<3; ++r )
                    out[ r ] = bind( r, 0 ) * x + bind( r, 1 ) * y + bind( r, 2 ) * z;
                const Float64 length = sqrt( out[ 0 ] * out[ 0 ] + out[ 1 ] * out[ 1 ] + out[ 2 ] * out[ 2 ] );
                for ( UInt32 r=0; r<3; ++r )
                    n[ r ] = length > 0.0 ? (Float32) ( out[ r ] / length ) : (Float32) out[ r ];
            }
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CUsdSkelReader::ReadBlendShapes( const CUsdPrim& meshPrim, ASSETCONVERTER::CAssetMesh& mesh, const GUCEF::vector< GUCEF::vector< UInt32 > >& pointIndices )
{GUCEF_TRACE;

    CORE::CString::StringVector names;
    CORE::CString::StringVector targets;
    if ( !CUsdAttributeReader::GetTexts( meshPrim, "skel:blendShapes", names ) || names.empty() )
        return 0;
    meshPrim.GetRelationshipTargets( "skel:blendShapeTargets", targets );
    const CORE::CString subject = meshPrim.GetPath().GetText();
    MATH::TFloat64Matrix4D bind;
    const bool hasBind = ReadGeomBind( meshPrim, bind );
    UInt32 added = 0;
    for ( size_t i=0; i<names.size() && i<targets.size(); ++i )
    {
        CUsdPrim shape;
        if ( !m_context->GetStage().GetPrim( CUsdPath( targets[ i ] ), shape ) )
        {
            m_context->Warning( subject, "The blend shape " + names[ i ] + " names the prim " + targets[ i ] + ", which does not exist" );
            continue;
        }
        GUCEF::vector< Float64 > offsets;
        GUCEF::vector< Float64 > normalOffsets;
        GUCEF::vector< Int64 > shapePoints;
        CUsdAttributeReader::GetNumbers( shape, "offsets", offsets );
        CUsdAttributeReader::GetNumbers( shape, "normalOffsets", normalOffsets );
        const bool hasIndices = CUsdAttributeReader::GetIntegers( shape, "pointIndices", shapePoints );
        CORE::CString::StringVector shapeProperties;
        shape.GetPropertyNames( shapeProperties );
        for ( size_t p=0; p<shapeProperties.size(); ++p )
            if ( shapeProperties[ p ].StartsWith( "inbetweens:" ) )
            {
                m_context->ApproximatedOnce( "inbetweens", subject, "A blend shape has in-between shapes: only the full shape is converted" );
                break;
            }
        // the slot of a point in the offsets
        GUCEF::vector< Int32 > slotOfPoint;
        if ( hasIndices )
        {
            Int64 highest = -1;
            for ( size_t k=0; k<shapePoints.size(); ++k )
                if ( shapePoints[ k ] > highest )
                    highest = shapePoints[ k ];
            slotOfPoint.assign( (size_t) ( highest + 1 ), -1 );
            for ( size_t k=0; k<shapePoints.size(); ++k )
                if ( shapePoints[ k ] >= 0 )
                    slotOfPoint[ (size_t) shapePoints[ k ] ] = (Int32) k;
        }
        for ( size_t s=0; s<mesh.subMeshes.size() && s<pointIndices.size(); ++s )
        {
            const GUCEF::vector< UInt32 >& source = pointIndices[ s ];
            ASSETCONVERTER::CAssetMorphTarget target;
            target.name = names[ i ];
            target.positionDeltas.assign( source.size() * 3, 0.0f );
            if ( !normalOffsets.empty() )
                target.normalDeltas.assign( source.size() * 3, 0.0f );
            for ( size_t v=0; v<source.size(); ++v )
            {
                Int64 slot = source[ v ];
                if ( hasIndices )
                    slot = source[ v ] < slotOfPoint.size() ? slotOfPoint[ source[ v ] ] : -1;
                if ( slot < 0 )
                    continue;
                for ( UInt32 pass=0; pass<2; ++pass )
                {
                    const GUCEF::vector< Float64 >& data = 0 == pass ? offsets : normalOffsets;
                    if ( data.size() < (size_t) ( slot + 1 ) * 3 )
                        continue;
                    Float64 value[ 3 ] = { data[ (size_t) slot * 3 ], data[ (size_t) slot * 3 + 1 ], data[ (size_t) slot * 3 + 2 ] };
                    if ( hasBind )
                    {
                        const Float64 x = value[ 0 ], y = value[ 1 ], z = value[ 2 ];
                        for ( UInt32 r=0; r<3; ++r )
                            value[ r ] = bind( r, 0 ) * x + bind( r, 1 ) * y + bind( r, 2 ) * z;
                    }
                    ASSETCONVERTER::CAssetMorphTarget::TFloatVector& deltas = 0 == pass ? target.positionDeltas : target.normalDeltas;
                    for ( UInt32 c=0; c<3; ++c )
                        deltas[ v * 3 + c ] = (Float32) value[ c ];
                }
            }
            mesh.subMeshes[ s ].m_morphTargets.push_back( target );
        }
        ++added;
    }
    return added;
}

/*-------------------------------------------------------------------------*/

void
CUsdSkelReader::ReadJointChannels( const CUsdPrim& animation, const char* attribute, UInt32 components, ASSETCONVERTER::TAnimationPath path, const GUCEF::vector< Int32 >& jointNodes, Float64 timeCodesPerSecond, ASSETCONVERTER::CAssetAnimation& result, Float64& first, Float64& last ) const
{GUCEF_TRACE;

    GUCEF::vector< Float64 > times;
    CUsdAttributeReader::GetSampleTimes( animation, attribute, times );
    if ( times.empty() )
        return;
    GUCEF::vector< ASSETCONVERTER::CAssetAnimationChannel > channels( jointNodes.size() );
    for ( size_t j=0; j<jointNodes.size(); ++j )
    {
        channels[ j ].targetNode = jointNodes[ j ] >= 0 ? (UInt32) jointNodes[ j ] : 0;
        channels[ j ].path = path;
        channels[ j ].interpolation = ASSETCONVERTER::ANIMATIONINTERPOLATION_LINEAR;
    }
    for ( size_t t=0; t<times.size(); ++t )
    {
        CUsdValue value;
        GUCEF::vector< Float64 > numbers;
        if ( !CUsdAttributeReader::GetValueAt( animation, attribute, times[ t ], value ) )
            continue;
        CUsdAttributeReader::GetValueNumbers( value, numbers );
        if ( times[ t ] < first )
            first = times[ t ];
        if ( times[ t ] > last )
            last = times[ t ];
        for ( size_t j=0; j<jointNodes.size(); ++j )
        {
            if ( jointNodes[ j ] < 0 || ( j + 1 ) * components > numbers.size() )
                continue;
            ASSETCONVERTER::CAssetAnimationChannel& channel = channels[ j ];
            channel.times.push_back( (Float32) ( times[ t ] / timeCodesPerSecond ) );
            const Float64* n = &numbers[ j * components ];
            if ( ASSETCONVERTER::ANIMATIONPATH_ROTATION == path )
            {
                // real part first in the file, last in the model
                channel.values.push_back( (Float32) n[ 1 ] );
                channel.values.push_back( (Float32) n[ 2 ] );
                channel.values.push_back( (Float32) n[ 3 ] );
                channel.values.push_back( (Float32) n[ 0 ] );
            }
            else
            {
                for ( UInt32 c=0; c<components; ++c )
                    channel.values.push_back( (Float32) n[ c ] );
            }
        }
    }
    for ( size_t j=0; j<channels.size(); ++j )
        if ( jointNodes[ j ] >= 0 && !channels[ j ].times.empty() )
            result.channels.push_back( channels[ j ] );
}

/*-------------------------------------------------------------------------*/

void
CUsdSkelReader::ReadAnimation( const CUsdPrim& skeleton, Int32 skin, const GUCEF::vector< UInt32 >& morphNodes )
{GUCEF_TRACE;

    if ( skin < 0 )
        return;
    // the animation source of the skeleton or of its closest ancestor that has one
    CUsdPrim current = skeleton;
    CORE::CString::StringVector sources;
    for ( ;; )
    {
        current.GetRelationshipTargets( "skel:animationSource", sources );
        CUsdPrim parent;
        if ( !sources.empty() || !current.GetParent( parent ) )
            break;
        current = parent;
    }
    if ( sources.empty() )
        return;
    CUsdPrim source;
    if ( !m_context->GetStage().GetPrim( CUsdPath( sources[ 0 ] ), source ) || source.GetTypeName() != "SkelAnimation" )
        return;

    const CORE::CString subject = source.GetPath().GetText();
    const CORE::CString key = skeleton.GetPath().GetText() + "|" + subject;
    if ( m_context->Lookup( CUsdImportContext::CACHE_NODE, key ) >= 0 )
        return;
    m_context->Remember( CUsdImportContext::CACHE_NODE, key, 1 );

    ASSETCONVERTER::CAssetScene& scene = m_context->GetScene();
    const ASSETCONVERTER::CAssetSkin& skinData = scene.m_skins[ (size_t) skin ];
    CORE::CString::StringVector skeletonJoints;
    CUsdAttributeReader::GetTexts( skeleton, "joints", skeletonJoints );
    CORE::CString::StringVector animationJoints;
    if ( !CUsdAttributeReader::GetTexts( source, "joints", animationJoints ) || animationJoints.empty() )
        animationJoints = skeletonJoints;
    GUCEF::map< CORE::CString, UInt32 > skeletonIndex;
    IndexNames( skeletonJoints, skeletonIndex );
    GUCEF::vector< Int32 > jointNodes;
    for ( size_t j=0; j<animationJoints.size(); ++j )
    {
        GUCEF::map< CORE::CString, UInt32 >::const_iterator found = skeletonIndex.find( animationJoints[ j ] );
        jointNodes.push_back( found != skeletonIndex.end() && found->second < skinData.joints.size() ? (Int32) skinData.joints[ found->second ] : -1 );
    }

    ASSETCONVERTER::CAssetAnimation result;
    result.name = source.GetName();
    const Float64 rate = m_context->GetStage().GetTimeCodesPerSecond();
    Float64 first = 1.0e300;
    Float64 last = -1.0e300;
    ReadJointChannels( source, "translations", 3, ASSETCONVERTER::ANIMATIONPATH_TRANSLATION, jointNodes, rate, result, first, last );
    ReadJointChannels( source, "rotations", 4, ASSETCONVERTER::ANIMATIONPATH_ROTATION, jointNodes, rate, result, first, last );
    ReadJointChannels( source, "scales", 3, ASSETCONVERTER::ANIMATIONPATH_SCALE, jointNodes, rate, result, first, last );

    // blend shape weights
    CORE::CString::StringVector shapeNames;
    GUCEF::vector< Float64 > times;
    CUsdAttributeReader::GetTexts( source, "blendShapes", shapeNames );
    CUsdAttributeReader::GetSampleTimes( source, "blendShapeWeights", times );
    if ( !shapeNames.empty() && !times.empty() )
    {
        for ( size_t m=0; m<morphNodes.size(); ++m )
        {
            ASSETCONVERTER::CAssetAnimationChannel channel;
            channel.targetNode = morphNodes[ m ];
            channel.path = ASSETCONVERTER::ANIMATIONPATH_WEIGHTS;
            channel.interpolation = ASSETCONVERTER::ANIMATIONINTERPOLATION_LINEAR;
            channel.targetNames = shapeNames;
            for ( size_t t=0; t<times.size(); ++t )
            {
                CUsdValue value;
                GUCEF::vector< Float64 > numbers;
                if ( !CUsdAttributeReader::GetValueAt( source, "blendShapeWeights", times[ t ], value ) )
                    continue;
                CUsdAttributeReader::GetValueNumbers( value, numbers );
                if ( numbers.size() < shapeNames.size() )
                    continue;
                if ( times[ t ] < first )
                    first = times[ t ];
                if ( times[ t ] > last )
                    last = times[ t ];
                channel.times.push_back( (Float32) ( times[ t ] / rate ) );
                for ( size_t w=0; w<shapeNames.size(); ++w )
                    channel.values.push_back( (Float32) numbers[ w ] );
            }
            if ( !channel.times.empty() )
                result.channels.push_back( channel );
        }
    }
    if ( result.channels.empty() )
    {
        m_context->Info( subject, "The animation has no time samples: it is not converted" );
        return;
    }
    result.firstFrame = (Float32) first;
    result.lastFrame = (Float32) last;
    result.frameRate = (Float32) rate;
    result.sampled = false;
    result.loop = false;
    scene.m_animations.push_back( result );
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
