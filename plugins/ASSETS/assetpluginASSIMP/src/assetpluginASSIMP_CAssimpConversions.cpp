/*
 *  assetpluginASSIMP: CAssimpConversions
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

#include "assetpluginASSIMP_CAssimpConversions.h"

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

CORE::CString
CAssimpConversions::ToString( const aiString& text )
{GUCEF_TRACE;

    return CORE::CString( text.C_Str() );
}

/*-------------------------------------------------------------------------*/

MATH::TFloat32Matrix4D
CAssimpConversions::ToMatrix( const aiMatrix4x4& matrix )
{GUCEF_TRACE;

    const Float32 values[ 16 ] =
    {
        (Float32) matrix.a1, (Float32) matrix.b1, (Float32) matrix.c1, (Float32) matrix.d1,
        (Float32) matrix.a2, (Float32) matrix.b2, (Float32) matrix.c2, (Float32) matrix.d2,
        (Float32) matrix.a3, (Float32) matrix.b3, (Float32) matrix.c3, (Float32) matrix.d3,
        (Float32) matrix.a4, (Float32) matrix.b4, (Float32) matrix.c4, (Float32) matrix.d4
    };
    return MATH::TFloat32Matrix4D::FromColumnMajor( values );
}

/*-------------------------------------------------------------------------*/

MATH::TFloat32Vector3D
CAssimpConversions::ToVector( const aiVector3D& vector )
{GUCEF_TRACE;

    return MATH::TFloat32Vector3D( (Float32) vector.x, (Float32) vector.y, (Float32) vector.z );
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
