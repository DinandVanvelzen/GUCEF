/*
 *  gucefVECTORGFX: GUCEF module providing vector graphics: shapes, paints, rasterizing and drawings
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

#ifndef GUCEF_VECTORGFX_CSPHEREROWWORK_H
#define GUCEF_VECTORGFX_CSPHEREROWWORK_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_VECTORGFX_CSPHERECHANNELSOURCE_H
#include "gucefVECTORGFX_CSphereChannelSource.h"
#define GUCEF_VECTORGFX_CSPHERECHANNELSOURCE_H
#endif /* GUCEF_VECTORGFX_CSPHERECHANNELSOURCE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VECTORGFX {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The buffers that the rows of one call of CSphereShader::RenderRows() share, so that they are allocated once per call and not per row.
 *  The accessors are inline: the shading uses them per row in its inner loops.
 */
class CSphereRowWork
{
    public:

    typedef GUCEF::vector< Float64 > TFloat64Vector;

    CSphereRowWork( void );

    /** Where the channels of the field are read */
    CSphereChannelSource* GetSource( void ) const { return m_source; }
    void SetSource( CSphereChannelSource* source ) { m_source = source; }

    /** The values per channel (ESphereChannel) at the points, CH_COUNT vectors */
    TFloat64Vector* GetChannelValues( void ) { return m_channelValues; }

    /** The pixels of the row: red, green, blue and alpha, premultiplied */
    GUCEF::vector< Float32 >& GetRow( void ) { return m_row; }

    /** The normals in the view frame, 3 per point */
    TFloat64Vector& GetViewNormals( void ) { return m_viewNormals; }

    /** The normals in the frame of the sphere, 3 per point */
    TFloat64Vector& GetSphereNormals( void ) { return m_sphereNormals; }

    /** The points in the frame of the base maps, 3 per point */
    TFloat64Vector& GetBasePoints( void ) { return m_basePoints; }

    /** The first neighbour of each point for the relief, 3 per point */
    TFloat64Vector& GetReliefPoints1( void ) { return m_reliefPoints1; }

    /** The second neighbour of each point for the relief, 3 per point */
    TFloat64Vector& GetReliefPoints2( void ) { return m_reliefPoints2; }

    /** The first tangent at each point, 3 per point */
    TFloat64Vector& GetTangents1( void ) { return m_tangents1; }

    /** The second tangent at each point, 3 per point */
    TFloat64Vector& GetTangents2( void ) { return m_tangents2; }

    /** A neighbour in the frame of the base maps, 3 per point */
    TFloat64Vector& GetReliefBasePoints( void ) { return m_reliefBasePoints; }

    /** Points in the frame of the overlay, 3 per point */
    TFloat64Vector& GetOverlayPoints( void ) { return m_overlayPoints; }

    /** The points in the frame of the clouds, 3 per point */
    TFloat64Vector& GetCloudPoints( void ) { return m_cloudPoints; }

    /** The points that cast the cloud shadow in the frame of the clouds, 3 per point */
    TFloat64Vector& GetCloudShadowPoints( void ) { return m_cloudShadowPoints; }

    /** The elevation at the first neighbours */
    TFloat64Vector& GetReliefElevations1( void ) { return m_reliefElevations1; }

    /** The elevation at the second neighbours */
    TFloat64Vector& GetReliefElevations2( void ) { return m_reliefElevations2; }

    /** The overlay at the points */
    TFloat64Vector& GetOverlayValues( void ) { return m_overlayValues; }

    /** The overlay at the first neighbours */
    TFloat64Vector& GetOverlayValues1( void ) { return m_overlayValues1; }

    /** The overlay at the second neighbours */
    TFloat64Vector& GetOverlayValues2( void ) { return m_overlayValues2; }

    /** The cloud cover at the points */
    TFloat64Vector& GetCloudCover( void ) { return m_cloudCover; }

    /** The cloud cover that shades the points */
    TFloat64Vector& GetCloudShadow( void ) { return m_cloudShadow; }

    private:

    CSphereRowWork( const CSphereRowWork& src );
    CSphereRowWork& operator=( const CSphereRowWork& src );

    CSphereChannelSource* m_source;
    TFloat64Vector m_channelValues[ CH_COUNT ];
    GUCEF::vector< Float32 > m_row;
    TFloat64Vector m_viewNormals;
    TFloat64Vector m_sphereNormals;
    TFloat64Vector m_basePoints;
    TFloat64Vector m_reliefPoints1;
    TFloat64Vector m_reliefPoints2;
    TFloat64Vector m_tangents1;
    TFloat64Vector m_tangents2;
    TFloat64Vector m_reliefBasePoints;
    TFloat64Vector m_overlayPoints;
    TFloat64Vector m_cloudPoints;
    TFloat64Vector m_cloudShadowPoints;
    TFloat64Vector m_reliefElevations1;
    TFloat64Vector m_reliefElevations2;
    TFloat64Vector m_overlayValues;
    TFloat64Vector m_overlayValues1;
    TFloat64Vector m_overlayValues2;
    TFloat64Vector m_cloudCover;
    TFloat64Vector m_cloudShadow;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_CSPHEREROWWORK_H ? */
