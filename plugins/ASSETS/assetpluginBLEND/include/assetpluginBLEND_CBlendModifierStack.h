/*
 *  assetpluginBLEND: Evaluation of the modifier stack of an object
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

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDMODIFIERSTACK_H
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDMODIFIERSTACK_H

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

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDMESHEDITOR_H
#include "assetpluginBLEND_CBlendMeshEditor.h"
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDMESHEDITOR_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDMESHEDITOR_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDMODIFIERENVIRONMENT_H
#include "assetpluginBLEND_CBlendModifierEnvironment.h"
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDMODIFIERENVIRONMENT_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDMODIFIERENVIRONMENT_H ? */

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
 *  Evaluates the modifier stack of an object on its mesh, in the order of the stack, for the render: a modifier that is not
 *  enabled for renders is skipped. The armature modifier is not evaluated here (the armature reader deforms by weights). Evaluated:
 *  subdivision surface (Catmull-Clark), mirror, array, solidify (simple mode), weighted normal (face area), displace (without
 *  texture). Edge split and triangulate are met by the mesh reader, which splits at sharp edges and triangulates. Every other modifier
 *  (bevel, boolean, remesh, shrinkwrap, geometry nodes, decimate and so on) is reported and the mesh is exported without it, as
 *  it is when a modifier cannot be evaluated; a mesh with joint weights or morph targets is edited at its rest pose and carries the weights and
 *  morph deltas through the modifiers that have a rule for them (mirror, array, solidify, displace, weighted normal); the subdivision
 *  surface of such a mesh is not evaluated.
 */
class GUCEF_ASSETPLUGIN_BLEND_EXPORT_CPP CBlendModifierStack
{
    public:

    CBlendModifierStack( ASSETCONVERTER::CConversionReport& report );

    /**
     *  The type of a modifier block. The kinds that are evaluated are named by the struct of the block (the SDNA of the file
     *  states it); a block of another struct gives the number of ModifierData.type. The numbers that the files of Blender 2.7x
     *  to 4.2 confirm: Subsurf 1, Mirror 5, Decimate 6, Armature 8, Boolean 11, EdgeSplit 13, Bevel 24, Triangulate 44; Array 12,
     *  Displace 14, Solidify 33 and WeightedNormal 54 are from memory.
     */
    static Int64 TypeOf( const CBlendStructView& modifier );

    /** Whether modifiers are evaluated at all; true by default. When false the modifiers are reported and the base mesh is exported */
    void SetEvaluateModifiers( bool evaluate );

    bool GetEvaluateModifiers( void ) const;

    /** The highest number of levels of a subdivision modifier; 0 (default): the levels that the file asks for */
    void SetSubdivisionLevelsCap( UInt32 cap );

    UInt32 GetSubdivisionLevelsCap( void ) const;

    /** True when the object has a modifier that changes the mesh, so that the mesh of the object is its own */
    bool ChangesMesh( const CBlendStructView& object ) const;

    /** Evaluates the modifiers of 'object' on 'mesh' ('environment' gives the matrices of other objects, curves, images and vertex groups; without it the modifiers that need them are not evaluated); returns the number of modifiers that were not evaluated (they are in the report) */
    UInt32 Evaluate( const CBlendStructView& object, const CORE::CString& name, ASSETCONVERTER::CAssetMesh& mesh, CBlendMeshEditor::TFaceMaps& faces, CBlendModifierEnvironment* environment = GUCEF_NULL ) const;

    /**
     *  Names the modifiers of 'object' that are not evaluated for a reason that does not depend on the mesh (a kind that is not
     *  evaluated, or modifiers that are turned off): for an object that uses a mesh that was made before; returns their number
     */
    UInt32 ReportUnevaluated( const CBlendStructView& object, const CORE::CString& name ) const;

    private:

    CBlendModifierStack( const CBlendModifierStack& src );                /**< not implemented */
    CBlendModifierStack& operator=( const CBlendModifierStack& src );     /**< not implemented */

    private:

    ASSETCONVERTER::CConversionReport& m_report;
    bool m_evaluateModifiers;
    UInt32 m_subdivisionLevelsCap;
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

#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDMODIFIERSTACK_H ? */
