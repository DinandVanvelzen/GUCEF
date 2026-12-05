/*
 *  gucefANIMATION_TestApp: GUCEF test application for the Animation module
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

#include "TestHarvestSupport.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ANIMATION;

/*-------------------------------------------------------------------------*/

STestCopyOptions::STestCopyOptions( void )
    : renames( GUCEF_NULL )
    , drop( GUCEF_NULL )
    , reverseOrder( false )
    , genericNames( false )
    , scale( 1.0f )
{
}

/*-------------------------------------------------------------------------*/

bool
CopyTestSkeleton( const CSkeletonDefinition& source, const STestCopyOptions& options, CSkeletonDefinition& copy, const char* id )
{
    const UInt32 count = source.GetBoneCount();
    GUCEF::vector< GUCEF::vector< UInt32 > > children( count );
    GUCEF::vector< UInt32 > roots;
    for ( UInt32 b=0; b<count; ++b )
    {
        const Int32 parent = source.GetBone( b ).parent;
        if ( parent >= 0 )
            children[ parent ].push_back( b );
        else
            roots.push_back( b );
    }
    CSkeletonDefinitionBuilder builder;
    builder.SetId( id );
    GUCEF::vector< Int32 > inputOf( count, -1 );
    GUCEF::vector< UInt32 > stack;
    if ( options.reverseOrder )
        stack = roots;
    else
        for ( size_t r=roots.size(); r>0; --r )
            stack.push_back( roots[ r - 1 ] );
    UInt32 added = 0;
    while ( !stack.empty() )
    {
        const UInt32 b = stack.back();
        stack.pop_back();
        const CSkeletonDefinition::SBone& bone = source.GetBone( b );
        if ( GUCEF_NULL != options.drop && options.drop->find( bone.name ) != options.drop->end() )
            continue;
        CORE::CString name = bone.name;
        if ( GUCEF_NULL != options.renames )
        {
            TTestRoleMap::const_iterator renamed = options.renames->find( name );
            if ( renamed != options.renames->end() )
                name = (*renamed).second;
        }
        if ( options.genericNames )
        {
            CORE::CString number = CORE::UInt32ToString( b );
            while ( number.Length() < 3 )
                number = "0" + number;
            name = "Bone_" + number;
        }
        MATH::TFloat32Transform3D local = bone.bindLocal;
        local.position = local.position * options.scale;
        inputOf[ b ] = (Int32) builder.AddBone( name, bone.parent >= 0 ? inputOf[ bone.parent ] : -1, local );
        ++added;
        if ( options.reverseOrder )
            stack.insert( stack.end(), children[ b ].begin(), children[ b ].end() );
        else
            for ( size_t c=children[ b ].size(); c>0; --c )
                stack.push_back( children[ b ][ c - 1 ] );
    }
    return added > 0 && builder.Build( copy );
}

/*-------------------------------------------------------------------------*/

bool
BuildTestBodySkeleton( CSkeletonDefinition& skeleton, TTestRoleMap& bones )
{
    STestBodyOptions options;
    options.generic = false;
    CTestRig rig;
    AddTestBody( rig, options, bones );
    return rig.Build( skeleton, "test/body" );
}

/*-------------------------------------------------------------------------*/

void
GetMixamoStyleRenames( const CSkeletonDefinition& skeleton, const TTestRoleMap& bones, TTestRoleMap& renames )
{
    static const char* const pairs[][ 2 ] =
    {
        { "Chest", "Spine1" }, { "UpperChest", "Spine2" }, { "UpperArm", "Arm" }, { "LowerArm", "ForeArm" }, { "UpperLeg", "UpLeg" },
        { "LowerLeg", "Leg" }, { "Toes", "ToeBase" }, { "ThumbProximal", "HandThumb1" }, { "ThumbIntermediate", "HandThumb2" },
        { "ThumbDistal", "HandThumb3" }, { "IndexProximal", "HandIndex1" }, { "IndexIntermediate", "HandIndex2" }, { "IndexDistal", "HandIndex3" },
        { "MiddleProximal", "HandMiddle1" }, { "MiddleIntermediate", "HandMiddle2" }, { "MiddleDistal", "HandMiddle3" },
        { "RingProximal", "HandRing1" }, { "RingIntermediate", "HandRing2" }, { "RingDistal", "HandRing3" },
        { "LittleProximal", "HandPinky1" }, { "LittleIntermediate", "HandPinky2" }, { "LittleDistal", "HandPinky3" }
    };
    renames.clear();
    TTestRoleMap roleOfBone;
    for ( TTestRoleMap::const_iterator i=bones.begin(); i!=bones.end(); ++i )
        roleOfBone[ (*i).second ] = (*i).first;
    for ( UInt32 b=0; b<skeleton.GetBoneCount(); ++b )
    {
        const CORE::CString& bone = skeleton.GetBone( b ).name;
        TTestRoleMap::const_iterator role = roleOfBone.find( bone );
        CORE::CString name = role != roleOfBone.end() ? (*role).second : bone;
        for ( size_t p=0; p<sizeof( pairs ) / sizeof( pairs[ 0 ] ); ++p )
        {
            const CORE::CString from( pairs[ p ][ 0 ] );
            if ( name.EndsWith( from ) && ( name == from || name == "Left" + from || name == "Right" + from ) )
            {
                name = name.SubstrFromRange( 0, name.Length() - from.Length() ) + pairs[ p ][ 1 ];
                break;
            }
        }
        renames[ bone ] = "mixamorig:" + name;
    }
}

/*-------------------------------------------------------------------------*/
