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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                    //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDSUBDIVISIONMODIFIER_H
#include "assetpluginBLEND_CBlendSubdivisionModifier.h"
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDSUBDIVISIONMODIFIER_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDSUBDIVISIONMODIFIER_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDMIRRORMODIFIER_H
#include "assetpluginBLEND_CBlendMirrorModifier.h"
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDMIRRORMODIFIER_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDMIRRORMODIFIER_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDARRAYMODIFIER_H
#include "assetpluginBLEND_CBlendArrayModifier.h"
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDARRAYMODIFIER_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDARRAYMODIFIER_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDSOLIDIFYMODIFIER_H
#include "assetpluginBLEND_CBlendSolidifyModifier.h"
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDSOLIDIFYMODIFIER_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDSOLIDIFYMODIFIER_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDWEIGHTEDNORMALMODIFIER_H
#include "assetpluginBLEND_CBlendWeightedNormalModifier.h"
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDWEIGHTEDNORMALMODIFIER_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDWEIGHTEDNORMALMODIFIER_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDDISPLACEMODIFIER_H
#include "assetpluginBLEND_CBlendDisplaceModifier.h"
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDDISPLACEMODIFIER_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDDISPLACEMODIFIER_H ? */

#include "assetpluginBLEND_CBlendModifierStack.h"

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

/** ModifierData.type */
static const Int64 ModifierTypeSubsurf = 1;
static const Int64 ModifierTypeMirror = 5;
static const Int64 ModifierTypeArmature = 8;
static const Int64 ModifierTypeArray = 12;
static const Int64 ModifierTypeEdgeSplit = 13;
static const Int64 ModifierTypeDisplace = 14;
static const Int64 ModifierTypeSolidify = 33;
static const Int64 ModifierTypeTriangulate = 44;
static const Int64 ModifierTypeWeightedNormal = 54;

/** ModifierData.mode: the modifier is applied for renders */
static const Int64 ModifierModeRender = 1 << 1;

Int64
ModifierTypeOf( const CBlendStructView& modifier )
{
    return CBlendModifierStack::TypeOf( modifier );
}

Int64
ModifierModeOf( const CBlendStructView& modifier )
{
    return modifier.Has( "modifier.mode" ) ? modifier.GetInt( "modifier.mode" ) : modifier.GetInt( "mode" );
}

CORE::CString
ModifierNameOf( const CBlendStructView& modifier )
{
    const CORE::CString name = modifier.Has( "modifier.name" ) ? modifier.GetString( "modifier.name" ) : modifier.GetString( "name" );
    return name.IsNULLOrEmpty() ? "type " + CORE::Int64ToString( ModifierTypeOf( modifier ) ) : name;
}

/** The modifiers that are applied by the mesh reader or the armature reader, or that do not change the mesh */
bool
IsHandledElsewhere( Int64 type )
{
    return ModifierTypeArmature == type || ModifierTypeEdgeSplit == type || ModifierTypeTriangulate == type;
}

bool
IsEvaluated( Int64 type )
{
    return ModifierTypeSubsurf == type || ModifierTypeMirror == type || ModifierTypeArray == type || ModifierTypeDisplace == type || ModifierTypeSolidify == type || ModifierTypeWeightedNormal == type;
}

}

/*-------------------------------------------------------------------------*/

Int64
CBlendModifierStack::TypeOf( const CBlendStructView& modifier )
{GUCEF_TRACE;

    // the struct of a modifier is named after its kind, which the SDNA of the file states: it outranks the number, which differs between versions of Blender
    const CORE::CString& structName = modifier.GetStructName();
    if ( structName == "SubsurfModifierData" ) return ModifierTypeSubsurf;
    if ( structName == "MirrorModifierData" ) return ModifierTypeMirror;
    if ( structName == "ArmatureModifierData" ) return ModifierTypeArmature;
    if ( structName == "ArrayModifierData" ) return ModifierTypeArray;
    if ( structName == "EdgeSplitModifierData" ) return ModifierTypeEdgeSplit;
    if ( structName == "DisplaceModifierData" ) return ModifierTypeDisplace;
    if ( structName == "SolidifyModifierData" ) return ModifierTypeSolidify;
    if ( structName == "TriangulateModifierData" ) return ModifierTypeTriangulate;
    if ( structName == "WeightedNormalModifierData" ) return ModifierTypeWeightedNormal;
    return modifier.Has( "modifier.type" ) ? modifier.GetInt( "modifier.type" ) : modifier.GetInt( "type" );
}

/*-------------------------------------------------------------------------*/

