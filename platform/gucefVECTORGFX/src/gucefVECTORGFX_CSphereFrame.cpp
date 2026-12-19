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

#ifndef GUCEF_VECTORGFX_SPHEREFUNCTIONS_H
#include "gucefVECTORGFX_SphereFunctions.h"
#define GUCEF_VECTORGFX_SPHEREFUNCTIONS_H
#endif /* GUCEF_VECTORGFX_SPHEREFUNCTIONS_H ? */

#include "gucefVECTORGFX_CSphereFrame.h"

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

CSphereFrame::CSphereFrame( void )
    : m_instance() ,
      m_turn( 0.0 ) ,
      m_lightsOn( false ) ,
      m_supersampling( 1 ) ,
      m_r( 0.0 ) ,
      m_fineSize( 0 ) ,
      m_size( 0 ) ,
      m_half( 0.0 ) ,
      m_maxFrequency( 0.0 ) ,
      m_view() ,
      m_lightOnSphere( 0.0, 0.0, 1.0 ) ,
      m_cloudFrame() ,
      m_hueShift() ,
      m_pixelStart() ,
      m_pixels() ,
      m_glowStart() ,
      m_glow() ,
      m_geometryOf( GUCEF_NULL ) ,
      m_geometryGeneration( 0 ) ,
      m_geometryR( 0.0 ) ,
      m_geometryFine( 0 ) ,
      m_geometryBuilds( 0 ) ,
      m_fast() ,
      m_fastBuilds( 0 ) ,
      m_fastHeight( 0 ) ,
      m_surfaceTurns( 0.0 ) ,
      m_cloudTurns( 0.0 ) ,
      m_geometrySupersampling( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

UInt32
CSphereFrame::GetSize( void ) const
{GUCEF_TRACE;

    return m_size;
}

/*-------------------------------------------------------------------------*/

UInt32
CSphereFrame::GetSupersampling( void ) const
{GUCEF_TRACE;

    return m_supersampling;
}

/*-------------------------------------------------------------------------*/

Float64
CSphereFrame::GetCentre( void ) const
{GUCEF_TRACE;

    return 0 == m_supersampling ? 0.0 : m_half / (Float64) m_supersampling;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
