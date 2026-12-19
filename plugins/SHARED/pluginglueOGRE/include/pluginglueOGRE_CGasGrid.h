/*
 *  pluginglueOGRE: Generic GUCEF Ogre 'glue' module for functionality shared between plugins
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CGASGRID_H
#define GUCEF_PLUGINGLUE_OGRE_CGASGRID_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_OGRELINE_H
#include "pluginglueOGRE_ogreline.h"
#define GUCEF_PLUGINGLUE_OGRE_OGRELINE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_OGRELINE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace GUCEF_PLUGINGLUE_OGRECOMMON_LINE_NAMESPACE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The fields of a gas simulation on a regular grid of cubic cells (a MAC grid). Density, temperature, pressure and
 *  divergence live at the centres of the cells; the velocity components at the faces: u on the faces normal to X
 *  ((nx+1) * ny * nz of them), v normal to Y, w normal to Z. Positions in the sampling functions are in cells from the
 *  minimum corner of the grid, so the centre of cell (i,j,k) is at (i+0.5, j+0.5, k+0.5).
 *
 *  The scalars outside an open face are zero (ambient), outside a closed face they continue the edge value.
 *  The velocity continues the edge value on every side.
 */
class GUCEF_PLUGINGLUE_OGRELINE_EXPORT_CPP CGasGrid
{
    public:

    typedef GUCEF::vector< Float32 > TFieldVector;

    UInt32 nx;
    UInt32 ny;
    UInt32 nz;
    Float32 dx;                         /**< metres: the size of a cell */
    bool openBoundary[ 6 ];             /**< -x +x -y +y -z +z */
    TFieldVector u;
    TFieldVector v;
    TFieldVector w;
    TFieldVector density;
    TFieldVector temperature;
    TFieldVector pressure;
    TFieldVector divergence;

    CGasGrid( void );

    /** Allocates the fields, all zero */
    void Reset( UInt32 cellsX, UInt32 cellsY, UInt32 cellsZ, Float32 cellSize );

    UInt32 GetCellCount( void ) const;
    UInt32 CellIndex( UInt32 i, UInt32 j, UInt32 k ) const { return i + nx * ( j + ny * k ); }
    UInt32 UIndex( UInt32 i, UInt32 j, UInt32 k ) const { return i + ( nx + 1 ) * ( j + ny * k ); }
    UInt32 VIndex( UInt32 i, UInt32 j, UInt32 k ) const { return i + nx * ( j + ( ny + 1 ) * k ); }
    UInt32 WIndex( UInt32 i, UInt32 j, UInt32 k ) const { return i + nx * ( j + ny * k ); }

    /** Trilinear sample of a cell centred field at a position in cells */
    Float32 SampleCell( const TFieldVector& field, Float32 x, Float32 y, Float32 z ) const;

    /** Trilinear sample of the velocity at a position in cells */
    void SampleVelocity( Float32 x, Float32 y, Float32 z, Float32 out[ 3 ] ) const;

    /** Trilinear sample of one velocity component (0: u, 1: v, 2: w) at a position in cells */
    Float32 SampleVelocityComponent( UInt32 axis, Float32 x, Float32 y, Float32 z ) const;

    /** The velocity at the centre of a cell: the mean of its two faces per axis */
    void GetCellVelocity( UInt32 i, UInt32 j, UInt32 k, Float32 out[ 3 ] ) const;

    /** The sum of the density of all cells, times the cell volume */
    Float64 GetTotalDensity( void ) const;

    /** The density weighted mean position in cells; false (and 0) when there is no density */
    bool GetDensityCentroid( Float64 centroid[ 3 ] ) const;

    /** The largest absolute divergence of the velocity over the cells, from the faces */
    Float32 GetMaxDivergence( void ) const;

    private:

    Float32 FetchCell( const TFieldVector& field, Int32 i, Int32 j, Int32 k ) const;
    static Float32 SampleStaggered( const TFieldVector& field, UInt32 sx, UInt32 sy, UInt32 sz, Float32 x, Float32 y, Float32 z );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUCEF_PLUGINGLUE_OGRECOMMON_LINE_NAMESPACE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_OGRE_CGASGRID_H ? */