CBlendModifierStack::CBlendModifierStack( ASSETCONVERTER::CConversionReport& report )
    : m_report( report )
    , m_evaluateModifiers( true )
    , m_subdivisionLevelsCap( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CBlendModifierStack::SetEvaluateModifiers( bool evaluate )
{GUCEF_TRACE;

    m_evaluateModifiers = evaluate;
}

/*-------------------------------------------------------------------------*/

bool
CBlendModifierStack::GetEvaluateModifiers( void ) const
{GUCEF_TRACE;

    return m_evaluateModifiers;
}

/*-------------------------------------------------------------------------*/

void
CBlendModifierStack::SetSubdivisionLevelsCap( UInt32 cap )
{GUCEF_TRACE;

    m_subdivisionLevelsCap = cap;
}

/*-------------------------------------------------------------------------*/

UInt32
CBlendModifierStack::GetSubdivisionLevelsCap( void ) const
{GUCEF_TRACE;

    return m_subdivisionLevelsCap;
}

/*-------------------------------------------------------------------------*/

bool
CBlendModifierStack::ChangesMesh( const CBlendStructView& object ) const
{GUCEF_TRACE;

    if ( !m_evaluateModifiers )
        return false;
    CBlendStructView::TViewVector modifiers;
    if ( object.GetList( "modifiers", modifiers ) )
        for ( size_t m=0; m<modifiers.size(); ++m )
            if ( 0 != ( ModifierModeOf( modifiers[ m ] ) & ModifierModeRender ) && IsEvaluated( ModifierTypeOf( modifiers[ m ] ) ) )
                return true;
    return false;
}

/*-------------------------------------------------------------------------*/

UInt32
CBlendModifierStack::ReportUnevaluated( const CBlendStructView& object, const CORE::CString& name ) const
{GUCEF_TRACE;

    CBlendStructView::TViewVector modifiers;
    if ( !object.GetList( "modifiers", modifiers ) )
        return 0;
    UInt32 unevaluated = 0;
    CORE::CString names;
    for ( size_t m=0; m<modifiers.size(); ++m )
    {
        const Int64 type = ModifierTypeOf( modifiers[ m ] );
        if ( 0 == ( ModifierModeOf( modifiers[ m ] ) & ModifierModeRender ) || IsHandledElsewhere( type ) || ( m_evaluateModifiers && IsEvaluated( type ) ) )
            continue;
        ++unevaluated;
        if ( !names.IsNULLOrEmpty() )
            names += ", ";
        names += ModifierNameOf( modifiers[ m ] );
    }
    if ( unevaluated > 0 )
        m_report.AddSkipped( SourceName, name, CORE::UInt32ToString( unevaluated ) + " modifier(s) are not evaluated (" + names + "): the mesh is exported as far as the other modifiers go" );
    return unevaluated;
}

/*-------------------------------------------------------------------------*/

UInt32
CBlendModifierStack::Evaluate( const CBlendStructView& object, const CORE::CString& name, ASSETCONVERTER::CAssetMesh& mesh, CBlendMeshEditor::TFaceMaps& faces, CBlendModifierEnvironment* environment ) const
{GUCEF_TRACE;

    CBlendStructView::TViewVector modifiers;
    if ( !object.GetList( "modifiers", modifiers ) )
        return 0;

    CBlendModifierContext context( object, name, mesh, faces, m_report, environment );
    UInt32 unevaluated = 0;
    CORE::CString names;
    for ( size_t m=0; m<modifiers.size(); ++m )
    {
        const CBlendStructView& modifier = modifiers[ m ];
        const Int64 type = ModifierTypeOf( modifier );
        if ( 0 == ( ModifierModeOf( modifier ) & ModifierModeRender ) || IsHandledElsewhere( type ) )
            continue;

        bool isDone = false;
        if ( IsEvaluated( type ) && m_evaluateModifiers )
        {
            if ( ModifierTypeSubsurf == type && CBlendMeshEditor::HasVertexBoundData( mesh ) )
                m_report.AddSkipped( SourceName, name, "the " + ModifierNameOf( modifier ) + " modifier has no rule for the joint weights and morph targets of the mesh (the subdivision does not give where its new vertices come from): not evaluated" );
            else
            if ( ModifierTypeSubsurf == type )
                isDone = CBlendSubdivisionModifier::Apply( modifier, mesh, context, m_subdivisionLevelsCap );
            else
            if ( ModifierTypeMirror == type )
                isDone = CBlendMirrorModifier::Apply( modifier, mesh, context );
            else
            if ( ModifierTypeArray == type )
                isDone = CBlendArrayModifier::Apply( modifier, mesh, context );
            else
            if ( ModifierTypeSolidify == type )
                isDone = CBlendSolidifyModifier::Apply( modifier, mesh, context );
            else
            if ( ModifierTypeWeightedNormal == type )
                isDone = CBlendWeightedNormalModifier::Apply( modifier, mesh, context );
            else
            if ( ModifierTypeDisplace == type )
                isDone = CBlendDisplaceModifier::Apply( modifier, mesh, context );
        }
        if ( !isDone )
        {
            ++unevaluated;
            if ( !names.IsNULLOrEmpty() )
                names += ", ";
            names += ModifierNameOf( modifier );
        }
    }
    if ( unevaluated > 0 )
        m_report.AddSkipped( SourceName, name, CORE::UInt32ToString( unevaluated ) + " modifier(s) are not evaluated (" + names + "): the mesh is exported as far as the other modifiers go" );
    return unevaluated;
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
