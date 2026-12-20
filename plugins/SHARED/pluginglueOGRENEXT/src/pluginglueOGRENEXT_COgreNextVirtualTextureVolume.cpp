/*
 *  pluginglueOGRENEXT: Support library of the OgreNext plugin set: OgreNext Root setup, log, plugin loading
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

#include <math.h>
#include <algorithm>

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTVIRTUALTEXTUREVOLUME_H
#include "pluginglueOGRENEXT_COgreNextVirtualTextureVolume.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTVIRTUALTEXTUREVOLUME_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTVIRTUALTEXTUREVOLUME_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

COgreNextVirtualTextureVolume::COgreNextVirtualTextureVolume( void )
    : m_corner( Ogre::Vector3::ZERO )
    , m_orientation( Ogre::Quaternion::IDENTITY )
    , m_size( Ogre::Vector3::UNIT_SCALE )
    , m_levelCount( 4 )
    , m_resolution( 1024 )
    , m_granularity( 1 )
    , m_wantedFirstSide( 0.0f )
{GUCEF_TRACE;

    Invalidate();
}

/*-------------------------------------------------------------------------*/

void
COgreNextVirtualTextureVolume::SetBox( const Ogre::Vector3& corner, const Ogre::Quaternion& orientation, const Ogre::Vector3& size )
{GUCEF_TRACE;

    m_corner = corner;
    m_orientation = orientation;
    m_size.x = std::max( (Ogre::Real) fabs( size.x ), (Ogre::Real) 1.0e-3 );
    m_size.y = std::max( (Ogre::Real) fabs( size.y ), (Ogre::Real) 1.0e-3 );
    m_size.z = std::max( (Ogre::Real) fabs( size.z ), (Ogre::Real) 1.0e-3 );
    Invalidate();
}

/*-------------------------------------------------------------------------*/

void
COgreNextVirtualTextureVolume::SetLevels( UInt32 levelCount, UInt32 resolution, Float32 firstLevelSide )
{GUCEF_TRACE;

    m_levelCount = std::max( (UInt32) 1, std::min( levelCount, (UInt32) MaxLevels ) );
    m_resolution = MinResolution;
    while ( m_resolution < resolution && m_resolution < MaxResolution )
        m_resolution *= 2;
    m_wantedFirstSide = std::max( firstLevelSide, 0.0f );
    m_granularity = std::min( m_granularity, m_resolution );
    Invalidate();
}

/*-------------------------------------------------------------------------*/

