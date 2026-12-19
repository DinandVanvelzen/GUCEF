/*
 *  assetpluginMAX: the Editable Poly of a 3ds Max file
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

#ifndef GUCEF_ASSETPLUGIN_MAX_CMAXPOLYREADER_H
#define GUCEF_ASSETPLUGIN_MAX_CMAXPOLYREADER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_MAX_CMAXSCENE_H
#include "assetpluginMAX_CMaxScene.h"
#define GUCEF_ASSETPLUGIN_MAX_CMAXSCENE_H
#endif /* GUCEF_ASSETPLUGIN_MAX_CMAXSCENE_H ? */

#ifndef GUCEF_ASSETPLUGIN_MAX_CMAXGEOMETRY_H
#include "assetpluginMAX_CMaxGeometry.h"
#define GUCEF_ASSETPLUGIN_MAX_CMAXGEOMETRY_H
#endif /* GUCEF_ASSETPLUGIN_MAX_CMAXGEOMETRY_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace MAX {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Reads the geometry of an Editable Poly object: the container 0x08FE with the vertices (0x0100), the polygons (0x011A) and
 *  the map channels (a channel number 0x0124, its map vertices 0x0128 and its map faces 0x012B). The edges (0x010A) are not
 *  needed: the polygons hold the vertices.
 *
 *  A polygon record is the corner count, the vertex index of each corner, uint16 flags, and then the fields the flags say are
 *  there, in this order: 0x01 uint32 smoothing groups, 0x08 uint16 material id, 0x10 a uint32 of which the use is not known,
 *  0x20 the diagonals (2 * ( count - 3 ) uint32 positions of corners).
 */
class GUCEF_ASSETPLUGIN_MAX_EXPORT_CPP CMaxPolyReader
{
    public:

    explicit CMaxPolyReader( const CMaxScene& scene );

    /**
     *  Reads the Editable Poly object. False with the reason in 'problem' when the vertices or the polygons are missing or damaged.
     *  A map channel that is damaged is left out and named in 'notes'.
     */
    bool Read( UInt32 objectIndex, CMaxGeometry& geometry, CORE::CString& problem, CORE::CString::StringVector& notes ) const;

    private:

    CMaxPolyReader( const CMaxPolyReader& src );              /**< not implemented */
    CMaxPolyReader& operator=( const CMaxPolyReader& src );   /**< not implemented */

    bool ReadVertices( UInt32 chunk, CMaxGeometry& geometry, CORE::CString& problem ) const;

    bool ReadPolygons( UInt32 chunk, CMaxGeometry& geometry, CORE::CString& problem ) const;

    bool ReadMapFaces( UInt32 chunk, const CMaxGeometry& geometry, CMaxMapChannel& channel, CORE::CString& problem ) const;

    private:

    const CMaxScene& m_scene;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace MAX */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_MAX_CMAXPOLYREADER_H ? */
