/*
 *  AssetConverterLib: a named attachment point below a node of an asset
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

#include "AssetConverterLib_CAssetSocket.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CAssetSocket::CAssetSocket( void )
    : name()
    , node( 0 )
{GUCEF_TRACE;

    translation[ 0 ] = translation[ 1 ] = translation[ 2 ] = 0.0f;
    rotation[ 0 ] = rotation[ 1 ] = rotation[ 2 ] = 0.0f;
    rotation[ 3 ] = 1.0f;
    scale[ 0 ] = scale[ 1 ] = scale[ 2 ] = 1.0f;
}

/*-------------------------------------------------------------------------*/

MATH::TFloat32Transform3D
CAssetSocket::GetTransform( void ) const
{GUCEF_TRACE;

    return MATH::TFloat32Transform3D( MATH::TFloat32Transform3D::TPositionVector( translation[ 0 ], translation[ 1 ], translation[ 2 ] ),
                                      MATH::CTQuaternion< Float32 >::FromXYZW( rotation[ 0 ], rotation[ 1 ], rotation[ 2 ], rotation[ 3 ] ),
                                      MATH::CTVector3D< Float32 >( scale[ 0 ], scale[ 1 ], scale[ 2 ] ) );
}

/*-------------------------------------------------------------------------*/

void
CAssetSocket::SetTransform( const MATH::TFloat32Transform3D& transform )
{GUCEF_TRACE;

    translation[ 0 ] = transform.position.x;
    translation[ 1 ] = transform.position.y;
    translation[ 2 ] = transform.position.z;
    rotation[ 0 ] = transform.rotation.x;
    rotation[ 1 ] = transform.rotation.y;
    rotation[ 2 ] = transform.rotation.z;
    rotation[ 3 ] = transform.rotation.w;
    scale[ 0 ] = transform.scale.x;
    scale[ 1 ] = transform.scale.y;
    scale[ 2 ] = transform.scale.z;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
