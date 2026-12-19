/*
 *  pluginglueOGRE_TestApp: Test application for the Ogre glue modules (pluginglueOGRE, OgrePlugin_GucefVFS, OgreCodec_GucefIMAGE)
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

#include <string.h>

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRECOMMON_SFXCONVERSION_H
#include "pluginglueOGRECOMMON_SfxConversion.h"
#define GUCEF_PLUGINGLUE_OGRECOMMON_SFXCONVERSION_H
#endif /* GUCEF_PLUGINGLUE_OGRECOMMON_SFXCONVERSION_H ? */

#include "OgreLineTestSupport.h"
#include "common/TestSfxConversion.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF_OGRELINE_TEST_NAMESPACE;
using namespace GUCEF::PLUGINGLUE::GUCEF_PLUGINGLUE_OGRECOMMON_NAMESPACE;

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The bit pattern of a float */
UInt32
BitsOf( Float32 value )
{GUCEF_TRACE;

    UInt32 bits = 0;
    memcpy( &bits, &value, sizeof( bits ) );
    return bits;
}

/*-------------------------------------------------------------------------*/

Float32
FromBits( UInt32 bits )
{GUCEF_TRACE;

    Float32 value = 0.0f;
    memcpy( &value, &bits, sizeof( value ) );
    return value;
}

/*-------------------------------------------------------------------------*/

/** Values that stress the copy: signs of zero, the smallest denormal, infinities, NaN payloads and plain numbers */
const UInt32 TestBits[] =
{
    0x00000000u, 0x80000000u, 0x00000001u, 0x80000001u, 0x3F800000u, 0xBF800000u, 0x7F800000u, 0xFF800000u,
    0x7FC00001u, 0xFFC12345u, 0x7F7FFFFFu, 0x3E4CCCCDu, 0xC2F6E979u, 0x40490FDBu
};
const UInt32 TestBitsCount = sizeof( TestBits ) / sizeof( TestBits[ 0 ] );

}

/*-------------------------------------------------------------------------*/

void
GUCEF_OGRELINE_TEST_NAMESPACE::PerformSfxConversionTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "SfxConversion" );

    GUCEF_TESTFW_TESTCASE( "Sfx conversion: a vector round trips bit identically through the Ogre type and back" )
        try
        {
            for ( UInt32 i=0; i<TestBitsCount; ++i )
            {
                const MATH::TFloat32Vector3D original( FromBits( TestBits[ i ] ), FromBits( TestBits[ ( i + 1 ) % TestBitsCount ] ), FromBits( TestBits[ ( i + 5 ) % TestBitsCount ] ) );
                const Ogre::Vector3 ogre = ToOgre( original );
                ASSERT_TRUE( BitsOf( ogre.x ) == BitsOf( original.x ) && BitsOf( ogre.y ) == BitsOf( original.y ) && BitsOf( ogre.z ) == BitsOf( original.z ) );
                const MATH::TFloat32Vector3D back = ToMath( ogre );
                ASSERT_TRUE( BitsOf( back.x ) == BitsOf( original.x ) && BitsOf( back.y ) == BitsOf( original.y ) && BitsOf( back.z ) == BitsOf( original.z ) );

                MATH::TFloat32Vector3D assigned;
                AssignToMath( ogre, assigned );
                ASSERT_TRUE( BitsOf( assigned.x ) == BitsOf( original.x ) && BitsOf( assigned.y ) == BitsOf( original.y ) && BitsOf( assigned.z ) == BitsOf( original.z ) );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Sfx conversion: a quaternion keeps its components, the x, y, z, w of gucefMATH are the x, y, z, w of Ogre whatever the constructor order" )
        try
        {
            const MATH::TFloat32Quaternion q = MATH::TFloat32Quaternion::FromXYZW( 0.1f, 0.2f, 0.3f, 0.4f );
            const Ogre::Quaternion ogre = ToOgre( q );
            ASSERT_TRUE( 0.1f == ogre.x && 0.2f == ogre.y && 0.3f == ogre.z && 0.4f == ogre.w );
            const MATH::TFloat32Quaternion back = ToMath( Ogre::Quaternion( 0.4f, 0.1f, 0.2f, 0.3f ) );     // w, x, y, z
            ASSERT_TRUE( 0.1f == back.x && 0.2f == back.y && 0.3f == back.z && 0.4f == back.w );

            // the identity of both is the same rotation
            const MATH::TFloat32Quaternion identity = ToMath( Ogre::Quaternion::IDENTITY );
            ASSERT_TRUE( 0.0f == identity.x && 0.0f == identity.y && 0.0f == identity.z && 1.0f == identity.w );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Sfx conversion: a quaternion round trips bit identically through the Ogre type and back, in both directions" )
        try
        {
            for ( UInt32 i=0; i<TestBitsCount; ++i )
            {
                const MATH::TFloat32Quaternion original = MATH::TFloat32Quaternion::FromXYZW( FromBits( TestBits[ i ] ), FromBits( TestBits[ ( i + 2 ) % TestBitsCount ] ),
                                                                                              FromBits( TestBits[ ( i + 7 ) % TestBitsCount ] ), FromBits( TestBits[ ( i + 11 ) % TestBitsCount ] ) );
                const Ogre::Quaternion ogre = ToOgre( original );
                const MATH::TFloat32Quaternion back = ToMath( ogre );
                ASSERT_TRUE( BitsOf( back.x ) == BitsOf( original.x ) && BitsOf( back.y ) == BitsOf( original.y ) &&
                             BitsOf( back.z ) == BitsOf( original.z ) && BitsOf( back.w ) == BitsOf( original.w ) );
                ASSERT_TRUE( BitsOf( ogre.x ) == BitsOf( original.x ) && BitsOf( ogre.y ) == BitsOf( original.y ) &&
                             BitsOf( ogre.z ) == BitsOf( original.z ) && BitsOf( ogre.w ) == BitsOf( original.w ) );

                MATH::TFloat32Quaternion assigned;
                AssignToMath( ogre, assigned );
                ASSERT_TRUE( BitsOf( assigned.x ) == BitsOf( original.x ) && BitsOf( assigned.y ) == BitsOf( original.y ) &&
                             BitsOf( assigned.z ) == BitsOf( original.z ) && BitsOf( assigned.w ) == BitsOf( original.w ) );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
