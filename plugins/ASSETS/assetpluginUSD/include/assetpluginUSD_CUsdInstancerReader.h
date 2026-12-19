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
#ifndef GUCEF_ASSETPLUGIN_USD_CUSDINSTANCERREADER_H
#define GUCEF_ASSETPLUGIN_USD_CUSDINSTANCERREADER_H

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

#ifndef GUCEF_ASSETPLUGIN_USD_CUSDGEOMREADER_H
#include "assetpluginUSD_CUsdGeomReader.h"
#define GUCEF_ASSETPLUGIN_USD_CUSDGEOMREADER_H
#endif /* GUCEF_ASSETPLUGIN_USD_CUSDGEOMREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_USD_CUSDXFORMREADER_H
#include "assetpluginUSD_CUsdXformReader.h"
#define GUCEF_ASSETPLUGIN_USD_CUSDXFORMREADER_H
#endif /* GUCEF_ASSETPLUGIN_USD_CUSDXFORMREADER_H ? */

#ifndef ASSETCONVERTERLIB_CASSETINSTANCEBATCH_H
#include "AssetConverterLib_CAssetInstanceBatch.h"
#define ASSETCONVERTERLIB_CASSETINSTANCEBATCH_H
#endif /* ASSETCONVERTERLIB_CASSETINSTANCEBATCH_H ? */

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
 *  Converts a PointInstancer: every prototype becomes one mesh (the meshes below the prototype prim merged, with their
 *  transforms applied) and one batch of instances (position, orientation and scale of every instance that uses it).
 */
class GUCEF_ASSETPLUGIN_USD_EXPORT_CPP CUsdInstancerReader
{
    public:

    CUsdInstancerReader( CUsdImportContext& context, CUsdGeomReader& geom );

    /** Adds the batches of the instancer, below the node; false when the instancer has no instances (it is reported) */
    bool Read( const CUsdPrim& instancer, UInt32 node );

    private:

    CUsdInstancerReader( const CUsdInstancerReader& src );              /**< not implemented */
    CUsdInstancerReader& operator=( const CUsdInstancerReader& src );   /**< not implemented */

    /** The mesh of a prototype in the scene; -1 when the prototype holds no mesh */
    Int32 ReadPrototypeMesh( const CUsdPrim& prototype, const CORE::CString& key );

    void CollectMeshes( const CUsdPrim& prim, const MATH::TFloat64Matrix4D& parentMatrix, ASSETCONVERTER::CAssetMesh& merged, UInt32 depth );

    /** Moves the vertices of the submesh by the matrix and turns the triangles over for a matrix that mirrors */
    static void Transform( const MATH::TFloat64Matrix4D& matrix, ASSETCONVERTER::CAssetSubMesh& sub );

    CUsdImportContext* m_context;
    CUsdGeomReader* m_geom;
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

#endif /* GUCEF_ASSETPLUGIN_USD_CUSDINSTANCERREADER_H ? */
