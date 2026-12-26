/*
 *  AssetConverterLib: builds a rig edit document that carries the rig of one scene onto another by closest point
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#include "AssetConverterLib_CRigEditTransfer.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {


}

/*-------------------------------------------------------------------------*/

CRigEditTransfer::SSettings::SSettings( void )
    : weights()
    , fitBounds( true )
    , targetToSource( TMatrix::Identity() )
    , copyBones( true )
    , sourceAsset()
    , targetSourceSha256()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CRigEditTransfer::SResult::SResult( void )
    : targetToSource( TMatrix::Identity() )
    , bonesAdded( 0 )
    , bonesExisting( 0 )
    , weightSetCount( 0 )
    , targetVertexCount( 0 )
    , listedVertexCount( 0 )
    , meanDistance( 0.0 )
    , maxDistance( 0.0 )
    , problem()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CRigEditTransfer::CRigEditTransfer( void )
    : m_transfer()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

void
CRigEditTransfer::SetControl( CSkinWeightTransfer::TCancellationCheck check, CSkinWeightTransfer::TProgressReport progress, void* context )
{GUCEF_TRACE;

    m_transfer.SetControl( check, progress, context );
}

/*-------------------------------------------------------------------------*/

bool
CRigEditTransfer::Build( const CAssetScene& source, Int32 sourceSkin, const CAssetScene& target, const SSettings& settings,
                         CRigEditDocument& document, SResult& result )
{GUCEF_TRACE;

    result = SResult();
    document.Clear();
    m_transfer.Clear();
    if ( sourceSkin < 0 || (size_t) sourceSkin >= source.m_skins.size() )
    {
        result.problem = "the source scene has no skin " + CORE::Int32ToString( sourceSkin );
        return false;
    }
    const CAssetSkin& skin = source.m_skins[ sourceSkin ];
    CORE::CString::StringVector jointNames;
    for ( size_t j=0; j<skin.joints.size(); ++j )
        jointNames.push_back( skin.joints[ j ] < source.m_nodes.size() ? source.m_nodes[ skin.joints[ j ] ].name : CORE::CString::Empty );

    // the source surfaces: every skinned submesh of a mesh the skin deforms
    GUCEF::set< Int32 > meshes;
    for ( size_t n=0; n<source.m_nodes.size(); ++n )
        if ( source.m_nodes[ n ].skin == sourceSkin && source.m_nodes[ n ].mesh >= 0 && (size_t) source.m_nodes[ n ].mesh < source.m_meshes.size() )
            meshes.insert( source.m_nodes[ n ].mesh );
    if ( meshes.empty() && 1 == source.m_skins.size() )
    {
        // a scene with one skin whose nodes do not name it: every skinned submesh
        for ( size_t m=0; m<source.m_meshes.size(); ++m )
            meshes.insert( (Int32) m );
    }
    Float64 sourceLo[ 3 ] = { 0.0, 0.0, 0.0 }, sourceHi[ 3 ] = { 0.0, 0.0, 0.0 };
    bool sourceBounds = false;
    const TMatrix identity = TMatrix::Identity();
    for ( GUCEF::set< Int32 >::const_iterator m=meshes.begin(); m!=meshes.end(); ++m )
    {
        const CAssetMesh& mesh = source.m_meshes[ *m ];
        for ( size_t s=0; s<mesh.subMeshes.size(); ++s )
        {
            const CAssetSubMesh& subMesh = mesh.subMeshes[ s ];
            if ( !subMesh.IsSkinned() )
                continue;
            CORE::CString problem;
            if ( !m_transfer.AddSourceSubMesh( subMesh, jointNames, identity, problem ) )
            {
                GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, CORE::CString( "CRigEditTransfer: source submesh " ) << *m << "/" << (UInt32) s << " is left out: " << problem );
                continue;
            }
            Float64 lo[ 3 ], hi[ 3 ];
            if ( CSkinWeightTransfer::GetBounds( subMesh, identity, lo, hi ) )
            {
                for ( UInt32 i=0; i<3; ++i )
                {
                    sourceLo[ i ] = sourceBounds && sourceLo[ i ] < lo[ i ] ? sourceLo[ i ] : lo[ i ];
                    sourceHi[ i ] = sourceBounds && sourceHi[ i ] > hi[ i ] ? sourceHi[ i ] : hi[ i ];
                }
                sourceBounds = true;
            }
        }
    }
    if ( !m_transfer.Build( result.problem ) )
    {
        result.problem = "the skin deforms no usable submesh: " + result.problem;
        return false;
    }

    // alignment
    result.targetToSource = settings.targetToSource;
    if ( settings.fitBounds )
    {
        Float64 targetLo[ 3 ] = { 0.0, 0.0, 0.0 }, targetHi[ 3 ] = { 0.0, 0.0, 0.0 };
        bool targetBounds = false;
        for ( size_t m=0; m<target.m_meshes.size(); ++m )
        {
            for ( size_t s=0; s<target.m_meshes[ m ].subMeshes.size(); ++s )
            {
                Float64 lo[ 3 ], hi[ 3 ];
                if ( !CSkinWeightTransfer::GetBounds( target.m_meshes[ m ].subMeshes[ s ], identity, lo, hi ) )
                    continue;
                for ( UInt32 i=0; i<3; ++i )
                {
                    targetLo[ i ] = targetBounds && targetLo[ i ] < lo[ i ] ? targetLo[ i ] : lo[ i ];
                    targetHi[ i ] = targetBounds && targetHi[ i ] > hi[ i ] ? targetHi[ i ] : hi[ i ];
                }
                targetBounds = true;
            }
        }
        if ( targetBounds && sourceBounds )
            result.targetToSource = CSkinWeightTransfer::FitBounds( targetLo, targetHi, sourceLo, sourceHi );
    }
    const TMatrix sourceToTarget = result.targetToSource.Inverse();

    Int32 targetSkin = -1;
    for ( size_t s=0; s<target.m_skins.size() && targetSkin < 0; ++s )
        if ( target.m_skins[ s ].name == skin.name )
            targetSkin = (Int32) s;
    if ( targetSkin < 0 && !target.m_skins.empty() )
        targetSkin = 0;
    document.SetBase( target, settings.targetSourceSha256, targetSkin );

    // bones, parents first
    if ( settings.copyBones )
    {
        const size_t jointCount = skin.joints.size();
        GUCEF::vector< Int32 > jointOfNode( source.m_nodes.size(), -1 );
        for ( size_t j=0; j<jointCount; ++j )
            if ( skin.joints[ j ] < source.m_nodes.size() && jointOfNode[ skin.joints[ j ] ] < 0 )
                jointOfNode[ skin.joints[ j ] ] = (Int32) j;
        GUCEF::vector< Int32 > parentJoint( jointCount, -1 );
        for ( size_t j=0; j<jointCount; ++j )
        {
            if ( skin.joints[ j ] >= source.m_nodes.size() )
                continue;
            Int32 node = source.m_nodes[ skin.joints[ j ] ].parent;
            while ( node >= 0 && (size_t) node < source.m_nodes.size() && jointOfNode[ node ] < 0 )
                node = source.m_nodes[ node ].parent;
            if ( node >= 0 && (size_t) node < source.m_nodes.size() )
                parentJoint[ j ] = jointOfNode[ node ];
        }
        GUCEF::vector< UInt8 > done( jointCount, 0 );
        bool progress = true;
        while ( progress )
        {
            progress = false;
            for ( size_t j=0; j<jointCount; ++j )
            {
                if ( 0 != done[ j ] || ( parentJoint[ j ] >= 0 && 0 == done[ parentJoint[ j ] ] ) || skin.joints[ j ] >= source.m_nodes.size() )
                    continue;
                done[ j ] = 1;
                progress = true;
                const CORE::CString& name = jointNames[ j ];
                if ( name.IsNULLOrEmpty() )
                    continue;
                if ( target.FindNode( name ) >= 0 )
                {
                    ++result.bonesExisting;
                    continue;
                }
                const TMatrix bind = j < skin.inverseBindMatrices.size() ? skin.inverseBindMatrices[ j ].Inverse() : source.GetWorldMatrix( skin.joints[ j ] );
                MATH::TFloat32Transform3D transform;
                if ( !CRigEditDocument::MatrixToTransform( sourceToTarget * bind, transform ) )
                {
                    GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, CORE::CString( "CRigEditTransfer: the bind of joint \"" ) << name << "\" has no rotation and scale; the joint is left out" );
                    continue;
                }
                CORE::CDataNode* op = document.AddOperation( CRigEditDocument::OpAddBone );
                op->SetAttribute( "name", name );
                if ( parentJoint[ j ] >= 0 )
                    op->SetAttribute( "parent", jointNames[ parentJoint[ j ] ] );
                CRigEditDocument::WriteTransform( transform, *op->AddChild( "bindWorld", GUCEF_DATATYPE_OBJECT ) );
                ++result.bonesAdded;
            }
        }
    }

    // weights, per target submesh
    Float64 distanceSum = 0.0;
    for ( size_t m=0; m<target.m_meshes.size(); ++m )
    {
        for ( size_t s=0; s<target.m_meshes[ m ].subMeshes.size(); ++s )
        {
            const CAssetSubMesh& subMesh = target.m_meshes[ m ].subMeshes[ s ];
            if ( 0 == subMesh.GetVertexCount() )
                continue;
            CRigEditWeightSet set;
            CSkinWeightTransfer::SStatistics statistics;
            CORE::CString problem;
            if ( !m_transfer.Transfer( subMesh, (UInt32) m, (UInt32) s, result.targetToSource, settings.weights, set, statistics, problem ) )
            {
                result.problem = "the weights of target submesh " + CORE::ToString( (UInt32) m ) + "/" + CORE::ToString( (UInt32) s ) + " could not be transferred: " + problem;
                return false;
            }
            result.targetVertexCount += statistics.targetVertexCount;
            if ( 0 == set.GetVertexCount() )
                continue;
            result.listedVertexCount += statistics.listedCount;
            distanceSum += statistics.meanDistance * statistics.listedCount;
            if ( statistics.maxDistance > result.maxDistance )
                result.maxDistance = statistics.maxDistance;
            const CORE::CString key = "copy" + CORE::ToString( (UInt32) m ) + "_" + CORE::ToString( (UInt32) s );
            document.SetWeightSet( key, set );
            CORE::CDataNode* op = document.AddOperation( CRigEditDocument::OpSetWeights );
            op->SetAttribute( "method", "closestPoint" );
            if ( !settings.sourceAsset.IsNULLOrEmpty() )
                op->SetAttribute( "source", settings.sourceAsset );
            op->SetAttribute( "result", key );
            ++result.weightSetCount;
        }
    }
    result.meanDistance = result.listedVertexCount > 0 ? distanceSum / result.listedVertexCount : 0.0;

    GUCEF_DEBUG_LOG( CORE::LOGLEVEL_NORMAL, CORE::CString( "CRigEditTransfer: " ) << result.bonesAdded << " bones added, " << result.bonesExisting
        << " already present, " << result.listedVertexCount << " of " << result.targetVertexCount << " target vertices weighted in "
        << result.weightSetCount << " weight set(s)" );
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
