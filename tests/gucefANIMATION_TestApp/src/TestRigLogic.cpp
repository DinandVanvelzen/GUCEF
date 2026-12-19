/*
 *  gucefLIGHTBAKE: GUCEF module providing baked lighting: UV atlas generation, path traced lightmaps, light probes and reflection probes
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
#include <string.h>

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_ANIMATION_H
#include "gucefANIMATION.h"
#define GUCEF_ANIMATION_H
#endif /* GUCEF_ANIMATION_H ? */

#include "TestRigSupport.h"

#include "TestRigLogic.h"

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
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

typedef MATH::TFloat32Vector3D TVector;
typedef MATH::TFloat32Quaternion TQuaternion;

static const Float32 Tolerance = 1.0e-5f;

/*-------------------------------------------------------------------------*/

static bool
Near( Float32 a, Float32 b, Float32 tolerance = Tolerance )
{
    return fabsf( a - b ) <= tolerance;
}

/*-------------------------------------------------------------------------*/

static void
AddRow( CRigLogicDefinition::SConditionalTable& table, UInt16 input, UInt16 output, Float32 from, Float32 to, Float32 slope, Float32 cut )
{
    table.inputs.push_back( input );
    table.outputs.push_back( output );
    table.from.push_back( from );
    table.to.push_back( to );
    table.slope.push_back( slope );
    table.cut.push_back( cut );
}

/*-------------------------------------------------------------------------*/

/**
 *  A rig of 3 joints (jaw, brow, ghost: the skeleton of the tests has no ghost), 2 GUI controls, 3 raw controls, 2 PSD
 *  values, 2 blend shapes and 2 animated maps. The inputs vector is [ r0 r1 r2 p0 p1 ]:
 *    guiToRaw: r0 = g0 on [0,1]; r1 = 2 g0 - 1 on [0.5,1]; r2 = 0.5 g1 + 0.25 on [0,1], plus g1 on [0.9,1]
 *    PSD: p0 = ( r0 * 1 ) * ( r1 * 2 ), p1 = r2 * 0.5
 *    jaw group (rows ty, rx; inputs r0, p0): [ 1 0.5 ; 10 -5 ], LODs 2 then 1 rows
 *    brow group (rows tz, sy; inputs r2, p1): [ 2 4 ; 0.1 1 ], one LOD of 2 rows
 *    blend shapes: bs_mouth = r1, bs_brow = p1; LODs 2 then 1 entries
 *    animated maps: wm_a += 2 r2 - 0.5 on [0.3,1]; wm_b += 3 p0 on [0,1]; wm_a += r0 on [0.9,1]; LODs 3 then 1 entries
 */
