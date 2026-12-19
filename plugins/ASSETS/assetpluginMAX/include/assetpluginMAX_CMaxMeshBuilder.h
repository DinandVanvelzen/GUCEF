/*
 *  assetpluginMAX: the mesh of the intermediate model built from the geometry of a 3ds Max file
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

#ifndef GUCEF_ASSETPLUGIN_MAX_CMAXMESHBUILDER_H
#define GUCEF_ASSETPLUGIN_MAX_CMAXMESHBUILDER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETCONVERTERLIB_CASSETMESH_H
#include "AssetConverterLib_CAssetMesh.h"
#define ASSETCONVERTERLIB_CASSETMESH_H
#endif /* ASSETCONVERTERLIB_CASSETMESH_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

#ifndef GUCEF_MATH_TRANSFORMS_H
#include "gucefMATH_transforms.h"
#define GUCEF_MATH_TRANSFORMS_H
#endif /* GUCEF_MATH_TRANSFORMS_H ? */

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
 *  Builds the mesh of the intermediate model from the geometry of an Editable Poly: one sub mesh per material, triangles from
 *  the polygons (along the stored diagonals), a normal per corner from the smoothing groups, and the texture coordinate sets
 *  of the map channels 1 and up (the V axis is flipped: Max has V up). Corners that share their vertex, normal and map
 *  vertices share a vertex of the sub mesh.
 *
 *  Normals: the normal of a corner is the sum of the normals of the polygons at its vertex that have a smoothing group bit in
 *  common with the polygon of the corner, weighted by area; a polygon without smoothing groups has its own normal.
 *
 *  The material of a polygon follows from its material id: 'materialIds' and 'materials' are parallel lists (the ids of the
 *  sub materials of a Multi/Sub-Object material and their indices in the scene); an id that is not in the list uses the
 *  material at the id modulo the number of materials, as Max does. A single material has an empty id list.
 */
class GUCEF_ASSETPLUGIN_MAX_EXPORT_CPP CMaxMeshBuilder
{
    public:

    typedef GUCEF::vector< Int32 > TInt32Vector;

    CMaxMeshBuilder( ASSETCONVERTER::CConversionReport& report );

    /**
     *  Builds 'mesh' from the geometry. 'offset' (may be GUCEF_NULL) is applied to the positions first; a mirroring offset turns
     *  the polygons over. False when the geometry has no triangle.
     */
    bool Build( const CMaxGeometry& geometry, const TInt32Vector& materialIds, const TInt32Vector& materials,
                const MATH::TFloat32Transform3D* offset, const CORE::CString& subject, ASSETCONVERTER::CAssetMesh& mesh );

    /** Cuts the polygon into triangles along its diagonals: three positions in the corner list per triangle. False when it fell back to a fan */
    static bool Triangulate( const CMaxPolygon& polygon, GUCEF::vector< UInt32 >& triangles );

    private:

    CMaxMeshBuilder( const CMaxMeshBuilder& src );              /**< not implemented */
    CMaxMeshBuilder& operator=( const CMaxMeshBuilder& src );   /**< not implemented */

    Int32 FindMaterial( UInt16 materialId, const TInt32Vector& materialIds, const TInt32Vector& materials ) const;

    /** The normal of each corner from the normals that the mesh specifies, brought to the space of the node by 'offset' (may be GUCEF_NULL) */
    void SpecifiedNormals( const CMaxGeometry& geometry, const MATH::TFloat32Transform3D* offset, GUCEF::vector< GUCEF::vector< Float32 > >& cornerNormals ) const;

    void ComputeNormals( const CMaxGeometry& geometry, const GUCEF::vector< Float32 >& positions, GUCEF::vector< GUCEF::vector< Float32 > >& cornerNormals ) const;

    private:

    ASSETCONVERTER::CConversionReport& m_report;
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

#endif /* GUCEF_ASSETPLUGIN_MAX_CMAXMESHBUILDER_H ? */
