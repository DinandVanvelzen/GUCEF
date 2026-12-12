/*
 *  gucefVECTORGFX: GUCEF module providing vector graphics: shapes, paints, rasterizing and drawings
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

#ifndef GUCEF_VECTORGFX_CSPHERERENDERQUEUE_H
#include "gucefVECTORGFX_CSphereRenderQueue.h"
#define GUCEF_VECTORGFX_CSPHERERENDERQUEUE_H
#endif /* GUCEF_VECTORGFX_CSPHERERENDERQUEUE_H ? */

#include "gucefVECTORGFX_CSphereRenderWorker.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VECTORGFX {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CSphereRenderWorker::CSphereRenderWorker( CSphereRenderQueue& queue )
    : MT::CActiveObject()
    , m_queue( queue )
    , m_scratch()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSphereRenderWorker::~CSphereRenderWorker()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const MT::CILockable*
CSphereRenderWorker::AsLockable( void ) const
{GUCEF_TRACE;

    return this;
}

/*-------------------------------------------------------------------------*/

bool
CSphereRenderWorker::OnThreadStart( void* taskdata )
{GUCEF_TRACE;

    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSphereRenderWorker::OnThreadCycle( void* taskdata )
{GUCEF_TRACE;

    return !m_queue.RunTask( m_scratch );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
