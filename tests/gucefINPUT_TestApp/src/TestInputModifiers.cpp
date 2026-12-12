/*
 *  gucefINPUT_TestApp: GUCEF test application for the INPUT module
 *  Copyright (C) 2002 - 2026.  Dinand Vanvelzen
 *
 *  This library is free software; you can redistribute it and/or
 *  modify it under the terms of the GNU Lesser General Public
 *  License as published by the Free Software Foundation; either
 *  version 2.1 of the License, or (at your option) any later version.
 *
 *  This library is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 *  Lesser General Public License for more details.
 *
 *  You should have received a copy of the GNU Lesser General Public
 *  License along with this library; if not, write to the Free Software
 *  Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA 02111-1307 USA
 */

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEFINPUT_H
#include "gucefINPUT.h"
#define GUCEFINPUT_H
#endif /* GUCEFINPUT_H ? */

#ifndef GUCEF_INPUT_CINPUTGLOBAL_H
#include "gucefINPUT_CInputGlobal.h"
#define GUCEF_INPUT_CINPUTGLOBAL_H
#endif /* GUCEF_INPUT_CINPUTGLOBAL_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "TestInputModifiers.h"
#include "TestInputSupport.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF
{

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

static INPUT::CInputValue
ApplyOnce( const INPUT::CInputModifierDefinition& modifier, const INPUT::CInputValue& value, const Float32 deltaSeconds = 0.1f, const Float32 fieldOfView = 90.0f )
{
    INPUT::CInputModifierDefinition::SState state;
    return modifier.Apply( value, deltaSeconds, fieldOfView, state );
}

/*-------------------------------------------------------------------------*/

void
PerformInputModifierTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefINPUT.Modifiers" );

    GUCEF_TESTFW_TESTCASE( "DeadZone: axial and radial at 0.1, 0.5 and 1.0 with the stock thresholds" )
    try
    {
        INPUT::CInputModifierDefinition radial( INPUT::INPUTMODIFIER_DEADZONE );
        ASSERT_TRUE( Near( 0.2f, radial.lowerThreshold ) && Near( 1.0f, radial.upperThreshold ) && INPUT::INPUTDEADZONE_RADIAL == radial.deadZoneType );
        INPUT::CInputModifierDefinition axial( INPUT::INPUTMODIFIER_DEADZONE );
        axial.deadZoneType = INPUT::INPUTDEADZONE_AXIAL;

        // one dimension: both types agree
        ASSERT_TRUE( NearValue( ApplyOnce( radial, INPUT::CInputValue( 0.1f ) ), 0.0f ) );
        ASSERT_TRUE( NearValue( ApplyOnce( axial, INPUT::CInputValue( 0.1f ) ), 0.0f ) );
        ASSERT_TRUE( NearValue( ApplyOnce( radial, INPUT::CInputValue( 0.5f ) ), 0.375f ) );
        ASSERT_TRUE( NearValue( ApplyOnce( axial, INPUT::CInputValue( 0.5f ) ), 0.375f ) );
        ASSERT_TRUE( NearValue( ApplyOnce( radial, INPUT::CInputValue( 1.0f ) ), 1.0f ) );
        ASSERT_TRUE( NearValue( ApplyOnce( axial, INPUT::CInputValue( 1.0f ) ), 1.0f ) );
        ASSERT_TRUE( NearValue( ApplyOnce( radial, INPUT::CInputValue( -0.5f ) ), -0.375f ) );
        ASSERT_TRUE( NearValue( ApplyOnce( axial, INPUT::CInputValue( 2.0f ) ), 1.0f ) );

        // two dimensions: the length of the vector against each axis on its own
        ASSERT_TRUE( NearValue( ApplyOnce( axial, INPUT::CInputValue( 0.1f, 0.1f ) ), 0.0f, 0.0f ) );
        ASSERT_TRUE( NearValue( ApplyOnce( radial, INPUT::CInputValue( 0.1f, 0.1f ) ), 0.0f, 0.0f ) );
        ASSERT_TRUE( NearValue( ApplyOnce( axial, INPUT::CInputValue( 0.5f, 0.5f ) ), 0.375f, 0.375f ) );
        ASSERT_TRUE( NearValue( ApplyOnce( radial, INPUT::CInputValue( 0.5f, 0.5f ) ), 0.44822f, 0.44822f ) );
        ASSERT_TRUE( NearValue( ApplyOnce( radial, INPUT::CInputValue( 1.0f, 0.0f ) ), 1.0f, 0.0f ) );
        // 0.15 on both axes is below 0.2 each but above it as a length
        ASSERT_TRUE( NearValue( ApplyOnce( axial, INPUT::CInputValue( 0.15f, 0.15f ) ), 0.0f, 0.0f ) );
        ASSERT_FALSE( NearValue( ApplyOnce( radial, INPUT::CInputValue( 0.15f, 0.15f ) ), 0.0f, 0.0f ) );

        INPUT::CInputModifierDefinition unscaled( INPUT::INPUTMODIFIER_DEADZONE );
        unscaled.deadZoneType = INPUT::INPUTDEADZONE_UNSCALED_RADIAL;
        ASSERT_TRUE( NearValue( ApplyOnce( unscaled, INPUT::CInputValue( 0.1f, 0.1f ) ), 0.0f, 0.0f ) );
        ASSERT_TRUE( NearValue( ApplyOnce( unscaled, INPUT::CInputValue( 0.5f, 0.5f ) ), 0.5f, 0.5f ) );
        ASSERT_TRUE( NearValue( ApplyOnce( unscaled, INPUT::CInputValue( 2.0f, 0.0f ) ), 1.0f, 0.0f ) );

        // thresholds other than the stock ones
        INPUT::CInputModifierDefinition wide( INPUT::INPUTMODIFIER_DEADZONE );
        wide.lowerThreshold = 0.5f;
        wide.upperThreshold = 0.75f;
        ASSERT_TRUE( NearValue( ApplyOnce( wide, INPUT::CInputValue( 0.5f ) ), 0.0f ) );
        ASSERT_TRUE( NearValue( ApplyOnce( wide, INPUT::CInputValue( 0.625f ) ), 0.5f ) );
        ASSERT_TRUE( NearValue( ApplyOnce( wide, INPUT::CInputValue( 0.75f ) ), 1.0f ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Negate, Scalar, ScaleByDeltaTime and ToWorldSpace" )
    try
    {
        INPUT::CInputModifierDefinition negate( INPUT::INPUTMODIFIER_NEGATE );
        ASSERT_TRUE( NearValue( ApplyOnce( negate, INPUT::CInputValue( 1.0f, 2.0f, 3.0f ) ), -1.0f, -2.0f, -3.0f ) );
        negate.negateY = false;
        ASSERT_TRUE( NearValue( ApplyOnce( negate, INPUT::CInputValue( 1.0f, 2.0f, 3.0f ) ), -1.0f, 2.0f, -3.0f ) );
        negate.negateX = false;
        negate.negateZ = false;
        negate.negateY = true;
        ASSERT_TRUE( NearValue( ApplyOnce( negate, INPUT::CInputValue( 1.0f, 2.0f, 3.0f ) ), 1.0f, -2.0f, 3.0f ) );

        INPUT::CInputModifierDefinition scalar( INPUT::INPUTMODIFIER_SCALAR );
        ASSERT_TRUE( NearValue( ApplyOnce( scalar, INPUT::CInputValue( 1.0f, 2.0f, 3.0f ) ), 1.0f, 2.0f, 3.0f ) );
        scalar.scalarX = 50.0f;
        scalar.scalarY = 50.0f;
        ASSERT_TRUE( NearValue( ApplyOnce( scalar, INPUT::CInputValue( 1.0f, 2.0f, 3.0f ) ), 50.0f, 100.0f, 3.0f ) );

        INPUT::CInputModifierDefinition perSecond( INPUT::INPUTMODIFIER_SCALE_BY_DELTA_TIME );
        ASSERT_TRUE( NearValue( ApplyOnce( perSecond, INPUT::CInputValue( 2.0f, 4.0f, 0.0f ), 0.5f ), 1.0f, 2.0f, 0.0f ) );

        INPUT::CInputModifierDefinition world( INPUT::INPUTMODIFIER_TO_WORLD_SPACE );
        ASSERT_TRUE( NearValue( ApplyOnce( world, INPUT::CInputValue( 1.0f, 2.0f, 3.0f ) ), 2.0f, 1.0f, 3.0f ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SwizzleAxis: every order, and a one dimensional value moving to y" )
    try
    {
        INPUT::CInputModifierDefinition swizzle( INPUT::INPUTMODIFIER_SWIZZLE_AXIS );
        const INPUT::CInputValue input( 1.0f, 2.0f, 3.0f );
        ASSERT_TRUE( INPUT::INPUTSWIZZLE_YXZ == swizzle.swizzleOrder );
        ASSERT_TRUE( NearValue( ApplyOnce( swizzle, input ), 2.0f, 1.0f, 3.0f ) );
        swizzle.swizzleOrder = INPUT::INPUTSWIZZLE_ZYX;
        ASSERT_TRUE( NearValue( ApplyOnce( swizzle, input ), 3.0f, 2.0f, 1.0f ) );
        swizzle.swizzleOrder = INPUT::INPUTSWIZZLE_XZY;
        ASSERT_TRUE( NearValue( ApplyOnce( swizzle, input ), 1.0f, 3.0f, 2.0f ) );
        swizzle.swizzleOrder = INPUT::INPUTSWIZZLE_YZX;
        ASSERT_TRUE( NearValue( ApplyOnce( swizzle, input ), 2.0f, 3.0f, 1.0f ) );
        swizzle.swizzleOrder = INPUT::INPUTSWIZZLE_ZXY;
        ASSERT_TRUE( NearValue( ApplyOnce( swizzle, input ), 3.0f, 1.0f, 2.0f ) );

        // a key reports in x, with the swizzle it is the forward axis
        swizzle.swizzleOrder = INPUT::INPUTSWIZZLE_YXZ;
        ASSERT_TRUE( NearValue( ApplyOnce( swizzle, INPUT::CInputValue( 1.0f ) ), 0.0f, 1.0f, 0.0f ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "The four keys of a move: swizzle and negate give the move vector" )
    try
    {
        // W: swizzle YXZ. S: swizzle YXZ then negate on y only. A: negate on x only. D: nothing.
        INPUT::CInputModifierDefinition swizzle( INPUT::INPUTMODIFIER_SWIZZLE_AXIS );
        INPUT::CInputModifierDefinition negateY( INPUT::INPUTMODIFIER_NEGATE );
        negateY.negateX = false;
        negateY.negateZ = false;
        INPUT::CInputModifierDefinition negateX( INPUT::INPUTMODIFIER_NEGATE );
        negateX.negateY = false;
        negateX.negateZ = false;

        const INPUT::CInputValue keyDown( 1.0f );
        ASSERT_TRUE( NearValue( ApplyOnce( swizzle, keyDown ), 0.0f, 1.0f ) );
        ASSERT_TRUE( NearValue( ApplyOnce( negateY, ApplyOnce( swizzle, keyDown ) ), 0.0f, -1.0f ) );
        ASSERT_TRUE( NearValue( ApplyOnce( negateX, keyDown ), -1.0f, 0.0f ) );
        ASSERT_TRUE( NearValue( keyDown, 1.0f, 0.0f ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Smooth: follows the input over its time and keeps its state per modifier" )
    try
    {
        INPUT::CInputModifierDefinition smooth( INPUT::INPUTMODIFIER_SMOOTH );
        smooth.smoothTime = 0.1f;
        INPUT::CInputModifierDefinition::SState state;

        // the first update starts at the input
        INPUT::CInputValue out = smooth.Apply( INPUT::CInputValue( 1.0f ), 0.1f, 90.0f, state );
        ASSERT_TRUE( NearValue( out, 1.0f ) );
        // one time constant towards zero leaves 1/e
        out = smooth.Apply( INPUT::CInputValue( 0.0f ), 0.1f, 90.0f, state );
        ASSERT_TRUE( Near( 0.36788f, out.GetX(), 0.001f ) );
        out = smooth.Apply( INPUT::CInputValue( 0.0f ), 0.1f, 90.0f, state );
        ASSERT_TRUE( Near( 0.13534f, out.GetX(), 0.001f ) );

        // a second state is independent
        INPUT::CInputModifierDefinition::SState other;
        ASSERT_TRUE( NearValue( smooth.Apply( INPUT::CInputValue( 0.5f ), 0.1f, 90.0f, other ), 0.5f ) );

        // no smoothing time: the input passes
        smooth.smoothTime = 0.0f;
        ASSERT_TRUE( NearValue( smooth.Apply( INPUT::CInputValue( 0.25f ), 0.1f, 90.0f, state ), 0.25f ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Response curves: exponential, user curve and field of view scaling" )
    try
    {
        INPUT::CInputModifierDefinition exponential( INPUT::INPUTMODIFIER_RESPONSE_CURVE_EXPONENTIAL );
        exponential.exponentX = 2.0f;
        exponential.exponentY = 2.0f;
        exponential.exponentZ = 1.0f;
        ASSERT_TRUE( NearValue( ApplyOnce( exponential, INPUT::CInputValue( 0.5f, -0.5f, 0.0f ) ), 0.25f, -0.25f, 0.0f ) );
        ASSERT_TRUE( NearValue( ApplyOnce( exponential, INPUT::CInputValue( 1.0f, -1.0f, 0.5f ) ), 1.0f, -1.0f, 0.5f ) );

        INPUT::CInputModifierDefinition curve( INPUT::INPUTMODIFIER_RESPONSE_CURVE_USER );
        ASSERT_TRUE( NearValue( ApplyOnce( curve, INPUT::CInputValue( 0.7f, -0.2f, 0.0f ) ), 0.7f, -0.2f, 0.0f ) );
        curve.curveX.push_back( INPUT::CInputModifierDefinition::SCurvePoint( 0.0f, 0.0f ) );
        curve.curveX.push_back( INPUT::CInputModifierDefinition::SCurvePoint( 0.5f, 0.1f ) );
        curve.curveX.push_back( INPUT::CInputModifierDefinition::SCurvePoint( 1.0f, 1.0f ) );
        ASSERT_TRUE( NearValue( ApplyOnce( curve, INPUT::CInputValue( 0.25f ) ), 0.05f ) );
        ASSERT_TRUE( NearValue( ApplyOnce( curve, INPUT::CInputValue( 0.75f ) ), 0.55f ) );
        ASSERT_TRUE( NearValue( ApplyOnce( curve, INPUT::CInputValue( 2.0f ) ), 1.0f ) );
        ASSERT_TRUE( NearValue( ApplyOnce( curve, INPUT::CInputValue( -1.0f ) ), 0.0f ) );

        INPUT::CInputModifierDefinition fov( INPUT::INPUTMODIFIER_FOV_SCALING );
        fov.fovScale = 2.0f;
        ASSERT_TRUE( NearValue( ApplyOnce( fov, INPUT::CInputValue( 1.0f ), 0.1f, 45.0f ), 1.0f ) );
        ASSERT_TRUE( NearValue( ApplyOnce( fov, INPUT::CInputValue( 1.0f ), 0.1f, 90.0f ), 2.0f ) );
        fov.fovScalingType = INPUT::INPUTFOVSCALING_UNSCALED;
        ASSERT_TRUE( NearValue( ApplyOnce( fov, INPUT::CInputValue( 1.0f ), 0.1f, 45.0f ), 2.0f ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Modifier definitions: type names, data node round trip and unknown types" )
    try
    {
        for ( UInt32 i=0; i<INPUT::INPUTMODIFIER_COUNT; ++i )
        {
            INPUT::CInputModifierDefinition modifier( (INPUT::TInputModifierType) i );
            switch ( i )
            {
                case INPUT::INPUTMODIFIER_DEADZONE: modifier.lowerThreshold = 0.3f; modifier.upperThreshold = 0.9f; modifier.deadZoneType = INPUT::INPUTDEADZONE_UNSCALED_RADIAL; break;
                case INPUT::INPUTMODIFIER_NEGATE: modifier.negateX = false; modifier.negateZ = false; break;
                case INPUT::INPUTMODIFIER_SCALAR: modifier.scalarX = 50.0f; modifier.scalarY = 25.0f; modifier.scalarZ = 0.5f; break;
                case INPUT::INPUTMODIFIER_SWIZZLE_AXIS: modifier.swizzleOrder = INPUT::INPUTSWIZZLE_XZY; break;
                case INPUT::INPUTMODIFIER_SMOOTH: modifier.smoothTime = 0.25f; break;
                case INPUT::INPUTMODIFIER_RESPONSE_CURVE_EXPONENTIAL: modifier.exponentX = 2.0f; modifier.exponentY = 3.0f; break;
                case INPUT::INPUTMODIFIER_RESPONSE_CURVE_USER:
                    modifier.curveX.push_back( INPUT::CInputModifierDefinition::SCurvePoint( 0.0f, 0.0f ) );
                    modifier.curveX.push_back( INPUT::CInputModifierDefinition::SCurvePoint( 1.0f, 0.5f ) );
                    modifier.curveZ.push_back( INPUT::CInputModifierDefinition::SCurvePoint( -1.0f, 1.0f ) );
                    break;
                case INPUT::INPUTMODIFIER_FOV_SCALING: modifier.fovScale = 1.5f; modifier.fovScalingType = INPUT::INPUTFOVSCALING_UNSCALED; break;
                default: break;
            }

            ASSERT_TRUE( !INPUT::CInputModifierDefinition::TypeToString( modifier.type ).IsNULLOrEmpty() );
            INPUT::TInputModifierType parsedType = INPUT::INPUTMODIFIER_COUNT;
            ASSERT_TRUE( INPUT::CInputModifierDefinition::StringToType( INPUT::CInputModifierDefinition::TypeToString( modifier.type ), parsedType ) && parsedType == modifier.type );

            CORE::CDataNode node;
            ASSERT_TRUE( modifier.Serialize( node ) );
            INPUT::CInputModifierDefinition loaded;
            ASSERT_TRUE( loaded.Deserialize( node ) );
            ASSERT_TRUE( loaded == modifier );
        }

        // a type that is not known cannot be read and leaves the target as it was
        CORE::CDataNode unknown;
        unknown.SetAttribute( "type", CORE::CString( "noSuchModifier" ) );
        INPUT::CInputModifierDefinition target( INPUT::INPUTMODIFIER_SCALAR );
        target.scalarX = 7.0f;
        ASSERT_FALSE( target.Deserialize( unknown ) );
        ASSERT_TRUE( INPUT::INPUTMODIFIER_SCALAR == target.type && Near( 7.0f, target.scalarX ) );

        // parameters that are left out take the stock value
        CORE::CDataNode bare;
        bare.SetAttribute( "type", CORE::CString( "deadZone" ) );
        INPUT::CInputModifierDefinition stock;
        ASSERT_TRUE( stock.Deserialize( bare ) );
        ASSERT_TRUE( Near( 0.2f, stock.lowerThreshold ) && Near( 1.0f, stock.upperThreshold ) && INPUT::INPUTDEADZONE_RADIAL == stock.deadZoneType );

        // user curves are kept in order of input however they were stored
        CORE::CDataNode unsorted;
        unsorted.SetAttribute( "type", CORE::CString( "responseCurveUser" ) );
        CORE::CDataNode* curveNode = unsorted.AddChild( "curveX", GUCEF_DATATYPE_ARRAY );
        CORE::CDataNode* high = curveNode->AddChild( "point", GUCEF_DATATYPE_OBJECT );
        high->SetAttribute( "input", 1.0f );
        high->SetAttribute( "output", 1.0f );
        CORE::CDataNode* low = curveNode->AddChild( "point", GUCEF_DATATYPE_OBJECT );
        low->SetAttribute( "input", 0.0f );
        low->SetAttribute( "output", 0.0f );
        INPUT::CInputModifierDefinition sorted;
        ASSERT_TRUE( sorted.Deserialize( unsorted ) );
        ASSERT_TRUE( 2 == sorted.curveX.size() && Near( 0.0f, sorted.curveX[ 0 ].input ) && Near( 1.0f, sorted.curveX[ 1 ].input ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

} /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

void
PerformInputModifierTests( void )
{
    GUCEF::PerformInputModifierTests();
}
