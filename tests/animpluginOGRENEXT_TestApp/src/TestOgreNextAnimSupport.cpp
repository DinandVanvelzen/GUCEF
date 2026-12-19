/*
 *  animpluginOGRENEXT_TestApp: GUCEF test application for the animpluginOGRENEXT plugin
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

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

#include "TestOgreNextAnimSupport.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ANIMATION;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

const char* const TestBoneNames[ TestBoneCount ] = { "Hip", "Spine", "Head", "Tail1", "Tail2" };
const Int32 TestBoneParents[ TestBoneCount ] = { -1, 0, 1, 0, 3 };
const Float32 TestBoneLocals[ TestBoneCount ][ 3 ] =
{
    { 0.0f, 1.0f, 0.0f }  ,
    { 0.0f, 0.5f, 0.0f }  ,
    { 0.0f, 0.5f, 0.0f }  ,
    { 0.0f, 0.0f, -0.3f } ,
    { 0.0f, 0.0f, -0.4f }
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

CORE::CString
GetTestWorkDir( void )
{GUCEF_TRACE;

    CORE::CString dir = CORE::RelativePath( "$CURWORKDIR$" );
    CORE::AppendToPath( dir, "animpluginOGRENEXT_TestApp_Work" );
    return dir;
}

/*-------------------------------------------------------------------------*/

void
RemoveTestWorkDir( void )
{GUCEF_TRACE;

    const CORE::CString dir = GetTestWorkDir();
    if ( CORE::DirExists( dir ) )
        CORE::DeleteDir( dir, true );
}

/*-------------------------------------------------------------------------*/

bool
MatchesTestRig( const CSkeletonDefinition& definition )
{GUCEF_TRACE;

    const Float32 tolerance = 1.0e-4f;
    if ( TestBoneCount != definition.GetBoneCount() )
        return false;
    for ( UInt32 b=0; b<TestBoneCount; ++b )
    {
        const Int32 index = definition.FindBone( TestBoneNames[ b ] );
        if ( index < 0 )
            return false;
        const CSkeletonDefinition::SBone& bone = definition.GetBone( (UInt32) index );
        const CORE::CString parentName = bone.parent < 0 ? CORE::CString() : definition.GetBone( (UInt32) bone.parent ).name;
        const CORE::CString expectedParent = TestBoneParents[ b ] < 0 ? CORE::CString() : CORE::CString( TestBoneNames[ TestBoneParents[ b ] ] );
        if ( parentName != expectedParent )
            return false;
        MATH::TFloat32Transform3D expected;
        expected.position = MATH::TFloat32Transform3D::TPositionVector( TestBoneLocals[ b ][ 0 ], TestBoneLocals[ b ][ 1 ], TestBoneLocals[ b ][ 2 ] );
        if ( !NearTransform( bone.bindLocal, expected, tolerance ) )
            return false;

        // the inverse bind of a rig without rotations is the translation to minus the rest position
        Float32 rest[ 3 ] = { 0.0f, 0.0f, 0.0f };
        for ( Int32 c=(Int32) b; c>=0; c=TestBoneParents[ c ] )
            for ( UInt32 k=0; k<3; ++k )
                rest[ k ] += TestBoneLocals[ c ][ k ];
        MATH::TFloat32Matrix4D inverseBind;
        inverseBind.SetTranslation( MATH::TFloat32Matrix4D::TVector3( -rest[ 0 ], -rest[ 1 ], -rest[ 2 ] ) );
        if ( !bone.inverseBind.Equals( inverseBind, tolerance, tolerance ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
NearVector( const MATH::TFloat32Vector3D& a, const MATH::TFloat32Vector3D& b, Float32 tolerance )
{GUCEF_TRACE;

    return fabsf( a.x - b.x ) <= tolerance && fabsf( a.y - b.y ) <= tolerance && fabsf( a.z - b.z ) <= tolerance;
}

/*-------------------------------------------------------------------------*/

bool
NearRotation( const MATH::TFloat32Quaternion& a, const MATH::TFloat32Quaternion& b, Float32 tolerance )
{GUCEF_TRACE;

    const Float32 sign = ( a.x * b.x + a.y * b.y + a.z * b.z + a.w * b.w ) < 0.0f ? -1.0f : 1.0f;
    return fabsf( a.x - sign * b.x ) <= tolerance && fabsf( a.y - sign * b.y ) <= tolerance &&
           fabsf( a.z - sign * b.z ) <= tolerance && fabsf( a.w - sign * b.w ) <= tolerance;
}

/*-------------------------------------------------------------------------*/

bool
NearTransform( const MATH::TFloat32Transform3D& a, const MATH::TFloat32Transform3D& b, Float32 tolerance )
{GUCEF_TRACE;

    const MATH::TFloat32Vector3D pa( (Float32) a.position.x, (Float32) a.position.y, (Float32) a.position.z );
    const MATH::TFloat32Vector3D pb( (Float32) b.position.x, (Float32) b.position.y, (Float32) b.position.z );
    return NearVector( pa, pb, tolerance ) && NearRotation( a.rotation, b.rotation, tolerance ) && NearVector( a.scale, b.scale, tolerance );
}

/*-------------------------------------------------------------------------*/
