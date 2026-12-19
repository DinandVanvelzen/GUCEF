/*
 *  assetpluginBLEND: The Blender solidify modifier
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

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDSOLIDIFYMODIFIER_H
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDSOLIDIFYMODIFIER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                    //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef ASSETCONVERTERLIB_CASSETMESH_H
#include "AssetConverterLib_CAssetMesh.h"
#define ASSETCONVERTERLIB_CASSETMESH_H
#endif /* ASSETCONVERTERLIB_CASSETMESH_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDSTRUCTVIEW_H
#include "assetpluginBLEND_CBlendStructView.h"
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDSTRUCTVIEW_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDSTRUCTVIEW_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDMODIFIERCONTEXT_H
#include "assetpluginBLEND_CBlendModifierContext.h"
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDMODIFIERCONTEXT_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDMODIFIERCONTEXT_H ? */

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
//      NAMESPACE                                                   //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace BLEND {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The solidify modifier: the surface gets a second surface at the thickness, with the winding and normals
 *  reversed, and a rim of quads along the boundary edges. The direction of the offset factor is respected: -1 keeps the original
 *  surface outside and grows inward, 1 grows outward, 0 centres the shell on the original surface. Vertex normals are the
 *  surface normals of the welded vertices. The even thickness (every face around a vertex offset by the thickness) and the thickness
 *  factor of a vertex group (the factor at weight 0 from offset_fac_vg) are evaluated; the non-manifold mode is made per vertex along
 *  the vertex normal. The thickness clamp and the creases are not evaluated.
 */
class GUCEF_ASSETPLUGIN_BLEND_EXPORT_CPP CBlendSolidifyModifier
{
    public:

    /**
     *  Applies the modifier to the mesh and its face maps. False (with the reason in the report) when the modifier is not evaluated:
     *  the mesh is then left as it is. 'name' is the object that the modifier belongs to.
     */
    static bool Apply( const CBlendStructView& modifier, ASSETCONVERTER::CAssetMesh& mesh, CBlendModifierContext& context );

    private:

    CBlendSolidifyModifier( void );                                       /**< not implemented: static functions only */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                   //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace BLEND */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDSOLIDIFYMODIFIER_H ? */
