/*
 *  assetpluginBLEND: Cutting a triangulated submesh at a plane (the bisect of the mirror modifier)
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

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDMESHCUTTER_H
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDMESHCUTTER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETCONVERTERLIB_CASSETMESH_H
#include "AssetConverterLib_CAssetMesh.h"
#define ASSETCONVERTERLIB_CASSETMESH_H
#endif /* ASSETCONVERTERLIB_CASSETMESH_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDMESHEDITOR_H
#include "assetpluginBLEND_CBlendMeshEditor.h"
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDMESHEDITOR_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDMESHEDITOR_H ? */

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
 *  Cuts a submesh at the plane dot( normal, p ) + offset = 0 and removes what is on the negative side. A triangle that the plane
 *  crosses is clipped: its new corners lie on the plane and get every stream interpolated along the edge (positions, normals,
 *  tangents, UVs, colours, masks, joint influences and the morph target deltas); the clipped part is triangulated as a fan. A
 *  corner within 'threshold' of the plane counts as on the plane. The face numbers of the clipped triangles stay those of the face.
 */
class GUCEF_ASSETPLUGIN_BLEND_EXPORT_CPP CBlendMeshCutter
{
    public:

    /** 'origins' (optional) names the vertex that every vertex descends from: a corner on a cut edge gets the origin of its nearer end. Returns the number of triangles that were clipped. */
    static UInt32 KeepPositiveSide( ASSETCONVERTER::CAssetSubMesh& sub, CBlendMeshEditor::TUInt32Vector& faces, CBlendMeshEditor::TUInt32Vector* origins,
                                    const Float32* normal, Float32 offset, Float32 threshold );

    private:

    CBlendMeshCutter( void );                                       /**< not implemented: static functions only */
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

#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDMESHCUTTER_H ? */
