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

#ifndef GUCEF_GEOMETRY_CSTEPPEDSURFACEHIT_H
#define GUCEF_GEOMETRY_CSTEPPEDSURFACEHIT_H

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

/** Which cell a point belongs to, filled by the queries of CSteppedSurfaceQuery */
class GUCEF_GEOMETRY_PUBLIC_CPP CSteppedSurfaceHit
{
    public:

    CSteppedSurfaceHit( void )
        : m_cellX( 0 )
        , m_cellZ( 0 )
        , m_surfaceType( 0 )
        , m_surfaceKind( 0 )
    {
    }

    GUCEF_GEOMETRY_FORCE_INLINE Int32 GetCellX( void ) const { return m_cellX; }    /**< for a wall the cell it goes down from */
    GUCEF_GEOMETRY_FORCE_INLINE void SetCellX( Int32 value ) { m_cellX = value; }

    GUCEF_GEOMETRY_FORCE_INLINE Int32 GetCellZ( void ) const { return m_cellZ; }
    GUCEF_GEOMETRY_FORCE_INLINE void SetCellZ( Int32 value ) { m_cellZ = value; }

    GUCEF_GEOMETRY_FORCE_INLINE UInt8 GetSurfaceType( void ) const { return m_surfaceType; }
    GUCEF_GEOMETRY_FORCE_INLINE void SetSurfaceType( UInt8 value ) { m_surfaceType = value; }

    GUCEF_GEOMETRY_FORCE_INLINE UInt8 GetSurfaceKind( void ) const { return m_surfaceKind; }    /**< a CSteppedSurfaceQuery::ESurfaceKind */
    GUCEF_GEOMETRY_FORCE_INLINE void SetSurfaceKind( UInt8 value ) { m_surfaceKind = value; }

    private:

    Int32 m_cellX;
    Int32 m_cellZ;
    UInt8 m_surfaceType;
    UInt8 m_surfaceKind;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GEOMETRY */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GEOMETRY_CSTEPPEDSURFACEHIT_H ? */
