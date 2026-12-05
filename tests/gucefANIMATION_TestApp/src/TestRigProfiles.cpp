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

#include <math.h>

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_ANIMATION_H
#include "gucefANIMATION.h"
#define GUCEF_ANIMATION_H
#endif /* GUCEF_ANIMATION_H ? */

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#include "TestAnimationSupport.h"

#include "TestRigSupport.h"

#include "TestRigProfiles.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

using namespace GUCEF;
using namespace GUCEF::ANIMATION;

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

static const char* const RigMountName = "rigtest";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static bool
Near( Float32 a, Float32 b )
{
    return fabs( a - b ) <= 1.0e-5f;
}

/*-------------------------------------------------------------------------*/

static bool
Near( const MATH::TFloat32Vector3D& a, const MATH::TFloat32Vector3D& b )
{
    return Near( a.x, b.x ) && Near( a.y, b.y ) && Near( a.z, b.z );
}

/*-------------------------------------------------------------------------*/

static bool
SameRoles( const CRigRole& a, const CRigRole& b )
{
    if ( !( a.id == b.id ) || !( a.parent == b.parent ) || a.required != b.required || a.kind != b.kind || a.side != b.side ||
         !( a.mirror == b.mirror ) || !Near( a.direction, b.direction ) || a.translation != b.translation || a.limit.enabled != b.limit.enabled )
        return false;
    if ( a.limit.enabled && ( !Near( a.limit.swingFirst, b.limit.swingFirst ) || !Near( a.limit.swingSecond, b.limit.swingSecond ) ||
                              !Near( a.limit.twistMinimum, b.limit.twistMinimum ) || !Near( a.limit.twistMaximum, b.limit.twistMaximum ) ) )
        return false;
    if ( ROLEKIND_CHAIN == a.kind )
    {
        if ( a.chainMinimum != b.chainMinimum || a.chainMaximum != b.chainMaximum || a.chainCurve.size() != b.chainCurve.size() )
            return false;
        for ( size_t i=0; i<a.chainCurve.size(); ++i )
        {
            if ( !Near( a.chainCurve[ i ], b.chainCurve[ i ] ) )
                return false;
        }
    }
    return ROLEKIND_DERIVED != a.kind || ( a.deriveFrom == b.deriveFrom && Near( a.twistFraction, b.twistFraction ) );
}

/*-------------------------------------------------------------------------*/

