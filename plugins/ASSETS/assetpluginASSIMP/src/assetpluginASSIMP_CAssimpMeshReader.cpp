/*
 *  assetpluginASSIMP: CAssimpMeshReader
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
#include <algorithm>

#ifndef GUCEF_MATH_MATRICES_H
#include "gucefMATH_matrices.h"
#define GUCEF_MATH_MATRICES_H
#endif /* GUCEF_MATH_MATRICES_H ? */

#include "assetpluginASSIMP_CAssimpConversions.h"
#include "assetpluginASSIMP_CAssimpMeshReader.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace ASSIMP {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

static const char* const SourceName = "assimp";

/** The influences of a vertex: the weight and the joint, strongest first */
typedef std::pair< Float32, UInt32 > TInfluence;

static bool
StrongerInfluence( const TInfluence& a, const TInfluence& b )
{
    if ( a.first != b.first )
        return a.first > b.first;
    return a.second < b.second;
}

/*-------------------------------------------------------------------------*/

static bool
SameMatrix( const aiMatrix4x4& a, const aiMatrix4x4& b )
{
    const ai_real* x = &a.a1;
    const ai_real* y = &b.a1;
    for ( UInt32 i=0; i<16; ++i )
        if ( fabs( x[ i ] - y[ i ] ) > 1e-4 )
            return false;
    return true;
}

/*-------------------------------------------------------------------------*/

CAssimpMeshReader::CAssimpMeshReader( const aiScene& source                    ,
                                      const CAssimpNodeMap& nodes              ,
                                      ASSETCONVERTER::CAssetScene& scene       ,
                                      ASSETCONVERTER::CConversionReport& report )
    : m_source( source )
    , m_nodes( nodes )
    , m_scene( scene )
    , m_report( report )
    , m_meshes()
    , m_skins()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAssimpMeshReader::~CAssimpMeshReader()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CAssimpMeshReader::IsTriangleMesh( const aiMesh& mesh )
{GUCEF_TRACE;

    return mesh.mNumVertices > 0 && mesh.mNumFaces > 0 && 0 != ( mesh.mPrimitiveTypes & aiPrimitiveType_TRIANGLE );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CAssimpMeshReader::GetMorphTargetName( const aiAnimMesh* target, UInt32 ordinal )
{GUCEF_TRACE;

    if ( GUCEF_NULL != target && target->mName.length > 0 )
        return CAssimpConversions::ToString( target->mName );
    return "morph" + CORE::UInt32ToString( ordinal );
}

/*-------------------------------------------------------------------------*/

Int32
CAssimpMeshReader::FindBoneNode( const aiBone& bone ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL != bone.mNode )
    {
        const Int32 byNode = m_nodes.FindByNode( bone.mNode );
        if ( byNode >= 0 )
            return byNode;
    }
    return m_nodes.FindByName( CAssimpConversions::ToString( bone.mName ) );
}

/*-------------------------------------------------------------------------*/

