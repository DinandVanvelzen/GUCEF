/*
 *  assetpluginBLEND: The skeletons of the armature objects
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

#include <utility>

#ifndef ASSETCONVERTERLIB_CASSETSKIN_H
#include "AssetConverterLib_CAssetSkin.h"
#define ASSETCONVERTERLIB_CASSETSKIN_H
#endif /* ASSETCONVERTERLIB_CASSETSKIN_H ? */

#include "assetpluginBLEND_CBlendArmatureReader.h"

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

/** Bone.flag: the bone does not deform (BONE_NO_DEFORM) */
static const Int64 BoneNoDeform = 1 << 6;

/** The most bones that an armature is read with; more belongs to a damaged file */
static const UInt32 MaxBones = 65536;

}

/*-------------------------------------------------------------------------*/

CBlendArmatureReader::CBone::CBone( void )
    : m_name()
    , m_parent( -1 )
    , m_armatureMatrix()
    , m_restLocal()
    , m_length( 0.0f )
    , m_isDeform( true )
    , m_node( -1 )
{GUCEF_TRACE;

}

CBlendArmatureReader::CBone::CBone( const CORE::CString& name, Int32 parent, const MATH::TFloat32Matrix4D& armatureMatrix, const MATH::TFloat32Transform3D& restLocal, Float32 length, bool isDeform )
    : m_name( name )
    , m_parent( parent )
    , m_armatureMatrix( armatureMatrix )
    , m_restLocal( restLocal )
    , m_length( length )
    , m_isDeform( isDeform )
    , m_node( -1 )
{GUCEF_TRACE;

}

const CORE::CString& CBlendArmatureReader::CBone::GetName( void ) const { return m_name; }
Int32 CBlendArmatureReader::CBone::GetParent( void ) const { return m_parent; }
const MATH::TFloat32Matrix4D& CBlendArmatureReader::CBone::GetArmatureMatrix( void ) const { return m_armatureMatrix; }
const MATH::TFloat32Transform3D& CBlendArmatureReader::CBone::GetRestLocal( void ) const { return m_restLocal; }
Float32 CBlendArmatureReader::CBone::GetLength( void ) const { return m_length; }
bool CBlendArmatureReader::CBone::IsDeform( void ) const { return m_isDeform; }
Int32 CBlendArmatureReader::CBone::GetNode( void ) const { return m_node; }
void CBlendArmatureReader::CBone::SetNode( Int32 node ) { m_node = node; }

/*-------------------------------------------------------------------------*/

CBlendArmatureReader::CArmature::CArmature( void )
    : m_bones()
    , m_jointOfBone()
    , m_boneOfJoint()
    , m_node( -1 )
{GUCEF_TRACE;

}

void
CBlendArmatureReader::CArmature::AddBone( const CBone& bone )
{GUCEF_TRACE;

    m_bones.push_back( bone );
    if ( bone.IsDeform() )
    {
        m_jointOfBone.push_back( (Int32) m_boneOfJoint.size() );
        m_boneOfJoint.push_back( (Int32) m_bones.size() - 1 );
    }
    else
        m_jointOfBone.push_back( -1 );
}

UInt32 CBlendArmatureReader::CArmature::GetBoneCount( void ) const { return (UInt32) m_bones.size(); }
const CBlendArmatureReader::CBone& CBlendArmatureReader::CArmature::GetBone( UInt32 index ) const { return m_bones[ index ]; }
CBlendArmatureReader::CBone& CBlendArmatureReader::CArmature::GetBone( UInt32 index ) { return m_bones[ index ]; }
UInt32 CBlendArmatureReader::CArmature::GetJointCount( void ) const { return (UInt32) m_boneOfJoint.size(); }
Int32 CBlendArmatureReader::CArmature::GetJointOfBone( UInt32 bone ) const { return bone < m_jointOfBone.size() ? m_jointOfBone[ bone ] : -1; }
Int32 CBlendArmatureReader::CArmature::GetBoneOfJoint( UInt32 joint ) const { return joint < m_boneOfJoint.size() ? m_boneOfJoint[ joint ] : -1; }
Int32 CBlendArmatureReader::CArmature::GetNode( void ) const { return m_node; }
void CBlendArmatureReader::CArmature::SetNode( Int32 node ) { m_node = node; }

Int32
CBlendArmatureReader::CArmature::FindBone( const CORE::CString& name ) const
{GUCEF_TRACE;

    for ( size_t b=0; b<m_bones.size(); ++b )
        if ( m_bones[ b ].GetName() == name )
            return (Int32) b;
    return -1;
}

/*-------------------------------------------------------------------------*/

