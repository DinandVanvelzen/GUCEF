/*
 *  pluginglueOGRE: Builds an Ogre terrain group from a terrain definition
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CTERRAINBUILDER_H
#define GUCEF_PLUGINGLUE_OGRE_CTERRAINBUILDER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CTERRAINDEFINITION_H
#include "pluginglueOGRE_CTerrainDefinition.h"
#define GUCEF_PLUGINGLUE_OGRE_CTERRAINDEFINITION_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CTERRAINDEFINITION_H ? */

#include "OgreVector.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      FORWARD DECLARATIONS                                               //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace Ogre {
class SceneManager;
class TerrainGroup;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Makes an Ogre::TerrainGroup of a CTerrainDefinition: one terrain per page of the definition, with its heights, its layers
 *  (the textures in the layout of the Ogre terrain material) and its blend maps. The heights file and the images are read from
 *  a resource group. The pure helpers need neither a render system nor the Ogre terrain component.
 *
 *  Build() installs CGupTerrainMaterialGenerator as the default material generator of the terrain options and registers
 *  the pages with it: the layers are drawn with their offsets, rotations, repeat lengths, blend modes and surface
 *  textures (the third texture of a layer) and the holes of a page are left out. The level of detail (maxPixelError,
 *  compositeMapDistance) and the shadow casting of the definition go into the global terrain options: the terrain built
 *  last sets them for every terrain.
 *
 *  The Ogre terrain component is not built for every platform (OGRE_BUILD_COMPONENT_TERRAIN): there Build() fails with
 *  a problem text and nothing is made.
 */
class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP CTerrainBuilder
{
    public:

    /** Whether the Ogre terrain component is part of this build */
    static bool IsSupported( void );

    /**
     *  Makes the terrain group of 'definition' in 'sceneManager'. 'origin' is the place of the corner of the grid with the smallest
     *  column and row (the derived position of the node of the terrain): column c lies at origin.x + c * spacing and row r at
     *  origin.z + r * spacing. The group is not rotated. The caller owns the group and gives it to Destroy() before the scene manager goes.
     */
    static bool Build( const CTerrainDefinition& definition   ,
                       const CORE::CString& resourceGroup     ,
                       Ogre::SceneManager& sceneManager       ,
                       const Ogre::Vector3& origin            ,
                       Ogre::TerrainGroup*& group             ,
                       CORE::CString& problem                 );

    /** The same with the heights already read (ReadHeights()) */
    static bool Build( const CTerrainDefinition& definition   ,
                       const GUCEF::vector< UInt16 >& samples ,
                       const CORE::CString& resourceGroup     ,
                       Ogre::SceneManager& sceneManager       ,
                       const Ogre::Vector3& origin            ,
                       Ogre::TerrainGroup*& group             ,
                       CORE::CString& problem                 );

    /** Takes the terrain group out of the scene; does nothing for NULL */
    static void Destroy( Ogre::TerrainGroup* group );

    /** Deletes the global terrain options that Build() made: before the Ogre Root goes */
    static void Shutdown( void );

    /** Reads the raw 16 bit little endian heights of the definition from the resource group: columns * rows samples, row 0 first */
    static bool ReadHeights( const CTerrainDefinition& definition   ,
                             const CORE::CString& resourceGroup     ,
                             GUCEF::vector< UInt16 >& samples       ,
                             CORE::CString& problem                 );

    /**
     *  The heights of page (pageX, pageZ) in the order the Ogre terrain takes them, (pageQuads + 1) squared:
     *  out[ y * (Q+1) + x ] = bias + scale * S( pageX*Q + x, pageZ*Q + Q - y ) with S( c, r ) = samples[ r * columns + c ].
     *  The terrain space of Ogre has its y axis along world -Z, so its first row is the row of the page with the largest z.
     */
    static void ComputePageHeights( const CTerrainDefinition& definition        ,
                                    const GUCEF::vector< UInt16 >& samples      ,
                                    UInt32 pageX                                ,
                                    UInt32 pageZ                                ,
                                    GUCEF::vector< Float32 >& out               );

    /**
     *  The box that the pages of the terrain cover when the corner of the grid with the smallest column and row is at 'origin':
     *  x and z from the origin over pagesX * pageQuads and pagesZ * pageQuads quads of the spacing, y between the lowest and the
     *  highest height of those samples
     */
    static void GetBounds( const CTerrainDefinition& definition        ,
                           const GUCEF::vector< UInt16 >& samples      ,
                           const Ogre::Vector3& origin                 ,
                           Ogre::Vector3& minimum                      ,
                           Ogre::Vector3& maximum                      );

    /** The slot of page (pageX, pageZ) in the terrain group: (pageX, -pageZ) */
    static void GetPageSlot( UInt32 pageX, UInt32 pageZ, long& slotX, long& slotY );

    /** The origin of the terrain group for a grid whose smallest corner is at 'nodeOrigin': the centre of page (0, 0) */
    static Ogre::Vector3 GetGroupOrigin( const Ogre::Vector3& nodeOrigin, UInt32 pageQuads, Float32 spacing );

    /**
     *  Resamples a square grey image of 'sourceSize' pixels (row 0 first, 0..255) to a blend map of 'targetSize' pixels
     *  (values 0..1): bilinear, the corners of the target on the corners of the source. Equal sizes copy.
     */
    static void ResampleBlend( const GUCEF::vector< UInt8 >& source, UInt32 sourceSize, UInt32 targetSize, GUCEF::vector< Float32 >& out );

    private:

    CTerrainBuilder( void );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_OGRE_CTERRAINBUILDER_H ? */
