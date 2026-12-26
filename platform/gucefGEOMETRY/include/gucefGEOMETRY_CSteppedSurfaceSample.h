/*
 *  gucefGEOMETRY: GUCEF module providing geometry: shapes, spaces and spatial queries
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

#ifndef GUCEF_GEOMETRY_CSTEPPEDSURFACESAMPLE_H
#define GUCEF_GEOMETRY_CSTEPPEDSURFACESAMPLE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GEOMETRY_MACROS_H
#include "gucefGEOMETRY_macros.h"
#define GUCEF_GEOMETRY_MACROS_H
#endif /* GUCEF_GEOMETRY_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GEOMETRY {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The value of the ground of a CSteppedSurfaceShape at one place */
class GUCEF_GEOMETRY_PUBLIC_CPP CSteppedSurfaceSample
{
    public:

    CSteppedSurfaceSample( void )
        : m_height( 0.0f )
        , m_base( 0.0f )
        , m_slopeX( 0.0f )
        , m_slopeZ( 0.0f )
    {
    }

    GUCEF_GEOMETRY_FORCE_INLINE Float32 GetHeight( void ) const { return m_height; }    /**< smooth height with relief */
    GUCEF_GEOMETRY_FORCE_INLINE void SetHeight( Float32 value ) { m_height = value; }

    GUCEF_GEOMETRY_FORCE_INLINE Float32 GetBase( void ) const { return m_base; }    /**< bilinear height of the cells */
    GUCEF_GEOMETRY_FORCE_INLINE void SetBase( Float32 value ) { m_base = value; }

    GUCEF_GEOMETRY_FORCE_INLINE Float32 GetSlopeX( void ) const { return m_slopeX; }
    GUCEF_GEOMETRY_FORCE_INLINE void SetSlopeX( Float32 value ) { m_slopeX = value; }

    GUCEF_GEOMETRY_FORCE_INLINE Float32 GetSlopeZ( void ) const { return m_slopeZ; }
    GUCEF_GEOMETRY_FORCE_INLINE void SetSlopeZ( Float32 value ) { m_slopeZ = value; }

    GUCEF_GEOMETRY_FORCE_INLINE void Set( Float32 height, Float32 base, Float32 slopeX, Float32 slopeZ )
    {
        m_height = height;
        m_base = base;
        m_slopeX = slopeX;
        m_slopeZ = slopeZ;
    }

    GUCEF_GEOMETRY_FORCE_INLINE void Add( Float32 height, Float32 base, Float32 slopeX, Float32 slopeZ )
    {
        m_height += height;
        m_base += base;
        m_slopeX += slopeX;
        m_slopeZ += slopeZ;
    }

    GUCEF_GEOMETRY_FORCE_INLINE void Scale( Float32 factor )
    {
        m_height *= factor;
        m_base *= factor;
        m_slopeX *= factor;
        m_slopeZ *= factor;
    }

    private:

    Float32 m_height;
    Float32 m_base;
    Float32 m_slopeX;
    Float32 m_slopeZ;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GEOMETRY */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GEOMETRY_CSTEPPEDSURFACESAMPLE_H ? */
