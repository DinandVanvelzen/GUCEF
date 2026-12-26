/*
 *  AssetWorkbenchLib: a source model and its reduced result side by side in the stage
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

#include <algorithm>
#include <math.h>

#ifndef ASSETWORKBENCHLIB_CSURFACEINSPECTIONVIEW_H
#include "AssetWorkbenchLib_CSurfaceInspectionView.h"
#define ASSETWORKBENCHLIB_CSURFACEINSPECTIONVIEW_H
#endif /* ASSETWORKBENCHLIB_CSURFACEINSPECTIONVIEW_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef ASSETWORKBENCHLIB_CISTAGEMODEL_H
#include "AssetWorkbenchLib_CIStageModel.h"
#define ASSETWORKBENCHLIB_CISTAGEMODEL_H
#endif /* ASSETWORKBENCHLIB_CISTAGEMODEL_H ? */

#ifndef ASSETWORKBENCHLIB_CIWORKBENCHSTAGE_H
#include "AssetWorkbenchLib_CIWorkbenchStage.h"
#define ASSETWORKBENCHLIB_CIWORKBENCHSTAGE_H
#endif /* ASSETWORKBENCHLIB_CIWORKBENCHSTAGE_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_MATH_CTTRANSFORM3D_H
#include "gucefMATH_CTTransform3D.h"
#define GUCEF_MATH_CTTRANSFORM3D_H
#endif /* GUCEF_MATH_CTTRANSFORM3D_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CSurfaceInspectionView::CSide::CSide( void )
    : m_model( GUCEF_NULL )
    , m_bounds()
    , m_scale( 1.0f )
{GUCEF_TRACE;

    for ( UInt32 c=0; c<3; ++c )
    {
        m_base[ c ] = 0.0f;
        m_offset[ c ] = 0.0f;
    }
}

/*-------------------------------------------------------------------------*/

