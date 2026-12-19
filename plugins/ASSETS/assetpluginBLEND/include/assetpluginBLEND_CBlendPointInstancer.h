/*
 *  assetpluginBLEND: Instances of the children of a mesh at its vertices and faces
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

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDPOINTINSTANCER_H
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDPOINTINSTANCER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDMESHTOPOLOGY_H
#include "assetpluginBLEND_CBlendMeshTopology.h"
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDMESHTOPOLOGY_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDMESHTOPOLOGY_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDINSTANCECHILD_H
#include "assetpluginBLEND_CBlendInstanceChild.h"
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDINSTANCECHILD_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDINSTANCECHILD_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDINSTANCEFLAGS_H
#include "assetpluginBLEND_CBlendInstanceFlags.h"
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDINSTANCEFLAGS_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDINSTANCEFLAGS_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_MACROS_H
#include "assetpluginBLEND_macros.h"
#define GUCEF_ASSETPLUGIN_BLEND_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace BLEND {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Instances the children of a mesh object at the vertices or the faces of the mesh (Blender "Instancing: Vertices" and "Instancing: Faces").
 *  Every child becomes one CAssetInstanceBatch below the node of the parent: the transforms are relative to that node.
 *
 *  A vertex instance sits at the vertex; with the rotation option it is turned to the vertex normal (CBlendInstanceOrientation::VecToQuat
 *  with the track and up axes of the child). A face instance sits at the mean of the corners of the face, with Z along the face normal and
 *  X along the first edge (TriToQuat), and with the scale option it is scaled by the square root of the area of the face times the scale factor of the parent.
 *  The transform of the instance is that placement times the matrix of the child relative to the parent. The mesh of the parent is the mesh as it is in
 *  the file, before its modifiers.
 */
class GUCEF_ASSETPLUGIN_BLEND_EXPORT_CPP CBlendPointInstancer
{
    public:

    typedef GUCEF::vector< CBlendInstanceChild > TChildVector;

    CBlendPointInstancer( ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report );

    /**
     *  Adds the batches of 'children' for the instancing 'kind' (vertices or faces) of the parent; 'transflag' says whether the rotation and the scale
     *  options are on and 'faceScale' is the scale factor of the faces. Returns the number of instances that were made.
     */
    UInt32 Build( const CORE::CString& parentName, UInt32 parentNode, CBlendInstanceFlags::EKind kind, Int64 transflag, Float32 faceScale,
                  const CBlendInstanceFlags& flags, const CBlendMeshTopology& topology, const TChildVector& children );

    private:

    CBlendPointInstancer( const CBlendPointInstancer& src );                /**< not implemented */
    CBlendPointInstancer& operator=( const CBlendPointInstancer& src );     /**< not implemented */

    private:

    ASSETCONVERTER::CAssetScene& m_scene;
    ASSETCONVERTER::CConversionReport& m_report;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace BLEND */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDPOINTINSTANCER_H ? */
