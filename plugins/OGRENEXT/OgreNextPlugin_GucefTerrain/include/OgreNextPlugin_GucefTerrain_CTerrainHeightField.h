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

#ifndef GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_CTERRAINHEIGHTFIELD_H
#define GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_CTERRAINHEIGHTFIELD_H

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
 *  The heights of a terrain in main memory with its place in the world: samples of 16 bits at the corners of quads, for the pictures of the renderer, for
 *  the bounds of the cells and for the questions of an application.
 */
class GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_EXPORT_CPP CTerrainHeightField
{
    public:

    typedef GUCEF::vector< UInt16 > THeightVector;

    CTerrainHeightField( void );

    /** 'columns' and 'rows' are the samples along x and z, 2 at least, and 'heights' has them row by row. 'heights' has what was here before afterwards.
     *  False when the numbers do not fit */
    bool Set( UInt32 columns, UInt32 rows, THeightVector& heights );

    void Clear( void );

    /** The world has the sample 0, 0 at x, z; the value 0 is the height y and 65535 the height y + range. 'spacing' is the metres between two samples */
    void SetPlace( Float32 x, Float32 y, Float32 z, Float32 range, Float32 spacing );

    bool IsEmpty( void ) const;

    UInt32 GetColumns( void ) const;

    UInt32 GetRows( void ) const;

    const UInt16* GetHeights( void ) const;

    /** The sample at a place, the nearest one of the border beyond it */
    UInt16 GetSample( Int32 column, Int32 row ) const;

    Float32 GetX( void ) const;

    Float32 GetY( void ) const;

    Float32 GetZ( void ) const;

    Float32 GetRange( void ) const;

    Float32 GetSpacing( void ) const;

    /** The height in the world below or above a place, on the triangles that are drawn. The border goes on beyond the terrain */
    Float32 GetHeightAt( Float32 worldX, Float32 worldZ ) const;

    bool IsInside( Float32 worldX, Float32 worldZ ) const;

    /** The upward normal in the world at a sample, by the differences to its neighbours */
    void GetNormal( Int32 column, Int32 row, Float32 normal[ 3 ] ) const;

    /** The lowest and the highest height in the world within a cell and on its border */
    void GetBounds( const CTerrainCell& cell, Float32& lowest, Float32& highest ) const;

    /** The lowest and the highest height in the world */
    void GetBounds( Float32& lowest, Float32& highest ) const;

    private:

    typedef GUCEF::vector< THeightVector > TLevelVector;

    void MakeBounds( void );

    /** The cells of a level along a side with 'quads' quads */
    static UInt32 GetCellCount( UInt32 quads, UInt32 level );

    private:

    UInt32 m_columns;
    UInt32 m_rows;
    THeightVector m_heights;
    TLevelVector m_bounds;      /**< for every level the lowest and the highest value of its cells */
    Float32 m_x;
    Float32 m_y;
    Float32 m_z;
    Float32 m_range;
    Float32 m_spacing;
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

#endif /* GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_CTERRAINHEIGHTFIELD_H ? */
