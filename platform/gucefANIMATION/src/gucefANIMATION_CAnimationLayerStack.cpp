/*
 *  gucefANIMATION: GUCEF module providing skeletal animation: skeletons, poses, clips and retargeting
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

#ifndef GUCEF_ANIMATION_CBONEMASK_H
#include "gucefANIMATION_CBoneMask.h"
#define GUCEF_ANIMATION_CBONEMASK_H
#endif /* GUCEF_ANIMATION_CBONEMASK_H ? */

#ifndef GUCEF_ANIMATION_CPOSEBLENDER_H
#include "gucefANIMATION_CPoseBlender.h"
#define GUCEF_ANIMATION_CPOSEBLENDER_H
#endif /* GUCEF_ANIMATION_CPOSEBLENDER_H ? */

#include "gucefANIMATION_CAnimationLayerStack.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static GUCEF_ANIMATION_REALTIME_CONTEXT Float32
ClampUnit( Float32 value )
{
    // NaN becomes 0
    if ( !( value > 0.0f ) )
        return 0.0f;
    return value < 1.0f ? value : 1.0f;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CAnimationLayerStack::SLayer::SLayer( void )
    : mode( ANIMATIONLAYERMODE_OVERRIDE )
    , weight( 1.0f )
    , mask( GUCEF_NULL )
{

}

/*-------------------------------------------------------------------------*/

CAnimationLayerStack::CAnimationLayerStack( void )
    : m_layers()
    , m_rotationMode( ROTATIONBLENDMODE_NLERP )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CAnimationLayerStack::SetLayerCount( UInt32 count )
{GUCEF_TRACE;

    m_layers.resize( count );
}

/*-------------------------------------------------------------------------*/

UInt32
CAnimationLayerStack::GetLayerCount( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return static_cast< UInt32 >( m_layers.size() );
}

/*-------------------------------------------------------------------------*/

bool
CAnimationLayerStack::SetLayer( UInt32 index, TAnimationLayerMode mode, Float32 weight, const CBoneMask* mask ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( index >= m_layers.size() || mode < 0 || mode >= ANIMATIONLAYERMODE_COUNT )
        return false;
    SLayer& layer = m_layers[ index ];
    layer.mode = mode;
    layer.weight = ClampUnit( weight );
    layer.mask = mask;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAnimationLayerStack::SetLayerWeight( UInt32 index, Float32 weight ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( index >= m_layers.size() )
        return false;
    m_layers[ index ].weight = ClampUnit( weight );
    return true;
}

/*-------------------------------------------------------------------------*/

const CAnimationLayerStack::SLayer&
CAnimationLayerStack::GetLayer( UInt32 index ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    GUCEF_ANIMATION_ASSERT( index < m_layers.size() );
    return m_layers[ index ];
}

/*-------------------------------------------------------------------------*/

void
CAnimationLayerStack::SetRotationBlendMode( TRotationBlendMode mode ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    m_rotationMode = mode;
}

/*-------------------------------------------------------------------------*/

TRotationBlendMode
CAnimationLayerStack::GetRotationBlendMode( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_rotationMode;
}

/*-------------------------------------------------------------------------*/

bool
CAnimationLayerStack::ApplyLayer( UInt32 index, const CPose& layerPose, CPose& inOut ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( index >= m_layers.size() )
        return false;
    const SLayer& layer = m_layers[ index ];
    if ( layerPose.GetBoneCount() != inOut.GetBoneCount() ||
         ( GUCEF_NULL != layer.mask && layer.mask->GetBoneCount() != inOut.GetBoneCount() ) )
        return false;
    if ( !( layer.weight > 0.0f ) )
        return true;

    if ( ANIMATIONLAYERMODE_ADDITIVE == layer.mode )
    {
        if ( GUCEF_NULL != layer.mask )
            return CPoseBlender::ApplyAdditiveMasked( inOut, layerPose, *layer.mask, layer.weight, inOut );
        return CPoseBlender::ApplyAdditive( inOut, layerPose, layer.weight, inOut );
    }
    if ( GUCEF_NULL != layer.mask )
        return CPoseBlender::BlendMasked( inOut, layerPose, *layer.mask, layer.weight, inOut, m_rotationMode );
    return CPoseBlender::Blend( inOut, layerPose, layer.weight, inOut, m_rotationMode );
}

/*-------------------------------------------------------------------------*/

bool
CAnimationLayerStack::Apply( const CPose& base, const CPose* const* layerPoses, CPose& out ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( &out != &base && !out.CopyFrom( base ) )
        return false;
    const UInt32 count = static_cast< UInt32 >( m_layers.size() );
    for ( UInt32 i=0; i<count; ++i )
    {
        if ( GUCEF_NULL == layerPoses || GUCEF_NULL == layerPoses[ i ] )
            continue;
        if ( !ApplyLayer( i, *layerPoses[ i ], out ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