bool
CAssimpMeshReader::ReadNodeMeshes( const aiNode& node, Int32& meshIndex, Int32& skinIndex )
{GUCEF_TRACE;

    meshIndex = -1;
    skinIndex = -1;

    GUCEF::vector< UInt32 > sources;
    CORE::CString key;
    for ( UInt32 m=0; m<node.mNumMeshes; ++m )
    {
        const UInt32 index = node.mMeshes[ m ];
        if ( index >= m_source.mNumMeshes || GUCEF_NULL == m_source.mMeshes[ index ] )
            continue;
        const aiMesh& mesh = *m_source.mMeshes[ index ];
        if ( !IsTriangleMesh( mesh ) )
        {
            m_report.AddSkipped( SourceName, CAssimpConversions::ToString( mesh.mName ).IsNULLOrEmpty() ? CAssimpConversions::ToString( node.mName ) : CAssimpConversions::ToString( mesh.mName ), "a mesh of points or lines is not part of the model" );
            continue;
        }
        sources.push_back( index );
        key += CORE::UInt32ToString( index ) + ",";
    }
    if ( sources.empty() )
        return false;

    TGroupMap::const_iterator known = m_meshes.find( key );
    if ( known != m_meshes.end() )
    {
        meshIndex = (Int32) (*known).second;
        TGroupMap::const_iterator knownSkin = m_skins.find( key );
        skinIndex = knownSkin != m_skins.end() ? (Int32) (*knownSkin).second : -1;
        return true;
    }

    ASSETCONVERTER::CAssetMesh mesh;
    const aiMesh& first = *m_source.mMeshes[ sources[ 0 ] ];
    mesh.name = 1 == sources.size() && first.mName.length > 0 ? CAssimpConversions::ToString( first.mName ) : CAssimpConversions::ToString( node.mName );

    TJointOfNodeMap jointOfNode;
    const Int32 skin = ReadSkin( sources, mesh.name, jointOfNode );
    for ( size_t s=0; s<sources.size(); ++s )
    {
        ASSETCONVERTER::CAssetSubMesh subMesh;
        BuildSubMesh( *m_source.mMeshes[ sources[ s ] ], jointOfNode, skin >= 0, subMesh );
        if ( subMesh.m_positions.empty() )
            continue;
        mesh.subMeshes.push_back( subMesh );
    }
    if ( mesh.subMeshes.empty() )
        return false;
    EqualiseMorphTargets( mesh );

    m_scene.m_meshes.push_back( mesh );
    meshIndex = (Int32) m_scene.m_meshes.size() - 1;
    m_meshes[ key ] = (UInt32) meshIndex;
    skinIndex = skin;
    if ( skin >= 0 )
        m_skins[ key ] = (UInt32) skin;
    return true;
}

/*-------------------------------------------------------------------------*/

Int32
CAssimpMeshReader::ReadSkin( const GUCEF::vector< UInt32 >& sources, const CORE::CString& name, TJointOfNodeMap& jointOfNode )
{GUCEF_TRACE;

    ASSETCONVERTER::CAssetSkin skin;
    skin.name = name;
    GUCEF::vector< aiMatrix4x4 > offsets;
    bool conflict = false;
    for ( size_t s=0; s<sources.size(); ++s )
    {
        const aiMesh& mesh = *m_source.mMeshes[ sources[ s ] ];
        for ( UInt32 b=0; b<mesh.mNumBones; ++b )
        {
            const aiBone& bone = *mesh.mBones[ b ];
            const Int32 node = FindBoneNode( bone );
            if ( node < 0 )
            {
                m_report.AddWarning( SourceName, name, "the bone " + CAssimpConversions::ToString( bone.mName ) + " has no node: its weights are dropped" );
                continue;
            }
            TJointOfNodeMap::const_iterator known = jointOfNode.find( (UInt32) node );
            if ( known != jointOfNode.end() )
            {
                if ( !SameMatrix( offsets[ (*known).second ], bone.mOffsetMatrix ) )
                    conflict = true;
                continue;
            }
            jointOfNode[ (UInt32) node ] = (UInt32) skin.joints.size();
            skin.joints.push_back( (UInt32) node );
            skin.inverseBindMatrices.push_back( CAssimpConversions::ToMatrix( bone.mOffsetMatrix ) );
            offsets.push_back( bone.mOffsetMatrix );
        }
    }
    if ( skin.joints.empty() )
        return -1;
    if ( conflict )
        m_report.AddApproximation( SourceName, name, "the meshes of the node bind a joint with different offset matrices: the first is used for the skin" );

    // the root of the skeleton: the one joint whose parent is not a joint
    GUCEF::set< UInt32 > joints( skin.joints.begin(), skin.joints.end() );
    Int32 root = -1;
    UInt32 roots = 0;
    for ( size_t j=0; j<skin.joints.size(); ++j )
    {
        const Int32 parent = m_scene.m_nodes[ skin.joints[ j ] ].parent;
        if ( parent < 0 || joints.find( (UInt32) parent ) == joints.end() )
        {
            root = (Int32) skin.joints[ j ];
            ++roots;
        }
    }
    skin.skeletonRoot = 1 == roots ? root : -1;
    m_scene.m_skins.push_back( skin );
    return (Int32) m_scene.m_skins.size() - 1;
}

/*-------------------------------------------------------------------------*/

