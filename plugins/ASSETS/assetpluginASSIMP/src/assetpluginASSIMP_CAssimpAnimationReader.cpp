/*
 *  assetpluginASSIMP: CAssimpAnimationReader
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

#ifndef GUCEF_ASSETPLUGIN_ASSIMP_CASSIMPCONVERSIONS_H
#include "assetpluginASSIMP_CAssimpConversions.h"
#define GUCEF_ASSETPLUGIN_ASSIMP_CASSIMPCONVERSIONS_H
#endif /* GUCEF_ASSETPLUGIN_ASSIMP_CASSIMPCONVERSIONS_H ? */

#ifndef GUCEF_ASSETPLUGIN_ASSIMP_CASSIMPMESHREADER_H
#include "assetpluginASSIMP_CAssimpMeshReader.h"
#define GUCEF_ASSETPLUGIN_ASSIMP_CASSIMPMESHREADER_H
#endif /* GUCEF_ASSETPLUGIN_ASSIMP_CASSIMPMESHREADER_H ? */

#include "assetpluginASSIMP_CAssimpAnimationReader.h"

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

/** The ticks per second of an animation that does not say */
static const Float64 DefaultTicksPerSecond = 25.0;

CAssimpAnimationReader::CAssimpAnimationReader( const aiScene& source                    ,
                                                const CAssimpNodeMap& nodes              ,
                                                ASSETCONVERTER::CAssetScene& scene       ,
                                                ASSETCONVERTER::CConversionReport& report )
    : m_source( source )
    , m_nodes( nodes )
    , m_scene( scene )
    , m_report( report )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAssimpAnimationReader::~CAssimpAnimationReader()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CAssimpAnimationReader::AddTime( TFloatVector& times, Float64 seconds )
{GUCEF_TRACE;

    const Float32 time = (Float32) seconds;
    if ( !times.empty() && time <= times.back() )
        return false;
    times.push_back( time );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CAssimpAnimationReader::ReadAnimations( void )
{GUCEF_TRACE;

    for ( UInt32 a=0; a<m_source.mNumAnimations; ++a )
        if ( GUCEF_NULL != m_source.mAnimations[ a ] )
            ReadAnimation( *m_source.mAnimations[ a ], a );
}

/*-------------------------------------------------------------------------*/

void
CAssimpAnimationReader::ReadAnimation( const aiAnimation& source, UInt32 ordinal )
{GUCEF_TRACE;

    ASSETCONVERTER::CAssetAnimation animation;
    animation.name = source.mName.length > 0 ? CAssimpConversions::ToString( source.mName ) : "animation" + CORE::UInt32ToString( ordinal );
    animation.sourceTake = animation.name;
    animation.sampled = false;
    animation.loop = false;

    Float64 ticksPerSecond = source.mTicksPerSecond;
    if ( ticksPerSecond <= 0.0 )
    {
        ticksPerSecond = DefaultTicksPerSecond;
        m_report.AddApproximation( SourceName, animation.name, "the animation does not state its ticks per second: 25 is assumed" );
    }
    animation.frameRate = (Float32) ticksPerSecond;
    animation.firstFrame = 0.0f;
    animation.lastFrame = (Float32) source.mDuration;

    for ( UInt32 c=0; c<source.mNumChannels; ++c )
    {
        if ( GUCEF_NULL == source.mChannels[ c ] )
            continue;
        ReadNodeChannel( *source.mChannels[ c ], ticksPerSecond, animation );
        if ( aiAnimBehaviour_REPEAT == source.mChannels[ c ]->mPostState )
            animation.loop = true;
    }
    for ( UInt32 c=0; c<source.mNumMorphMeshChannels; ++c )
        if ( GUCEF_NULL != source.mMorphMeshChannels[ c ] )
            ReadMorphChannel( *source.mMorphMeshChannels[ c ], ticksPerSecond, animation );
    for ( UInt32 c=0; c<source.mNumMeshChannels; ++c )
        if ( GUCEF_NULL != source.mMeshChannels[ c ] )
            ReadMeshChannel( *source.mMeshChannels[ c ], ticksPerSecond, animation );

    if ( animation.channels.empty() )
    {
        m_report.AddInfo( SourceName, animation.name, "the animation animates nothing: no clip" );
        return;
    }
    m_scene.m_animations.push_back( animation );
}

/*-------------------------------------------------------------------------*/

void
CAssimpAnimationReader::ReadNodeChannel( const aiNodeAnim& source, Float64 ticksPerSecond, ASSETCONVERTER::CAssetAnimation& animation )
{GUCEF_TRACE;

    const CORE::CString nodeName = CAssimpConversions::ToString( source.mNodeName );
    const Int32 target = m_nodes.FindByName( nodeName );
    if ( target < 0 )
    {
        m_report.AddWarning( SourceName, animation.name, "the animation channel names the node " + nodeName + ", which the model does not have: the channel is dropped" );
        return;
    }

    if ( source.mNumPositionKeys > 0 )
    {
        ASSETCONVERTER::CAssetAnimationChannel channel;
        channel.targetNode = (UInt32) target;
        channel.path = ASSETCONVERTER::ANIMATIONPATH_TRANSLATION;
        for ( UInt32 k=0; k<source.mNumPositionKeys; ++k )
        {
            const aiVectorKey& key = source.mPositionKeys[ k ];
            if ( !AddTime( channel.times, key.mTime / ticksPerSecond ) )
                continue;
            channel.values.push_back( (Float32) key.mValue.x );
            channel.values.push_back( (Float32) key.mValue.y );
            channel.values.push_back( (Float32) key.mValue.z );
        }
        animation.channels.push_back( channel );
    }
    if ( source.mNumRotationKeys > 0 )
    {
        ASSETCONVERTER::CAssetAnimationChannel channel;
        channel.targetNode = (UInt32) target;
        channel.path = ASSETCONVERTER::ANIMATIONPATH_ROTATION;
        for ( UInt32 k=0; k<source.mNumRotationKeys; ++k )
        {
            const aiQuatKey& key = source.mRotationKeys[ k ];
            if ( !AddTime( channel.times, key.mTime / ticksPerSecond ) )
                continue;
            channel.values.push_back( (Float32) key.mValue.x );
            channel.values.push_back( (Float32) key.mValue.y );
            channel.values.push_back( (Float32) key.mValue.z );
            channel.values.push_back( (Float32) key.mValue.w );
        }
        animation.channels.push_back( channel );
    }
    if ( source.mNumScalingKeys > 0 )
    {
        ASSETCONVERTER::CAssetAnimationChannel channel;
        channel.targetNode = (UInt32) target;
        channel.path = ASSETCONVERTER::ANIMATIONPATH_SCALE;
        for ( UInt32 k=0; k<source.mNumScalingKeys; ++k )
        {
            const aiVectorKey& key = source.mScalingKeys[ k ];
            if ( !AddTime( channel.times, key.mTime / ticksPerSecond ) )
                continue;
            channel.values.push_back( (Float32) key.mValue.x );
            channel.values.push_back( (Float32) key.mValue.y );
            channel.values.push_back( (Float32) key.mValue.z );
        }
        animation.channels.push_back( channel );
    }
}

/*-------------------------------------------------------------------------*/

void
CAssimpAnimationReader::CollectMeshNodes( const aiNode& node, const CORE::CString& meshName, GUCEF::vector< UInt32 >& nodes, const aiMesh*& mesh ) const
{GUCEF_TRACE;

    for ( UInt32 m=0; m<node.mNumMeshes; ++m )
    {
        const UInt32 index = node.mMeshes[ m ];
        if ( index >= m_source.mNumMeshes || GUCEF_NULL == m_source.mMeshes[ index ] )
            continue;
        if ( CAssimpConversions::ToString( m_source.mMeshes[ index ]->mName ) != meshName )
            continue;
        const Int32 modelNode = m_nodes.FindByNode( &node );
        if ( modelNode >= 0 && m_scene.m_nodes[ modelNode ].mesh >= 0 )
        {
            nodes.push_back( (UInt32) modelNode );
            if ( GUCEF_NULL == mesh )
                mesh = m_source.mMeshes[ index ];
        }
        break;
    }
    for ( UInt32 c=0; c<node.mNumChildren; ++c )
        CollectMeshNodes( *node.mChildren[ c ], meshName, nodes, mesh );
}

/*-------------------------------------------------------------------------*/

void
CAssimpAnimationReader::FindMeshNodes( const CORE::CString& meshName, GUCEF::vector< UInt32 >& nodes, const aiMesh*& mesh ) const
{GUCEF_TRACE;

    mesh = GUCEF_NULL;
    if ( GUCEF_NULL != m_source.mRootNode )
        CollectMeshNodes( *m_source.mRootNode, meshName, nodes, mesh );
}

/*-------------------------------------------------------------------------*/

void
CAssimpAnimationReader::GetTargetNames( UInt32 node, CORE::CString::StringVector& names ) const
{GUCEF_TRACE;

    names.clear();
    const Int32 meshIndex = m_scene.m_nodes[ node ].mesh;
    if ( meshIndex < 0 || m_scene.m_meshes[ meshIndex ].subMeshes.empty() )
        return;
    const ASSETCONVERTER::CAssetSubMesh& subMesh = m_scene.m_meshes[ meshIndex ].subMeshes[ 0 ];
    for ( size_t t=0; t<subMesh.m_morphTargets.size(); ++t )
        names.push_back( subMesh.m_morphTargets[ t ].name );
}

/*-------------------------------------------------------------------------*/

void
CAssimpAnimationReader::ReadMorphChannel( const aiMeshMorphAnim& source, Float64 ticksPerSecond, ASSETCONVERTER::CAssetAnimation& animation )
{GUCEF_TRACE;

    const CORE::CString meshName = CAssimpConversions::ToString( source.mName );
    GUCEF::vector< UInt32 > nodes;
    const aiMesh* mesh = GUCEF_NULL;
    FindMeshNodes( meshName, nodes, mesh );
    if ( nodes.empty() || GUCEF_NULL == mesh )
    {
        m_report.AddWarning( SourceName, animation.name, "the morph channel names the mesh " + meshName + ", which no node shows: the channel is dropped" );
        return;
    }

    for ( size_t n=0; n<nodes.size(); ++n )
    {
        CORE::CString::StringVector names;
        GetTargetNames( nodes[ n ], names );
        if ( names.empty() )
        {
            m_report.AddWarning( SourceName, animation.name, "the mesh " + meshName + " has no morph targets: the morph channel is dropped" );
            return;
        }

        ASSETCONVERTER::CAssetAnimationChannel channel;
        channel.targetNode = nodes[ n ];
        channel.path = ASSETCONVERTER::ANIMATIONPATH_WEIGHTS;
        channel.targetNames = names;
        for ( UInt32 k=0; k<source.mNumKeys; ++k )
        {
            const aiMeshMorphKey& key = source.mKeys[ k ];
            if ( !AddTime( channel.times, key.mTime / ticksPerSecond ) )
                continue;
            TFloatVector weights( names.size(), 0.0f );
            for ( UInt32 v=0; v<key.mNumValuesAndWeights; ++v )
            {
                const UInt32 ordinal = key.mValues[ v ];
                if ( ordinal >= mesh->mNumAnimMeshes )
                    continue;
                const CORE::CString name = CAssimpMeshReader::GetMorphTargetName( mesh->mAnimMeshes[ ordinal ], ordinal );
                for ( size_t t=0; t<names.size(); ++t )
                    if ( names[ t ] == name )
                        weights[ t ] = (Float32) key.mWeights[ v ];
            }
            channel.values.insert( channel.values.end(), weights.begin(), weights.end() );
        }
        animation.channels.push_back( channel );
    }
}

/*-------------------------------------------------------------------------*/

void
CAssimpAnimationReader::ReadMeshChannel( const aiMeshAnim& source, Float64 ticksPerSecond, ASSETCONVERTER::CAssetAnimation& animation )
{GUCEF_TRACE;

    const CORE::CString meshName = CAssimpConversions::ToString( source.mName );
    GUCEF::vector< UInt32 > nodes;
    const aiMesh* mesh = GUCEF_NULL;
    FindMeshNodes( meshName, nodes, mesh );
    if ( nodes.empty() || GUCEF_NULL == mesh )
    {
        m_report.AddWarning( SourceName, animation.name, "the mesh channel names the mesh " + meshName + ", which no node shows: the channel is dropped" );
        return;
    }

    for ( size_t n=0; n<nodes.size(); ++n )
    {
        CORE::CString::StringVector names;
        GetTargetNames( nodes[ n ], names );
        if ( names.empty() )
        {
            m_report.AddWarning( SourceName, animation.name, "the mesh " + meshName + " has no animation meshes: the mesh channel is dropped" );
            return;
        }

        ASSETCONVERTER::CAssetAnimationChannel channel;
        channel.targetNode = nodes[ n ];
        channel.path = ASSETCONVERTER::ANIMATIONPATH_WEIGHTS;
        channel.interpolation = ASSETCONVERTER::ANIMATIONINTERPOLATION_STEP;
        channel.targetNames = names;
        for ( UInt32 k=0; k<source.mNumKeys; ++k )
        {
            const aiMeshKey& key = source.mKeys[ k ];
            if ( !AddTime( channel.times, key.mTime / ticksPerSecond ) )
                continue;
            TFloatVector weights( names.size(), 0.0f );
            if ( key.mValue < mesh->mNumAnimMeshes )
            {
                const CORE::CString name = CAssimpMeshReader::GetMorphTargetName( mesh->mAnimMeshes[ key.mValue ], key.mValue );
                for ( size_t t=0; t<names.size(); ++t )
                    if ( names[ t ] == name )
                        weights[ t ] = 1.0f;
            }
            channel.values.insert( channel.values.end(), weights.begin(), weights.end() );
        }
        animation.channels.push_back( channel );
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
