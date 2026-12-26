/*
 *  AssetConverterLib: the skeletons of a scene as gucefANIMATION skeleton definitions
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

#include <algorithm>

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_MATH_VECTORS_H
#include "gucefMATH_vectors.h"
#define GUCEF_MATH_VECTORS_H
#endif /* GUCEF_MATH_VECTORS_H ? */

#ifndef GUCEF_MATH_QUATERNIONS_H
#include "gucefMATH_quaternions.h"
#define GUCEF_MATH_QUATERNIONS_H
#endif /* GUCEF_MATH_QUATERNIONS_H ? */

#ifndef GUCEF_ANIMATION_CSKELETONDEFINITION_H
#include "gucefANIMATION_CSkeletonDefinition.h"
#define GUCEF_ANIMATION_CSKELETONDEFINITION_H
#endif /* GUCEF_ANIMATION_CSKELETONDEFINITION_H ? */

#ifndef GUCEF_ANIMATION_CSKELETONDEFINITIONBUILDER_H
#include "gucefANIMATION_CSkeletonDefinitionBuilder.h"
#define GUCEF_ANIMATION_CSKELETONDEFINITIONBUILDER_H
#endif /* GUCEF_ANIMATION_CSKELETONDEFINITIONBUILDER_H ? */

#ifndef GUCEF_ANIMATION_ENUMSTRINGS_H
#include "gucefANIMATION_EnumStrings.h"
#define GUCEF_ANIMATION_ENUMSTRINGS_H
#endif /* GUCEF_ANIMATION_ENUMSTRINGS_H ? */

#ifndef GUCEF_ANIMATION_CPOSE_H
#include "gucefANIMATION_CPose.h"
#define GUCEF_ANIMATION_CPOSE_H
#endif /* GUCEF_ANIMATION_CPOSE_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

#ifndef ASSETCONVERTERLIB_CRIGEDITDOCUMENT_H
#include "AssetConverterLib_CRigEditDocument.h"
#define ASSETCONVERTERLIB_CRIGEDITDOCUMENT_H
#endif /* ASSETCONVERTERLIB_CRIGEDITDOCUMENT_H ? */

#include "AssetConverterLib_CAssetSkeletonBuilder.h"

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

const char* const SkeletonSource = "AnimationSkeleton";

typedef MATH::TFloat32Matrix4D TMatrix;
typedef GUCEF::map< UInt32, UInt32 > TNodeIndexMap;

UInt32
FindRoot( GUCEF::vector< UInt32 >& parents, UInt32 i )
{
    while ( parents[ i ] != i )
    {
        parents[ i ] = parents[ parents[ i ] ];
        i = parents[ i ];
    }
    return i;
}

/** One group of GroupSkins() while it is sorted: its joint count and its skins */
struct SGroup
{
    size_t joints;
    CAssetSkeletonBuilder::TUInt32Vector skins;

    bool operator<( const SGroup& other ) const
    {
        if ( joints != other.joints )
            return joints > other.joints;
        return skins[ 0 ] < other.skins[ 0 ];
    }
};

/** The skins of a group, the one with the most joints first */
struct SSkinOrder
{
    const CAssetScene* scene;

    bool operator()( UInt32 a, UInt32 b ) const
    {
        const size_t countA = scene->m_skins[ a ].joints.size();
        const size_t countB = scene->m_skins[ b ].joints.size();
        if ( countA != countB )
            return countA > countB;
        return a < b;
    }
};