CSurfaceInspectionView::CSurfaceInspectionView( CIWorkbenchStage& stage )
    : m_stage( stage )
    , m_shown( SHOWN_BOTH )
    , m_yaw( 0.0f )
    , m_isArranged( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSurfaceInspectionView::~CSurfaceInspectionView()
{GUCEF_TRACE;

    Unload();
}

/*-------------------------------------------------------------------------*/

void
CSurfaceInspectionView::Remove( CSide& side )
{GUCEF_TRACE;

    if ( GUCEF_NULL != side.m_model )
        m_stage.DestroyObject( side.m_model );
    side = CSide();
    m_isArranged = false;
}

/*-------------------------------------------------------------------------*/

bool
CSurfaceInspectionView::OnLoaded( CSide& side, const TBox& bounds )
{GUCEF_TRACE;

    side.m_bounds = bounds;
    TBox own;
    if ( side.m_model->GetGeometryBounds( own, GUCEF_NULL, GUCEF_NULL ) && !own.IsEmpty() && !bounds.IsEmpty() )
    {
        // a loader of the engine can read a file in other units than the converter
        const TBox::TVector wanted = bounds.GetExtents();
        const TBox::TVector there = own.GetExtents();
        const Float32 wantedLargest = std::max( wanted.x, std::max( wanted.y, wanted.z ) );
        const Float32 largest = std::max( there.x, std::max( there.y, there.z ) );
        if ( largest > 0.0f && wantedLargest > 0.0f && fabsf( wantedLargest / largest - 1.0f ) > 0.001f )
            side.m_scale = wantedLargest / largest;
        const TBox::TPoint ownMiddle = own.GetCentre();
        const TBox::TPoint middle = bounds.GetCentre();
        side.m_base[ 0 ] = middle.x - ownMiddle.x * side.m_scale;
        side.m_base[ 1 ] = middle.y - ownMiddle.y * side.m_scale;
        side.m_base[ 2 ] = middle.z - ownMiddle.z * side.m_scale;
    }
    m_isArranged = false;
    m_stage.MarkDirty();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSurfaceInspectionView::LoadScene( CSurfaceInspectionJob::ESide side, const ASSETCONVERTER::CAssetScene& scene, const TBox& bounds, CORE::CString& problem )
{GUCEF_TRACE;

    CSide& place = m_sides[ side ];
    Remove( place );
    if ( !m_stage.IsInitialized() )
    {
        problem = "the stage is not initialized";
        return false;
    }
    // the names of what is built are unique in the process
    static UInt32 serial = 0;
    CORE::CDataNode options( "options" );
    options.SetAttribute( "name", "surfaceview" + CORE::UInt32ToString( ++serial ) );
    place.m_model = m_stage.CreateModel();
    if ( GUCEF_NULL == place.m_model || !place.m_model->LoadBuilt( scene, options, problem ) )
    {
        Remove( place );
        return false;
    }
    return OnLoaded( place, bounds );
}

/*-------------------------------------------------------------------------*/

bool
CSurfaceInspectionView::LoadFile( CSurfaceInspectionJob::ESide side, const CORE::CString& group, const CORE::CString& name, const TBox& bounds, bool isPainted, CORE::CString& problem )
{GUCEF_TRACE;

    CSide& place = m_sides[ side ];
    Remove( place );
    if ( !m_stage.IsInitialized() )
    {
        problem = "the stage is not initialized";
        return false;
    }
    place.m_model = m_stage.CreateModel();
    if ( GUCEF_NULL == place.m_model || !place.m_model->Load( group, name, GUCEF_NULL, problem ) ||
         ( isPainted && !place.m_model->SetDisplayMode( STAGEDISPLAYMODE_VERTEX_COLOURS, problem ) ) )
    {
        Remove( place );
        return false;
    }
    return OnLoaded( place, bounds );
}

/*-------------------------------------------------------------------------*/

void
CSurfaceInspectionView::Unload( void )
{GUCEF_TRACE;

    for ( UInt32 s=0; s<(UInt32) CSurfaceInspectionJob::SIDE_COUNT; ++s )
        Remove( m_sides[ s ] );
}

/*-------------------------------------------------------------------------*/

bool
CSurfaceInspectionView::HasModel( CSurfaceInspectionJob::ESide side ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_sides[ side ].m_model;
}

/*-------------------------------------------------------------------------*/

bool
CSurfaceInspectionView::IsLoaded( void ) const
{GUCEF_TRACE;

    return HasModel( CSurfaceInspectionJob::SIDE_SOURCE ) || HasModel( CSurfaceInspectionJob::SIDE_RESULT );
}

/*-------------------------------------------------------------------------*/

CIStageModel*
CSurfaceInspectionView::GetModel( CSurfaceInspectionJob::ESide side ) const
{GUCEF_TRACE;

    return m_sides[ side ].m_model;
}

/*-------------------------------------------------------------------------*/

void
CSurfaceInspectionView::SetShown( EShown shown )
{GUCEF_TRACE;

    if ( shown == m_shown )
        return;
    m_shown = shown;
    m_isArranged = false;
}

/*-------------------------------------------------------------------------*/

CSurfaceInspectionView::EShown
CSurfaceInspectionView::GetShown( void ) const
{GUCEF_TRACE;

    return m_shown;
}

/*-------------------------------------------------------------------------*/

bool
CSurfaceInspectionView::IsSideBySide( void ) const
{GUCEF_TRACE;

    return SHOWN_BOTH == m_shown && HasModel( CSurfaceInspectionJob::SIDE_SOURCE ) && HasModel( CSurfaceInspectionJob::SIDE_RESULT );
}

/*-------------------------------------------------------------------------*/

bool
CSurfaceInspectionView::IsSeen( UInt32 side ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_sides[ side ].m_model )
        return false;
    const UInt32 other = (UInt32) CSurfaceInspectionJob::SIDE_COUNT - 1 - side;
    return SHOWN_BOTH == m_shown || GUCEF_NULL == m_sides[ other ].m_model || ( SHOWN_SOURCE == m_shown ) == ( (UInt32) CSurfaceInspectionJob::SIDE_SOURCE == side );
}

/*-------------------------------------------------------------------------*/

CSurfaceInspectionView::TBox
CSurfaceInspectionView::GetSharedBox( void ) const
{GUCEF_TRACE;

    TBox box;
    for ( UInt32 s=0; s<(UInt32) CSurfaceInspectionJob::SIDE_COUNT; ++s )
        if ( GUCEF_NULL != m_sides[ s ].m_model && !m_sides[ s ].m_bounds.IsEmpty() )
        {
            box.min = box.min.Min( m_sides[ s ].m_bounds.min );
            box.max = box.max.Max( m_sides[ s ].m_bounds.max );
        }
    return box;
}

/*-------------------------------------------------------------------------*/

void
CSurfaceInspectionView::Arrange( Float32 yaw )
{GUCEF_TRACE;

    if ( !IsLoaded() || ( m_isArranged && ( yaw == m_yaw || !IsSideBySide() ) ) )
        return;
    m_yaw = yaw;
    m_isArranged = true;
    // the middle of the models over the origin and their lowest point on the ground; the same for both, so that a difference in place stays one
    const TBox box = GetSharedBox();
    const TBox::TPoint middle = box.GetCentre();
    const TBox::TVector half = box.GetHalfExtents();
    // the direction to the right of a camera that looks from +Z turned towards +X
    const Float32 right[ 2 ] = { cosf( yaw ), -sinf( yaw ) };
    const Float32 distance = IsSideBySide() ? 1.12f * ( fabsf( right[ 0 ] ) * half.x + fabsf( right[ 1 ] ) * half.z ) : 0.0f;
    for ( UInt32 s=0; s<(UInt32) CSurfaceInspectionJob::SIDE_COUNT; ++s )
    {
        CSide& side = m_sides[ s ];
        if ( GUCEF_NULL == side.m_model )
            continue;
        const Float32 along = CSurfaceInspectionJob::SIDE_SOURCE == s ? -distance : distance;
        side.m_offset[ 0 ] = along * right[ 0 ] - middle.x;
        side.m_offset[ 1 ] = box.IsEmpty() ? 0.0f : -box.min.y;
        side.m_offset[ 2 ] = along * right[ 1 ] - middle.z;
        MATH::CTTransform3D< Float32 > place;
        place.position.x = side.m_base[ 0 ] + side.m_offset[ 0 ];
        place.position.y = side.m_base[ 1 ] + side.m_offset[ 1 ];
        place.position.z = side.m_base[ 2 ] + side.m_offset[ 2 ];
        side.m_model->SetOwnTransform( place, side.m_scale );
        side.m_model->SetVisible( IsSeen( s ) );
    }
    m_stage.MarkDirty();
}

/*-------------------------------------------------------------------------*/

void
CSurfaceInspectionView::GetOffset( CSurfaceInspectionJob::ESide side, Float32& x, Float32& y, Float32& z ) const
{GUCEF_TRACE;

    x = m_sides[ side ].m_offset[ 0 ];
    y = m_sides[ side ].m_offset[ 1 ];
    z = m_sides[ side ].m_offset[ 2 ];
}

/*-------------------------------------------------------------------------*/

void
CSurfaceInspectionView::GetBoundingSphere( COrbitController::SVector3& center, Float32& radius ) const
{GUCEF_TRACE;

    const TBox::TVector half = GetSharedBox().GetHalfExtents();
    const Float32 around = sqrtf( half.x * half.x + half.z * half.z );
    const Float32 aside = IsSideBySide() ? 2.12f * around : around;
    center = COrbitController::SVector3( 0.0f, half.y, 0.0f );
    radius = std::max( 0.001f, sqrtf( aside * aside + half.y * half.y ) );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