static CRigLogicDefinition::SContent
MakeContent( void )
{
    CRigLogicDefinition::SContent c;
    c.name = "synthetic";
    c.lodCount = 2;
    c.guiControls.push_back( "CTRL_expressions.mouthOpen" );
    c.guiControls.push_back( "CTRL_expressions.browUp" );
    c.rawControls.push_back( "raw_a" );
    c.rawControls.push_back( "raw_b" );
    c.rawControls.push_back( "raw_c" );
    c.blendShapes.push_back( "bs_mouth" );
    c.blendShapes.push_back( "bs_brow" );
    c.animatedMaps.push_back( "wm_a" );
    c.animatedMaps.push_back( "wm_b" );
    c.jointNames.push_back( "jaw" );
    c.jointNames.push_back( "brow" );
    c.jointNames.push_back( "ghost" );

    const Float32 translations[ 9 ] = { 0.0f, -1.5f, 0.25f,   0.5f, 2.0f, 3.0f,   0.0f, 0.0f, 0.0f };
    const Float32 rotations[ 9 ] = { 0.0f, 90.0f, 0.0f,   0.0f, 0.0f, 0.0f,   0.0f, 0.0f, 0.0f };
    c.neutralTranslations.assign( translations, translations + 9 );
    c.neutralRotations.assign( rotations, rotations + 9 );
    c.rotationOrder = "XYZ";

    AddRow( c.guiToRaw, 0, 0, 0.0f, 1.0f, 1.0f, 0.0f );
    AddRow( c.guiToRaw, 0, 1, 0.5f, 1.0f, 2.0f, -1.0f );
    AddRow( c.guiToRaw, 1, 2, 0.0f, 1.0f, 0.5f, 0.25f );
    AddRow( c.guiToRaw, 1, 2, 0.9f, 1.0f, 1.0f, 0.0f );

    c.psdCount = 2;
    c.psdRows.push_back( 0 ); c.psdColumns.push_back( 0 ); c.psdValues.push_back( 1.0f );
    c.psdRows.push_back( 0 ); c.psdColumns.push_back( 1 ); c.psdValues.push_back( 2.0f );
    c.psdRows.push_back( 1 ); c.psdColumns.push_back( 2 ); c.psdValues.push_back( 0.5f );

    c.jointRows = 27;
    c.jointColumns = 5;

    CRigLogicDefinition::SJointGroup jaw;
    jaw.lods.push_back( 2 ); jaw.lods.push_back( 1 );
    jaw.inputs.push_back( 0 ); jaw.inputs.push_back( 3 );
    jaw.outputs.push_back( 1 ); jaw.outputs.push_back( 3 );
    jaw.values.push_back( 1.0f ); jaw.values.push_back( 0.5f ); jaw.values.push_back( 10.0f ); jaw.values.push_back( -5.0f );
    jaw.joints.push_back( 0 );
    c.jointGroups.push_back( jaw );

    CRigLogicDefinition::SJointGroup brow;
    brow.lods.push_back( 2 );
    brow.inputs.push_back( 2 ); brow.inputs.push_back( 4 );
    brow.outputs.push_back( 11 ); brow.outputs.push_back( 16 );
    brow.values.push_back( 2.0f ); brow.values.push_back( 4.0f ); brow.values.push_back( 0.1f ); brow.values.push_back( 1.0f );
    brow.joints.push_back( 1 );
    c.jointGroups.push_back( brow );

    c.blendShapeLods.push_back( 2 ); c.blendShapeLods.push_back( 1 );
    c.blendShapeInputs.push_back( 1 ); c.blendShapeOutputs.push_back( 0 );
    c.blendShapeInputs.push_back( 4 ); c.blendShapeOutputs.push_back( 1 );

    AddRow( c.rawToAnimatedMaps, 2, 0, 0.3f, 1.0f, 2.0f, -0.5f );
    AddRow( c.rawToAnimatedMaps, 3, 1, 0.0f, 1.0f, 3.0f, 0.0f );
    AddRow( c.rawToAnimatedMaps, 0, 0, 0.9f, 1.0f, 1.0f, 0.0f );
    c.animatedMapLods.push_back( 3 ); c.animatedMapLods.push_back( 1 );
    return c;
}

/*-------------------------------------------------------------------------*/

static void
SetMouthAndBrow( CRigLogicInstance& instance, Float32 mouth, Float32 brow )
{
    instance.SetGuiControl( "CTRL_expressions.mouthOpen", mouth );
    instance.SetGuiControl( "CTRL_expressions.browUp", brow );
}

/*-------------------------------------------------------------------------*/

