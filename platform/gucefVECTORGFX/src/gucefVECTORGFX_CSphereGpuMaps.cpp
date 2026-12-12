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

#include "gucefVECTORGFX_CSphereGpuMaps.h"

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

CSphereGpuMaps::CSphereGpuMaps( void )
    : m_faceSize( 0 )
    , m_levelCount( 0 )
    , m_textures(  )
    , m_ranges(  )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CSphereGpuMaps::SetFaceSize( UInt32 faceSize )
{GUCEF_TRACE;

    m_faceSize = faceSize;
}

/*-------------------------------------------------------------------------*/

UInt32
CSphereGpuMaps::GetFaceSize( void ) const
{GUCEF_TRACE;

    return m_faceSize;
}

/*-------------------------------------------------------------------------*/

void
CSphereGpuMaps::SetLevelCount( UInt32 levelCount )
{GUCEF_TRACE;

    m_levelCount = levelCount;
}

/*-------------------------------------------------------------------------*/

UInt32
CSphereGpuMaps::GetLevelCount( void ) const
{GUCEF_TRACE;

    return m_levelCount;
}

/*-------------------------------------------------------------------------*/

void
CSphereGpuMaps::SetTextures( const TTextureVector& textures )
{GUCEF_TRACE;

    m_textures = textures;
}

/*-------------------------------------------------------------------------*/

const CSphereGpuMaps::TTextureVector&
CSphereGpuMaps::GetTextures( void ) const
{GUCEF_TRACE;

    return m_textures;
}

/*-------------------------------------------------------------------------*/

CSphereGpuMaps::TTextureVector&
CSphereGpuMaps::GetTextures( void )
{GUCEF_TRACE;

    return m_textures;
}

/*-------------------------------------------------------------------------*/

void
CSphereGpuMaps::SetRanges( const TFloat32Vector& ranges )
{GUCEF_TRACE;

    m_ranges = ranges;
}

/*-------------------------------------------------------------------------*/

const CSphereGpuMaps::TFloat32Vector&
CSphereGpuMaps::GetRanges( void ) const
{GUCEF_TRACE;

    return m_ranges;
}

/*-------------------------------------------------------------------------*/

CSphereGpuMaps::TFloat32Vector&
CSphereGpuMaps::GetRanges( void )
{GUCEF_TRACE;

    return m_ranges;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