void
CAssimpMeshReader::BuildSubMesh( const aiMesh& mesh, const TJointOfNodeMap& jointOfNode, bool skinned, ASSETCONVERTER::CAssetSubMesh& subMesh )
{GUCEF_TRACE;

    const UInt32 vertexCount = mesh.mNumVertices;
    const CORE::CString subject = CAssimpConversions::ToString( mesh.mName );

    subMesh.m_positions.reserve( vertexCount * 3 );
    for ( UInt32 v=0; v<vertexCount; ++v )
    {
        subMesh.m_positions.push_back( (Float32) mesh.mVertices[ v ].x );
        subMesh.m_positions.push_back( (Float32) mesh.mVertices[ v ].y );
        subMesh.m_positions.push_back( (Float32) mesh.mVertices[ v ].z );
    }

    const bool hasNormals = GUCEF_NULL != mesh.mNormals;
    if ( hasNormals )
    {
        subMesh.m_normals.reserve( vertexCount * 3 );
        for ( UInt32 v=0; v<vertexCount; ++v )
        {
            subMesh.m_normals.push_back( (Float32) mesh.mNormals[ v ].x );
            subMesh.m_normals.push_back( (Float32) mesh.mNormals[ v ].y );
            subMesh.m_normals.push_back( (Float32) mesh.mNormals[ v ].z );
        }
    }

    // the tangent has the handedness of the bitangent in its fourth component
    if ( hasNormals && GUCEF_NULL != mesh.mTangents && GUCEF_NULL != mesh.mBitangents )
    {
        subMesh.m_tangents.reserve( vertexCount * 4 );
        for ( UInt32 v=0; v<vertexCount; ++v )
        {
            const aiVector3D& n = mesh.mNormals[ v ];
            const aiVector3D& t = mesh.mTangents[ v ];
            const aiVector3D& b = mesh.mBitangents[ v ];
            const aiVector3D cross = n ^ t;
            subMesh.m_tangents.push_back( (Float32) t.x );
            subMesh.m_tangents.push_back( (Float32) t.y );
            subMesh.m_tangents.push_back( (Float32) t.z );
            subMesh.m_tangents.push_back( cross * b < 0.0f ? -1.0f : 1.0f );
        }
    }

    UInt32 uvSets = 0;
    UInt32 droppedUvSets = 0;
    for ( UInt32 set=0; set<AI_MAX_NUMBER_OF_TEXTURECOORDS; ++set )
    {
        if ( GUCEF_NULL == mesh.mTextureCoords[ set ] )
            continue;
        if ( uvSets >= ASSETCONVERTER::CAssetSubMesh::MaxUvSets )
        {
            ++droppedUvSets;
            continue;
        }
        ASSETCONVERTER::CAssetSubMesh::TFloatVector& uv = subMesh.m_uvSets[ uvSets ];
        uv.reserve( vertexCount * 2 );
        for ( UInt32 v=0; v<vertexCount; ++v )
        {
            uv.push_back( (Float32) mesh.mTextureCoords[ set ][ v ].x );
            uv.push_back( 1.0f - (Float32) mesh.mTextureCoords[ set ][ v ].y );
        }
        if ( mesh.mNumUVComponents[ set ] > 2 )
            m_report.AddApproximation( SourceName, subject, "UV set " + CORE::UInt32ToString( set ) + " has 3 components: the third is dropped" );
        ++uvSets;
    }
    if ( droppedUvSets > 0 )
        m_report.AddApproximation( SourceName, subject, CORE::UInt32ToString( droppedUvSets ) + " UV sets beyond the " + CORE::UInt32ToString( ASSETCONVERTER::CAssetSubMesh::MaxUvSets ) + " the model holds are dropped" );

    if ( GUCEF_NULL != mesh.mColors[ 0 ] )
    {
        subMesh.m_colours.reserve( vertexCount * 4 );
        for ( UInt32 v=0; v<vertexCount; ++v )
        {
            subMesh.m_colours.push_back( (Float32) mesh.mColors[ 0 ][ v ].r );
            subMesh.m_colours.push_back( (Float32) mesh.mColors[ 0 ][ v ].g );
            subMesh.m_colours.push_back( (Float32) mesh.mColors[ 0 ][ v ].b );
            subMesh.m_colours.push_back( (Float32) mesh.mColors[ 0 ][ v ].a );
        }
    }
    UInt32 extraColourSets = 0;
    for ( UInt32 set=1; set<AI_MAX_NUMBER_OF_COLOR_SETS; ++set )
        if ( GUCEF_NULL != mesh.mColors[ set ] )
            ++extraColourSets;
    if ( extraColourSets > 0 )
        m_report.AddApproximation( SourceName, subject, CORE::UInt32ToString( extraColourSets ) + " colour sets beyond the first are dropped" );

    subMesh.m_indices.reserve( mesh.mNumFaces * 3 );
    for ( UInt32 f=0; f<mesh.mNumFaces; ++f )
    {
        const aiFace& face = mesh.mFaces[ f ];
        if ( 3 != face.mNumIndices )
            continue;
        for ( UInt32 i=0; i<3; ++i )
            subMesh.m_indices.push_back( face.mIndices[ i ] );
    }
    subMesh.m_materialIndex = mesh.mMaterialIndex < m_source.mNumMaterials ? (Int32) mesh.mMaterialIndex : -1;

    // the influences: all of them, strongest first, normalised
    if ( skinned && mesh.mNumBones > 0 )
    {
        GUCEF::vector< GUCEF::vector< TInfluence > > influences( vertexCount );
        for ( UInt32 b=0; b<mesh.mNumBones; ++b )
        {
            const aiBone& bone = *mesh.mBones[ b ];
            const Int32 node = FindBoneNode( bone );
            if ( node < 0 )
                continue;
            TJointOfNodeMap::const_iterator joint = jointOfNode.find( (UInt32) node );
            if ( joint == jointOfNode.end() )
                continue;
            for ( UInt32 w=0; w<bone.mNumWeights; ++w )
            {
                const aiVertexWeight& weight = bone.mWeights[ w ];
                if ( weight.mVertexId < vertexCount && weight.mWeight > 0.0f )
                    influences[ weight.mVertexId ].push_back( TInfluence( (Float32) weight.mWeight, (*joint).second ) );
            }
        }

        UInt32 most = 0;
        UInt32 unbound = 0;
        for ( UInt32 v=0; v<vertexCount; ++v )
        {
            std::sort( influences[ v ].begin(), influences[ v ].end(), StrongerInfluence );
            if ( influences[ v ].empty() )
                ++unbound;
            if ( influences[ v ].size() > most )
                most = (UInt32) influences[ v ].size();
        }
        if ( most > 0 )
        {
            if ( unbound > 0 )
                m_report.AddApproximation( SourceName, subject, "vertices without a skin weight are bound to the first joint" );
            subMesh.m_influencesPerVertex = most;
            subMesh.m_joints.assign( (size_t) vertexCount * most, 0 );
            subMesh.m_weights.assign( (size_t) vertexCount * most, 0.0f );
            for ( UInt32 v=0; v<vertexCount; ++v )
            {
                Float32 sum = 0.0f;
                for ( size_t i=0; i<influences[ v ].size(); ++i )
                    sum += influences[ v ][ i ].first;
                if ( influences[ v ].empty() )
                {
                    subMesh.m_weights[ (size_t) v * most ] = 1.0f;
                    continue;
                }
                for ( size_t i=0; i<influences[ v ].size(); ++i )
                {
                    subMesh.m_joints[ (size_t) v * most + i ] = influences[ v ][ i ].second;
                    subMesh.m_weights[ (size_t) v * most + i ] = influences[ v ][ i ].first / sum;
                }
            }
        }
    }

    BuildMorphTargets( mesh, subMesh );
}

