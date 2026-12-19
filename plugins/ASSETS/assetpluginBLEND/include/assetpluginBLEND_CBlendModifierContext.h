/*
 *  assetpluginBLEND: The state that the evaluators of the modifiers of one object share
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

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDMODIFIERCONTEXT_H
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDMODIFIERCONTEXT_H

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
 *  What the evaluators of the modifiers of one object share: the object, its name for the report, the report, the faces of the
 *  triangles (the faces of Blender, for the subdivision), the environment of the scene (may be absent) and the origin of every
 *  vertex. The origin of a vertex is the vertex of the mesh as it was read that it descends from, with the bit OriginMirrored
 *  set for a vertex of a mirrored copy (the mirror modifier gives a copy the vertex groups of the other side): the weights of
 *  vertex groups are looked up through it. Operations that cannot say where a new vertex comes from drop the origins.
 */
class GUCEF_ASSETPLUGIN_BLEND_EXPORT_CPP CBlendModifierContext
{
    public:

    typedef CBlendMeshEditor::TUInt32Vector TUInt32Vector;
    typedef GUCEF::vector< TUInt32Vector > TOriginMaps;

    static const UInt32 OriginMirrored = 0x80000000u;

    CBlendModifierContext( const CBlendStructView& object, const CORE::CString& name, const ASSETCONVERTER::CAssetMesh& mesh, CBlendMeshEditor::TFaceMaps& faces,
                           ASSETCONVERTER::CConversionReport& report, CBlendModifierEnvironment* environment );

    const CBlendStructView& GetObject( void ) const;

    const CORE::CString& GetName( void ) const;

    ASSETCONVERTER::CConversionReport& GetReport( void ) const;

    CBlendMeshEditor::TFaceMaps& GetFaces( void );

    /** The environment of the scene; GUCEF_NULL when the evaluation has none */
    CBlendModifierEnvironment* GetEnvironment( void ) const;

    /** Whether the origin of every vertex is known */
    bool HasOrigins( void ) const;

    void DropOrigins( void );

    TUInt32Vector& GetOrigins( UInt32 subMesh );

    /** The weight of the vertex group of vertex 'vertex' of submesh 'subMesh' of the mesh now; false when it cannot be told */
    bool GetGroupWeight( UInt32 subMesh, UInt32 vertex, const CORE::CString& group, Float32& weight ) const;

    /** The world matrix of the object; false when the environment cannot give it */
    bool GetObjectMatrix( MATH::TFloat32Matrix4D& matrix ) const;

    /** The world matrix of the object that a pointer of a modifier names; false for no object or no environment */
    bool GetPointedMatrix( const CBlendStructView& pointer, MATH::TFloat32Matrix4D& matrix ) const;

    private:

    CBlendModifierContext( const CBlendModifierContext& src );                /**< not implemented */
    CBlendModifierContext& operator=( const CBlendModifierContext& src );     /**< not implemented */

    private:

    CBlendStructView m_object;
    CORE::CString m_name;
    CBlendMeshEditor::TFaceMaps& m_faces;
    ASSETCONVERTER::CConversionReport& m_report;
    CBlendModifierEnvironment* m_environment;
    TOriginMaps m_origins;
    bool m_hasOrigins;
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

#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDMODIFIERCONTEXT_H ? */
