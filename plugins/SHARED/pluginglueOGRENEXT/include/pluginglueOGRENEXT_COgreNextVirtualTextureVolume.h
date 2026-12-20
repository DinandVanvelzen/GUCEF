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

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTVIRTUALTEXTUREVOLUME_H
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTVIRTUALTEXTUREVOLUME_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgreMatrix3.h"
#include "OgreQuaternion.h"
#include "OgreVector3.h"

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H
#include "pluginglueOGRENEXT_macros.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H ? */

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
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The levels of a runtime virtual texture (COgreNextRuntimeVirtualTexture) over a box: which texels of which level are to be drawn when the camera moves. It
 *  uses no graphics card.
 *
 *  The box has its corner at 'corner', is turned by 'orientation' and 'size' long along its axes; y is up in it. A local place is in metres from the corner along those axes.
 *
 *  The levels are squares over x and z around the camera, each with 'resolution' x 'resolution' texels; level l is the side of the first level times 2^l
 *  wide. The texels of a level are a fixed grid: texel ( i, k ) begins at the local place ( i, k ) times GetTexelSize(). A level holds those from GetLevelOrigin() on, and
 *  texel ( i, k ) is in its texture at ( i mod resolution, k mod resolution ). When the camera moves, the texels that stay in the square keep their place and only those that come
 *  in are drawn. The origins move in steps of OriginStep texels, or of the granularity when that is larger: the regions to be drawn begin and end at its multiples, so that
 *  mipmaps and compressed blocks belong to one region.
 */
class GUCEF_PLUGINGLUE_OGRENEXT_EXPORT_CPP COgreNextVirtualTextureVolume
{
    public:

    enum ELimits
    {
        MaxLevels = 8,
        OriginStep = 8,
        MinResolution = 16,
        MaxResolution = 4096
    };

    /** Texels of the grid of a level: plain data */
    class CRegion
    {
        public:

        UInt32 level;
        Int32 x;
        Int32 z;
        UInt32 width;
        UInt32 depth;
    };

    typedef GUCEF::vector< CRegion >    TRegionVector;

    COgreNextVirtualTextureVolume( void );

    /** Everything is to be drawn again after it */
    void SetBox( const Ogre::Vector3& corner, const Ogre::Quaternion& orientation, const Ogre::Vector3& size );

    /**
     *  The levels: 'levelCount' from 1 to MaxLevels, 'resolution' is raised to a power of 2 from MinResolution to MaxResolution. With 'firstLevelSide' 0 the last level is as
     *  wide as the box. Everything is to be drawn again after it
     */
    void SetLevels( UInt32 levelCount, UInt32 resolution, Float32 firstLevelSide );

    /** A power of 2 up to the resolution, 1 by default. Everything is to be drawn again after it */
    void SetGranularity( UInt32 texels );

    UInt32 GetGranularity( void ) const;

    const Ogre::Vector3& GetCorner( void ) const;
    const Ogre::Quaternion& GetOrientation( void ) const;
    const Ogre::Vector3& GetSize( void ) const;
    UInt32 GetLevelCount( void ) const;
    UInt32 GetResolution( void ) const;
    Float32 GetLevelSide( UInt32 level ) const;
    Float32 GetTexelSize( UInt32 level ) const;

    Ogre::Vector3 ToLocal( const Ogre::Vector3& world ) const;
    Ogre::Vector3 ToWorld( const Ogre::Vector3& local ) const;

    /** Whether the level was drawn since the box and the levels were set */
    bool IsLevelDrawn( UInt32 level ) const;

    /** The first texel that a level holds along x and z */
    void GetLevelOrigin( UInt32 level, Int32 origin[ 2 ] ) const;

    /** The surface beneath changed: all levels are to be drawn again */
    void Invalidate( void );

    /** The surface in a box of the world changed: the texels above it are to be drawn again */
    void Invalidate( const Ogre::Vector3& minimum, const Ogre::Vector3& maximum );

    /**
     *  Moves the levels to a camera and gives the texels that have to be drawn for that, at most those of 'maxLevels' levels, the finest first. The levels count as drawn after it;
     *  those that are left out stay where they are until a later call. Returns the number of levels in 'regions'
     */
    UInt32 Move( const Ogre::Vector3& camera, UInt32 maxLevels, TRegionVector& regions );

    private:

    /** The state of a level: plain data */
    class CLevel
    {
        public:

        bool isDrawn;
        Int32 origin[ 2 ];
        bool isDirty;
        Int32 dirtyFrom[ 2 ];       /**< the texels to be drawn again, up to 'dirtyTo' without it */
        Int32 dirtyTo[ 2 ];
    };

    void GetTargetOrigin( UInt32 level, const Ogre::Vector3& cameraLocal, Int32 origin[ 2 ] ) const;

    static void AddRegion( UInt32 level, Int32 fromX, Int32 fromZ, Int32 toX, Int32 toZ, TRegionVector& regions );

    private:

    Ogre::Vector3 m_corner;
    Ogre::Quaternion m_orientation;
    Ogre::Vector3 m_size;
    UInt32 m_levelCount;
    UInt32 m_resolution;
    UInt32 m_granularity;
    Float32 m_wantedFirstSide;
    CLevel m_levels[ MaxLevels ];
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRENEXT */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTVIRTUALTEXTUREVOLUME_H ? */