/*-------------------------------------------------------------------------*/

void
CAssimpMeshReader::BuildMorphTargets( const aiMesh& mesh, ASSETCONVERTER::CAssetSubMesh& subMesh )
{GUCEF_TRACE;

    const UInt32 vertexCount = mesh.mNumVertices;
    for ( UInt32 a=0; a<mesh.mNumAnimMeshes; ++a )
    {
        const aiAnimMesh* animMesh = mesh.mAnimMeshes[ a ];
        if ( GUCEF_NULL == animMesh )
            continue;
        ASSETCONVERTER::CAssetMorphTarget target;
        target.name = GetMorphTargetName( animMesh, a );
        target.defaultWeight = (Float32) animMesh->mWeight;

        target.positionDeltas.assign( (size_t) vertexCount * 3, 0.0f );
        if ( animMesh->mNumVertices == vertexCount && GUCEF_NULL != animMesh->mVertices )
        {
            for ( UInt32 v=0; v<vertexCount; ++v )
            {
                target.positionDeltas[ v * 3 + 0 ] = (Float32) ( animMesh->mVertices[ v ].x - mesh.mVertices[ v ].x );
                target.positionDeltas[ v * 3 + 1 ] = (Float32) ( animMesh->mVertices[ v ].y - mesh.mVertices[ v ].y );
                target.positionDeltas[ v * 3 + 2 ] = (Float32) ( animMesh->mVertices[ v ].z - mesh.mVertices[ v ].z );
            }
        }
        else
        {
            m_report.AddWarning( SourceName, CAssimpConversions::ToString( mesh.mName ), "the animation mesh " + target.name + " has no vertices that match those of its mesh: the target changes nothing" );
        }
        if ( animMesh->mNumVertices == vertexCount && GUCEF_NULL != animMesh->mNormals && GUCEF_NULL != mesh.mNormals )
        {
            target.normalDeltas.assign( (size_t) vertexCount * 3, 0.0f );
            for ( UInt32 v=0; v<vertexCount; ++v )
            {
                target.normalDeltas[ v * 3 + 0 ] = (Float32) ( animMesh->mNormals[ v ].x - mesh.mNormals[ v ].x );
                target.normalDeltas[ v * 3 + 1 ] = (Float32) ( animMesh->mNormals[ v ].y - mesh.mNormals[ v ].y );
                target.normalDeltas[ v * 3 + 2 ] = (Float32) ( animMesh->mNormals[ v ].z - mesh.mNormals[ v ].z );
            }
        }
        if ( animMesh->mNumVertices == vertexCount && GUCEF_NULL != animMesh->mTangents && GUCEF_NULL != mesh.mTangents )
        {
            target.tangentDeltas.assign( (size_t) vertexCount * 3, 0.0f );
            for ( UInt32 v=0; v<vertexCount; ++v )
            {
                target.tangentDeltas[ v * 3 + 0 ] = (Float32) ( animMesh->mTangents[ v ].x - mesh.mTangents[ v ].x );
                target.tangentDeltas[ v * 3 + 1 ] = (Float32) ( animMesh->mTangents[ v ].y - mesh.mTangents[ v ].y );
                target.tangentDeltas[ v * 3 + 2 ] = (Float32) ( animMesh->mTangents[ v ].z - mesh.mTangents[ v ].z );
            }
        }
        subMesh.m_morphTargets.push_back( target );
    }
}