/** The skeleton of the modifier tests: root with jaw and brow, in a neutral pose of translations only */
static bool
MakeFaceSkeleton( CSkeletonDefinition& skeleton )
{
    CTestRig rig;
    rig.AddAt( "root", "", TVector( 0.0f, 0.0f, 0.0f ), TQuaternion() );
    rig.AddAt( "jaw", "root", TVector( 0.0f, -1.5f, 0.25f ), TQuaternion() );
    rig.AddAt( "brow", "root", TVector( 0.5f, 2.0f, 3.0f ), TQuaternion() );
    return rig.Build( skeleton, "test/face" );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformRigLogicTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "RigLogic: A synthetic definition is valid and the checks refuse broken ones" )
    try
    {
        CRigLogicDefinition definition;
        definition.SetContent( MakeContent() );
        CORE::CString problem;
        ASSERT_TRUE( definition.IsValid( problem ) );
        ASSERT_TRUE( 3 == definition.GetJointCount() );

        CRigLogicDefinition::SContent broken = MakeContent();
        broken.jointGroups[ 0 ].values.pop_back();
        definition.SetContent( broken );
        ASSERT_FALSE( definition.IsValid( problem ) );

        broken = MakeContent();
        broken.blendShapeOutputs[ 1 ] = 2;
        definition.SetContent( broken );
        ASSERT_FALSE( definition.IsValid( problem ) );

        broken = MakeContent();
        broken.psdColumns[ 0 ] = 3;
        definition.SetContent( broken );
        ASSERT_FALSE( definition.IsValid( problem ) );

        broken = MakeContent();
        broken.jointRows = 18;
        definition.SetContent( broken );
        ASSERT_FALSE( definition.IsValid( problem ) );

        broken = MakeContent();
        broken.jointGroups[ 1 ].lods[ 0 ] = 3;
        definition.SetContent( broken );
        ASSERT_FALSE( definition.IsValid( problem ) );

        CRigLogicInstance instance;
        ASSERT_FALSE( instance.Bind( definition ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RigLogic: The GUI mapping, PSD values, joint deltas, blend shape and animated map weights match the hand computation" )
    try
    {
        CRigLogicDefinition definition;
        definition.SetContent( MakeContent() );
        CRigLogicInstance instance;
        ASSERT_TRUE( instance.Bind( definition ) );
        ASSERT_TRUE( 2 == instance.GetGuiControlCount() && 3 == instance.GetRawControlCount() && 2 == instance.GetPsdCount() );

        // g0 = 0.8, g1 = 0.4: raw [ 0.8, 2*0.8-1 = 0.6, 0.5*0.4+0.25 = 0.45 ]; p0 = 0.8*1 * 0.6*2 = 0.96, p1 = 0.45*0.5 = 0.225
        SetMouthAndBrow( instance, 0.8f, 0.4f );
        instance.Evaluate( 0 );
        const Float32* inputs = instance.GetInputs();
        ASSERT_TRUE( Near( inputs[ 0 ], 0.8f ) && Near( inputs[ 1 ], 0.6f ) && Near( inputs[ 2 ], 0.45f ) );
        ASSERT_TRUE( Near( inputs[ 3 ], 0.96f ) && Near( inputs[ 4 ], 0.225f ) );

        // jaw ty = 1*0.8 + 0.5*0.96 = 1.28, rx = 10*0.8 - 5*0.96 = 3.2; brow tz = 2*0.45 + 4*0.225 = 1.8, sy = 0.1*0.45 + 1*0.225 = 0.27
        const Float32* deltas = instance.GetJointDeltas();
        for ( UInt32 o=0; o<27; ++o )
        {
            Float32 expected = 0.0f;
            expected = 1 == o ? 1.28f : expected;
            expected = 3 == o ? 3.2f : expected;
            expected = 11 == o ? 1.8f : expected;
            expected = 16 == o ? 0.27f : expected;
            ASSERT_TRUE( Near( deltas[ o ], expected ) );
        }

        // bs_mouth = r1 = 0.6, bs_brow = p1 = 0.225
        ASSERT_TRUE( Near( instance.GetBlendShapeWeights()[ 0 ], 0.6f ) && Near( instance.GetBlendShapeWeights()[ 1 ], 0.225f ) );

        // wm_a = 2*0.45 - 0.5 = 0.4 (r0 = 0.8 is outside [0.9,1]); wm_b = 3*0.96 = 2.88 limited to 1
        ASSERT_TRUE( Near( instance.GetAnimatedMapWeights()[ 0 ], 0.4f ) && Near( instance.GetAnimatedMapWeights()[ 1 ], 1.0f ) );

        // the same controls give the same bits
        const Float32 first = instance.GetJointDeltas()[ 1 ];
        instance.Evaluate( 0 );
        ASSERT_TRUE( first == instance.GetJointDeltas()[ 1 ] );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RigLogic: A LOD cuts rows, entries and table entries; a LOD past the last uses the last" )
    try
    {
        CRigLogicDefinition definition;
        definition.SetContent( MakeContent() );
        CRigLogicInstance instance;
        ASSERT_TRUE( instance.Bind( definition ) );
        SetMouthAndBrow( instance, 0.8f, 0.4f );

        // LOD 1: the jaw group keeps its first row (ty = 1.28), rx is cut; blend shape 1 is cut; wm_b is cut
        for ( UInt32 lod=1; lod<4; ++lod )
        {
            instance.Evaluate( lod );
            ASSERT_TRUE( Near( instance.GetJointDeltas()[ 1 ], 1.28f ) && 0.0f == instance.GetJointDeltas()[ 3 ] );
            ASSERT_TRUE( Near( instance.GetJointDeltas()[ 11 ], 1.8f ) && Near( instance.GetJointDeltas()[ 16 ], 0.27f ) );
            ASSERT_TRUE( Near( instance.GetBlendShapeWeights()[ 0 ], 0.6f ) && 0.0f == instance.GetBlendShapeWeights()[ 1 ] );
            ASSERT_TRUE( Near( instance.GetAnimatedMapWeights()[ 0 ], 0.4f ) && 0.0f == instance.GetAnimatedMapWeights()[ 1 ] );
        }

        // back to LOD 0: everything returns
        instance.Evaluate( 0 );
        ASSERT_TRUE( Near( instance.GetJointDeltas()[ 3 ], 3.2f ) && Near( instance.GetBlendShapeWeights()[ 1 ], 0.225f ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RigLogic: Raw controls set directly bypass the mapping, rows outside their range add nothing and raw limiting follows the definition" )
    try
    {
        CRigLogicDefinition definition;
        definition.SetContent( MakeContent() );
        CRigLogicInstance instance;
        ASSERT_TRUE( instance.Bind( definition ) );

        ASSERT_TRUE( instance.SetRawControl( "raw_a", 1.0f ) && instance.SetRawControl( "raw_b", 0.5f ) && instance.SetRawControl( "raw_c", 0.0f ) );
        ASSERT_FALSE( instance.SetRawControl( "missing", 1.0f ) || instance.SetRawControl( 3, 1.0f ) || instance.SetGuiControl( 2, 1.0f ) );
        instance.Evaluate( 0 );
        // p0 = 1*1 * 0.5*2 = 1; jaw ty = 1*1 + 0.5*1 = 1.5, rx = 10 - 5 = 5
        ASSERT_TRUE( Near( instance.GetInputs()[ 3 ], 1.0f ) && Near( instance.GetJointDeltas()[ 1 ], 1.5f ) && Near( instance.GetJointDeltas()[ 3 ], 5.0f ) );

        // g1 = 1 sums two rows into r2: 0.5 + 0.25 + 1 = 1.75, limited to 1 (or kept)
        instance.SetGuiControl( "CTRL_expressions.browUp", 1.0f );
        instance.SetGuiControl( "CTRL_expressions.mouthOpen", 0.0f );
        instance.Evaluate( 0 );
        ASSERT_TRUE( Near( instance.GetInputs()[ 2 ], 1.0f ) && Near( instance.GetInputs()[ 1 ], 0.0f ) );

        CRigLogicDefinition::SContent unlimited = MakeContent();
        unlimited.clampRawControls = false;
        CRigLogicDefinition other;
        other.SetContent( unlimited );
        CRigLogicInstance unlimitedInstance;
        ASSERT_TRUE( unlimitedInstance.Bind( other ) );
        unlimitedInstance.SetGuiControl( "CTRL_expressions.browUp", 1.0f );
        unlimitedInstance.Evaluate( 0 );
        ASSERT_TRUE( Near( unlimitedInstance.GetInputs()[ 2 ], 1.75f ) );

        instance.Reset();
        instance.Evaluate( 0 );
        ASSERT_TRUE( 0.0f == instance.GetJointDeltas()[ 1 ] && 0.0f == instance.GetInputs()[ 0 ] );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RigLogic: The .guprig form round trips and every damage is refused" )
    try
    {
        CRigLogicDefinition definition;
        definition.SetContent( MakeContent() );
        CORE::CDynamicBuffer bytes;
        CORE::CString problem;
        ASSERT_TRUE( definition.Write( bytes, problem ) );
        ASSERT_TRUE( 0 == memcmp( bytes.GetConstBufferPtr(), "GUPRIGLG", 8 ) );

        CRigLogicDefinition read;
        ASSERT_TRUE( read.Read( bytes.GetConstBufferPtr(), bytes.GetDataSize(), problem ) );
        CORE::CDynamicBuffer again;
        ASSERT_TRUE( read.Write( again, problem ) );
        ASSERT_TRUE( again.GetDataSize() == bytes.GetDataSize() && 0 == memcmp( again.GetConstBufferPtr(), bytes.GetConstBufferPtr(), bytes.GetDataSize() ) );
        ASSERT_TRUE( read.GetContent().jointNames.size() == 3 && read.GetContent().jointNames[ 1 ] == "brow" && "XYZ" == read.GetContent().rotationOrder );

        CRigLogicInstance instance;
        ASSERT_TRUE( instance.Bind( read ) );
        SetMouthAndBrow( instance, 0.8f, 0.4f );
        instance.Evaluate( 0 );
        ASSERT_TRUE( Near( instance.GetJointDeltas()[ 3 ], 3.2f ) && Near( instance.GetAnimatedMapWeights()[ 0 ], 0.4f ) );

        // every truncation and every flipped byte is refused (the chunk table and the chunks carry CRCs)
        for ( UInt32 cut=0; cut<bytes.GetDataSize(); cut+=7 )
        {
            CRigLogicDefinition target;
            ASSERT_FALSE( target.Read( bytes.GetConstBufferPtr(), cut, problem ) );
        }
        for ( UInt32 at=0; at<bytes.GetDataSize(); at+=11 )
        {
            CORE::CDynamicBuffer damaged;
            damaged.CopyFrom( bytes.GetDataSize(), bytes.GetConstBufferPtr() );
            UInt8* p = static_cast< UInt8* >( damaged.GetBufferPtr() );
            // padding bytes between the chunks are outside every CRC: only bytes that count are checked
            const UInt8 original = p[ at ];
            p[ at ] = static_cast< UInt8 >( original ^ 0x5A );
            CRigLogicDefinition target;
            CORE::CString reason;
            const bool read2 = target.Read( damaged.GetConstBufferPtr(), damaged.GetDataSize(), reason );
            if ( read2 )
            {
                // accepted only when the damage was in padding: the content equals the original
                CORE::CDynamicBuffer check;
                ASSERT_TRUE( target.Write( check, reason ) && check.GetDataSize() == bytes.GetDataSize() && 0 == memcmp( check.GetConstBufferPtr(), bytes.GetConstBufferPtr(), bytes.GetDataSize() ) );
            }
        }

        // a definition that is not valid is not written
        CRigLogicDefinition::SContent broken = MakeContent();
        broken.psdValues.pop_back();
        CRigLogicDefinition invalid;
        invalid.SetContent( broken );
        CORE::CDynamicBuffer none;
        ASSERT_FALSE( invalid.Write( none, problem ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RigLogic: The modifier adds the deltas to the pose, half of them at weight 0.5, and reports the weights" )
    try
    {
        CSkeletonDefinition skeleton;
        ASSERT_TRUE( MakeFaceSkeleton( skeleton ) );
        const UInt32 jaw = (UInt32) skeleton.FindBone( "jaw" );
        const UInt32 brow = (UInt32) skeleton.FindBone( "brow" );

        CPoseModifierRegistry registry;
        ASSERT_TRUE( registry.IsRegistered( "rigLogic" ) );
        CORE::CString problem;
        CORE::CDataNode settings;
        CPoseModifierRegistry::TProductPtr product = registry.CreateConfigured( "rigLogic", settings, problem );
        ASSERT_TRUE( !product.IsNULL() && product->GetClassTypeName() == "GUCEF::ANIMATION::CRigLogicPoseModifier" );
        CRigLogicPoseModifier& modifier = static_cast< CRigLogicPoseModifier& >( *product );

        // no definition yet
        CAnimationParameterBlock parameters;
        ASSERT_FALSE( modifier.Bind( skeleton, GUCEF_NULL, problem ) );

        CRigLogicDefinition definition;
        definition.SetContent( MakeContent() );
        ASSERT_TRUE( modifier.SetDefinition( definition, problem ) );

        struct SSink : public CIRigLogicWeightSink
        {
            Float32 shapes[ 2 ];
            Float32 maps[ 2 ];
            UInt32 calls;
            SSink( void ) : calls( 0 ) { shapes[ 0 ] = shapes[ 1 ] = maps[ 0 ] = maps[ 1 ] = -1.0f; }
            virtual void OnRigLogicWeights( const CRigLogicDefinition&, const Float32* s, UInt32 sc, const Float32* m, UInt32 mc )
            {
                ++calls;
                if ( 2 == sc && 2 == mc )
                {
                    shapes[ 0 ] = s[ 0 ]; shapes[ 1 ] = s[ 1 ];
                    maps[ 0 ] = m[ 0 ]; maps[ 1 ] = m[ 1 ];
                }
            }
        } sink;
        modifier.SetWeightSink( &sink );

        // the parameters named like the GUI controls, with an underscore for the dot
        CAnimationParameterBlock::SParameterInfo info;
        info.type = ANIMATIONPARAMETERTYPE_FLOAT;
        info.name = "CTRL_expressions_mouthOpen";
        const UInt32 mouthParameter = parameters.AddParameter( info );
        info.name = "CTRL_expressions_browUp";
        const UInt32 browParameter = parameters.AddParameter( info );
        info.name = "unrelated";
        parameters.AddParameter( info );
        ASSERT_TRUE( modifier.BindParameters( parameters, problem ) && modifier.Bind( skeleton, GUCEF_NULL, problem ) );
        parameters.SetFloat( mouthParameter, 0.8f );
        parameters.SetFloat( browParameter, 0.4f );
        modifier.Update( 0.016f, parameters );

        CPose full;
        CPose half;
        CPose none;
        skeleton.GetBindPose( full );
        skeleton.GetBindPose( half );
        skeleton.GetBindPose( none );
        CModelSpacePose model;
        modifier.Apply( full, model, 1.0f );
        modifier.Apply( half, model, 0.5f );
        modifier.Apply( none, model, 0.0f );

        const TVector jawBind = skeleton.GetBone( jaw ).bindLocal.position;
        const TVector browBind = skeleton.GetBone( brow ).bindLocal.position;
        // jaw: ty +1.28, rotation 3.2 degrees about X: ( sin 1.6, 0, 0, cos 1.6 )
        ASSERT_TRUE( Near( full.GetTranslation( jaw ).y, jawBind.y + 1.28f ) && Near( full.GetTranslation( jaw ).x, jawBind.x ) );
        ASSERT_TRUE( Near( full.GetRotation( jaw ).x, 0.02792164f, 1.0e-5f ) && Near( full.GetRotation( jaw ).w, 0.99961012f, 1.0e-5f ) &&
                     Near( full.GetRotation( jaw ).y, 0.0f ) && Near( full.GetRotation( jaw ).z, 0.0f ) );
        // brow: tz +1.8, sy + 0.27
        ASSERT_TRUE( Near( full.GetTranslation( brow ).z, browBind.z + 1.8f ) && Near( full.GetScale( brow ).y, 1.27f ) && Near( full.GetScale( brow ).x, 1.0f ) );
        // half: 0.64 and 1.6 degrees: ( sin 0.8, 0, 0, cos 0.8 ), 0.9, 0.135
        ASSERT_TRUE( Near( half.GetTranslation( jaw ).y, jawBind.y + 0.64f ) && Near( half.GetRotation( jaw ).x, 0.01396218f, 1.0e-5f ) && Near( half.GetRotation( jaw ).w, 0.99990252f, 1.0e-5f ) );
        ASSERT_TRUE( Near( half.GetTranslation( brow ).z, browBind.z + 0.9f ) && Near( half.GetScale( brow ).y, 1.135f ) );
        // weight 0 leaves the pose
        ASSERT_TRUE( Near( none.GetTranslation( jaw ).y, jawBind.y ) && Near( none.GetRotation( jaw ).x, 0.0f ) && Near( none.GetScale( brow ).y, 1.0f ) );

        // the sink got the weights of the last call (weight 0): scaled to 0; of the call before: half
        ASSERT_TRUE( 3 == sink.calls && 0.0f == sink.shapes[ 0 ] && 0.0f == sink.maps[ 1 ] );
        modifier.Apply( half, model, 0.5f );
        ASSERT_TRUE( Near( sink.shapes[ 0 ], 0.3f ) && Near( sink.shapes[ 1 ], 0.1125f ) && Near( sink.maps[ 0 ], 0.2f ) && Near( sink.maps[ 1 ], 0.5f ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RigLogic: The neutral base sums Euler angles or composes a quaternion neutral, and blends with the incoming pose" )
    try
    {
        CSkeletonDefinition skeleton;
        ASSERT_TRUE( MakeFaceSkeleton( skeleton ) );
        const UInt32 jaw = (UInt32) skeleton.FindBone( "jaw" );

        CORE::CString problem;
        CORE::CDataNode settings;
        settings.SetAttribute( "base", "neutral" );
        CAnimationParameterBlock parameters;
        CModelSpacePose model;

        // Euler neutral ( 0, 90, 0 ) plus the delta ( 3.2, 0, 0 ): Ry( 90 ) after Rx( 3.2 ) about the fixed axes
        CRigLogicPoseModifier euler;
        CRigLogicDefinition definition;
        definition.SetContent( MakeContent() );
        ASSERT_TRUE( euler.LoadConfig( settings ) && euler.SetDefinition( definition, problem ) && euler.Bind( skeleton, GUCEF_NULL, problem ) );
        SetMouthAndBrow( euler.GetInstance(), 0.8f, 0.4f );
        euler.Update( 0.016f, parameters );
        CPose pose;
        skeleton.GetBindPose( pose );
        euler.Apply( pose, model, 1.0f );
        ASSERT_TRUE( Near( pose.GetRotation( jaw ).x, 0.01974358f, 1.0e-4f ) && Near( pose.GetRotation( jaw ).y, 0.70683109f, 1.0e-4f ) &&
                     Near( pose.GetRotation( jaw ).z, -0.01974358f, 1.0e-4f ) && Near( pose.GetRotation( jaw ).w, 0.70683109f, 1.0e-4f ) );
        // neutral translation ( 0, -1.5, 0.25 ) plus ( 0, 1.28, 0 )
        ASSERT_TRUE( Near( pose.GetTranslation( jaw ).y, -1.5f + 1.28f ) && Near( pose.GetTranslation( jaw ).z, 0.25f ) );

        // a quaternion neutral qy( 90 ) takes the delta qx( 3.2 ) on top: qx * qy
        CRigLogicDefinition::SContent quaternionContent = MakeContent();
        quaternionContent.neutralRotationsAreQuaternions = true;
        const Float32 rotations[ 12 ] = { 0.0f, 0.70710678f, 0.0f, 0.70710678f,   0.0f, 0.0f, 0.0f, 1.0f,   0.0f, 0.0f, 0.0f, 1.0f };
        quaternionContent.neutralRotations.assign( rotations, rotations + 12 );
        CRigLogicDefinition quaternionDefinition;
        quaternionDefinition.SetContent( quaternionContent );
        CRigLogicPoseModifier composed;
        ASSERT_TRUE( composed.LoadConfig( settings ) && composed.SetDefinition( quaternionDefinition, problem ) && composed.Bind( skeleton, GUCEF_NULL, problem ) );
        SetMouthAndBrow( composed.GetInstance(), 0.8f, 0.4f );
        composed.Update( 0.016f, parameters );
        CPose second;
        skeleton.GetBindPose( second );
        composed.Apply( second, model, 1.0f );
        ASSERT_TRUE( Near( second.GetRotation( jaw ).x, 0.01974358f, 1.0e-4f ) && Near( second.GetRotation( jaw ).y, 0.70683109f, 1.0e-4f ) &&
                     Near( second.GetRotation( jaw ).z, 0.01974358f, 1.0e-4f ) && Near( second.GetRotation( jaw ).w, 0.70683109f, 1.0e-4f ) );

        // weight 0.5 halves the translation change from the incoming pose (the bind pose here)
        CPose blended;
        skeleton.GetBindPose( blended );
        const TVector bind = skeleton.GetBone( jaw ).bindLocal.position;
        composed.Apply( blended, model, 0.5f );
        ASSERT_TRUE( Near( blended.GetTranslation( jaw ).y, bind.y + 0.5f * ( -1.5f + 1.28f - bind.y ), 1.0e-4f ) );

        // an unknown setting value is refused
        CORE::CDataNode wrong;
        wrong.SetAttribute( "base", "elsewhere" );
        CRigLogicPoseModifier refused;
        ASSERT_FALSE( refused.LoadConfig( wrong ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