void
COgreNextVirtualTextureVolume::SetGranularity( UInt32 texels )
{GUCEF_TRACE;

    m_granularity = 1;
    while ( m_granularity < texels && m_granularity < m_resolution )
        m_granularity *= 2;
    Invalidate();
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextVirtualTextureVolume::GetGranularity( void ) const
{GUCEF_TRACE;

    return m_granularity;
}

/*-------------------------------------------------------------------------*/

const Ogre::Vector3&
COgreNextVirtualTextureVolume::GetCorner( void ) const
{GUCEF_TRACE;

    return m_corner;
}

/*-------------------------------------------------------------------------*/

const Ogre::Quaternion&
COgreNextVirtualTextureVolume::GetOrientation( void ) const
{GUCEF_TRACE;

    return m_orientation;
}

/*-------------------------------------------------------------------------*/

const Ogre::Vector3&
COgreNextVirtualTextureVolume::GetSize( void ) const
{GUCEF_TRACE;

    return m_size;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextVirtualTextureVolume::GetLevelCount( void ) const
{GUCEF_TRACE;

    return m_levelCount;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextVirtualTextureVolume::GetResolution( void ) const
{GUCEF_TRACE;

    return m_resolution;
}

/*-------------------------------------------------------------------------*/

Float32
COgreNextVirtualTextureVolume::GetLevelSide( UInt32 level ) const
{GUCEF_TRACE;

    const Float32 first = m_wantedFirstSide > 0.0f ? m_wantedFirstSide : (Float32) std::max( m_size.x, m_size.z ) / (Float32) ( 1u << ( m_levelCount - 1 ) );
    return first * (Float32) ( 1u << level );
}

/*-------------------------------------------------------------------------*/

Float32
COgreNextVirtualTextureVolume::GetTexelSize( UInt32 level ) const
{GUCEF_TRACE;

    return GetLevelSide( level ) / (Float32) m_resolution;
}

/*-------------------------------------------------------------------------*/

Ogre::Vector3
COgreNextVirtualTextureVolume::ToLocal( const Ogre::Vector3& world ) const
{GUCEF_TRACE;

    return m_orientation.Inverse() * ( world - m_corner );
}

/*-------------------------------------------------------------------------*/

Ogre::Vector3
COgreNextVirtualTextureVolume::ToWorld( const Ogre::Vector3& local ) const
{GUCEF_TRACE;

    return m_corner + m_orientation * local;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextVirtualTextureVolume::IsLevelDrawn( UInt32 level ) const
{GUCEF_TRACE;

    return level < m_levelCount && m_levels[ level ].isDrawn;
}

/*-------------------------------------------------------------------------*/

void
COgreNextVirtualTextureVolume::GetLevelOrigin( UInt32 level, Int32 origin[ 2 ] ) const
{GUCEF_TRACE;

    origin[ 0 ] = m_levels[ level ].origin[ 0 ];
    origin[ 1 ] = m_levels[ level ].origin[ 1 ];
}

/*-------------------------------------------------------------------------*/

void
COgreNextVirtualTextureVolume::Invalidate( void )
{GUCEF_TRACE;

    for ( UInt32 l=0; l<MaxLevels; ++l )
    {
        CLevel& level = m_levels[ l ];
        level.isDrawn = level.isDirty = false;
        for ( UInt32 a=0; a<2; ++a )
            level.origin[ a ] = level.dirtyFrom[ a ] = level.dirtyTo[ a ] = 0;
    }
}

/*-------------------------------------------------------------------------*/

void
COgreNextVirtualTextureVolume::Invalidate( const Ogre::Vector3& minimum, const Ogre::Vector3& maximum )
{GUCEF_TRACE;

    Ogre::Vector3 from( Ogre::Vector3::ZERO ), to( Ogre::Vector3::ZERO );
    for ( UInt32 c=0; c<8; ++c )
    {
        const Ogre::Vector3 local = ToLocal( Ogre::Vector3( 0 != ( c & 1 ) ? maximum.x : minimum.x, 0 != ( c & 2 ) ? maximum.y : minimum.y, 0 != ( c & 4 ) ? maximum.z : minimum.z ) );
        if ( 0 == c )
            from = to = local;
        from.makeFloor( local );
        to.makeCeil( local );
    }
    if ( to.y < 0.0f || from.y > m_size.y )
        return;
    for ( UInt32 l=0; l<m_levelCount; ++l )
    {
        CLevel& level = m_levels[ l ];
        if ( !level.isDrawn )
            continue;
        const Float32 texel = GetTexelSize( l );
        const Float32 low[ 2 ] = { (Float32) from.x / texel, (Float32) from.z / texel };
        const Float32 high[ 2 ] = { (Float32) to.x / texel, (Float32) to.z / texel };
        Int32 first[ 2 ], end[ 2 ];
        bool isInside = true;
        for ( UInt32 a=0; a<2; ++a )
        {
            const Float32 origin = (Float32) level.origin[ a ];
            const Float32 last = origin + (Float32) m_resolution;
            const Float32 grain = (Float32) m_granularity;
            first[ a ] = (Int32) floorf( std::max( origin, std::min( low[ a ], last ) ) / grain ) * (Int32) m_granularity;
            end[ a ] = (Int32) ceilf( std::max( origin, std::min( high[ a ], last ) ) / grain ) * (Int32) m_granularity;
            isInside = isInside && first[ a ] < end[ a ];
        }
        if ( !isInside )
            continue;
        for ( UInt32 a=0; a<2; ++a )
        {
            level.dirtyFrom[ a ] = level.isDirty ? std::min( level.dirtyFrom[ a ], first[ a ] ) : first[ a ];
            level.dirtyTo[ a ] = level.isDirty ? std::max( level.dirtyTo[ a ], end[ a ] ) : end[ a ];
        }
        level.isDirty = true;
    }
}

/*-------------------------------------------------------------------------*/

void
COgreNextVirtualTextureVolume::GetTargetOrigin( UInt32 level, const Ogre::Vector3& cameraLocal, Int32 origin[ 2 ] ) const
{GUCEF_TRACE;

    const Float32 side = GetLevelSide( level );
    const Int32 stepTexels = std::max( (Int32) OriginStep, (Int32) m_granularity );
    const Float32 step = GetTexelSize( level ) * (Float32) stepTexels;
    const Float32 camera[ 2 ] = { (Float32) cameraLocal.x, (Float32) cameraLocal.z };
    const Float32 size[ 2 ] = { (Float32) m_size.x, (Float32) m_size.z };
    for ( UInt32 a=0; a<2; ++a )
    {
        const Float32 last = size[ a ] - side;
        const Float32 start = camera[ a ] - side * 0.5f;
        // the square stays over the box: at its far border it ends behind it, never before it
        if ( last <= 0.0f || start <= 0.0f )
            origin[ a ] = 0;
        else
        if ( start >= last )
            origin[ a ] = (Int32) ceilf( last / step ) * stepTexels;
        else
            origin[ a ] = (Int32) floorf( start / step ) * stepTexels;
    }
}

/*-------------------------------------------------------------------------*/

void
COgreNextVirtualTextureVolume::AddRegion( UInt32 level, Int32 fromX, Int32 fromZ, Int32 toX, Int32 toZ, TRegionVector& regions )
{GUCEF_TRACE;

    if ( fromX >= toX || fromZ >= toZ )
        return;
    CRegion region;
    region.level = level;
    region.x = fromX;
    region.z = fromZ;
    region.width = (UInt32) ( toX - fromX );
    region.depth = (UInt32) ( toZ - fromZ );
    regions.push_back( region );
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextVirtualTextureVolume::Move( const Ogre::Vector3& camera, UInt32 maxLevels, TRegionVector& regions )
{GUCEF_TRACE;

    regions.clear();
    const Ogre::Vector3 local = ToLocal( camera );
    const Int32 count = (Int32) m_resolution;
    UInt32 moved = 0;
    for ( UInt32 l=0; l<m_levelCount && moved<maxLevels; ++l )
    {
        CLevel& level = m_levels[ l ];
        Int32 origin[ 2 ];
        GetTargetOrigin( l, local, origin );
        const Int32 dx = origin[ 0 ] - level.origin[ 0 ];
        const Int32 dz = origin[ 1 ] - level.origin[ 1 ];
        if ( level.isDrawn && !level.isDirty && 0 == dx && 0 == dz )
            continue;
        ++moved;
        const Int32 endX = origin[ 0 ] + count;
        const Int32 endZ = origin[ 1 ] + count;
        if ( !level.isDrawn || abs( dx ) >= count || abs( dz ) >= count )
            AddRegion( l, origin[ 0 ], origin[ 1 ], endX, endZ, regions );
        else
        {
            // the columns that come in, then the rows without them
            const Int32 keptFrom[ 2 ] = { std::max( origin[ 0 ], level.origin[ 0 ] ), std::max( origin[ 1 ], level.origin[ 1 ] ) };
            const Int32 keptTo[ 2 ] = { std::min( endX, level.origin[ 0 ] + count ), std::min( endZ, level.origin[ 1 ] + count ) };
            AddRegion( l, origin[ 0 ], origin[ 1 ], keptFrom[ 0 ], endZ, regions );
            AddRegion( l, keptTo[ 0 ], origin[ 1 ], endX, endZ, regions );
            AddRegion( l, keptFrom[ 0 ], origin[ 1 ], keptTo[ 0 ], keptFrom[ 1 ], regions );
            AddRegion( l, keptFrom[ 0 ], keptTo[ 1 ], keptTo[ 0 ], endZ, regions );
            if ( level.isDirty )
                AddRegion( l, std::max( level.dirtyFrom[ 0 ], keptFrom[ 0 ] ), std::max( level.dirtyFrom[ 1 ], keptFrom[ 1 ] ), std::min( level.dirtyTo[ 0 ], keptTo[ 0 ] ), std::min( level.dirtyTo[ 1 ], keptTo[ 1 ] ), regions );
        }
        level.origin[ 0 ] = origin[ 0 ];
        level.origin[ 1 ] = origin[ 1 ];
        level.isDrawn = true;
        level.isDirty = false;
    }
    return moved;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRENEXT */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */
