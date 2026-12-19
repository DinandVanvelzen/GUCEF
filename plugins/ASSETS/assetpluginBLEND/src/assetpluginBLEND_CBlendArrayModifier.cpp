/*
 *  assetpluginBLEND: The Blender array modifier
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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "assetpluginBLEND_CBlendArrayModifier.h"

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

/** ArrayModifierData.offset_type */
static const Int64 ArrayOffsetConstant = 1;
static const Int64 ArrayOffsetRelative = 2;
static const Int64 ArrayOffsetObject = 4;

/** ArrayModifierData.fit_type */
static const Int64 ArrayFitLength = 1;
static const Int64 ArrayFitCurve = 2;

static const Int64 MaxCopies = 1000;

/*-------------------------------------------------------------------------*/

bool
CBlendArrayModifier::Apply( const CBlendStructView& modifier, ASSETCONVERTER::CAssetMesh& mesh, CBlendModifierContext& context )
{GUCEF_TRACE;

    ASSETCONVERTER::CConversionReport& report = context.GetReport();
    const CORE::CString& name = context.GetName();
    CBlendMeshEditor::TFaceMaps& faces = context.GetFaces();

    const Int64 fit = modifier.GetInt( "fit_type" );
    const Int64 offsetType = modifier.GetInt( "offset_type" );
    if ( 0 != modifier.GetPointer( "start_cap" ) || 0 != modifier.GetPointer( "end_cap" ) )
        report.AddApproximation( SourceName, name, "the array modifier has end caps: the caps are left out" );

    Float32 minimum[ 3 ] = { 0, 0, 0 }, maximum[ 3 ] = { 0, 0, 0 };
    if ( !CBlendMeshEditor::GetBounds( mesh, minimum, maximum ) )
        return true;
    Float32 constant[ 3 ] = { 0, 0, 0 }, relative[ 3 ] = { 0, 0, 0 };
    modifier.GetFloats( "offset", constant, 3 );
    modifier.GetFloats( "scale", relative, 3 );
    MATH::TFloat32Matrix4D step;
    for ( UInt32 c=0; c<3; ++c )
    {
        Float32 shift = 0.0f;
        if ( 0 != ( offsetType & ArrayOffsetConstant ) )
            shift += constant[ c ];
        if ( 0 != ( offsetType & ArrayOffsetRelative ) )
            shift += relative[ c ] * ( maximum[ c ] - minimum[ c ] );
        step( c, 3 ) = shift;
    }

    // the offset object: every copy is moved on by the transform that takes this object to the offset object
    if ( 0 != ( offsetType & ArrayOffsetObject ) && 0 != modifier.GetPointer( "offset_ob" ) )
    {
        MATH::TFloat32Matrix4D own, other;
        if ( !context.GetObjectMatrix( own ) || !context.GetPointedMatrix( modifier.Deref( "offset_ob" ), other ) )
        {
            report.AddSkipped( SourceName, name, "the array modifier is offset by an object whose matrix is not known: not evaluated" );
            return false;
        }
        step = step * own.InverseAffine() * other;
    }

    Int64 count = modifier.GetInt( "count", 1 );
    if ( ArrayFitLength == fit || ArrayFitCurve == fit )
    {
        Float32 length = (Float32) modifier.GetFloat( "length" );
        if ( ArrayFitCurve == fit )
        {
            // the length of the curve, times the scale of the curve object
            CBlendModifierEnvironment* environment = context.GetEnvironment();
            const CBlendStructView curveObject = GUCEF_NULL == environment ? CBlendStructView() : environment->ResolveObject( modifier.Deref( "curve_ob" ) );
            CBlendModifierEnvironment::TPathVector paths;
            MATH::TFloat32Matrix4D curveMatrix;
            if ( !curveObject.IsValid() || !environment->GetCurvePaths( curveObject, paths ) || paths.empty() || !environment->GetObjectMatrix( curveObject, curveMatrix ) )
            {
                report.AddSkipped( SourceName, name, "the array modifier is fitted to a curve that has no readable path: not evaluated" );
                return false;
            }
            // the scale of a matrix: the length of the unit diagonal vector after the linear part
            const Float32 k = 0.57735026919f;
            Float32 diagonal = 0.0f;
            for ( UInt32 r=0; r<3; ++r )
            {
                const Float32 row = ( curveMatrix( r, 0 ) + curveMatrix( r, 1 ) + curveMatrix( r, 2 ) ) * k;
                diagonal += row * row;
            }
            length = sqrtf( diagonal ) * paths[ 0 ].GetLength();
            report.AddApproximation( SourceName, name, "the array modifier is fitted to the length of the first spline of a curve as evaluated for renders: Blender measures its path of Curve.pathlen points" );
        }
        const Float32 distance = MATH::TFloat32Vector3D( step( 0, 3 ), step( 1, 3 ), step( 2, 3 ) ).GetLength();
        count = distance > 1.0e-6f ? (Int64) ( ( length + 1.0e-6f ) / distance ) : 1;
    }
    if ( count > MaxCopies )
    {
        report.AddApproximation( SourceName, name, "the array modifier makes " + CORE::Int64ToString( count ) + " copies: limited to " + CORE::Int64ToString( MaxCopies ) );
        count = MaxCopies;
    }
    if ( count < 2 )
        return true;

    CBlendMeshEditor::FitFaceMaps( mesh, faces );
    for ( size_t s=0; s<mesh.subMeshes.size(); ++s )
    {
        const ASSETCONVERTER::CAssetSubMesh original = mesh.subMeshes[ s ];
        const CBlendMeshEditor::TUInt32Vector originalFaces = faces[ s ];
        const CBlendModifierContext::TUInt32Vector originalOrigins = context.HasOrigins() ? context.GetOrigins( (UInt32) s ) : CBlendModifierContext::TUInt32Vector();
        MATH::TFloat32Matrix4D current;
        for ( Int64 i=1; i<count; ++i )
        {
            current = current * step;
            CBlendMeshEditor::AppendTransformedCopy( mesh.subMeshes[ s ], faces[ s ], original, originalFaces, current, false, false );
            if ( context.HasOrigins() )
                context.GetOrigins( (UInt32) s ).insert( context.GetOrigins( (UInt32) s ).end(), originalOrigins.begin(), originalOrigins.end() );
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
