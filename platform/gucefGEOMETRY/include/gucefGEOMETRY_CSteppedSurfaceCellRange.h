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

#ifndef GUCEF_GEOMETRY_CSTEPPEDSURFACECELLRANGE_H
#define GUCEF_GEOMETRY_CSTEPPEDSURFACECELLRANGE_H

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

/** What belongs to one cell in the level 0 meshes of a CSteppedSurfaceMesh */
class GUCEF_GEOMETRY_PUBLIC_CPP CSteppedSurfaceCellRange
{
    public:

    CSteppedSurfaceCellRange( void )
        : m_groundFirstIndex( 0 )
        , m_groundIndexCount( 0 )
        , m_wallFirstIndex( 0 )
        , m_wallIndexCount( 0 )
        , m_surfaceType( 0 )
    {
        for ( UInt32 n=0; n<3; ++n )
        {
            m_low[ n ] = 0.0f;
            m_high[ n ] = 0.0f;
        }
    }

    GUCEF_GEOMETRY_FORCE_INLINE UInt32 GetGroundFirstIndex( void ) const { return m_groundFirstIndex; }
    GUCEF_GEOMETRY_FORCE_INLINE void SetGroundFirstIndex( UInt32 value ) { m_groundFirstIndex = value; }

    GUCEF_GEOMETRY_FORCE_INLINE UInt32 GetGroundIndexCount( void ) const { return m_groundIndexCount; }    /**< 0 for a cell without ground */
    GUCEF_GEOMETRY_FORCE_INLINE void SetGroundIndexCount( UInt32 value ) { m_groundIndexCount = value; }

    GUCEF_GEOMETRY_FORCE_INLINE UInt32 GetWallFirstIndex( void ) const { return m_wallFirstIndex; }
    GUCEF_GEOMETRY_FORCE_INLINE void SetWallFirstIndex( UInt32 value ) { m_wallFirstIndex = value; }

    GUCEF_GEOMETRY_FORCE_INLINE UInt32 GetWallIndexCount( void ) const { return m_wallIndexCount; }    /**< the walls that go down from this cell */
    GUCEF_GEOMETRY_FORCE_INLINE void SetWallIndexCount( UInt32 value ) { m_wallIndexCount = value; }

    GUCEF_GEOMETRY_FORCE_INLINE UInt8 GetSurfaceType( void ) const { return m_surfaceType; }
    GUCEF_GEOMETRY_FORCE_INLINE void SetSurfaceType( UInt8 value ) { m_surfaceType = value; }

    /** The corners of the box around the ground and the walls of the cell, 3 values each */
    GUCEF_GEOMETRY_FORCE_INLINE const Float32* GetLow( void ) const { return m_low; }
    GUCEF_GEOMETRY_FORCE_INLINE const Float32* GetHigh( void ) const { return m_high; }

    /** Makes the box larger where the position is outside of it, or with 'isFirst' starts it there */
    GUCEF_GEOMETRY_FORCE_INLINE void AddToBox( const Float32* position, bool isFirst )
    {
        for ( UInt32 axis=0; axis<3; ++axis )
        {
            if ( isFirst || position[ axis ] < m_low[ axis ] )
                m_low[ axis ] = position[ axis ];
            if ( isFirst || position[ axis ] > m_high[ axis ] )
                m_high[ axis ] = position[ axis ];
        }
    }

    private:

    Float32 m_low[ 3 ];
    Float32 m_high[ 3 ];
    UInt32 m_groundFirstIndex;
    UInt32 m_groundIndexCount;
    UInt32 m_wallFirstIndex;
    UInt32 m_wallIndexCount;
    UInt8 m_surfaceType;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GEOMETRY */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GEOMETRY_CSTEPPEDSURFACECELLRANGE_H ? */
