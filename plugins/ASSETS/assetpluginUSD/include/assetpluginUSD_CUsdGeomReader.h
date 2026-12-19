/*
 *  assetpluginUSD: GUCEF asset converter plugin: USD import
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
#ifndef GUCEF_ASSETPLUGIN_USD_CUSDGEOMREADER_H
#define GUCEF_ASSETPLUGIN_USD_CUSDGEOMREADER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_USD_MACROS_H
#include "assetpluginUSD_macros.h"
#define GUCEF_ASSETPLUGIN_USD_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_USD_MACROS_H ? */

#ifndef GUCEF_ASSETPLUGIN_USD_CUSDIMPORTCONTEXT_H
#include "assetpluginUSD_CUsdImportContext.h"
#define GUCEF_ASSETPLUGIN_USD_CUSDIMPORTCONTEXT_H
#endif /* GUCEF_ASSETPLUGIN_USD_CUSDIMPORTCONTEXT_H ? */

#ifndef GUCEF_ASSETPLUGIN_USD_CUSDSHADEREADER_H
#include "assetpluginUSD_CUsdShadeReader.h"
#define GUCEF_ASSETPLUGIN_USD_CUSDSHADEREADER_H
#endif /* GUCEF_ASSETPLUGIN_USD_CUSDSHADEREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_USD_CUSDPRIMVAR_H
#include "assetpluginUSD_CUsdPrimvar.h"
#define GUCEF_ASSETPLUGIN_USD_CUSDPRIMVAR_H
#endif /* GUCEF_ASSETPLUGIN_USD_CUSDPRIMVAR_H ? */

#ifndef ASSETCONVERTERLIB_CASSETMESH_H
#include "AssetConverterLib_CAssetMesh.h"
#define ASSETCONVERTERLIB_CASSETMESH_H
#endif /* ASSETCONVERTERLIB_CASSETMESH_H ? */

#ifndef ASSETCONVERTERLIB_CASSETCAMERA_H
#include "AssetConverterLib_CAssetCamera.h"
#define ASSETCONVERTERLIB_CASSETCAMERA_H
#endif /* ASSETCONVERTERLIB_CASSETCAMERA_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace USD {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Converts the geometry prims of a stage: the polygon meshes with their primvars and the per-face materials of their
 *  subsets, and the cameras.
 */
class GUCEF_ASSETPLUGIN_USD_EXPORT_CPP CUsdGeomReader
{
    public:

    CUsdGeomReader( CUsdImportContext& context, CUsdShadeReader& shade );

    /**
     *  Converts a Mesh prim into the mesh: one submesh per material (the subsets and the rest of the faces), triangulated
     *  as fans. 'pointIndices' receives for every submesh the index of the USD point of each of its vertices, which
     *  the skinning and the blend shapes need. False when the prim has no usable geometry (it is reported).
     */
    bool ReadMesh( const CUsdPrim& prim, ASSETCONVERTER::CAssetMesh& mesh, GUCEF::vector< GUCEF::vector< UInt32 > >& pointIndices );

    bool ReadCamera( const CUsdPrim& prim, ASSETCONVERTER::CAssetCamera& camera );

    /** The index of the material in the scene for a mesh: a material that is double sided when the mesh is; -1 for none */
    Int32 GetMaterialIndex( const CORE::CString& materialPath, bool doubleSided );

    private:

    CUsdGeomReader( const CUsdGeomReader& src );              /**< not implemented */
    CUsdGeomReader& operator=( const CUsdGeomReader& src );   /**< not implemented */

    /** The materials of the faces: 'groups' are the material paths, 'faceGroup' the group of every face */
    void ReadFaceGroups( const CUsdPrim& prim, UInt32 faceCount, CORE::CString::StringVector& groups, GUCEF::vector< UInt32 >& faceGroup ) const;

    /** The normals of the points as the sum of the normals of the faces around them, for a mesh without normals */
    static void ComputePointNormals( const GUCEF::vector< Float64 >& points, const GUCEF::vector< Int64 >& counts, const GUCEF::vector< Int64 >& corners, bool flip, GUCEF::vector< Float64 >& normals );

    CUsdImportContext* m_context;
    CUsdShadeReader* m_shade;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace USD */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_USD_CUSDGEOMREADER_H ? */