CBlendArmatureReader::CBlendArmatureReader( ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report )
    : m_scene( scene )
    , m_report( report )
    , m_armatures()
    , m_keys()
    , m_hasNodes()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CBlendArmatureReader::ReadBones( const CBlendStructView::TViewVector& bones, Int32 parent, const MATH::TFloat32Matrix4D& parentMatrix, CArmature& armature )
{GUCEF_TRACE;

    for ( size_t b=0; b<bones.size() && armature.GetBoneCount() < MaxBones; ++b )
    {
        const CBlendStructView& bone = bones[ b ];
        // the pose of the bone at rest in the space of the armature; a bone whose matrix was not stored is built from its head and rotation
        MATH::TFloat32Matrix4D matrix;
        Float32 values[ 16 ];
        if ( 16 == bone.GetFloats( "arm_mat", values, 16 ) )
            matrix = MATH::TFloat32Matrix4D::FromColumnMajor( values );
        else
        {
            Float32 rotation[ 9 ] = { 1, 0, 0, 0, 1, 0, 0, 0, 1 }, head[ 3 ] = { 0, 0, 0 };
            bone.GetFloats( "bone_mat", rotation, 9 );
            bone.GetFloats( "head", head, 3 );
            const Float32 offset = parent >= 0 ? armature.GetBone( (UInt32) parent ).GetLength() : 0.0f;
            const Float32 local[ 16 ] = { rotation[ 0 ], rotation[ 1 ], rotation[ 2 ], 0.0f, rotation[ 3 ], rotation[ 4 ], rotation[ 5 ], 0.0f, rotation[ 6 ], rotation[ 7 ], rotation[ 8 ], 0.0f, head[ 0 ], head[ 1 ] + offset, head[ 2 ], 1.0f };
            matrix = parentMatrix * MATH::TFloat32Matrix4D::FromColumnMajor( local );
        }

        MATH::TFloat32Matrix4D relative = parent >= 0 ? parentMatrix.InverseAffine() * matrix : matrix;
        MATH::TFloat32Transform3D restLocal;
        if ( !MATH::TFloat32Transform3D::FromMatrix( relative, restLocal ) )
            restLocal = MATH::TFloat32Transform3D();
        Float32 length = (Float32) bone.GetFloat( "length", 0.0 );
        if ( !( length >= 0.0f ) )
            length = 0.0f;
        armature.AddBone( CBone( bone.GetString( "name" ), parent, matrix, restLocal, length, 0 == ( bone.GetInt( "flag" ) & BoneNoDeform ) ) );
        const Int32 index = (Int32) armature.GetBoneCount() - 1;

        CBlendStructView::TViewVector children;
        if ( bone.GetList( "childbase", children ) && !children.empty() )
            ReadBones( children, index, matrix, armature );
    }
}

/*-------------------------------------------------------------------------*/

Int32
CBlendArmatureReader::Find( UInt64 key ) const
{GUCEF_TRACE;

    for ( size_t a=0; a<m_keys.size(); ++a )
        if ( m_keys[ a ] == key )
            return (Int32) a;
    return -1;
}

/*-------------------------------------------------------------------------*/

Int32
CBlendArmatureReader::Describe( UInt64 key, const CBlendStructView& armatureObject )
{GUCEF_TRACE;

    const Int32 known = Find( key );
    if ( known >= 0 )
        return known;
    const CBlendStructView data = armatureObject.Deref( "data" );
    CBlendStructView::TViewVector roots;
    if ( !data.IsValid() || !data.GetList( "bonebase", roots ) || roots.empty() )
        return -1;
    CArmature armature;
    ReadBones( roots, -1, MATH::TFloat32Matrix4D::Identity(), armature );
    if ( 0 == armature.GetBoneCount() )
        return -1;
    m_armatures.push_back( armature );
    m_keys.push_back( key );
    m_hasNodes.push_back( 0 );
    return (Int32) m_armatures.size() - 1;
}

/*-------------------------------------------------------------------------*/

UInt32 CBlendArmatureReader::GetArmatureCount( void ) const { return (UInt32) m_armatures.size(); }
const CBlendArmatureReader::CArmature& CBlendArmatureReader::GetArmature( UInt32 index ) const { return m_armatures[ index ]; }
bool CBlendArmatureReader::HasNodes( UInt32 armature ) const { return armature < m_hasNodes.size() && 0 != m_hasNodes[ armature ]; }

/*-------------------------------------------------------------------------*/

void
CBlendArmatureReader::AddNodes( UInt32 armatureIndex, UInt32 armatureNode )
{GUCEF_TRACE;

    if ( armatureIndex >= m_armatures.size() || 0 != m_hasNodes[ armatureIndex ] )
        return;
    CArmature& armature = m_armatures[ armatureIndex ];
    armature.SetNode( (Int32) armatureNode );
    m_hasNodes[ armatureIndex ] = 1;
    for ( UInt32 b=0; b<armature.GetBoneCount(); ++b )
    {
        CBone& bone = armature.GetBone( b );
        const Int32 parentNode = bone.GetParent() >= 0 ? armature.GetBone( (UInt32) bone.GetParent() ).GetNode() : (Int32) armatureNode;
        const UInt32 node = m_scene.AddNode( bone.GetName(), parentNode );
        m_scene.m_nodes[ node ].transform = bone.GetRestLocal();
        m_scene.m_nodes[ node ].extras.SetAttribute( "blendBone", true );
        bone.SetNode( (Int32) node );
    }
}

