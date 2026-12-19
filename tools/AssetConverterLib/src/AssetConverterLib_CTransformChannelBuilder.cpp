/*
 *  AssetConverterLib: keys of a node transform over time as animation channels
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

#ifndef GUCEF_MATH_VECTORS_H
#include "gucefMATH_vectors.h"
#define GUCEF_MATH_VECTORS_H
#endif /* GUCEF_MATH_VECTORS_H ? */

#ifndef GUCEF_MATH_QUATERNIONS_H
#include "gucefMATH_quaternions.h"
#define GUCEF_MATH_QUATERNIONS_H
#endif /* GUCEF_MATH_QUATERNIONS_H ? */

#include "AssetConverterLib_CTransformChannelBuilder.h"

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

CTransformChannelBuilder::CTransformChannelBuilder( void )
    : m_times()
    , m_translations()
    , m_rotations()
    , m_scales()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CTransformChannelBuilder::~CTransformChannelBuilder()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CTransformChannelBuilder::AddKey( Float32 seconds, const MATH::TFloat32Transform3D& transform )
{GUCEF_TRACE;

    m_times.push_back( seconds );
    m_translations.push_back( transform.position.x );
    m_translations.push_back( transform.position.y );
    m_translations.push_back( transform.position.z );
    m_scales.push_back( transform.scale.x );
    m_scales.push_back( transform.scale.y );
    m_scales.push_back( transform.scale.z );

    Float32 q[ 4 ] = { transform.rotation.x, transform.rotation.y, transform.rotation.z, transform.rotation.w };
    const size_t previous = m_rotations.size();
    if ( previous >= 4 )
    {
        const Float32 dot = q[ 0 ] * m_rotations[ previous - 4 ] + q[ 1 ] * m_rotations[ previous - 3 ] +
                            q[ 2 ] * m_rotations[ previous - 2 ] + q[ 3 ] * m_rotations[ previous - 1 ];
        if ( dot < 0.0f )
        {
            for ( UInt32 c=0; c<4; ++c )
                q[ c ] = -q[ c ];
        }
    }
    for ( UInt32 c=0; c<4; ++c )
        m_rotations.push_back( q[ c ] );
}

/*-------------------------------------------------------------------------*/

UInt32
CTransformChannelBuilder::GetKeyCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_times.size();
}

/*-------------------------------------------------------------------------*/

Float32
CTransformChannelBuilder::GetFirstTime( void ) const
{GUCEF_TRACE;

    return m_times.empty() ? 0.0f : m_times.front();
}

/*-------------------------------------------------------------------------*/

Float32
CTransformChannelBuilder::GetLastTime( void ) const
{GUCEF_TRACE;

    return m_times.empty() ? 0.0f : m_times.back();
}

/*-------------------------------------------------------------------------*/

void
CTransformChannelBuilder::AppendChannels( UInt32 node, CAssetAnimation& animation ) const
{GUCEF_TRACE;

    if ( m_times.empty() )
        return;

    CAssetAnimationChannel translation;
    translation.targetNode = node;
    translation.path = ANIMATIONPATH_TRANSLATION;
    translation.interpolation = ANIMATIONINTERPOLATION_LINEAR;
    translation.times = m_times;
    translation.values = m_translations;
    animation.channels.push_back( translation );

    CAssetAnimationChannel rotation;
    rotation.targetNode = node;
    rotation.path = ANIMATIONPATH_ROTATION;
    rotation.interpolation = ANIMATIONINTERPOLATION_LINEAR;
    rotation.times = m_times;
    rotation.values = m_rotations;
    animation.channels.push_back( rotation );

    CAssetAnimationChannel scale;
    scale.targetNode = node;
    scale.path = ANIMATIONPATH_SCALE;
    scale.interpolation = ANIMATIONINTERPOLATION_LINEAR;
    scale.times = m_times;
    scale.values = m_scales;
    animation.channels.push_back( scale );
}

/*-------------------------------------------------------------------------*/

bool
CTransformChannelBuilder::FromMatrix( const MATH::TFloat64Matrix4D& matrix, MATH::TFloat32Transform3D& transform )
{GUCEF_TRACE;

    MATH::TFloat64Vector3D translation;
    MATH::TFloat64Quaternion rotation;
    MATH::TFloat64Vector3D scale;
    if ( matrix.Decompose( translation, rotation, scale ) )
    {
        transform = MATH::TFloat32Transform3D( MATH::TFloat32Vector3D( (Float32) translation.x, (Float32) translation.y, (Float32) translation.z ),
                                               MATH::TFloat32Quaternion( rotation )                                                               ,
                                               MATH::TFloat32Vector3D( (Float32) scale.x, (Float32) scale.y, (Float32) scale.z )                 );
        return true;
    }

    const MATH::TFloat64Vector3D axisX( matrix( 0, 0 ), matrix( 1, 0 ), matrix( 2, 0 ) );
    const MATH::TFloat64Vector3D axisY( matrix( 0, 1 ), matrix( 1, 1 ), matrix( 2, 1 ) );
    const MATH::TFloat64Vector3D axisZ( matrix( 0, 2 ), matrix( 1, 2 ), matrix( 2, 2 ) );
    transform = MATH::TFloat32Transform3D( MATH::TFloat32Vector3D( (Float32) matrix( 0, 3 ), (Float32) matrix( 1, 3 ), (Float32) matrix( 2, 3 ) ),
                                           MATH::TFloat32Quaternion::Identity()                                                                 ,
                                           MATH::TFloat32Vector3D( (Float32) axisX.GetLength(), (Float32) axisY.GetLength(), (Float32) axisZ.GetLength() ) );
    return false;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