/*-------------------------------------------------------------------------*/

void
CAssimpMeshReader::EqualiseMorphTargets( ASSETCONVERTER::CAssetMesh& mesh )
{GUCEF_TRACE;

    // the targets of the submeshes by name, in the order of first appearance: a submesh without a target gets one that changes nothing
    CORE::CString::StringVector names;
    for ( size_t s=0; s<mesh.subMeshes.size(); ++s )
    {
        for ( size_t t=0; t<mesh.subMeshes[ s ].m_morphTargets.size(); ++t )
        {
            const CORE::CString& name = mesh.subMeshes[ s ].m_morphTargets[ t ].name;
            if ( std::find( names.begin(), names.end(), name ) == names.end() )
                names.push_back( name );
        }
    }
    if ( names.empty() )
        return;

    for ( size_t s=0; s<mesh.subMeshes.size(); ++s )
    {
        ASSETCONVERTER::CAssetSubMesh& subMesh = mesh.subMeshes[ s ];
        ASSETCONVERTER::CAssetSubMesh::TMorphTargetVector ordered;
        for ( size_t n=0; n<names.size(); ++n )
        {
            bool found = false;
            for ( size_t t=0; t<subMesh.m_morphTargets.size() && !found; ++t )
            {
                if ( subMesh.m_morphTargets[ t ].name == names[ n ] )
                {
                    ordered.push_back( subMesh.m_morphTargets[ t ] );
                    found = true;
                }
            }
            if ( !found )
            {
                ASSETCONVERTER::CAssetMorphTarget empty;
                empty.name = names[ n ];
                empty.positionDeltas.assign( (size_t) subMesh.GetVertexCount() * 3, 0.0f );
                ordered.push_back( empty );
            }
        }
        subMesh.m_morphTargets = ordered;
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSIMP */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
