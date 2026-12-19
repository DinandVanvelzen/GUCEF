/*
 *  assetpluginUNREAL: converts a read groom asset into a groom of the intermediate scene, bound to a skinned submesh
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALGROOMCONVERTER_H
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALGROOMCONVERTER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALGROOMREADER_H
#include "assetpluginUNREAL_CUnrealGroomReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALGROOMREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALGROOMREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALGROOMBINDING_H
#include "assetpluginUNREAL_CUnrealGroomBinding.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALGROOMBINDING_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALGROOMBINDING_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNREAL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Turns a CUnrealGroomReader into a CAssetGroom of the scene:
 *  - groups: one per entry of HairGroupsInfo, strands by their groom_group_id (the GroupID of the entry); name from
 *    groom_group_name; width HairWidth (one width for the group when HairWidth_Override, else the per point
 *    groom_width), root and tip scale, shadow density; colours when groom_color exists; root UVs; guide strands
 *    flagged (they are kept, a renderer does not draw them); the physics and interpolation settings as data; the
 *    material slot name and the material path of the slot in the group extras ("materialSlot", "material").
 *  - levels of detail: the LOD list of group 0 (screen size, decimation, angular threshold, thickness, visibility,
 *    geometry type); every group's own list is kept in its extras ("lods") because the asset has one per group. The
 *    cards and helmet mesh sources are listed in the groom extras ("cards", "meshes": group, LOD, mesh object path,
 *    material slot); 'groupMeshes' stays -1 until CUnrealGroomMeshImporter::AddMeshes() imports those meshes.
 *  - binding: with a target (bindMesh >= 0) every strand root is bound by CHairRootBinder (8 influences), with a
 *    template source the whole strand is carried by the frame of its root triangle.
 *  Curves of another basis than NoBasis or another type than Linear (Bezier curves of variable order) are refused by
 *  name: how Unreal evaluates their points is not verified, and a polyline through the control points is not what it
 *  draws.
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealGroomConverter
{
    public:

    /** The number of influences per strand root */
    static const UInt32 BindInfluences = 8;

    /**
     *  @param binding the binding asset (optional): its name and root counts are compared and noted
     *  @param bindMesh, bindSubMesh the skinned submesh of the scene the roots are bound to; -1: unbound
     *  @param skin, node the skin of that submesh and the node the groom sits on (-1: none)
     *  @param source the submesh the groom was made on, for a template transfer (NULL: none)
     *  @param groomIndex receives the index of the new groom
     *  @return false (with the reason in the report: skipped for refused curves, an error for damaged data) when no
     *  groom was added
     */
    static bool AddGroom( const CUnrealGroomReader& groom                   ,
                          const CUnrealGroomBinding* binding                ,
                          Int32 bindMesh                                    ,
                          Int32 bindSubMesh                                 ,
                          Int32 skin                                        ,
                          Int32 node                                        ,
                          const ASSETCONVERTER::CAssetSubMesh* source       ,
                          ASSETCONVERTER::CAssetScene& scene                ,
                          ASSETCONVERTER::CConversionReport& report         ,
                          Int32& groomIndex                                 );

    /** "strands", "cards" or "meshes" for an EGroomGeometryType enumerator; empty for another */
    static CORE::CString GeometryTypeOf( const CORE::CString& enumerator );

    private:
    CUnrealGroomConverter( void );  /**< only static members */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALGROOMCONVERTER_H ? */
