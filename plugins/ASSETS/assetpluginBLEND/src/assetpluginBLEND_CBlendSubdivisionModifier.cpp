/*
 *  assetpluginBLEND: The Blender subdivision surface modifier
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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                    //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <math.h>

#ifndef GUCEF_MATH_VECTORS_H
#include "gucefMATH_vectors.h"
#define GUCEF_MATH_VECTORS_H
#endif /* GUCEF_MATH_VECTORS_H ? */

#ifndef ASSETCONVERTERLIB_CCATMULLCLARKSUBDIVIDER_H
#include "AssetConverterLib_CCatmullClarkSubdivider.h"
#define ASSETCONVERTERLIB_CCATMULLCLARKSUBDIVIDER_H
#endif /* ASSETCONVERTERLIB_CCATMULLCLARKSUBDIVIDER_H ? */

#include "assetpluginBLEND_CBlendSubdivisionModifier.h"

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
//      IMPLEMENTATION                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

static const char* const SourceName = "blend";

}

/*-------------------------------------------------------------------------*/

bool
CBlendSubdivisionModifier::Apply( const CBlendStructView& modifier, ASSETCONVERTER::CAssetMesh& mesh, CBlendModifierContext& context, UInt32 levelsCap )
{GUCEF_TRACE;

    ASSETCONVERTER::CConversionReport& report = context.GetReport();
    const CORE::CString& name = context.GetName();
    CBlendMeshEditor::TFaceMaps& faces = context.GetFaces();
    (void) report; (void) name; (void) faces;

    if ( 0 != modifier.GetInt( "subdivType" ) )
    {
        report.AddSkipped( SourceName, name, "the subdivision modifier is of the simple type: not evaluated" );
        return false;
    }
    Int64 levels = modifier.GetInt( "renderLevels" );
    if ( levelsCap > 0 && levels > (Int64) levelsCap )
        levels = (Int64) levelsCap;
    if ( levels <= 0 )
        return true;
    if ( levels > 6 )
        levels = 6;

    CBlendMeshEditor::FitFaceMaps( mesh, faces );
    const ASSETCONVERTER::CCatmullClarkSubdivider subdivider;
    for ( size_t s=0; s<mesh.subMeshes.size(); ++s )
    {
        ASSETCONVERTER::CAssetSubMesh result;
        CBlendMeshEditor::TUInt32Vector resultFaces;
        const UInt32 applied = subdivider.Subdivide( mesh.subMeshes[ s ], faces[ s ], (UInt32) levels, result, resultFaces );
        if ( applied < (UInt32) levels )
            report.AddApproximation( SourceName, name, "the subdivision modifier is limited to " + CORE::UInt32ToString( applied ) + " level(s) for a submesh: the mesh would be too large or is not a valid surface" );
        if ( applied > 0 )
        {
            mesh.subMeshes[ s ] = result;
            faces[ s ] = resultFaces;
            context.DropOrigins();
        }
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                   //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace BLEND */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
