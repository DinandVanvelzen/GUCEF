/*
 *  AssetWorkbenchLib: the preparation of the surface for weight painting, on a thread of a pool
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

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#include "AssetWorkbenchLib_CWeightPaintPrepareJob.h"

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

CWeightPaintPrepareJob::CWeightPaintPrepareJob( CWeightPaintSurface* surface )
    : CIAssetLoadJob()
    , m_surface( surface )
    , m_problem()
    , m_durationInMs( 0.0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CWeightPaintPrepareJob::~CWeightPaintPrepareJob()
{GUCEF_TRACE;

    GUCEF_DELETE m_surface;
    m_surface = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CWeightPaintPrepareJob::Prepare( CAssetLoadControl& control )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_surface || control.IsCancelled() )
        return false;
    const UInt64 start = MT::PrecisionTickCount();
    const bool built = m_surface->Build( m_problem );
    m_durationInMs = MT::PrecisionTimerTicksToMs( MT::PrecisionTickCount() - start );
    return built && !control.IsCancelled();
}

/*-------------------------------------------------------------------------*/

CIAssetLoadJob::EStepResult
CWeightPaintPrepareJob::Step( void )
{GUCEF_TRACE;

    // the tool takes the surface when the job has ended
    return STEP_DONE;
}

/*-------------------------------------------------------------------------*/

void
CWeightPaintPrepareJob::Discard( void )
{GUCEF_TRACE;

    GUCEF_DELETE m_surface;
    m_surface = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CWeightPaintPrepareJob::GetProblem( void ) const
{GUCEF_TRACE;

    return m_problem;
}

/*-------------------------------------------------------------------------*/

CWeightPaintSurface*
CWeightPaintPrepareJob::TakeSurface( void )
{GUCEF_TRACE;

    CWeightPaintSurface* surface = m_surface;
    m_surface = GUCEF_NULL;
    return surface;
}

/*-------------------------------------------------------------------------*/

Float64
CWeightPaintPrepareJob::GetDurationInMs( void ) const
{GUCEF_TRACE;

    return m_durationInMs;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
