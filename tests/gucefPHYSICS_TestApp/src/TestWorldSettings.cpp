/*
 *  gucefPHYSICS_TestApp: GUCEF test application for the Physics module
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

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_CDSTORECODECREGISTRY_H
#include "CDStoreCodecRegistry.h"
#define GUCEF_CORE_CDSTORECODECREGISTRY_H
#endif /* GUCEF_CORE_CDSTORECODECREGISTRY_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#ifndef GUCEF_CORE_CPLUGINCONTROL_H
#include "CPluginControl.h"
#define GUCEF_CORE_CPLUGINCONTROL_H
#endif /* GUCEF_CORE_CPLUGINCONTROL_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_PHYSICS_H
#include "gucefPHYSICS.h"
#define GUCEF_PHYSICS_H
#endif /* GUCEF_PHYSICS_H ? */

#include "TestWorldSettings.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CJsonCodecHelper
{
    public:

    typedef CORE::CDStoreCodecRegistry::TDStoreCodecPtr TCodecPtr;

    static bool GetJsonCodec( TCodecPtr& codec )
    {GUCEF_TRACE;

        return CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry().TryLookup( "json", codec, false ) && !codec.IsNULL();
    }

    static bool EnsureAvailable( void )
    {GUCEF_TRACE;

        TCodecPtr codec;
        if ( GetJsonCodec( codec ) )
            return true;
        CORE::CPluginControl& pluginControl = CORE::CCoreGlobal::Instance()->GetPluginControl();
        if ( !pluginControl.AddPluginFromDir( "$MODULEDIR$/dstorepluginJSONPARSER", "test", true ) )
            pluginControl.AddPluginFromDir( "$MODULEDIR$/dstorepluginJSONPARSER_d", "test", true );
        return GetJsonCodec( codec );
    }

    static bool WriteJson( const CORE::CDataNode& tree, CORE::CString& text )
    {GUCEF_TRACE;

        TCodecPtr codec;
        if ( !GetJsonCodec( codec ) )
            return false;
        CORE::CDynamicBuffer buffer;
        {
            CORE::CDynamicBufferAccess access( &buffer, false );
            if ( !codec->StoreDataTree( &tree, &access ) )
                return false;
        }
        UInt32 size = buffer.GetDataSize();
        const char* data = static_cast< const char* >( buffer.GetConstBufferPtr() );
        while ( size > 0 && '\0' == data[ size - 1 ] )
            --size;
        text = CORE::CString( data, size );
        return true;
    }

    static bool ParseJson( const CORE::CString& text, CORE::CDataNode& tree )
    {GUCEF_TRACE;

        TCodecPtr codec;
        if ( !GetJsonCodec( codec ) )
            return false;
        tree.Clear();
        CORE::CDynamicBuffer buffer;
        buffer.CopyFrom( text.ByteSize() - 1, text.C_String() );
        CORE::CDynamicBufferAccess access( buffer );
        return codec->BuildDataTree( &tree, &access );
    }

    static const CORE::CDataNode* FindNodeWithMember( const CORE::CDataNode& node, const char* name )
    {GUCEF_TRACE;

        if ( GUCEF_NULL != node.GetAttribute( name ) || GUCEF_NULL != node.FindChild( name ) )
            return &node;
        CORE::CDataNode::const_iterator i = node.ConstBegin();
        while ( i != node.ConstEnd() )
        {
            const CORE::CDataNode* found = FindNodeWithMember( **i, name );
            if ( GUCEF_NULL != found )
                return found;
            ++i;
        }
        return GUCEF_NULL;
    }

    template < typename T >
    static void PopulateCustomSettings( PHYSICS::CTPhysicsWorldSettings< T >& settings )
    {
        typedef PHYSICS::CTPhysicsKindTraits< T > TTraits;
        settings.SetGravity( MATH::CTVector3D< T >( TTraits::FromFloat64( 1.25 ), TTraits::FromFloat64( -12.5 ), TTraits::FromFloat64( -0.5 ) ) );
        settings.SetSubStepCount( 8 );
        settings.SetRelaxIterations( 3 );
        settings.SetContactHertz( TTraits::FromFloat64( 45.0 ) );
        settings.SetContactDampingRatio( TTraits::FromFloat64( 12.0 ) );
        settings.SetJointHertz( TTraits::FromFloat64( 90.0 ) );
        settings.SetJointDampingRatio( TTraits::FromFloat64( 4.0 ) );
        settings.SetMaxContactPushVelocity( TTraits::FromFloat64( 5.5 ) );
        settings.SetLinearSlop( TTraits::FromFloat64( 0.0025 ) );
        settings.SetSpeculativeDistance( TTraits::FromFloat64( 0.015 ) );
        settings.SetRestitutionThreshold( TTraits::FromFloat64( 1.5 ) );
        settings.SetHitEventThreshold( TTraits::FromFloat64( 2.25 ) );
        settings.SetSleepLinearThreshold( TTraits::FromFloat64( 0.03 ) );
        settings.SetSleepAngularThreshold( TTraits::FromFloat64( 0.04 ) );
        settings.SetTimeToSleep( TTraits::FromFloat64( 0.75 ) );
        settings.SetMaxLinearSpeed( TTraits::FromFloat64( 250.0 ) );
        settings.SetEnableSleep( false );
        settings.SetEnableContinuous( false );
        settings.SetEnableWarmStarting( false );
        settings.SetBodyCapacity( 2048 );
        settings.SetColliderCapacity( 3072 );
        settings.SetContactCapacity( 8192 );
        settings.SetJointCapacity( 512 );
        settings.SetFixedCapacity( true );
        settings.SetDimension( PHYSICS::PHYSICSDIMENSION_2D );
        settings.SetMinimumParallelBatchContacts( 32 );
        settings.SetMinimumParallelBatchBodies( 64 );
        settings.GetLayerMatrix().SetCollides( 1, 62, false );
        settings.GetLayerMatrix().SetLayerName( 1, "Dynamic" );
        settings.GetLayerMatrix().SetLayerName( 62, "Sensor" );
    }
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformWorldSettingsTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "WorldSettings: Defaults, clamping and effective contact hertz" )
    try
    {
        PHYSICS::CPhysicsWorldSettings s32;
        ASSERT_TRUE( 4 == s32.GetSubStepCount() );
        ASSERT_TRUE( 1 == s32.GetRelaxIterations() );
        ASSERT_TRUE( s32.GetEnableSleep() );
        ASSERT_TRUE( s32.GetEnableContinuous() );
        ASSERT_TRUE( s32.GetEnableWarmStarting() );
        ASSERT_TRUE( 1024 == s32.GetBodyCapacity() );
        ASSERT_TRUE( 1024 == s32.GetColliderCapacity() );
        ASSERT_TRUE( 4096 == s32.GetContactCapacity() );
        ASSERT_TRUE( 256 == s32.GetJointCapacity() );
        ASSERT_FALSE( s32.GetFixedCapacity() );
        ASSERT_TRUE( s32.GetDimension() == PHYSICS::PHYSICSDIMENSION_3D );

        /* At 60 Hz with 4 sub-steps (240 Hz sub-step rate), quarter rate is 60 Hz so 30 Hz is preserved */
        const Float32 dt60 = 1.0f / 60.0f;
        ASSERT_TRUE( s32.GetEffectiveContactHertz( dt60 ) == 30.0f );

        /* At 10 Hz with 4 sub-steps (40 Hz sub-step rate), quarter rate is 10 Hz so 30 Hz clamps to 10 Hz */
        ASSERT_TRUE( s32.GetEffectiveContactHertz( 0.1f ) == 10.0f );

        /* Clamping invalid values */
        s32.SetSubStepCount( 0 );
        s32.SetLinearSlop( -1.0f );
        s32.SetMinimumParallelBatchContacts( 0 );
        s32.SetMinimumParallelBatchBodies( 0 );
        s32.Clamp();
        ASSERT_TRUE( 1 == s32.GetSubStepCount() );
        ASSERT_TRUE( 0.0f == s32.GetLinearSlop() );
        ASSERT_TRUE( 1 == s32.GetMinimumParallelBatchContacts() );
        ASSERT_TRUE( 1 == s32.GetMinimumParallelBatchBodies() );

        /* Fixed-point worlds are always deterministic even if caller sets determinism false */
        PHYSICS::CPhysicsWorldSettingsFixed sFixed;
        sFixed.SetDeterminism( false );
        ASSERT_TRUE( sFixed.IsDeterministicEffective() );
        sFixed.Clamp();
        ASSERT_TRUE( sFixed.GetDeterminism() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "WorldSettings: DataNode exact round-trip for Float32, Float64 and TFixed32_32" )
    try
    {
        /* Float32 */
        {
            PHYSICS::CPhysicsWorldSettings src;
            CJsonCodecHelper::PopulateCustomSettings( src );
            CORE::CDataNode configRoot( "root" );
            ASSERT_TRUE( src.SaveConfig( configRoot ) );

            PHYSICS::CPhysicsWorldSettings dst;
            ASSERT_TRUE( dst.LoadConfig( configRoot ) );
            ASSERT_TRUE( dst == src );
        }

        /* Float64 */
        {
            PHYSICS::CPhysicsWorldSettings64 src;
            CJsonCodecHelper::PopulateCustomSettings( src );
            src.SetLinearSlop( 0.0051234567890123 );
            CORE::CDataNode configRoot( "root" );
            ASSERT_TRUE( src.SaveConfig( configRoot ) );

            PHYSICS::CPhysicsWorldSettings64 dst;
            ASSERT_TRUE( dst.LoadConfig( configRoot ) );
            ASSERT_TRUE( dst == src );
        }

        /* TFixed32_32: exact decimal string representation and bit-identical raw round-trip */
        {
            PHYSICS::CPhysicsWorldSettingsFixed src;
            CJsonCodecHelper::PopulateCustomSettings( src );
            const MATH::TFixed32_32 exactSlop = MATH::TFixed32_32::FromRaw( 21474837LL );
            const MATH::TFixed32_32 exactSpeed = MATH::TFixed32_32::FromRaw( ( 123LL << 32 ) + 987654321LL );
            src.SetLinearSlop( exactSlop );
            src.SetMaxLinearSpeed( exactSpeed );

            CORE::CDataNode configRoot( "root" );
            ASSERT_TRUE( src.SaveConfig( configRoot ) );

            const CORE::CDataNode* section = configRoot.FindChild( PHYSICS::CPhysicsWorldSettingsFixed::SectionName );
            ASSERT_TRUE( GUCEF_NULL != section );
            const CORE::CDataNode::TKeyValuePair* slopAttr = section->GetAttribute( "linearSlop" );
            ASSERT_TRUE( GUCEF_NULL != slopAttr );
            ASSERT_TRUE( slopAttr->second.GetTypeId() == GUCEF_DATATYPE_STRING || slopAttr->second.GetTypeId() == GUCEF_DATATYPE_ASCII_STRING || slopAttr->second.GetTypeId() == GUCEF_DATATYPE_UTF8_STRING );
            ASSERT_TRUE( slopAttr->second.AsString() == exactSlop.ToString() );

            PHYSICS::CPhysicsWorldSettingsFixed dst;
            ASSERT_TRUE( dst.LoadConfig( configRoot ) );
            ASSERT_TRUE( dst == src );
            ASSERT_TRUE( dst.GetLinearSlop().GetRaw() == exactSlop.GetRaw() );
            ASSERT_TRUE( dst.GetMaxLinearSpeed().GetRaw() == exactSpeed.GetRaw() );
        }

        /* Failed deserialize leaves target unchanged */
        {
            PHYSICS::CPhysicsWorldSettings target;
            CJsonCodecHelper::PopulateCustomSettings( target );
            const PHYSICS::CPhysicsWorldSettings snapshot( target );

            CORE::CDataNode badNode( PHYSICS::CPhysicsWorldSettings::SectionName );
            badNode.SetAttribute( "dimension", static_cast< UInt32 >( 99 ) );
            ASSERT_FALSE( target.Deserialize( badNode ) );
            ASSERT_TRUE( target == snapshot );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "WorldSettings: JSON exact round-trip for Float32, Float64 and TFixed32_32" )
    try
    {
        if ( !CJsonCodecHelper::EnsureAvailable() )
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "WorldSettings: dstorepluginJSONPARSER not available, skipping JSON round-trip check" );
        }
        else
        {
            /* Float32 */
            {
                PHYSICS::CPhysicsWorldSettings src;
                CJsonCodecHelper::PopulateCustomSettings( src );
                CORE::CDataNode node;
                ASSERT_TRUE( src.Serialize( node ) );

                CORE::CString json;
                ASSERT_TRUE( CJsonCodecHelper::WriteJson( node, json ) );

                CORE::CDataNode parsed;
                ASSERT_TRUE( CJsonCodecHelper::ParseJson( json, parsed ) );
                const CORE::CDataNode* holder = CJsonCodecHelper::FindNodeWithMember( parsed, "subStepCount" );
                ASSERT_TRUE( GUCEF_NULL != holder );

                PHYSICS::CPhysicsWorldSettings dst;
                ASSERT_TRUE( dst.Deserialize( *holder ) );
                ASSERT_TRUE( dst == src );
            }

            /* Float64 */
            {
                PHYSICS::CPhysicsWorldSettings64 src;
                CJsonCodecHelper::PopulateCustomSettings( src );
                src.SetLinearSlop( 0.0051234567890123 );
                CORE::CDataNode node;
                ASSERT_TRUE( src.Serialize( node ) );

                CORE::CString json;
                ASSERT_TRUE( CJsonCodecHelper::WriteJson( node, json ) );

                CORE::CDataNode parsed;
                ASSERT_TRUE( CJsonCodecHelper::ParseJson( json, parsed ) );
                const CORE::CDataNode* holder = CJsonCodecHelper::FindNodeWithMember( parsed, "subStepCount" );
                ASSERT_TRUE( GUCEF_NULL != holder );

                PHYSICS::CPhysicsWorldSettings64 dst;
                ASSERT_TRUE( dst.Deserialize( *holder ) );
                ASSERT_TRUE( dst == src );
            }

            /* TFixed32_32 */
            {
                PHYSICS::CPhysicsWorldSettingsFixed src;
                CJsonCodecHelper::PopulateCustomSettings( src );
                const MATH::TFixed32_32 exactSlop = MATH::TFixed32_32::FromRaw( 21474837LL );
                const MATH::TFixed32_32 exactSpeed = MATH::TFixed32_32::FromRaw( ( 123LL << 32 ) + 987654321LL );
                src.SetLinearSlop( exactSlop );
                src.SetMaxLinearSpeed( exactSpeed );
                CORE::CDataNode node;
                ASSERT_TRUE( src.Serialize( node ) );

                CORE::CString json;
                ASSERT_TRUE( CJsonCodecHelper::WriteJson( node, json ) );

                CORE::CDataNode parsed;
                ASSERT_TRUE( CJsonCodecHelper::ParseJson( json, parsed ) );
                const CORE::CDataNode* holder = CJsonCodecHelper::FindNodeWithMember( parsed, "subStepCount" );
                ASSERT_TRUE( GUCEF_NULL != holder );

                PHYSICS::CPhysicsWorldSettingsFixed dst;
                ASSERT_TRUE( dst.Deserialize( *holder ) );
                ASSERT_TRUE( dst == src );
                ASSERT_TRUE( dst.GetLinearSlop().GetRaw() == exactSlop.GetRaw() );
                ASSERT_TRUE( dst.GetMaxLinearSpeed().GetRaw() == exactSpeed.GetRaw() );
            }
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