bool
IsNearIdentity( const TMatrix& m )
{
    return m.Equals( TMatrix::Identity(), 1.0e-5f, 1.0e-5f );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
CAssetSkeletonBuilder::GroupSkins( const CAssetScene& scene, TSkinGroupVector& groups )
{GUCEF_TRACE;

    groups.clear();
    const UInt32 skinCount = (UInt32) scene.m_skins.size();
    GUCEF::vector< UInt32 > parents( skinCount, 0 );
    TNodeIndexMap skinOfJoint;
    GUCEF::vector< UInt8 > valid( skinCount, 0 );
    for ( UInt32 s=0; s<skinCount; ++s )
        parents[ s ] = s;
    for ( UInt32 s=0; s<skinCount; ++s )
    {
        const CAssetSkin& skin = scene.m_skins[ s ];
        for ( size_t j=0; j<skin.joints.size(); ++j )
        {
            const UInt32 node = skin.joints[ j ];
            if ( node >= scene.m_nodes.size() )
                continue;
            valid[ s ] = 1;
            TNodeIndexMap::const_iterator found = skinOfJoint.find( node );
            if ( found == skinOfJoint.end() )
                skinOfJoint[ node ] = s;
            else
                parents[ FindRoot( parents, s ) ] = FindRoot( parents, (*found).second );
        }
    }

    // a joint below a joint of another skin belongs to the same armature
    for ( TNodeIndexMap::const_iterator j = skinOfJoint.begin(); j != skinOfJoint.end(); ++j )
    {
        Int32 ancestor = scene.m_nodes[ (*j).first ].parent;
        UInt32 guard = 0;
        while ( ancestor >= 0 && (size_t) ancestor < scene.m_nodes.size() && guard++ < scene.m_nodes.size() )
        {
            TNodeIndexMap::const_iterator found = skinOfJoint.find( (UInt32) ancestor );
            if ( found != skinOfJoint.end() )
            {
                parents[ FindRoot( parents, (*j).second ) ] = FindRoot( parents, (*found).second );
                break;
            }
            ancestor = scene.m_nodes[ ancestor ].parent;
        }
    }

    GUCEF::vector< SGroup > found;
    TNodeIndexMap groupOfRoot;
    for ( UInt32 s=0; s<skinCount; ++s )
    {
        if ( 0 == valid[ s ] )
            continue;
        const UInt32 root = FindRoot( parents, s );
        TNodeIndexMap::const_iterator g = groupOfRoot.find( root );
        if ( g == groupOfRoot.end() )
        {
            groupOfRoot[ root ] = (UInt32) found.size();
            found.push_back( SGroup() );
            found.back().joints = 0;
            found.back().skins.push_back( s );
        }
        else
        {
            found[ (*g).second ].skins.push_back( s );
        }
    }
    for ( size_t g=0; g<found.size(); ++g )
    {
        GUCEF::set< UInt32 > unique;
        for ( size_t s=0; s<found[ g ].skins.size(); ++s )
        {
            const CAssetSkin& skin = scene.m_skins[ found[ g ].skins[ s ] ];
            for ( size_t j=0; j<skin.joints.size(); ++j )
                if ( skin.joints[ j ] < scene.m_nodes.size() )
                    unique.insert( skin.joints[ j ] );
        }
        found[ g ].joints = unique.size();
        SSkinOrder order;
        order.scene = &scene;
        std::sort( found[ g ].skins.begin(), found[ g ].skins.end(), order );
    }
    std::sort( found.begin(), found.end() );
    for ( size_t g=0; g<found.size(); ++g )
        groups.push_back( found[ g ].skins );
}

namespace {

/** The values of the array member 'name' of 'node' as floats; false when it does not hold exactly 'count' */
bool
ReadFloatArray( const CORE::CDataNode& node, const char* name, Float32* values, UInt32 count )
{GUCEF_TRACE;

    const CORE::CDataNode* array = node.FindChild( name );
    if ( GUCEF_NULL == array )
        return false;
    UInt32 n = 0;
    for ( const CORE::CDataNode* entry = array->GetFirstChild(); GUCEF_NULL != entry; entry = entry->GetNext() )
    {
        if ( n >= count )
            return false;
        values[ n++ ] = entry->GetValue().AsFloat32( 0.0f );
    }
    return n == count;
}

/**
 *  Applies the rig facts that concern the skeleton as a whole. "translationRetarget" has a member per bone, named
 *  after the source node, whose value is the mode ("animation", "skeleton", "animationScaled", "animationRelative",
 *  "orientAndScale"). "retargetSources" has an array per retarget source, named after the source, of objects with the
 *  members "bone" (the source node name), "translation" (3 floats) and "rotation" (4 floats, x y z w) that hold the
 *  local transform of the bone in that pose; bones the source does not list have their bind transform in it.
 */
void
ApplyRigFacts( const CAssetScene& scene, const ANIMATION::CSkeletonDefinitionBuilder::TUInt32Vector& oldToNew, const CAssetSkeletonBuilder::TJointVector& inputJoints, ANIMATION::CSkeletonDefinition& skeleton, CConversionReport* report, const CORE::CString& subject )
{GUCEF_TRACE;

    // the bone of a source node name
    typedef GUCEF::map< CORE::CString, UInt32 > TBoneByNode;
    TBoneByNode boneOfNode;
    for ( size_t i=0; i<inputJoints.size(); ++i )
        boneOfNode[ scene.m_nodes[ inputJoints[ i ].node ].name ] = oldToNew[ i ];

    const CORE::CDataNode* modes = scene.m_rig.FindChild( "translationRetarget" );
    if ( GUCEF_NULL != modes )
    {
        for ( UInt32 a=0; a<modes->GetAttCount(); ++a )
        {
            const CORE::CDataNode::TKeyValuePair* attribute = modes->GetAttribute( a );
            TBoneByNode::const_iterator bone = boneOfNode.find( attribute->first );
            ANIMATION::TTranslationRetargetMode mode = ANIMATION::TRANSLATIONRETARGET_ANIMATION;
            if ( bone == boneOfNode.end() || !ANIMATION::FromString( attribute->second.AsString(), mode ) || !skeleton.SetTranslationRetargetMode( (*bone).second, mode ) )
            {
                if ( GUCEF_NULL != report )
                    report->AddApproximation( SkeletonSource, subject, "the translation retarget mode of \"" + attribute->first + "\" is not applied: the bone or the mode is not known" );
            }
        }
    }

    const CORE::CDataNode* sources = scene.m_rig.FindChild( "retargetSources" );
    if ( GUCEF_NULL != sources )
    {
        for ( const CORE::CDataNode* source = sources->GetFirstChild(); GUCEF_NULL != source; source = source->GetNext() )
        {
            ANIMATION::CPose pose;
            skeleton.GetBindPose( pose );
            for ( const CORE::CDataNode* entry = source->GetFirstChild(); GUCEF_NULL != entry; entry = entry->GetNext() )
            {
                TBoneByNode::const_iterator bone = boneOfNode.find( entry->GetAttributeValueOrChildValueByName( "bone" ).AsString() );
                Float32 translation[ 3 ];
                Float32 rotation[ 4 ];
                if ( bone == boneOfNode.end() || !ReadFloatArray( *entry, "translation", translation, 3 ) || !ReadFloatArray( *entry, "rotation", rotation, 4 ) )
                {
                    if ( GUCEF_NULL != report )
                        report->AddApproximation( SkeletonSource, subject, "an entry of the retarget source \"" + source->GetName() + "\" is not applied: the bone is not known or the transform is incomplete" );
                    continue;
                }
                pose.SetTranslation( (*bone).second, MATH::TFloat32Vector3D( translation[ 0 ], translation[ 1 ], translation[ 2 ] ) );
                pose.SetRotation( (*bone).second, MATH::TFloat32Quaternion::FromXYZW( rotation[ 0 ], rotation[ 1 ], rotation[ 2 ], rotation[ 3 ] ).Normalized() );
            }
            if ( !skeleton.SetRetargetSource( source->GetName(), pose ) && GUCEF_NULL != report )
                report->AddApproximation( SkeletonSource, subject, "the retarget source \"" + source->GetName() + "\" is not applied: the skeleton refuses it" );
        }
    }

    // the bones each level of detail does not evaluate: an array per level of bone names
    const CORE::CDataNode* removal = scene.m_rig.FindChild( "lodBoneRemoval" );
    if ( GUCEF_NULL != removal )
    {
        UInt32 lod = 0;
        for ( const CORE::CDataNode* level = removal->GetFirstChild(); GUCEF_NULL != level; level = level->GetNext(), ++lod )
        {
            ANIMATION::CSkeletonDefinition::TUInt32Vector bones;
            for ( const CORE::CDataNode* entry = level->GetFirstChild(); GUCEF_NULL != entry; entry = entry->GetNext() )
            {
                TBoneByNode::const_iterator bone = boneOfNode.find( entry->GetValue().AsString() );
                if ( bone != boneOfNode.end() )
                    bones.push_back( (*bone).second );
                else if ( GUCEF_NULL != report )
                    report->AddApproximation( SkeletonSource, subject, "the bone \"" + entry->GetValue().AsString() + "\" removed at level of detail " + CORE::UInt32ToString( lod ) + " is not applied: the bone is not known" );
            }
            if ( !bones.empty() && !skeleton.SetLodRemovedBones( lod, bones ) && GUCEF_NULL != report )
                report->AddApproximation( SkeletonSource, subject, "the removed bones of level of detail " + CORE::UInt32ToString( lod ) + " are not applied: the skeleton refuses them" );
        }
    }
}

}

/*-------------------------------------------------------------------------*/

bool
CAssetSkeletonBuilder::ToTransform( const MATH::TFloat32Matrix4D& matrix, MATH::TFloat32Transform3D& transform )
{GUCEF_TRACE;

    MATH::TFloat32Vector3D t;
    MATH::TFloat32Quaternion r;
    MATH::TFloat32Vector3D s;
    if ( matrix.Decompose( t, r, s ) )
    {
        transform = MATH::TFloat32Transform3D( t, r, s );
        return true;
    }
    // a matrix that comes from inverting a Float32 inverse bind matrix is often a little off orthogonal
    if ( CRigEditDocument::MatrixToTransform( matrix, transform ) )
        return transform.ToMatrix().Equals( matrix, 1.0e-3f, 1.0e-3f );
    transform = MATH::TFloat32Transform3D( matrix.GetTranslation(), MATH::TFloat32Quaternion(), MATH::TFloat32Vector3D::One() );
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CAssetSkeletonBuilder::Build( const CAssetScene& scene                 ,
                              const TUInt32Vector& skins               ,
                              const CORE::CString& skeletonId          ,
                              ANIMATION::CSkeletonDefinition& skeleton ,
                              TJointVector& joints                     ,
                              CConversionReport* report                )
{GUCEF_TRACE;

    // the joints of all skins, each once, with their world bind transform in the space of the first skin
    TNodeIndexMap jointOfNode;
    GUCEF::vector< UInt32 > nodes;
    GUCEF::vector< TMatrix > bindWorld;
    CORE::CString subject;
    bool missingMatrices = false;
    UInt32 disagreeing = 0;
    for ( size_t s=0; s<skins.size(); ++s )
    {
        if ( skins[ s ] >= scene.m_skins.size() )
            continue;
        const CAssetSkin& skin = scene.m_skins[ skins[ s ] ];
        if ( subject.IsNULLOrEmpty() )
            subject = skin.name;

        // the correction from the bind space of this skin to that of the first: through the first joint they share
        TMatrix correction = TMatrix::Identity();
        for ( size_t j=0; j<skin.joints.size() && s > 0; ++j )
        {
            TNodeIndexMap::const_iterator found = jointOfNode.find( skin.joints[ j ] );
            TMatrix own;
            if ( found != jointOfNode.end() && j < skin.inverseBindMatrices.size() && skin.inverseBindMatrices[ j ].TryInverse( own, 0.0f ) )
            {
                correction = bindWorld[ (*found).second ] * skin.inverseBindMatrices[ j ];
                break;
            }
        }

        for ( size_t j=0; j<skin.joints.size(); ++j )
        {
            const UInt32 node = skin.joints[ j ];
            if ( node >= scene.m_nodes.size() )
                continue;
            TMatrix world;
            const bool hasMatrix = j < skin.inverseBindMatrices.size() && skin.inverseBindMatrices[ j ].TryInverse( world, 0.0f );
            if ( hasMatrix )
                world = correction * world;
            TNodeIndexMap::const_iterator found = jointOfNode.find( node );
            if ( found != jointOfNode.end() )
            {
                if ( hasMatrix && !world.Equals( bindWorld[ (*found).second ], 1.0e-3f, 1.0e-3f ) )
                    ++disagreeing;
                continue;
            }
            if ( !hasMatrix )
            {
                world = scene.GetWorldMatrix( node );
                missingMatrices = true;
            }
            jointOfNode[ node ] = (UInt32) nodes.size();
            nodes.push_back( node );
            bindWorld.push_back( world );
        }
    }
    if ( nodes.empty() )
    {
        if ( GUCEF_NULL != report )
            report->AddSkipped( SkeletonSource, subject, "the skin has no joints: no skeleton definition" );
        return false;
    }

    // the roles of bones that rig edits set are the role hints
    const CORE::CDataNode* roles = scene.m_rig.FindChild( "roles" );

    ANIMATION::CSkeletonDefinitionBuilder builder;
    builder.SetId( skeletonId );
    builder.SetInverseBindTolerance( 1.0e-3f );
    TJointVector inputJoints( nodes.size() );
    CORE::CString::StringSet names;
    UInt32 sheared = 0;
    for ( size_t i=0; i<nodes.size(); ++i )
    {
        SJoint& joint = inputJoints[ i ];
        joint.node = nodes[ i ];

        Int32 parentJoint = -1;
        TMatrix offset = TMatrix::Identity();
        Int32 ancestor = scene.m_nodes[ joint.node ].parent;
        UInt32 guard = 0;
        while ( ancestor >= 0 && (size_t) ancestor < scene.m_nodes.size() && guard++ < scene.m_nodes.size() )
        {
            TNodeIndexMap::const_iterator found = jointOfNode.find( (UInt32) ancestor );
            if ( found != jointOfNode.end() )
            {
                parentJoint = (Int32) (*found).second;
                break;
            }
            offset = scene.m_nodes[ ancestor ].transform.ToMatrix() * offset;
            joint.offsetNodes.push_back( (UInt32) ancestor );
            ancestor = scene.m_nodes[ ancestor ].parent;
        }
        joint.parentOffset = IsNearIdentity( offset ) ? TMatrix::Identity() : offset;

        TMatrix local = bindWorld[ i ];
        if ( parentJoint >= 0 )
        {
            TMatrix parentInverse;
            if ( bindWorld[ parentJoint ].TryInverse( parentInverse, 0.0f ) )
                local = parentInverse * bindWorld[ i ];
        }
        MATH::TFloat32Transform3D bindLocal;
        if ( !ToTransform( local, bindLocal ) )
            ++sheared;

        CORE::CString name = scene.m_nodes[ joint.node ].name;
        if ( name.IsNULLOrEmpty() )
            name = "bone" + CORE::UInt32ToString( (UInt32) i );
        CORE::CString unique = name;
        for ( UInt32 n=2; !names.insert( unique ).second; ++n )
            unique = name + "_" + CORE::UInt32ToString( n );

        const UInt32 index = builder.AddBone( unique, parentJoint, bindLocal );
        TMatrix inverseBind;
        if ( bindWorld[ i ].TryInverse( inverseBind, 0.0f ) )
            builder.SetInverseBind( index, inverseBind );
        if ( GUCEF_NULL != roles )
        {
            const CORE::CString role = roles->GetAttributeValue( scene.m_nodes[ joint.node ].name ).AsString();
            if ( !role.IsNULLOrEmpty() )
                builder.SetRoleHint( index, role );
        }
    }

    ANIMATION::CSkeletonDefinition built;
    ANIMATION::CSkeletonDefinitionBuilder::TUInt32Vector oldToNew;
    ANIMATION::CSkeletonDefinitionBuilder::SBuildReport buildReport;
    if ( !builder.Build( built, oldToNew, &buildReport ) )
    {
        if ( GUCEF_NULL != report )
            report->AddSkipped( SkeletonSource, subject, "no skeleton definition: " + buildReport.error );
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "AssetSkeletonBuilder: " << skeletonId << ": " << buildReport.error );
        return false;
    }

    joints.assign( inputJoints.size(), SJoint() );
    for ( size_t i=0; i<inputJoints.size(); ++i )
        joints[ oldToNew[ i ] ] = inputJoints[ i ];
    ApplyRigFacts( scene, oldToNew, inputJoints, built, report, subject );
    skeleton = built;

    if ( GUCEF_NULL != report )
    {
        if ( missingMatrices )
            report->AddApproximation( SkeletonSource, subject, "the skin lacks inverse bind matrices: the rest pose of its joints is used as the binding pose" );
        if ( disagreeing > 0 )
            report->AddApproximation( SkeletonSource, subject, CORE::UInt32ToString( disagreeing ) + " joint(s) that several skins share bind differently in them: the skin with the most joints counts" );
        if ( sheared > 0 )
            report->AddApproximation( SkeletonSource, subject, CORE::UInt32ToString( sheared ) + " joint(s) bind with shear, which a bone transform cannot hold" );
    }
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