static bool
SameProfiles( const CRigProfile& a, const CRigProfile& b )
{
    if ( !( a.id == b.id ) || !( a.displayName == b.displayName ) || !( a.referencePose == b.referencePose ) || !( a.heightRole == b.heightRole ) ||
         !( a.rootRole == b.rootRole ) || !( a.muscleTableId == b.muscleTableId ) || a.aliasTableIds != b.aliasTableIds ||
         a.GetRoleCount() != b.GetRoleCount() || a.masks.size() != b.masks.size() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "TestRigProfiles: profile \"" << a.id << "\" differs in its header, role count or mask count" );
        return false;
    }
    for ( UInt32 i=0; i<a.GetRoleCount(); ++i )
    {
        const Int32 other = b.FindRole( a.GetRole( i ).id );
        if ( other < 0 || !SameRoles( a.GetRole( i ), b.GetRole( static_cast< UInt32 >( other ) ) ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "TestRigProfiles: profile \"" << a.id << "\" differs in role \"" << a.GetRole( i ).id << "\"" );
            return false;
        }
    }
    CRigProfile::TMaskMap::const_iterator m = a.masks.begin();
    while ( m != a.masks.end() )
    {
        const CBoneMaskDefinition* other = b.FindMask( (*m).first );
        if ( GUCEF_NULL == other || other->include.size() != (*m).second.include.size() )
            return false;
        for ( size_t i=0; i<other->include.size(); ++i )
        {
            const CBoneMaskDefinition::SEntry& x = (*m).second.include[ i ];
            const CBoneMaskDefinition::SEntry& y = other->include[ i ];
            if ( !( x.role == y.role ) || !( x.bone == y.bone ) || !Near( x.weight, y.weight ) || x.subtree != y.subtree || x.falloff != y.falloff )
                return false;
        }
        ++m;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

static bool
SameAliasTables( const CRigAliasTable& a, const CRigAliasTable& b )
{
    return a.id == b.id && a.profileId == b.profileId && a.prefixes == b.prefixes && a.aliases == b.aliases &&
           a.ignore == b.ignore && a.derived == b.derived;
}

/*-------------------------------------------------------------------------*/

static bool
SameSynonyms( const CRigSynonymTable& a, const CRigSynonymTable& b )
{
    CORE::CDataNode treeA( "synonyms", GUCEF_DATATYPE_OBJECT );
    CORE::CDataNode treeB( "synonyms", GUCEF_DATATYPE_OBJECT );
    CORE::CDataNodeSerializableSettings settings;
    CORE::CString textA;
    CORE::CString textB;
    return a.Serialize( treeA, settings ) && b.Serialize( treeB, settings ) && WriteJsonText( treeA, textA ) &&
           WriteJsonText( treeB, textB ) && textA == textB;
}

/*-------------------------------------------------------------------------*/

/** Equal definitions in both registries */
static bool
SameRegistries( const CRigProfileRegistry& a, const CRigProfileRegistry& b )
{
    CRigProfileRegistry::TStringVector idsA;
    CRigProfileRegistry::TStringVector idsB;
    a.ObtainProfileIds( idsA );
    b.ObtainProfileIds( idsB );
    if ( idsA.size() != idsB.size() )
        return false;
    for ( size_t i=0; i<idsA.size(); ++i )
    {
        TRigProfilePtr x;
        TRigProfilePtr y;
        if ( !a.TryGetProfile( idsA[ i ], x ) || !b.TryGetProfile( idsA[ i ], y ) || !SameProfiles( *x, *y ) )
            return false;
    }
    a.ObtainAliasTableIds( idsA );
    b.ObtainAliasTableIds( idsB );
    if ( idsA != idsB )
        return false;
    for ( size_t i=0; i<idsA.size(); ++i )
    {
        TRigAliasTablePtr x;
        TRigAliasTablePtr y;
        if ( !a.TryGetAliasTable( idsA[ i ], x ) || !b.TryGetAliasTable( idsA[ i ], y ) || !SameAliasTables( *x, *y ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "TestRigProfiles: alias table \"" << idsA[ i ] << "\" differs" );
            return false;
        }
    }
    return SameSynonyms( *a.GetSynonymTable(), *b.GetSynonymTable() );
}

/*-------------------------------------------------------------------------*/

template < class T >
static bool
ReadFromText( const char* text, T& definition )
{
    CORE::CDataNode tree;
    if ( !ParseJsonText( text, tree ) )
        return false;
    const CORE::CDataNode* document = FindNodeWithMember( tree, "format" );
    CORE::CDataNodeSerializableSettings settings;
    return GUCEF_NULL != document && definition.Deserialize( *document, settings );
}

/*-------------------------------------------------------------------------*/

static bool
StoreText( const char* path, const char* text )
{
    CORE::CDynamicBuffer data;
    const CORE::CString content( text );
    data.CopyFrom( content.ByteSize() - 1, content.C_String() );
    return VFS::CVfsGlobal::Instance()->GetVfs().StoreAsFile( CORE::CString( path ), data, 0, true );
}

/*-------------------------------------------------------------------------*/

static CRigRole
Role( const char* id, const char* parent )
{
    CRigRole role;
    role.id = id;
    role.parent = parent;
    return role;
}

/*-------------------------------------------------------------------------*/

/** A valid profile of a root and a mirror pair */
static CRigProfile
SmallProfile( void )
{
    CRigProfile profile;
    profile.id = "small";
    CRigRole left = Role( "Left", "Base" );
    left.side = ROLESIDE_LEFT;
    left.mirror = "Right";
    left.direction = MATH::TFloat32Vector3D( 1.0f, 0.0f, 0.0f );
    CRigRole right = Role( "Right", "Base" );
    right.side = ROLESIDE_RIGHT;
    right.mirror = "Left";
    profile.AddRole( left );
    profile.AddRole( Role( "Base", "" ) );
    profile.AddRole( right );
    return profile;
}

/*-------------------------------------------------------------------------*/

static bool
Refused( CRigProfile& profile, const char* mentions )
{
    CRigProfile::TStringVector problems;
    if ( profile.Finalize( &problems ) || profile.IsFinalized() )
        return false;
    for ( size_t i=0; i<problems.size(); ++i )
    {
        if ( problems[ i ].HasSubstr( mentions, true ) >= 0 )
            return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

static Float32
WeightOf( const CBoneMask& mask, const CSkeletonDefinition& skeleton, const char* bone )
{
    const Int32 index = skeleton.FindBone( bone );
    return index >= 0 ? mask.GetWeight( static_cast< UInt32 >( index ) ) : -1.0f;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformRigProfileTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "RigProfiles: Every delivered profile and alias table is valid" )
    try
    {
        const CRigProfileRegistry registry;
        CRigProfileRegistry::TStringVector ids;
        registry.ObtainProfileIds( ids );
        ASSERT_TRUE( 5 == ids.size() && ids[ 0 ] == "humanoid" && ids[ 1 ] == "quadruped" && ids[ 2 ] == "bird" && ids[ 3 ] == "serpent" && ids[ 4 ] == "custom" );

        CRigProfileRegistry::TProfileVector profiles;
        registry.ObtainProfiles( profiles );
        for ( size_t p=0; p<profiles.size(); ++p )
        {
            const CRigProfile& profile = *profiles[ p ];
            ASSERT_TRUE( profile.IsFinalized() );
            for ( UInt32 i=0; i<profile.GetRoleCount(); ++i )
            {
                ASSERT_TRUE( profile.GetParentIndex( i ) < static_cast< Int32 >( i ) );
                const Int32 mirror = profile.GetMirrorIndex( i );
                ASSERT_TRUE( mirror < 0 || profile.GetMirrorIndex( static_cast< UInt32 >( mirror ) ) == static_cast< Int32 >( i ) );
            }
            CRigProfileRegistry::TAliasTableVector tables;
            registry.ObtainAliasTablesOfProfile( profile, tables );
            ASSERT_TRUE( tables.size() == profile.aliasTableIds.size() );
            for ( size_t t=0; t<tables.size(); ++t )
            {
                ASSERT_TRUE( tables[ t ]->id == profile.aliasTableIds[ t ] );
                ASSERT_TRUE( tables[ t ]->ValidateAgainst( profile ) );
            }
        }

        TRigProfilePtr humanoid;
        ASSERT_TRUE( registry.TryGetProfile( "humanoid", humanoid ) );
        UInt32 bones = 0;
        UInt32 derived = 0;
        for ( UInt32 i=0; i<humanoid->GetRoleCount(); ++i )
        {
            if ( ROLEKIND_BONE == humanoid->GetRole( i ).kind )
                ++bones;
            else
                ++derived;
        }
        ASSERT_TRUE( 55 == bones && 8 == derived && 15 == humanoid->GetRequiredRoleCount() );
        const char* const masks[] = { "upper-body", "lower-body", "arms", "left-arm", "right-arm", "head", "fingers" };
        for ( UInt32 i=0; i<7; ++i )
            ASSERT_TRUE( GUCEF_NULL != humanoid->FindMask( masks[ i ] ) );
        const Int32 arm = humanoid->FindRole( "RightUpperArm" );
        ASSERT_TRUE( arm >= 0 && ROLESIDE_RIGHT == humanoid->GetRole( static_cast< UInt32 >( arm ) ).side );
        ASSERT_TRUE( Near( -1.0f, humanoid->GetRole( static_cast< UInt32 >( arm ) ).direction.x ) );
        ASSERT_TRUE( humanoid->GetRole( static_cast< UInt32 >( humanoid->GetParentIndex( static_cast< UInt32 >( arm ) ) ) ).id == "RightShoulder" );
        const Int32 twist = humanoid->FindRole( "RightLowerArmTwist" );
        ASSERT_TRUE( twist >= 0 && humanoid->GetRole( static_cast< UInt32 >( twist ) ).deriveFrom == "RightHand" );

        TRigProfilePtr serpent;
        ASSERT_TRUE( registry.TryGetProfile( "serpent", serpent ) );
        const Int32 body = serpent->FindRole( "Body" );
        ASSERT_TRUE( body >= 0 && ROLEKIND_CHAIN == serpent->GetRole( static_cast< UInt32 >( body ) ).kind );
        ASSERT_TRUE( 2 == serpent->GetRole( static_cast< UInt32 >( body ) ).chainMinimum && 256 == serpent->GetRole( static_cast< UInt32 >( body ) ).chainMaximum );

        TRigProfilePtr custom;
        ASSERT_TRUE( registry.TryGetProfile( "custom", custom ) );
        ASSERT_TRUE( 0 == custom->GetRoleCount() && custom->masks.empty() );

        TRigAliasTablePtr unreal;
        ASSERT_TRUE( registry.TryGetAliasTable( "humanoid.unreal", unreal ) );
        CRigAliasTable::TRoleAliasMap::const_iterator right = unreal->aliases.find( "RightLowerLeg" );
        ASSERT_TRUE( right != unreal->aliases.end() && (*right).second[ 0 ] == "calf_r" );

        // the module global has them too
        TRigProfilePtr global;
        ASSERT_TRUE( CAnimationGlobal::Instance()->GetRigProfileRegistry().TryGetProfile( "quadruped", global ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RigProfiles: Invalid profiles are refused with the reason" )
    try
    {
        CRigProfile good = SmallProfile();
        ASSERT_TRUE( good.Finalize() );
        ASSERT_TRUE( 0 == good.FindRole( "Base" ) && 1 == good.FindRole( "Left" ) && 0 == good.GetParentIndex( 2 ) && 2 == good.GetMirrorIndex( 1 ) );
        CRigProfile::TUInt32Vector children;
        good.GetChildRoles( 0, children );
        ASSERT_TRUE( 2 == children.size() );

        CRigProfile cycle = SmallProfile();
        cycle.AddRole( Role( "A", "B" ) );
        cycle.AddRole( Role( "B", "A" ) );
        ASSERT_TRUE( Refused( cycle, "cycle" ) );
        CRigProfile orphan = SmallProfile();
        orphan.AddRole( Role( "A", "Nothing" ) );
        ASSERT_TRUE( Refused( orphan, "does not exist" ) );
        CRigProfile twice = SmallProfile();
        twice.AddRole( Role( "Base", "" ) );
        ASSERT_TRUE( Refused( twice, "more than once" ) );
        CRigProfile lopsided = SmallProfile();
        CRigRole third = Role( "Third", "Base" );
        third.side = ROLESIDE_LEFT;
        third.mirror = "Right";
        lopsided.AddRole( third );
        ASSERT_TRUE( Refused( lopsided, "not symmetric" ) );
        CRigProfile longDirection = SmallProfile();
        CRigRole crooked = Role( "A", "Base" );
        crooked.direction = MATH::TFloat32Vector3D( 1.0f, 1.0f, 0.0f );
        longDirection.AddRole( crooked );
        ASSERT_TRUE( Refused( longDirection, "unit length" ) );
        CRigProfile badMask = SmallProfile();
        CBoneMaskDefinition mask;
        mask.AddRole( "Nothing" );
        badMask.AddMask( "m", mask );
        ASSERT_TRUE( Refused( badMask, "mask" ) );
        CRigProfile badHeight = SmallProfile();
        badHeight.heightRole = "Nothing";
        ASSERT_TRUE( Refused( badHeight, "height role" ) );
        CRigProfile badChain = SmallProfile();
        CRigRole chain = Role( "Tail", "Base" );
        chain.kind = ROLEKIND_CHAIN;
        chain.chainMinimum = 5;
        chain.chainMaximum = 4;
        badChain.AddRole( chain );
        ASSERT_TRUE( Refused( badChain, "range" ) );
        CRigProfile badDerive = SmallProfile();
        CRigRole helper = Role( "Twist", "Base" );
        helper.kind = ROLEKIND_DERIVED;
        helper.deriveFrom = "Nothing";
        badDerive.AddRole( helper );
        ASSERT_TRUE( Refused( badDerive, "derives" ) );

        // unfinalised profiles are neither registered nor written
        CRigProfileRegistry registry( false );
        CORE::CTSharedPtr< CRigProfile, MT::CMutex > unfinished( GUCEF_NEW CRigProfile( SmallProfile() ) );
        ASSERT_FALSE( registry.RegisterProfile( TRigProfilePtr( unfinished ) ) );

        // an alias table for roles its profile lacks is refused
        CORE::CTSharedPtr< CRigProfile, MT::CMutex > small( GUCEF_NEW CRigProfile( good ) );
        ASSERT_TRUE( registry.RegisterProfile( TRigProfilePtr( small ) ) );
        CORE::CTSharedPtr< CRigAliasTable, MT::CMutex > table( GUCEF_NEW CRigAliasTable() );
        table->id = "small.test";
        table->profileId = "small";
        table->AddAliases( "Elbow", "elbow" );
        CRigProfileRegistry::TStringVector problems;
        ASSERT_FALSE( registry.RegisterAliasTable( TRigAliasTablePtr( table ), &problems ) );
        ASSERT_FALSE( problems.empty() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RigProfiles: The JSON forms of profiles, alias tables, synonyms and masks round trip" )
    try
    {
        ASSERT_TRUE( LoadJsonCodecForTests() );
        const CRigProfileRegistry registry;
        const CAnimationJsonCodec codec;
        CRigProfileRegistry::TProfileVector profiles;
        registry.ObtainProfiles( profiles );
        for ( size_t p=0; p<profiles.size(); ++p )
        {
            CORE::CDynamicBuffer data;
            {
                CORE::CDynamicBufferAccess access( &data, false );
                ASSERT_TRUE( codec.WriteRigProfile( *profiles[ p ], access ) );
            }
            ASSERT_TRUE( CRigProfileJsonCodec().CanRead( data.GetConstBufferPtr(), data.GetDataSize() < 4096 ? data.GetDataSize() : 4096 ) );
            CRigProfile read;
            CORE::CDynamicBufferAccess access( data );
            ASSERT_TRUE( codec.ReadRigProfile( access, read ) );
            ASSERT_TRUE( SameProfiles( *profiles[ p ], read ) );
        }

        CRigProfileRegistry::TStringVector ids;
        registry.ObtainAliasTableIds( ids );
        ASSERT_TRUE( 10 == ids.size() );
        for ( size_t i=0; i<ids.size(); ++i )
        {
            TRigAliasTablePtr table;
            ASSERT_TRUE( registry.TryGetAliasTable( ids[ i ], table ) );
            CORE::CDynamicBuffer data;
            {
                CORE::CDynamicBufferAccess access( &data, false );
                ASSERT_TRUE( codec.WriteRigAliasTable( *table, access ) );
            }
            CRigAliasTable read;
            CORE::CDynamicBufferAccess access( data );
            ASSERT_TRUE( codec.ReadRigAliasTable( access, read ) );
            ASSERT_TRUE( SameAliasTables( *table, read ) );
        }

        {
            CORE::CDynamicBuffer data;
            {
                CORE::CDynamicBufferAccess access( &data, false );
                ASSERT_TRUE( codec.WriteRigSynonymTable( *registry.GetSynonymTable(), access ) );
            }
            CRigSynonymTable read;
            CORE::CDynamicBufferAccess access( data );
            ASSERT_TRUE( codec.ReadRigSynonymTable( access, read ) );
            ASSERT_TRUE( SameSynonyms( *registry.GetSynonymTable(), read ) );
        }

        CBoneMaskDefinition mask;
        mask.id = "upper";
        mask.profileId = "humanoid";
        mask.AddRole( "Spine", 0.5f, true, 2 );
        mask.AddBone( "weapon", 1.0f );
        CORE::CDynamicBuffer data;
        {
            CORE::CDynamicBufferAccess access( &data, false );
            ASSERT_TRUE( codec.WriteBoneMask( mask, access ) );
        }
        CBoneMaskDefinition read;
        CORE::CDynamicBufferAccess access( data );
        ASSERT_TRUE( codec.ReadBoneMask( access, read ) );
        ASSERT_TRUE( read.id == "upper" && read.profileId == "humanoid" && 2 == read.include.size() );
        ASSERT_TRUE( read.include[ 0 ].role == "Spine" && 0.5f == read.include[ 0 ].weight && read.include[ 0 ].subtree && 2 == read.include[ 0 ].falloff );
        ASSERT_TRUE( read.include[ 1 ].bone == "weapon" && !read.include[ 1 ].subtree );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RigProfiles: A hand written profile with chains, limits, masks and a derived role is read" )
    try
    {
        ASSERT_TRUE( LoadJsonCodecForTests() );
        const char* const text =
            "{ \"format\": \"rigprofile\", \"version\": 1, \"id\": \"lamia\", \"displayName\": \"Lamia\","
            "  \"space\": { \"up\": \"+Y\", \"forward\": \"+Z\", \"left\": \"+X\", \"units\": \"m\" },"
            "  \"referencePose\": \"T\", \"heightRole\": \"Hips\", \"rootRole\": \"Hips\","
            "  \"roles\": ["
            "    { \"id\": \"LeftArm\", \"parent\": \"Hips\", \"required\": true, \"side\": \"left\", \"mirror\": \"RightArm\", \"direction\": [ 1, 0, 0 ], \"limit\": { \"swing\": [ 100, 90 ], \"twist\": [ -90, 90 ] } },"
            "    { \"id\": \"RightArm\", \"parent\": \"Hips\", \"required\": true, \"side\": \"right\", \"mirror\": \"LeftArm\", \"direction\": [ -1, 0, 0 ] },"
            "    { \"id\": \"Hips\", \"parent\": \"\", \"required\": true, \"side\": \"center\", \"translation\": \"scaled\" },"
            "    { \"id\": \"ArmTwist\", \"parent\": \"LeftArm\", \"kind\": \"derived\", \"derive\": { \"from\": \"LeftArm\", \"twistFraction\": 0.5 } }"
            "  ],"
            "  \"chains\": [ { \"id\": \"Coil\", \"parent\": \"Hips\", \"chain\": { \"min\": 2, \"max\": 64, \"curve\": [ [ 0, -1, 0 ], [ 0, 0, -1 ] ] }, \"direction\": [ 0, 0, -1 ] } ],"
            "  \"masks\": { \"arms\": { \"include\": [ { \"role\": \"LeftArm\", \"subtree\": true }, { \"role\": \"RightArm\", \"weight\": 0.25 } ] } },"
            "  \"aliases\": [ \"lamia.own\" ] }";
        CRigProfile profile;
        ASSERT_TRUE( ReadFromText( text, profile ) );
        ASSERT_TRUE( 5 == profile.GetRoleCount() && 0 == profile.FindRole( "Hips" ) && 3 == profile.GetRequiredRoleCount() );
        const CRigRole& coil = profile.GetRole( static_cast< UInt32 >( profile.FindRole( "Coil" ) ) );
        ASSERT_TRUE( ROLEKIND_CHAIN == coil.kind && 2 == coil.chainMinimum && 64 == coil.chainMaximum && 2 == coil.chainCurve.size() );
        ASSERT_TRUE( Near( coil.GetChainDirection( 0.0f ), MATH::TFloat32Vector3D( 0.0f, -1.0f, 0.0f ) ) );
        ASSERT_TRUE( Near( coil.GetChainDirection( 1.0f ), MATH::TFloat32Vector3D( 0.0f, 0.0f, -1.0f ) ) );
        ASSERT_TRUE( Near( coil.GetChainDirection( 0.5f ), MATH::TFloat32Vector3D( 0.0f, -0.70710678f, -0.70710678f ) ) );
        const CRigRole& arm = profile.GetRole( static_cast< UInt32 >( profile.FindRole( "LeftArm" ) ) );
        ASSERT_TRUE( arm.limit.enabled && Near( arm.limit.swingFirst, 1.7453293f ) );
        const CBoneMaskDefinition* arms = profile.FindMask( "arms" );
        ASSERT_TRUE( GUCEF_NULL != arms && 2 == arms->include.size() && 0.25f == arms->include[ 1 ].weight && arms->profileId == "lamia" );
        ASSERT_TRUE( 1 == profile.aliasTableIds.size() );

        const char* const aliasText =
            "{ \"format\": \"rigaliases\", \"version\": 1, \"id\": \"lamia.own\", \"profile\": \"lamia\", \"prefixes\": [ \"\" ],"
            "  \"aliases\": { \"Hips\": [ \"pelvis\" ], \"LeftArm\": [ \"upperarm_l\", \"arm.L\" ] },"
            "  \"ignore\": [ \"ik_*\" ], \"derived\": { \"ArmTwist\": [ \"upperarm_twist_01_l\" ] } }";
        CRigAliasTable table;
        ASSERT_TRUE( ReadFromText( aliasText, table ) );
        ASSERT_TRUE( table.prefixes.empty() && 2 == table.aliases[ "LeftArm" ].size() && 1 == table.ignore.size() && 1 == table.derived.size() );
        ASSERT_TRUE( table.ValidateAgainst( profile ) );

        CRigProfile unchanged = SmallProfile();
        ASSERT_TRUE( unchanged.Finalize() );
        ASSERT_FALSE( ReadFromText( "{ \"format\": \"rigprofile\", \"version\": 2, \"id\": \"x\" }", unchanged ) );
        ASSERT_FALSE( ReadFromText( "{ \"format\": \"rigmap\", \"version\": 1, \"id\": \"x\" }", unchanged ) );
        ASSERT_FALSE( ReadFromText( "{ \"format\": \"rigprofile\", \"version\": 1, \"id\": \"x\", \"roles\": [ { \"id\": \"a\", \"parent\": \"b\" } ] }", unchanged ) );
        ASSERT_FALSE( ReadFromText( "{ \"format\": \"rigprofile\", \"version\": 1, \"id\": \"x\", \"roles\": [ { \"id\": \"a\", \"side\": \"top\" } ] }", unchanged ) );
        ASSERT_FALSE( ReadFromText( "{ \"format\": \"rigprofile\", \"version\": 1, \"id\": \"x\", \"roles\": [ { \"id\": \"a\", \"direction\": [ 1, 0 ] } ] }", unchanged ) );
        ASSERT_FALSE( ReadFromText( "{ \"format\": \"rigprofile\", \"version\": 1, \"id\": \"x\", \"space\": { \"up\": \"+Z\", \"forward\": \"+Y\", \"left\": \"+X\" } }", unchanged ) );
        ASSERT_TRUE( unchanged.id == "small" && 3 == unchanged.GetRoleCount() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RigProfiles: Files of a VFS folder add definitions and replace the compiled-in ones of the same id" )
    try
    {
        ASSERT_TRUE( LoadJsonCodecForTests() );
        CORE::CString directory = CORE::RelativePath( "$CURWORKDIR$" );
        CORE::AppendToPath( directory, "gucefANIMATION_TestApp_Rigs" );
        CORE::CreateDirs( directory );
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        ASSERT_TRUE( vfs.AddRoot( directory, RigMountName, true, false, RigMountName ) );

        CRigProfileRegistry registry;
        ASSERT_TRUE( registry.SaveToVfsPath( "rigtest/saved" ) );
        CRigProfileRegistry reloaded( false );
        UInt32 loaded = 0;
        ASSERT_TRUE( reloaded.LoadFromVfsPath( "rigtest/saved", GUCEF_NULL, &loaded ) );
        ASSERT_TRUE( 16 == loaded );
        // the order of registration is that of the files
        CRigProfileRegistry::TStringVector ids;
        reloaded.ObtainProfileIds( ids );
        ASSERT_TRUE( 5 == ids.size() );
        TRigProfilePtr before;
        TRigProfilePtr after;
        for ( size_t i=0; i<ids.size(); ++i )
        {
            ASSERT_TRUE( registry.TryGetProfile( ids[ i ], before ) && reloaded.TryGetProfile( ids[ i ], after ) && SameProfiles( *before, *after ) );
        }

        TRigProfilePtr original;
        ASSERT_TRUE( registry.TryGetProfile( "humanoid", original ) );
        ASSERT_TRUE( StoreText( "rigtest/own/humanoid.rigprofile.json",
                                "{ \"format\": \"rigprofile\", \"version\": 1, \"id\": \"humanoid\", \"displayName\": \"Own\", \"roles\": [ { \"id\": \"Hips\" } ] }" ) );
        ASSERT_TRUE( StoreText( "rigtest/own/sub/drone.rigprofile.json",
                                "{ \"format\": \"rigprofile\", \"version\": 1, \"id\": \"drone\", \"roles\": [ { \"id\": \"Core\" } ] }" ) );
        ASSERT_TRUE( StoreText( "rigtest/own/drone.own.rigaliases.json",
                                "{ \"format\": \"rigaliases\", \"version\": 1, \"id\": \"drone.own\", \"profile\": \"drone\", \"aliases\": { \"Core\": [ \"kern\" ] } }" ) );
        ASSERT_TRUE( StoreText( "rigtest/own/broken.rigprofile.json", "{ \"format\": \"rigprofile\", " ) );
        ASSERT_TRUE( StoreText( "rigtest/own/readme.txt", "not a definition" ) );
        CRigProfileRegistry::TStringVector problems;
        ASSERT_FALSE( registry.LoadFromVfsPath( "rigtest/own", &problems, &loaded ) );
        ASSERT_TRUE( 3 == loaded && 1 == problems.size() && problems[ 0 ].HasSubstr( "broken", true ) >= 0 );
        TRigProfilePtr replaced;
        ASSERT_TRUE( registry.TryGetProfile( "humanoid", replaced ) );
        ASSERT_TRUE( replaced->displayName == "Own" && 1 == replaced->GetRoleCount() );
        ASSERT_TRUE( 63 == original->GetRoleCount() );     // a definition handed out stays as it was
        TRigAliasTablePtr droneAliases;
        ASSERT_TRUE( registry.TryGetProfile( "drone", replaced ) && registry.TryGetAliasTable( "drone.own", droneAliases ) );
        registry.ObtainProfileIds( ids );
        ASSERT_TRUE( 6 == ids.size() && ids[ 0 ] == "humanoid" && ids[ 5 ] == "drone" );
        ASSERT_TRUE( registry.UnregisterProfile( "drone" ) && !registry.UnregisterProfile( "drone" ) );
        ASSERT_TRUE( registry.UnregisterAliasTable( "drone.own" ) );
        ASSERT_FALSE( registry.LoadFromVfsPath( "rigtest/nowhere" ) );

        ASSERT_TRUE( vfs.UnmountArchiveByName( RigMountName ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RigProfiles: The data files of the module hold the compiled-in definitions" )
    try
    {
        ASSERT_TRUE( LoadJsonCodecForTests() );
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        ASSERT_TRUE( vfs.MountModuleData( "gucefANIMATION" ) );
        CRigProfileRegistry files( false );
        UInt32 loaded = 0;
        ASSERT_TRUE( files.LoadFromVfsPath( "gucefANIMATION/rigprofiles", GUCEF_NULL, &loaded ) );
        ASSERT_TRUE( 16 == loaded );
        const CRigProfileRegistry builtIn;
        // loading the files over the compiled-in definitions keeps the order of the profiles
        CRigProfileRegistry over;
        ASSERT_TRUE( over.LoadFromVfsPath( "gucefANIMATION/rigprofiles" ) );
        ASSERT_TRUE( SameRegistries( builtIn, over ) );
        CRigProfileRegistry::TStringVector ids;
        files.ObtainProfileIds( ids );
        ASSERT_TRUE( 5 == ids.size() );
        TRigProfilePtr a;
        TRigProfilePtr b;
        for ( size_t i=0; i<ids.size(); ++i )
            ASSERT_TRUE( builtIn.TryGetProfile( ids[ i ], a ) && files.TryGetProfile( ids[ i ], b ) && SameProfiles( *a, *b ) );
        CRigProfileRegistry::TStringVector builtInTables;
        CRigProfileRegistry::TStringVector fileTables;
        builtIn.ObtainAliasTableIds( builtInTables );
        files.ObtainAliasTableIds( fileTables );
        ASSERT_TRUE( builtInTables == fileTables );
        ASSERT_TRUE( SameSynonyms( *builtIn.GetSynonymTable(), *files.GetSynonymTable() ) );
        ASSERT_TRUE( vfs.UnmountArchiveByName( "gucefANIMATION" ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RigMapping: The JSON form round trips and the codec registry selects it" )
    try
    {
        ASSERT_TRUE( LoadJsonCodecForTests() );
        const char* const text =
            "{ \"format\": \"rigmap\", \"version\": 1, \"skeleton\": \"packs/heroes/knight.gucskel.json\", \"skeletonHash\": \"9f3a00000000beef\","
            "  \"bindings\": ["
            "    { \"profile\": \"humanoid\", \"roles\": { \"Hips\": \"pelvis\", \"Spine\": \"spine_01\", \"LeftUpperArm\": \"upper_arm.L\" }, \"partial\": false },"
            "    { \"profile\": \"serpent\", \"chains\": { \"Body\": [ \"Bone_040\", \"Bone_041\", \"Bone_042\" ] }, \"attach\": \"Hips\" }"
            "  ],"
            "  \"referenceCorrections\": { \"upper_arm.L\": [ 0.0, 0.0, -0.3826834, 0.9238795 ] },"
            "  \"options\": { \"unmappedBones\": \"bind\", \"rootMotionBone\": \"root\", \"footIkFixup\": true } }";
        CRigMapping mapping;
        ASSERT_TRUE( ReadFromText( text, mapping ) );
        ASSERT_TRUE( mapping.skeletonPath == "packs/heroes/knight.gucskel.json" );
        ASSERT_TRUE( mapping.skeletonHash == ( ( static_cast< UInt64 >( 0x9f3a0000U ) << 32 ) | 0x0000beefU ) );
        ASSERT_TRUE( 2 == mapping.bindings.size() && 3 == mapping.bindings[ 0 ].roles.size() && 3 == mapping.bindings[ 1 ].chains[ "Body" ].size() );
        ASSERT_TRUE( mapping.bindings[ 1 ].attach == "Hips" && UNMAPPEDBONEMODE_BIND == mapping.unmappedBones && mapping.footIkFixup );
        ASSERT_TRUE( 1 == mapping.referenceCorrections.size() && Near( mapping.referenceCorrections[ "upper_arm.L" ].w, 0.9238795f ) );
        CRigMapping::TStringVector bones;
        ASSERT_TRUE( mapping.GetBonesOfRole( "", "Body", bones ) && 3 == bones.size() );
        ASSERT_FALSE( mapping.GetBonesOfRole( "humanoid", "Body", bones ) );
        CORE::CString profile;
        CORE::CString role;
        Int32 chainIndex = 0;
        ASSERT_TRUE( mapping.FindRoleOfBone( "Bone_041", profile, role, chainIndex ) && profile == "serpent" && role == "Body" && 1 == chainIndex );
        ASSERT_TRUE( mapping.FindRoleOfBone( "pelvis", profile, role, chainIndex ) && role == "Hips" && -1 == chainIndex );
        ASSERT_FALSE( mapping.FindRoleOfBone( "tail", profile, role, chainIndex ) );

        const CAnimationCodecRegistry& codecs = CAnimationGlobal::Instance()->GetCodecRegistry();
        CAnimationCodecRegistry::TCodecPtr codec = codecs.CreateCodec( "rigmap-json" );
        ASSERT_TRUE( !codec.IsNULL() && codec->CanHandle( ANIMATIONDEFINITIONKIND_RIGMAPPING ) && !codec->CanHandle( ANIMATIONDEFINITIONKIND_CLIP ) );
        CORE::CDynamicBuffer data;
        {
            CORE::CDynamicBufferAccess access( &data, false );
            ASSERT_TRUE( codec->WriteRigMapping( mapping, access ) );
        }
        CORE::CString type;
        const UInt32 probe = data.GetDataSize() < CAnimationCodecRegistry::HeaderProbeSize ? data.GetDataSize() : CAnimationCodecRegistry::HeaderProbeSize;
        ASSERT_TRUE( codecs.TryGetTypeByHeader( data.GetConstBufferPtr(), probe, ANIMATIONDEFINITIONKIND_RIGMAPPING, type ) && type == "rigmap-json" );
        ASSERT_TRUE( codecs.TryGetTypeByPath( "a/knight.rigmap.json", ANIMATIONDEFINITIONKIND_RIGMAPPING, type ) && type == "rigmap-json" );
        ASSERT_TRUE( codecs.TryGetTypeByPath( "a/humanoid.RigProfile.json", ANIMATIONDEFINITIONKIND_RIGPROFILE, type ) && type == "rigprofile-json" );
        CRigMapping read;
        {
            CORE::CDynamicBufferAccess access( data );
            ASSERT_TRUE( codec->ReadRigMapping( access, read ) );
        }
        ASSERT_TRUE( read.skeletonPath == mapping.skeletonPath && read.skeletonHash == mapping.skeletonHash );
        ASSERT_TRUE( 2 == read.bindings.size() && read.bindings[ 0 ].roles == mapping.bindings[ 0 ].roles && read.bindings[ 1 ].chains == mapping.bindings[ 1 ].chains );
        ASSERT_TRUE( read.bindings[ 1 ].attach == "Hips" && read.rootMotionBone == "root" && read.footIkFixup && UNMAPPEDBONEMODE_BIND == read.unmappedBones );
        ASSERT_TRUE( 1 == read.referenceCorrections.size() && Near( read.referenceCorrections[ "upper_arm.L" ].z, -0.3826834f ) );

        ASSERT_FALSE( ReadFromText( "{ \"format\": \"rigmap\", \"version\": 1 }", read ) );
        ASSERT_FALSE( ReadFromText( "{ \"format\": \"rigmap\", \"version\": 1, \"skeletonHash\": \"xyz\", \"bindings\": [] }", read ) );
        ASSERT_FALSE( ReadFromText( "{ \"format\": \"rigmap\", \"version\": 1, \"bindings\": [ { \"profile\": \"humanoid\", \"roles\": { \"Hips\": \"a\", \"Spine\": \"a\" } } ] }", read ) );
        ASSERT_FALSE( ReadFromText( "{ \"format\": \"rigmap\", \"version\": 1, \"bindings\": [], \"referenceCorrections\": { \"a\": [ 1, 1, 0, 0 ] } }", read ) );
        ASSERT_FALSE( ReadFromText( "{ \"format\": \"rigmap\", \"version\": 1, \"bindings\": [], \"options\": { \"unmappedBones\": \"drop\" } }", read ) );
        ASSERT_TRUE( 2 == read.bindings.size() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RigMapping: Validation against profiles and skeleton" )
    try
    {
        const CRigProfileRegistry registry;
        CTestRig rig;
        rig.Add( "base" );
        CORE::CString::StringVector coil;
        AddTestChain( rig, "coil_", 4, "base", coil );
        rig.Add( "skull", "base" );
        CSkeletonDefinition skeleton;
        ASSERT_TRUE( rig.Build( skeleton ) );

        CRigMapping good;
        good.SetSkeleton( skeleton );
        CRigMapping::SBinding& binding = good.GetOrAddBinding( "serpent" );
        binding.roles[ "Head" ] = "skull";
        binding.chains[ "Body" ] = coil;
        ASSERT_TRUE( good.ValidateAgainst( registry, skeleton ) );
        ASSERT_TRUE( &good.GetOrAddBinding( "serpent" ) == good.FindBinding( "serpent" ) );

        CRigMapping bad = good;
        bad.bindings[ 0 ].chains.clear();
        ASSERT_FALSE( bad.ValidateAgainst( registry, skeleton ) );      // the required body is missing
        bad.bindings[ 0 ].partial = true;
        ASSERT_TRUE( bad.ValidateAgainst( registry, skeleton ) );
        bad = good;
        bad.bindings[ 0 ].chains[ "Body" ].resize( 1 );
        ASSERT_FALSE( bad.ValidateAgainst( registry, skeleton ) );      // shorter than the chain allows
        bad = good;
        bad.bindings[ 0 ].chains[ "Body" ][ 0 ] = coil[ 1 ];
        bad.bindings[ 0 ].chains[ "Body" ][ 1 ] = coil[ 0 ];
        ASSERT_FALSE( bad.ValidateAgainst( registry, skeleton ) );      // upwards
        bad = good;
        bad.bindings[ 0 ].roles[ "Head" ] = "nothing";
        ASSERT_FALSE( bad.ValidateAgainst( registry, skeleton ) );
        bad = good;
        bad.bindings[ 0 ].roles[ "Elbow" ] = "base";
        ASSERT_FALSE( bad.ValidateAgainst( registry, skeleton ) );
        bad = good;
        bad.bindings[ 0 ].profileId = "centaur";
        ASSERT_FALSE( bad.ValidateAgainst( registry, skeleton ) );
        bad = good;
        bad.bindings[ 0 ].attach = "Hips";
        ASSERT_FALSE( bad.ValidateAgainst( registry, skeleton ) );
        bad = good;
        bad.rootMotionBone = "nothing";
        CRigMapping::TStringVector problems;
        ASSERT_FALSE( bad.ValidateAgainst( registry, skeleton, &problems ) );
        ASSERT_TRUE( 1 == problems.size() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "BoneMaskBuilder: Masks are built from bone names and, through a mapping, from roles" )
    try
    {
        const CRigProfileRegistry registry;
        CTestRig rig;
        TTestRoleMap expected;
        AddTestHumanoid( rig, TESTNAMING_UNITY, expected );
        CORE::CString::StringVector tail;
        AddTestChain( rig, "tail_", 8, "Hips", tail );
        CSkeletonDefinition skeleton;
        ASSERT_TRUE( rig.Build( skeleton ) );
        CRigMapping mapping;
        mapping.SetSkeleton( skeleton );
        CRigMapping::SBinding& body = mapping.GetOrAddBinding( "humanoid" );
        TTestRoleMap::const_iterator i = expected.begin();
        while ( i != expected.end() )
        {
            body.roles[ (*i).first ] = (*i).second;
            ++i;
        }
        mapping.GetOrAddBinding( "serpent" ).chains[ "Body" ] = tail;

        const CBoneMaskBuilder builder;
        CBoneMask mask;
        CBoneMaskBuilder::SReport report;
        CBoneMaskDefinition byName;
        byName.AddBone( "Spine", 1.0f, true );
        byName.AddBone( "Head", 0.25f );
        byName.AddBone( "nothing" );
        ASSERT_TRUE( builder.Build( byName, skeleton, mask, GUCEF_NULL, GUCEF_NULL, &report ) );
        ASSERT_TRUE( skeleton.GetBoneCount() == mask.GetBoneCount() );
        ASSERT_TRUE( 2 == report.resolvedEntries && 1 == report.unresolved.size() && report.unresolved[ 0 ] == "nothing" );
        ASSERT_TRUE( 1.0f == WeightOf( mask, skeleton, "Chest" ) && 1.0f == WeightOf( mask, skeleton, "LeftHand" ) );
        ASSERT_TRUE( 0.25f == WeightOf( mask, skeleton, "Head" ) && 0.0f == WeightOf( mask, skeleton, "Hips" ) );

        // profile masks through the mapping
        ASSERT_TRUE( builder.BuildProfileMask( "upper-body", skeleton, mapping, registry, mask ) );
        ASSERT_TRUE( 1.0f == WeightOf( mask, skeleton, "RightHand" ) && 0.0f == WeightOf( mask, skeleton, "LeftFoot" ) && 0.0f == WeightOf( mask, skeleton, "Hips" ) );
        ASSERT_TRUE( builder.BuildProfileMask( "lower-body", skeleton, mapping, registry, mask ) );
        ASSERT_TRUE( 1.0f == WeightOf( mask, skeleton, "Hips" ) && 1.0f == WeightOf( mask, skeleton, "RightToes" ) && 0.0f == WeightOf( mask, skeleton, "Spine" ) );
        ASSERT_TRUE( builder.BuildProfileMask( "body", skeleton, mapping, registry, mask ) );
        ASSERT_TRUE( 1.0f == WeightOf( mask, skeleton, "tail_01" ) && 1.0f == WeightOf( mask, skeleton, "tail_08" ) && 0.0f == WeightOf( mask, skeleton, "Spine" ) );
        ASSERT_FALSE( builder.BuildProfileMask( "wings", skeleton, mapping, registry, mask ) );

        // an optional role that has no bone hands a subtree entry to the roles below it
        mapping.bindings[ 0 ].roles.erase( "LeftShoulder" );
        ASSERT_TRUE( builder.BuildProfileMask( "left-arm", skeleton, mapping, registry, mask ) );
        ASSERT_TRUE( 1.0f == WeightOf( mask, skeleton, "LeftUpperArm" ) && 1.0f == WeightOf( mask, skeleton, "LeftHand" ) );
        ASSERT_TRUE( 0.0f == WeightOf( mask, skeleton, "LeftShoulder" ) && 0.0f == WeightOf( mask, skeleton, "RightHand" ) );

        // falloff along a chain taken bone by bone and down a subtree
        CBoneMaskDefinition fading;
        fading.AddRole( "Body", 1.0f, false, 3 );
        ASSERT_TRUE( builder.Build( fading, skeleton, mask, &mapping, &registry ) );
        ASSERT_TRUE( Near( 0.25f, WeightOf( mask, skeleton, "tail_01" ) ) && Near( 0.75f, WeightOf( mask, skeleton, "tail_03" ) ) );
        ASSERT_TRUE( Near( 1.0f, WeightOf( mask, skeleton, "tail_08" ) ) );
        CBoneMaskDefinition down;
        down.AddRole( "Spine", 0.5f, true, 1 );
        down.profileId = "humanoid";
        ASSERT_TRUE( builder.Build( down, skeleton, mask, &mapping, &registry ) );
        ASSERT_TRUE( Near( 0.25f, WeightOf( mask, skeleton, "Spine" ) ) && Near( 0.5f, WeightOf( mask, skeleton, "Chest" ) ) );
        down.profileId = "serpent";
        ASSERT_FALSE( builder.Build( down, skeleton, mask, &mapping, &registry ) );

        CBoneMaskDefinition withoutMapping;
        withoutMapping.AddRole( "Spine" );
        ASSERT_FALSE( builder.Build( withoutMapping, skeleton, mask ) );
        CBoneMaskDefinition invalid;
        invalid.AddBone( "Spine", 2.0f );
        ASSERT_FALSE( builder.Build( invalid, skeleton, mask ) );
        CBoneMaskDefinition nothing;
        ASSERT_TRUE( builder.Build( nothing, skeleton, mask ) );
        ASSERT_TRUE( 0.0f == WeightOf( mask, skeleton, "Spine" ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
