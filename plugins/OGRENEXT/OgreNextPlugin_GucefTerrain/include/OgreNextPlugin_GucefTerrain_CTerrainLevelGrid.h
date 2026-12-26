/*
 *  OgreNextPlugin_GucefTerrain: OgreNext plugin with the terrain renderer of GUCEF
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

#ifndef GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_CTERRAINLEVELGRID_H
#define GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_CTERRAINLEVELGRID_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

#ifndef GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_CTERRAINCELL_H
#include "OgreNextPlugin_GucefTerrain_CTerrainCell.h"
#define GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_CTERRAINCELL_H
#endif /* GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_CTERRAINCELL_H ? */

#ifndef GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_MACROS_H
#include "OgreNextPlugin_GucefTerrain_macros.h"
#define GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_MACROS_H
#endif /* GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_MACROS_H ? */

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
 *  Chooses the cells that cover a terrain for a place of the eye: rings around it, each with quads twice as wide as those of the ring within. Every place is
 *  in one cell. All lengths are in quads of the finest grid.
 *
 *  The vertices of a level turn into the surface of the next one between GetMorphStart() and GetMorphEnd(), by the largest of the distances along x and z
 *  and of the height of the eye above the ground. The border of a ring lies where that is complete on its side and has not begun on the other, so the
 *  rings fit without cracks and without a jump when the eye moves.
 *
 *  The levels finer than the height of the eye needs are left out.
 */
class GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_EXPORT_CPP CTerrainLevelGrid
{
    public:

    static const UInt32 CellQuads = 32;             /**< the quads of a side of a patch */
    static const UInt32 MinRingFactor = 4;
    static const UInt32 DefaultRingFactor = 6;

    typedef GUCEF::vector< CTerrainCell > TCellVector;

    CTerrainLevelGrid( void );

    /** The quads of the terrain along x and z */
    void SetSize( UInt32 columns, UInt32 rows );

    /** How far a level reaches, in cells of its own size: more give finer quads on the screen and more of them. Made even, MinRingFactor at least */
    void SetRingFactor( UInt32 factor );

    UInt32 GetRingFactor( void ) const;

    UInt32 GetLevelCount( void ) const;

    /** The width of a cell of a level */
    static Int32 GetCellSize( UInt32 level );

    /** 'cells' is made anew and keeps its memory */
    void Select( Float32 eyeX, Float32 eyeZ, Float32 eyeHeight, TCellVector& cells ) const;

    Float32 GetMorphStart( UInt32 level ) const;

    /** The coarsest level stays as it is: its end is its start */
    Float32 GetMorphEnd( UInt32 level ) const;

    private:

    void UpdateLevelCount( void );

    private:

    Int32 m_columns;
    Int32 m_rows;
    UInt32 m_ringFactor;
    UInt32 m_levelCount;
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

#endif /* GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_CTERRAINLEVELGRID_H ? */
