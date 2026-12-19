/*
 *  assetpluginBLEND: Meshes of a Blender file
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

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDMESHREADER_H
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDMESHREADER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDSTRUCTVIEW_H
#include "assetpluginBLEND_CBlendStructView.h"
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDSTRUCTVIEW_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDSTRUCTVIEW_H ? */

#ifndef ASSETCONVERTERLIB_CASSETMESH_H
#include "AssetConverterLib_CAssetMesh.h"
#define ASSETCONVERTERLIB_CASSETMESH_H
#endif /* ASSETCONVERTERLIB_CASSETMESH_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDMESHTOPOLOGY_H
#include "assetpluginBLEND_CBlendMeshTopology.h"
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDMESHTOPOLOGY_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDMESHTOPOLOGY_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_MACROS_H
#include "assetpluginBLEND_macros.h"
#define GUCEF_ASSETPLUGIN_BLEND_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace BLEND {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Reads a Mesh struct into submeshes, one per material slot, whatever generation of Blender wrote it:
 *  - attribute meshes (Blender 3.6 and later: the arrays are CustomData layers named "position", ".corner_vert",
 *    "material_index", "sharp_face", ".edge_verts", "sharp_edge", UV maps as float2 layers, and the face offsets are
 *    an array of the mesh);
 *  - polygon meshes (2.63 up to 3.5: MVert, MEdge, MPoly, MLoop and MLoopUV layers or arrays);
 *  - tessellated faces (up to 2.62: MFace with MTFace).
 *  Faces are triangulated (concave faces by ear clipping in the plane of the face, keeping their winding). The normal
 *  of every corner is the one that Blender shades with (CBlendNormalCalculator: smooth and flat faces, sharp edges,
 *  the smoothing angle of the Blender versions that had one, custom split normals). V of the UV maps is flipped to the
 *  top-left origin of the model. The submesh gets the material slot as its materialIndex; the scene builder turns
 *  the slot into a material of the scene.
 */
class GUCEF_ASSETPLUGIN_BLEND_EXPORT_CPP CBlendMeshReader
{
    public:

    CBlendMeshReader( ASSETCONVERTER::CConversionReport& report );

    typedef GUCEF::vector< UInt32 > TUInt32Vector;

    /**
     *  The slots of the submeshes are their materialIndex; false (with the reason in the report) when the mesh has no readable geometry.
     *  'sourceVertices' (when given) gets, per submesh, the vertex of the Blender mesh that each vertex of the submesh was made from
     *  (a vertex with several sets of corner attributes is several vertices of the submesh), so that per vertex data such as
     *  vertex groups and shape keys can be carried over. 'faceOfTriangle' (when given) gets, per submesh, the number of the face of the
     *  Blender mesh that each triangle was made from (the triangles of a face are consecutive and have one number). 'topology' (when given) gets
     *  the vertices and faces of the mesh as they are in the file.
     */
    bool Read( const CBlendStructView& mesh, ASSETCONVERTER::CAssetMesh& out, GUCEF::vector< TUInt32Vector >* sourceVertices = GUCEF_NULL, GUCEF::vector< TUInt32Vector >* faceOfTriangle = GUCEF_NULL, CBlendMeshTopology* topology = GUCEF_NULL );

    private:

    CBlendMeshReader( const CBlendMeshReader& src );                /**< not implemented */
    CBlendMeshReader& operator=( const CBlendMeshReader& src );     /**< not implemented */

    private:

    ASSETCONVERTER::CConversionReport& m_report;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace BLEND */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDMESHREADER_H ? */
