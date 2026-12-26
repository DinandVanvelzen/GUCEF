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

#ifndef GUCEF_GEOMETRY_CSTEPPEDSURFACECELL_H
#define GUCEF_GEOMETRY_CSTEPPEDSURFACECELL_H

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

/** One cell of a CSteppedSurfaceShape: a copy of what the view has, with the slopes at its corners */
class GUCEF_GEOMETRY_PUBLIC_CPP CSteppedSurfaceCell
{
    public:

    CSteppedSurfaceCell( void )
        : m_liquidHeight( 0.0f )
        , m_hasGround( false )
        , m_liquidType( 0 )
        , m_liquidDirection( 0 )
        , m_surfaceType( 0 )
    {
        for ( UInt32 n=0; n<4; ++n )
        {
            m_height[ n ] = 0.0f;
            m_slopeX[ n ] = 0.0f;
            m_slopeZ[ n ] = 0.0f;
        }
    }

    GUCEF_GEOMETRY_FORCE_INLINE Float32 GetHeight( UInt32 index ) const { return m_height[ index ]; }
    GUCEF_GEOMETRY_FORCE_INLINE void SetHeight( UInt32 index, Float32 value ) { m_height[ index ] = value; }
    GUCEF_GEOMETRY_FORCE_INLINE const Float32* GetHeights( void ) const { return m_height; }

    GUCEF_GEOMETRY_FORCE_INLINE Float32 GetSlopeX( UInt32 index ) const { return m_slopeX[ index ]; }
    GUCEF_GEOMETRY_FORCE_INLINE void SetSlopeX( UInt32 index, Float32 value ) { m_slopeX[ index ] = value; }
    GUCEF_GEOMETRY_FORCE_INLINE const Float32* GetSlopesX( void ) const { return m_slopeX; }

    GUCEF_GEOMETRY_FORCE_INLINE Float32 GetSlopeZ( UInt32 index ) const { return m_slopeZ[ index ]; }
    GUCEF_GEOMETRY_FORCE_INLINE void SetSlopeZ( UInt32 index, Float32 value ) { m_slopeZ[ index ] = value; }
    GUCEF_GEOMETRY_FORCE_INLINE const Float32* GetSlopesZ( void ) const { return m_slopeZ; }

    GUCEF_GEOMETRY_FORCE_INLINE Float32 GetLiquidHeight( void ) const { return m_liquidHeight; }
    GUCEF_GEOMETRY_FORCE_INLINE void SetLiquidHeight( Float32 value ) { m_liquidHeight = value; }

    GUCEF_GEOMETRY_FORCE_INLINE bool HasGround( void ) const { return m_hasGround; }
    GUCEF_GEOMETRY_FORCE_INLINE void SetHasGround( bool value ) { m_hasGround = value; }

    GUCEF_GEOMETRY_FORCE_INLINE UInt8 GetLiquidType( void ) const { return m_liquidType; }    /**< 0 for no liquid */
    GUCEF_GEOMETRY_FORCE_INLINE void SetLiquidType( UInt8 value ) { m_liquidType = value; }

    GUCEF_GEOMETRY_FORCE_INLINE UInt8 GetLiquidDirection( void ) const { return m_liquidDirection; }
    GUCEF_GEOMETRY_FORCE_INLINE void SetLiquidDirection( UInt8 value ) { m_liquidDirection = value; }

    GUCEF_GEOMETRY_FORCE_INLINE UInt8 GetSurfaceType( void ) const { return m_surfaceType; }
    GUCEF_GEOMETRY_FORCE_INLINE void SetSurfaceType( UInt8 value ) { m_surfaceType = value; }

    private:

    Float32 m_height[ 4 ];
    Float32 m_slopeX[ 4 ];
    Float32 m_slopeZ[ 4 ];
    Float32 m_liquidHeight;
    bool m_hasGround;
    UInt8 m_liquidType;
    UInt8 m_liquidDirection;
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

#endif /* GUCEF_GEOMETRY_CSTEPPEDSURFACECELL_H ? */
