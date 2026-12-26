/*
 *  gucefGUI: GUCEF module providing a uniform interface towards GUI backends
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

#include "gucefGUI_CSyntheticPointer.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUI {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CSyntheticPointer::CSyntheticPointer( void )
    : m_defaultModel()
    , m_motionModel( &m_defaultModel )
    , m_x( 0 )
    , m_y( 0 )
    , m_samples()
    , m_nextSampleIndex( 0 )
    , m_plannedSpeed( 1.0f )
    , m_elapsedMs( 0.0 )
    , m_moving( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSyntheticPointer::~CSyntheticPointer()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CSyntheticPointer::SetMotionModel( CPointerMotionModel* model )
{GUCEF_TRACE;

    m_motionModel = ( GUCEF_NULL != model ) ? model : &m_defaultModel;
}

/*-------------------------------------------------------------------------*/

CPointerMotionModel*
CSyntheticPointer::GetMotionModel( void ) const
{GUCEF_TRACE;

    return m_motionModel;
}

/*-------------------------------------------------------------------------*/

void
CSyntheticPointer::SetPosition( Int32 x, Int32 y )
{GUCEF_TRACE;

    m_x = x;
    m_y = y;
}

/*-------------------------------------------------------------------------*/

Int32
CSyntheticPointer::GetX( void ) const
{GUCEF_TRACE;

    return m_x;
}

/*-------------------------------------------------------------------------*/

Int32
CSyntheticPointer::GetY( void ) const
{GUCEF_TRACE;

    return m_y;
}

/*-------------------------------------------------------------------------*/

void
CSyntheticPointer::PlanMoveTo( Int32 toX               ,
                               Int32 toY               ,
                               UInt32 targetWidth      ,
                               UInt32 seed             ,
                               Float32 speedMultiplier ,
                               bool skipPresentation   )
{GUCEF_TRACE;

    m_plannedSpeed = speedMultiplier > 0.0f ? speedMultiplier : 1.0f;
    m_elapsedMs = 0.0;
    m_nextSampleIndex = 0;
    m_samples.clear();

    m_motionModel->PlanPath( m_x, m_y, toX, toY, targetWidth, seed, m_plannedSpeed, skipPresentation, m_samples );
    m_moving = !m_samples.empty();
}

/*-------------------------------------------------------------------------*/

bool
CSyntheticPointer::Advance( UInt32 deltaMs                 ,
                            Float32 currentSpeedMultiplier ,
                            bool skipPresentation          ,
                            Int32& outX                    ,
                            Int32& outY                    )
{GUCEF_TRACE;

    if ( !m_moving || m_samples.empty() )
        return false;

    if ( skipPresentation )
    {
        const CPointerMotionModel::SMotionSample& last = m_samples.back();
        m_x = last.x;
        m_y = last.y;
        outX = m_x;
        outY = m_y;
        m_nextSampleIndex = (UInt32) m_samples.size();
        m_moving = false;
        return true;
    }

    const Float32 effectiveSpeed = currentSpeedMultiplier > 0.0f ? currentSpeedMultiplier : 1.0f;
    const Float64 speedRatio = (Float64) effectiveSpeed / (Float64) m_plannedSpeed;
    m_elapsedMs += (Float64) deltaMs * speedRatio;

    bool moved = false;
    while ( m_nextSampleIndex < (UInt32) m_samples.size() &&
            (Float64) m_samples[ m_nextSampleIndex ].timeMs <= m_elapsedMs )
    {
        m_x = m_samples[ m_nextSampleIndex ].x;
        m_y = m_samples[ m_nextSampleIndex ].y;
        outX = m_x;
        outY = m_y;
        moved = true;
        ++m_nextSampleIndex;
    }

    if ( m_nextSampleIndex >= (UInt32) m_samples.size() )
        m_moving = false;

    return moved;
}

/*-------------------------------------------------------------------------*/

bool
CSyntheticPointer::IsMoving( void ) const
{GUCEF_TRACE;

    return m_moving;
}

/*-------------------------------------------------------------------------*/

void
CSyntheticPointer::CancelMove( void )
{GUCEF_TRACE;

    m_samples.clear();
    m_nextSampleIndex = 0;
    m_elapsedMs = 0.0;
    m_moving = false;
}

/*-------------------------------------------------------------------------*/

const CPointerMotionModel::TMotionSampleVector&
CSyntheticPointer::GetPlannedSamples( void ) const
{GUCEF_TRACE;

    return m_samples;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