/*-------------------------------------------------------------------------*/

Int32
CBlendArmatureReader::AddSkin( UInt32 armatureIndex, UInt32 meshNode, const CORE::CString& name )
{GUCEF_TRACE;

    if ( armatureIndex >= m_armatures.size() || 0 == m_hasNodes[ armatureIndex ] || 0 == m_armatures[ armatureIndex ].GetJointCount() )
        return -1;
    const CArmature& armature = m_armatures[ armatureIndex ];
    const MATH::TFloat32Matrix4D meshWorld = m_scene.GetWorldMatrix( meshNode );
    ASSETCONVERTER::CAssetSkin skin;
    skin.name = name;
    skin.skeletonRoot = armature.GetNode();
    for ( UInt32 j=0; j<armature.GetJointCount(); ++j )
    {
        const CBone& bone = armature.GetBone( (UInt32) armature.GetBoneOfJoint( j ) );
        skin.joints.push_back( (UInt32) bone.GetNode() );
        skin.inverseBindMatrices.push_back( m_scene.GetWorldMatrix( (UInt32) bone.GetNode() ).InverseAffine() * meshWorld );
    }
    m_scene.m_skins.push_back( skin );
    m_scene.m_nodes[ meshNode ].skin = (Int32) m_scene.m_skins.size() - 1;
    return (Int32) m_scene.m_skins.size() - 1;
}

/*-------------------------------------------------------------------------*/

UInt32
CBlendArmatureReader::ApplyWeights( UInt32 armatureIndex, const CBlendVertexGroups& groups, const GUCEF::vector< GUCEF::vector< UInt32 > >& sourceVertices, ASSETCONVERTER::CAssetMesh& mesh ) const
{GUCEF_TRACE;

    if ( armatureIndex >= m_armatures.size() )
        return 0;
    const CArmature& armature = m_armatures[ armatureIndex ];

    // the joint of every vertex group: the deform bone of that name
    GUCEF::vector< Int32 > jointOfGroup;
    for ( UInt32 g=0; g<groups.GetGroupCount(); ++g )
    {
        const Int32 bone = armature.FindBone( groups.GetGroupName( g ) );
        jointOfGroup.push_back( bone >= 0 ? armature.GetJointOfBone( (UInt32) bone ) : -1 );
    }

    UInt32 unweighted = 0;
    for ( size_t s=0; s<mesh.subMeshes.size() && s<sourceVertices.size(); ++s )
    {
        ASSETCONVERTER::CAssetSubMesh& sub = mesh.subMeshes[ s ];
        const UInt32 vertexCount = sub.GetVertexCount();
        GUCEF::vector< GUCEF::vector< std::pair< Float32, UInt32 > > > influences( vertexCount );
        UInt32 most = 1;
        for ( UInt32 v=0; v<vertexCount && v<sourceVertices[ s ].size(); ++v )
        {
            const UInt32 source = sourceVertices[ s ][ v ];
            for ( UInt32 i=0; i<groups.GetInfluenceCount( source ); ++i )
            {
                const UInt32 group = groups.GetGroupOf( source, i );
                const Float32 weight = groups.GetWeightOf( source, i );
                if ( group < jointOfGroup.size() && jointOfGroup[ group ] >= 0 && weight > 0.0f )
                    influences[ v ].push_back( std::make_pair( weight, (UInt32) jointOfGroup[ group ] ) );
            }
            // the strongest first
            GUCEF::vector< std::pair< Float32, UInt32 > >& list = influences[ v ];
            for ( size_t a=1; a<list.size(); ++a )
                for ( size_t b=a; b>0 && list[ b ].first > list[ b - 1 ].first; --b )
                    std::swap( list[ b ], list[ b - 1 ] );
            if ( list.size() > most )
                most = (UInt32) list.size();
        }
        sub.m_influencesPerVertex = most;
        sub.m_joints.assign( (size_t) vertexCount * most, 0 );
        sub.m_weights.assign( (size_t) vertexCount * most, 0.0f );
        for ( UInt32 v=0; v<vertexCount; ++v )
        {
            Float32 sum = 0.0f;
            for ( size_t i=0; i<influences[ v ].size(); ++i )
                sum += influences[ v ][ i ].first;
            if ( !( sum > 0.0f ) )
            {
                ++unweighted;
                continue;
            }
            for ( size_t i=0; i<influences[ v ].size(); ++i )
            {
                sub.m_joints[ (size_t) v * most + i ] = influences[ v ][ i ].second;
                sub.m_weights[ (size_t) v * most + i ] = influences[ v ][ i ].first / sum;
            }
        }
    }
    return unweighted;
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
