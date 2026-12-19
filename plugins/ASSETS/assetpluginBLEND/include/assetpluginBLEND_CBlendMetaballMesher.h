/*
 *  assetpluginBLEND: The polygonizer of Blender metaballs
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

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDMETABALLMESHER_H
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDMETABALLMESHER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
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

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDMETAELEMENT_H
#include "assetpluginBLEND_CBlendMetaElement.h"
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDMETAELEMENT_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDMETAELEMENT_H ? */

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
 *  Evaluates the implicit surface of a Blender metaball the way a render does and gives it as a mesh.
 *
 *  Family: the metaball objects whose names are the same up to a number (Ball, Ball.001, ...) make one surface; the object without a number
 *  is the basis that has the mesh, the elements of the others are placed in its space through the matrices of the objects.
 *
 *  Surface: the density of all elements (CBlendMetaElement) is summed; the surface is where it equals MetaBall.thresh. The field is sampled
 *  on a lattice of cubes of MetaBall.rendersize (wiresize when that is not usable) whose corners lie at (i - 0.5) * size. A cube is
 *  polygonized when the surface passes through it; the search starts at the surface that is met from the centre of every element along
 *  +X and spreads over the faces that the surface crosses, so a part of the surface that no element reaches is not made. On every cube
 *  edge that the surface crosses a vertex is placed where the density equals the threshold (linear between the corners; by bisection
 *  for a threshold of 0.2 or less, where the linear estimate is poor); the polygon of every loop of crossed edges is split to triangles.
 *  Normals are the gradient of the density. The material slot is 0.
 */
class GUCEF_ASSETPLUGIN_BLEND_EXPORT_CPP CBlendMetaballMesher
{
    public:

    typedef GUCEF::vector< CBlendMetaElement > TElementVector;

    CBlendMetaballMesher( ASSETCONVERTER::CConversionReport& report );

    /** The name of an object without the number that Blender adds to make names unique (".001") */
    static CORE::CString GetFamilyName( const CORE::CString& objectName );

    /** Whether the object is the basis of its family: its name has no number, or the number is zero */
    static bool IsBasis( const CORE::CString& objectName );

    /** Adds the elements of a MetaBall, placed by 'toBasis'; gives the number of elements that were added (hidden and unreadable ones are left out) */
    UInt32 ReadElements( const CBlendStructView& metaBall, const MATH::TFloat32Matrix4D& toBasis, const CORE::CString& name, TElementVector& elements ) const;

    /** The mesh of the surface of the elements, with the threshold and sizes of the MetaBall of the basis. False when the surface has no triangles */
    bool BuildMesh( const CBlendStructView& basisMetaBall, const TElementVector& elements, const CORE::CString& name, ASSETCONVERTER::CAssetMesh& mesh ) const;

    private:

    CBlendMetaballMesher( const CBlendMetaballMesher& src );                /**< not implemented */
    CBlendMetaballMesher& operator=( const CBlendMetaballMesher& src );     /**< not implemented */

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

#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDMETABALLMESHER_H ? */
