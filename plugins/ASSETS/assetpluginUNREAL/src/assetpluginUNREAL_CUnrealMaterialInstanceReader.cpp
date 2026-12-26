/*
 *  assetpluginUNREAL: Follows the parent chain of a material instance to its master material and collects the parameters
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
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPROPERTYREADER_H
#include "assetpluginUNREAL_CUnrealPropertyReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPROPERTYREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPROPERTYREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H
#include "assetpluginUNREAL_CUnrealObjectProperties.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALINSTANCEREADER_H
#include "assetpluginUNREAL_CUnrealMaterialInstanceReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALINSTANCEREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALINSTANCEREADER_H ? */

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
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Whether the bOverride_ flag of a base property override is set */
static bool
IsOverridden( const CORE::CDataNode& overrides, const char* flag )
{GUCEF_TRACE;

    const CORE::CDataNode* value = overrides.FindChild( flag );
    return GUCEF_NULL != value && value->GetValue().AsBool( false );
}

/*-------------------------------------------------------------------------*/

/** The value of a property without the prefix of its enumeration: EMaterialShadingModel::MSM_Cloth and MSM_Cloth are the same */
static CORE::CString
EnumValue( const CORE::CString& text )
{
    const Int32 at = text.HasSubstr( "::" );
    return at >= 0 ? text.SubstrFromRange( (UInt32) at + 2, text.Length() ) : text;
}

/*-------------------------------------------------------------------------*/

/** The object path an object property refers to, empty when it is null */
static CORE::CString
ObjectPathOf( const CORE::CDataNode* node )
{
    return GUCEF_NULL == node ? CORE::CString() : node->GetAttributeValue( "path" ).AsString();
}

/*-------------------------------------------------------------------------*/

/**
 *  The key of the parameter of an entry of one of the parameter arrays of an instance: its name, with the layer or blend
 *  index of CUnrealResolvedMaterial::ParameterKey() when ParameterInfo gives a layer or blend association
 */
static CORE::CString
ParameterNameOf( const CORE::CDataNode& entry )
{
    const CORE::CDataNode* info = entry.FindChild( "ParameterInfo" );
    const CORE::CDataNode* name = GUCEF_NULL != info ? info->FindChild( "Name" ) : GUCEF_NULL;
    if ( GUCEF_NULL == name )
        name = entry.FindChild( "ParameterName" );      // older assets
    if ( GUCEF_NULL == name )
        return CORE::CString();
    const CORE::CDataNode* association = GUCEF_NULL != info ? info->FindChild( "Association" ) : GUCEF_NULL;
    const CORE::CDataNode* index = GUCEF_NULL != info ? info->FindChild( "Index" ) : GUCEF_NULL;
    return CUnrealResolvedMaterial::ParameterKey( name->GetValue().AsString(),
                                                  GUCEF_NULL != association ? association->GetValue().AsString() : CORE::CString(),
                                                  GUCEF_NULL != index ? index->GetValue().AsInt32( 0 ) : 0 );
}

/*-------------------------------------------------------------------------*/

/**
 *  The texture coordinate v of the row of a curve in a curve atlas (CurveLinearColorAtlas): the row is the index of the
 *  curve in GradientCurves, the atlas has TextureHeight rows. False when the atlas cannot be read or does not hold the curve.
 */
static bool
AtlasRowOf( const CORE::CString& atlasPath, const CORE::CString& curvePath, const CUnrealObjectPathResolver& resolver, Float64& v )
{GUCEF_TRACE;

    CORE::CString vfsPath;
    if ( !resolver.ResolveReference( atlasPath, ASSETCONVERTER::CAssetReference::KindDependsOn, vfsPath, true ) )
        return false;
    CUnrealPackage package;
    if ( !package.Open( vfsPath ) )
        return false;
    for ( size_t e=0; e<package.GetExports().size(); ++e )
    {
        const CORE::CString className = package.GetClassName( package.GetExports()[ e ] );
        if ( !package.GetExports()[ e ].outerIndex.IsNull() || "CurveLinearColorAtlas" != className )
            continue;
        CUnrealArchiveReader reader;
        CORE::CDataNode root( "root" );
        CUnrealPropertyReader properties( package );
        if ( !package.OpenExportRange( (UInt32) e, reader ) || !properties.ReadExport( reader, root, className ) )
            return false;
        const CORE::CDataNode* curves = root.FindChild( "GradientCurves" );
        // TextureHeight (UE 4.26 and later), else the square TextureSize; a value that is not stored is the default 256
        const CORE::CDataNode* height = root.FindChild( "TextureHeight" );
        if ( GUCEF_NULL == height )
            height = root.FindChild( "TextureSize" );
        const Float64 rows = GUCEF_NULL != height ? height->GetValue().AsFloat64( 0.0 ) : 256.0;
        for ( UInt32 i=0; GUCEF_NULL != curves && rows > 0.0 && i<curves->GetNrOfDirectChildNodes(); ++i )
            if ( ObjectPathOf( curves->GetChildAtIndex( i ) ) == curvePath )
            {
                v = ( (Float64) i + 0.5 ) / rows;
                return true;
            }
        return false;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

static CUnrealResolvedMaterial::SColour
ColourOf( const CORE::CDataNode* node )
{
    // the members of a FLinearColor as CUnrealNativeStructs names them
    CUnrealResolvedMaterial::SColour colour = { 0.0, 0.0, 0.0, 1.0 };
    if ( GUCEF_NULL != node )
    {
        colour.r = node->GetAttributeValue( "r" ).AsFloat64( 0.0 );
        colour.g = node->GetAttributeValue( "g" ).AsFloat64( 0.0 );
        colour.b = node->GetAttributeValue( "b" ).AsFloat64( 0.0 );
        colour.a = node->GetAttributeValue( "a" ).AsFloat64( 1.0 );
    }
    return colour;
}

/*-------------------------------------------------------------------------*/

/**
 *  Applies the static switches of a static parameter set of an instance: what is set stays. The engine takes the value of
 *  an entry only when its bOverride flag is set, the value of the parent otherwise.
 */
static void
ApplyStaticSwitches( const CORE::CDataNode* parameterSet, CUnrealResolvedMaterial& out )
{GUCEF_TRACE;

    const CORE::CDataNode* switches = GUCEF_NULL != parameterSet ? parameterSet->FindChild( "StaticSwitchParameters" ) : GUCEF_NULL;
    for ( UInt32 i=0; GUCEF_NULL != switches && i<switches->GetNrOfDirectChildNodes(); ++i )
    {
        const CORE::CDataNode* entry = switches->GetChildAtIndex( i );
        const CORE::CString name = ParameterNameOf( *entry );
        const CORE::CDataNode* value = entry->FindChild( "Value" );
        // tagged properties leave out default values: a switch that is overridden without a stored value is off
        if ( !name.IsNULLOrEmpty() && IsOverridden( *entry, "bOverride" ) && !out.HasSwitch( name ) )
            out.switches[ name ] = GUCEF_NULL != value && value->GetValue().AsBool( false );
    }
}

/*-------------------------------------------------------------------------*/

/**
 *  Applies the parameter arrays and base property overrides of an instance: what is set stays
 *  @param editorData the properties of the editor-only data object of the instance, empty when it has none
 */
static void
ApplyInstance( const CORE::CDataNode& root, const CORE::CDataNode& editorData, const CUnrealObjectPathResolver& resolver, CUnrealResolvedMaterial& out )
{
    const CORE::CDataNode* scalars = root.FindChild( "ScalarParameterValues" );
    for ( UInt32 i=0; GUCEF_NULL != scalars && i<scalars->GetNrOfDirectChildNodes(); ++i )
    {
        const CORE::CDataNode* entry = scalars->GetChildAtIndex( i );
        const CORE::CString name = ParameterNameOf( *entry );
        const CORE::CDataNode* value = entry->FindChild( "ParameterValue" );
        if ( name.IsNULLOrEmpty() || GUCEF_NULL == value || out.HasScalar( name ) )
            continue;
        out.scalars[ name ] = value->GetValue().AsFloat64( 0.0 );
        // a curve atlas row parameter: the value is the row of the curve the instance picks
        const CORE::CDataNode* atlas = entry->FindChild( "AtlasData" );
        const CORE::CDataNode* used = GUCEF_NULL != atlas ? atlas->FindChild( "bIsUsedAsAtlasPosition" ) : GUCEF_NULL;
        if ( GUCEF_NULL != used && used->GetValue().AsBool( false ) )
        {
            const CORE::CString atlasPath = ObjectPathOf( atlas->FindChild( "Atlas" ) );
            Float64 v = 0.0;
            if ( AtlasRowOf( atlasPath, ObjectPathOf( atlas->FindChild( "Curve" ) ), resolver, v ) )
            {
                out.atlasPaths[ name ] = atlasPath;
                out.atlasRows[ name ] = v;
            }
            else
                out.problems.push_back( "The curve atlas row of " + name + " is not in the atlas " + atlasPath );
        }
    }
    const CORE::CDataNode* vectors = root.FindChild( "VectorParameterValues" );
    for ( UInt32 i=0; GUCEF_NULL != vectors && i<vectors->GetNrOfDirectChildNodes(); ++i )
    {
        const CORE::CDataNode* entry = vectors->GetChildAtIndex( i );
        const CORE::CString name = ParameterNameOf( *entry );
        if ( !name.IsNULLOrEmpty() && !out.HasColour( name ) )
            out.colours[ name ] = ColourOf( entry->FindChild( "ParameterValue" ) );
    }
    const CORE::CDataNode* textures = root.FindChild( "TextureParameterValues" );
    for ( UInt32 i=0; GUCEF_NULL != textures && i<textures->GetNrOfDirectChildNodes(); ++i )
    {
        const CORE::CDataNode* entry = textures->GetChildAtIndex( i );
        const CORE::CString name = ParameterNameOf( *entry );
        const CORE::CString path = ObjectPathOf( entry->FindChild( "ParameterValue" ) );
        if ( !name.IsNULLOrEmpty() && !out.HasTexture( name ) )
            out.textures[ name ] = path;
    }
    // the static switches: UE 5.2 and later keep them in StaticParametersRuntime, UE 5.1 in StaticParameters of the
    // editor-only data object of the instance, earlier versions in StaticParameters of the instance
    const CORE::CDataNode* runtime = root.FindChild( "StaticParametersRuntime" );
    ApplyStaticSwitches( runtime, out );
    ApplyStaticSwitches( root.FindChild( "StaticParameters" ), out );
    ApplyStaticSwitches( editorData.FindChild( "StaticParameters" ), out );
    // the material layer stack of the instance (FMaterialLayersFunctionsRuntimeData); the nearest instance that has one decides
    const CORE::CDataNode* layers = GUCEF_NULL != runtime ? runtime->FindChild( "MaterialLayers" ) : GUCEF_NULL;
    if ( GUCEF_NULL != layers && out.layerStack.IsEmpty() )
        CUnrealResolvedMaterial::ReadLayerStack( *layers, out.layerStack );
    // base property overrides (FMaterialInstanceBasePropertyOverrides): a value applies only when its bOverride_ flag is set
    // (UMaterialInstance takes the parent's value otherwise, also when the value is stored); tagged properties leave out
    // default values, so a set flag without a stored value overrides with the default of the struct
    const CORE::CDataNode* base = root.FindChild( "BasePropertyOverrides" );
    if ( GUCEF_NULL != base )
    {
        const CORE::CDataNode* blend = base->FindChild( "BlendMode" );
        if ( IsOverridden( *base, "bOverride_BlendMode" ) && out.blendMode.IsNULLOrEmpty() )
            out.blendMode = GUCEF_NULL != blend ? EnumValue( blend->GetValue().AsString() ) : CORE::CString( "BLEND_Opaque" );
        const CORE::CDataNode* shading = base->FindChild( "ShadingModel" );
        if ( IsOverridden( *base, "bOverride_ShadingModel" ) && out.shadingModel.IsNULLOrEmpty() )
            out.shadingModel = GUCEF_NULL != shading ? EnumValue( shading->GetValue().AsString() ) : CORE::CString( "MSM_DefaultLit" );
        const CORE::CDataNode* twoSided = base->FindChild( "TwoSided" );
        if ( IsOverridden( *base, "bOverride_TwoSided" ) && !out.hasTwoSided )
        {
            out.twoSided = GUCEF_NULL != twoSided && twoSided->GetValue().AsBool();
            out.hasTwoSided = true;
        }
        const CORE::CDataNode* clip = base->FindChild( "OpacityMaskClipValue" );
        if ( IsOverridden( *base, "bOverride_OpacityMaskClipValue" ) && !out.hasClipValue )
        {
            out.opacityMaskClipValue = GUCEF_NULL != clip ? clip->GetValue().AsFloat64( 0.3333 ) : 0.3333;
            out.hasClipValue = true;
        }
    }
    // the subsurface profile of an instance (bOverrideSubsurfaceProfile, outside the base property overrides)
    const CORE::CDataNode* overrideProfile = root.FindChild( "bOverrideSubsurfaceProfile" );
    if ( GUCEF_NULL != overrideProfile && overrideProfile->GetValue().AsBool( false ) && out.subsurfaceProfile.IsNULLOrEmpty() )
        out.subsurfaceProfile = ObjectPathOf( root.FindChild( "SubsurfaceProfile" ) );
}

/*-------------------------------------------------------------------------*/

/**
 *  The export that holds the editor-only data of a material (UE 5.1 and later keep the outputs of the material, EmissiveColor,
 *  BaseColor, Opacity and so on, in a MaterialEditorOnlyData object next to the material): the object the EditorOnlyData
 *  property names, else the export of that class that has the material as its outer. -1 when the package has none.
 */
static Int32
FindEditorOnlyData( CUnrealPackage& package, UInt32 masterExport, const CORE::CDataNode& root )
{GUCEF_TRACE;

    const CUnrealPackage::TExportVector& exports = package.GetExports();
    const CORE::CDataNode* property = root.FindChild( "EditorOnlyData" );
    if ( GUCEF_NULL != property )
    {
        const Int32 index = property->GetValue().AsInt32( 0 );
        if ( index > 0 && CUnrealPackageIndex( index ).ToExportIndex() < exports.size() )
            return (Int32) CUnrealPackageIndex( index ).ToExportIndex();
    }
    for ( size_t e=0; e<exports.size(); ++e )
    {
        if ( e == masterExport || !exports[ e ].outerIndex.IsExport() || exports[ e ].outerIndex.ToExportIndex() != masterExport )
            continue;
        if ( "MaterialEditorOnlyData" == package.GetClassName( exports[ e ] ) )
            return (Int32) e;
    }
    return -1;
}

/*-------------------------------------------------------------------------*/

/**
 *  The properties of the editor-only data object of an instance (UE 5.1 and later), the export that has the instance as its
 *  outer. The node stays empty when the instance has none; false when it cannot be read.
 */
static bool
ReadInstanceEditorOnlyData( CUnrealPackage& package, UInt32 instanceExport, CORE::CDataNode& data )
{GUCEF_TRACE;

    const CUnrealPackage::TExportVector& exports = package.GetExports();
    for ( size_t e=0; e<exports.size(); ++e )
    {
        if ( !exports[ e ].outerIndex.IsExport() || exports[ e ].outerIndex.ToExportIndex() != instanceExport )
            continue;
        const CORE::CString className = package.GetClassName( exports[ e ] );
        if ( className.HasSubstr( "EditorOnlyData" ) < 0 )
            continue;
        CUnrealArchiveReader reader;
        CUnrealPropertyReader properties( package );
        return package.OpenExportRange( (UInt32) e, reader ) && properties.ReadExport( reader, data, className );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** The visibility of the layers of the stack an instance holds (FMaterialLayersFunctionsEditorOnlyData::LayerStates) */
static void
ReadLayerStates( const CORE::CDataNode& editorData, CUnrealResolvedMaterial& out )
{GUCEF_TRACE;

    const CORE::CDataNode* parameters = editorData.FindChild( "StaticParameters" );
    const CORE::CDataNode* layers = GUCEF_NULL != parameters ? parameters->FindChild( "MaterialLayers" ) : GUCEF_NULL;
    const CORE::CDataNode* states = GUCEF_NULL != layers ? layers->FindChild( "LayerStates" ) : GUCEF_NULL;
    for ( UInt32 i=0; GUCEF_NULL != states && i<states->GetNrOfDirectChildNodes(); ++i )
        out.layerStack.visible.push_back( states->GetChildAtIndex( i )->GetValue().AsBool( true ) );
}

/*-------------------------------------------------------------------------*/

/**
 *  The defaults of the parameters of the collections the graph reads (CollectionParameter expressions, also those of the
 *  material functions of the pack). The collection package is read from the pack; the values are what the collection
 *  holds, the game may change them at runtime.
 */
static void
ReadCollections( const CUnrealMaterialGraph& graph, const CUnrealObjectPathResolver& resolver, CORE::CString::StringSet& done, CUnrealResolvedMaterial& out )
{GUCEF_TRACE;

    for ( CUnrealMaterialGraph::TNodeMap::const_iterator n = graph.nodes.begin(); n != graph.nodes.end(); ++n )
    {
        if ( "CollectionParameter" != (*n).second.className )
            continue;
        const CORE::CString collectionPath = ObjectPathOf( (*n).second.properties.FindChild( "Collection" ) );
        if ( collectionPath.IsNULLOrEmpty() || !done.insert( collectionPath ).second )
            continue;

        CORE::CString vfsPath;
        CUnrealPackage package;
        if ( !resolver.ResolveReference( collectionPath, ASSETCONVERTER::CAssetReference::KindDependsOn, vfsPath, true ) )
        {
            out.problems.push_back( "The parameter collection " + collectionPath + " is not in the pack: its values are 0" );
            continue;
        }
        if ( !package.Open( vfsPath ) )
        {
            out.problems.push_back( "The parameter collection " + collectionPath + " cannot be read: " + package.GetError() + ": its values are 0" );
            continue;
        }
        Int32 collectionExport = -1;
        for ( size_t e=0; e<package.GetExports().size() && collectionExport < 0; ++e )
        {
            if ( package.GetExports()[ e ].outerIndex.IsNull() && "MaterialParameterCollection" == package.GetClassName( package.GetExports()[ e ] ) )
                collectionExport = (Int32) e;
        }
        CUnrealArchiveReader reader;
        CORE::CDataNode root( "root" );
        CUnrealPropertyReader properties( package );
        if ( collectionExport < 0 || !package.OpenExportRange( (UInt32) collectionExport, reader ) || !properties.ReadExport( reader, root, "MaterialParameterCollection" ) )
        {
            out.problems.push_back( "The package of the parameter collection " + collectionPath + " holds no readable collection: its values are 0" );
            continue;
        }
        const CORE::CDataNode* scalars = root.FindChild( "ScalarParameters" );
        for ( UInt32 i=0; GUCEF_NULL != scalars && i<scalars->GetNrOfDirectChildNodes(); ++i )
        {
            const CORE::CDataNode* entry = scalars->GetChildAtIndex( i );
            const CORE::CDataNode* name = entry->FindChild( "ParameterName" );
            const CORE::CDataNode* value = entry->FindChild( "DefaultValue" );
            if ( GUCEF_NULL != name )
                out.collectionScalars[ CUnrealResolvedMaterial::CollectionKey( collectionPath, name->GetValue().AsString() ) ] = GUCEF_NULL != value ? value->GetValue().AsFloat64( 0.0 ) : 0.0;
        }
        const CORE::CDataNode* vectors = root.FindChild( "VectorParameters" );
        for ( UInt32 i=0; GUCEF_NULL != vectors && i<vectors->GetNrOfDirectChildNodes(); ++i )
        {
            const CORE::CDataNode* entry = vectors->GetChildAtIndex( i );
            const CORE::CDataNode* name = entry->FindChild( "ParameterName" );
            if ( GUCEF_NULL != name )
                out.collectionColours[ CUnrealResolvedMaterial::CollectionKey( collectionPath, name->GetValue().AsString() ) ] = ColourOf( entry->FindChild( "DefaultValue" ) );
        }
    }
    for ( CUnrealMaterialGraph::TFunctionMap::const_iterator f = graph.functions.begin(); f != graph.functions.end(); ++f )
        ReadCollections( (*f).second, resolver, done, out );
}

/*-------------------------------------------------------------------------*/

/** The master material: base properties, then the defaults of the parameter expressions for the parameters nobody set */
static void
ApplyMaster( CUnrealPackage& package, UInt32 masterExport, const CORE::CDataNode& root, const CUnrealObjectPathResolver& resolver, CUnrealResolvedMaterial& out )
{
    const CORE::CDataNode* blend = root.FindChild( "BlendMode" );
    if ( out.blendMode.IsNULLOrEmpty() )
        out.blendMode = GUCEF_NULL != blend ? EnumValue( blend->GetValue().AsString() ) : CORE::CString( "BLEND_Opaque" );
    const CORE::CDataNode* shading = root.FindChild( "ShadingModel" );
    if ( out.shadingModel.IsNULLOrEmpty() )
        out.shadingModel = GUCEF_NULL != shading ? EnumValue( shading->GetValue().AsString() ) : CORE::CString( "MSM_DefaultLit" );
    const CORE::CDataNode* domain = root.FindChild( "MaterialDomain" );
    if ( out.materialDomain.IsNULLOrEmpty() && GUCEF_NULL != domain )
        out.materialDomain = EnumValue( domain->GetValue().AsString() );
    const CORE::CDataNode* decalBlend = root.FindChild( "DecalBlendMode" );
    if ( out.decalBlendMode.IsNULLOrEmpty() && GUCEF_NULL != decalBlend )
        out.decalBlendMode = EnumValue( decalBlend->GetValue().AsString() );
    if ( !out.hasTwoSided )
    {
        const CORE::CDataNode* twoSided = root.FindChild( "TwoSided" );
        out.twoSided = GUCEF_NULL != twoSided && twoSided->GetValue().AsBool();
        out.hasTwoSided = true;
    }
    if ( !out.hasClipValue )
    {
        const CORE::CDataNode* clip = root.FindChild( "OpacityMaskClipValue" );
        out.opacityMaskClipValue = GUCEF_NULL != clip ? clip->GetValue().AsFloat64( 0.3333 ) : 0.3333;
        out.hasClipValue = true;
    }
    const CORE::CDataNode* lighting = root.FindChild( "TranslucencyLightingMode" );
    if ( GUCEF_NULL != lighting )
        out.translucencyLightingMode = EnumValue( lighting->GetValue().AsString() );
    const CORE::CDataNode* refraction = root.FindChild( "RefractionMethod" );
    if ( GUCEF_NULL == refraction )
        refraction = root.FindChild( "RefractionMode" );
    if ( GUCEF_NULL != refraction )
        out.refractionMode = EnumValue( refraction->GetValue().AsString() );
    if ( out.subsurfaceProfile.IsNULLOrEmpty() )
        out.subsurfaceProfile = ObjectPathOf( root.FindChild( "SubsurfaceProfile" ) );
    // booleans that are not stored have the default of the property
    const CORE::CDataNode* tangentSpace = root.FindChild( "bTangentSpaceNormal" );
    out.tangentSpaceNormal = GUCEF_NULL == tangentSpace || tangentSpace->GetValue().AsBool( true );
    const CORE::CDataNode* dither = root.FindChild( "DitherOpacityMask" );
    out.ditherOpacityMask = GUCEF_NULL != dither && dither->GetValue().AsBool( false );
    const CORE::CDataNode* fullyRough = root.FindChild( "bFullyRough" );
    out.fullyRough = GUCEF_NULL != fullyRough && fullyRough->GetValue().AsBool( false );
    const CORE::CDataNode* customizedUVs = root.FindChild( "NumCustomizedUVs" );
    out.numCustomizedUVs = GUCEF_NULL != customizedUVs ? (UInt32) customizedUVs->GetValue().AsInt32( 0 ) : 0;
    if ( out.numCustomizedUVs > 8 )
        out.numCustomizedUVs = 8;

    // the outputs of the material: on the material itself, or in its editor-only data (UE 5.1 and later); the material wins
    CORE::CDataNode merged( root );
    const Int32 editorOnly = FindEditorOnlyData( package, masterExport, root );
    if ( editorOnly >= 0 )
    {
        const CORE::CString editorName = package.GetExports()[ (size_t) editorOnly ].objectName;
        CUnrealArchiveReader editorReader;
        CORE::CDataNode editorData( "root" );
        CUnrealPropertyReader editorProperties( package );
        if ( !package.OpenExportRange( (UInt32) editorOnly, editorReader ) || !editorProperties.ReadExport( editorReader, editorData, "MaterialEditorOnlyData" ) )
            out.problems.push_back( "The editor-only data of " + editorName + " cannot be read" );
        else
        {
            for ( UInt32 c=0; c<editorData.GetNrOfDirectChildNodes(); ++c )
            {
                const CORE::CDataNode* child = editorData.GetChildAtIndex( c );
                if ( GUCEF_NULL == merged.FindChild( child->GetName() ) )
                    merged.AddChild( *child );
            }
        }
    }

    // the expression graph
    out.graph.Read( package, masterExport, &merged, &resolver );
    // the functions of the stack of the instance chain
    for ( size_t l=0; l<out.layerStack.layers.size(); ++l )
        out.graph.AddFunction( out.layerStack.layers[ l ], resolver );
    for ( size_t b=0; b<out.layerStack.blends.size(); ++b )
        out.graph.AddFunction( out.layerStack.blends[ b ], resolver );
    out.problems.insert( out.problems.end(), out.graph.problems.begin(), out.graph.problems.end() );
    CORE::CString::StringSet readCollections;
    ReadCollections( out.graph, resolver, readCollections, out );
    // the expressions that are parameters; a value that equals the default of its property is not stored, so it is 0 or false
    const CUnrealPackage::TExportVector& exports = package.GetExports();
    for ( size_t e=0; e<exports.size(); ++e )
    {
        if ( e == masterExport )
            continue;
        const CORE::CString className = package.GetClassName( exports[ e ] );
        const bool isScalar = "MaterialExpressionScalarParameter" == className;
        const bool isVector = "MaterialExpressionVectorParameter" == className;
        const bool isTexture = "MaterialExpressionTextureSampleParameter2D" == className;
        const bool isSwitch = "MaterialExpressionStaticSwitchParameter" == className || "MaterialExpressionStaticBoolParameter" == className;
        const bool isSample = "MaterialExpressionTextureSample" == className;
        const bool isAtlasRow = "MaterialExpressionCurveAtlasRowParameter" == className;
        if ( !isScalar && !isVector && !isTexture && !isSwitch && !isSample && !isAtlasRow )
            continue;
        CUnrealArchiveReader reader;
        CORE::CDataNode expression( "root" );
        CUnrealPropertyReader properties( package );
        if ( !package.OpenExportRange( (UInt32) e, reader ) || !properties.ReadExport( reader, expression, className ) )
        {
            out.problems.push_back( "The parameter expression " + exports[ e ].objectName + " cannot be read" );
            continue;
        }
        if ( isSample )
        {
            // a texture the master samples as it is, not as a parameter
            const CORE::CString path = ObjectPathOf( expression.FindChild( "Texture" ) );
            if ( !path.IsNULLOrEmpty() )
                out.sampledTextures[ exports[ e ].objectName ] = path;
            continue;
        }
        const CORE::CDataNode* nameNode = expression.FindChild( "ParameterName" );
        if ( GUCEF_NULL == nameNode )
            continue;
        const CORE::CString name = nameNode->GetValue().AsString();
        if ( isAtlasRow )
        {
            // the row of the curve of the expression when no instance picks one
            if ( out.atlasRows.end() != out.atlasRows.find( name ) )
                continue;
            const CORE::CString atlasPath = ObjectPathOf( expression.FindChild( "Atlas" ) );
            Float64 v = 0.0;
            if ( !atlasPath.IsNULLOrEmpty() && AtlasRowOf( atlasPath, ObjectPathOf( expression.FindChild( "Curve" ) ), resolver, v ) )
            {
                out.atlasPaths[ name ] = atlasPath;
                out.atlasRows[ name ] = v;
            }
            else
                out.problems.push_back( "The curve atlas row of " + name + " is not in the atlas " + atlasPath );
            continue;
        }
        if ( isScalar && !out.HasScalar( name ) )
        {
            const CORE::CDataNode* value = expression.FindChild( "DefaultValue" );
            out.scalars[ name ] = GUCEF_NULL != value ? value->GetValue().AsFloat64( 0.0 ) : 0.0;
        }
        else
        if ( isVector && !out.HasColour( name ) )
            out.colours[ name ] = ColourOf( expression.FindChild( "DefaultValue" ) );
        else
        if ( isTexture && !out.HasTexture( name ) )
            out.textures[ name ] = ObjectPathOf( expression.FindChild( "Texture" ) );
        else
        if ( isSwitch && !out.HasSwitch( name ) )
        {
            const CORE::CDataNode* value = expression.FindChild( "DefaultValue" );
            out.switches[ name ] = GUCEF_NULL != value && value->GetValue().AsBool();
        }
    }
}

/*-------------------------------------------------------------------------*/

bool
CUnrealMaterialInstanceReader::Resolve( const CORE::CString& materialPath, const CUnrealObjectPathResolver& resolver, CUnrealResolvedMaterial& out )
{GUCEF_TRACE;

    CORE::CString::StringSet visited;
    CORE::CString path = materialPath;
    for ( UInt32 depth=0; depth<MaxChainDepth; ++depth )
    {
        if ( !visited.insert( path ).second )
        {
            out.problems.push_back( "The parent chain of the material loops at " + path );
            return depth > 0;
        }
        CUnrealPackage package;
        if ( !package.Open( path ) )
        {
            out.problems.push_back( "The package " + path + " cannot be read: " + package.GetError() );
            return depth > 0;
        }
        out.chain.push_back( package.GetSummary().packageName );

        // the material object of the package: a top level export that is an instance or a material
        Int32 materialExport = -1;
        CORE::CString className;
        for ( size_t e=0; e<package.GetExports().size() && materialExport < 0; ++e )
        {
            if ( !package.GetExports()[ e ].outerIndex.IsNull() )
                continue;
            className = package.GetClassName( package.GetExports()[ e ] );
            if ( "MaterialInstanceConstant" == className || "Material" == className )
                materialExport = (Int32) e;
        }
        if ( materialExport < 0 )
        {
            out.problems.push_back( "The package " + package.GetSummary().packageName + " holds no material or material instance" );
            return depth > 0;
        }
        if ( 0 == depth )
            out.name = package.GetExports()[ (size_t) materialExport ].objectName;

        CUnrealArchiveReader reader;
        CORE::CDataNode root( "root" );
        CUnrealPropertyReader properties( package );
        if ( !package.OpenExportRange( (UInt32) materialExport, reader ) || !properties.ReadExport( reader, root, className ) )
        {
            out.problems.push_back( "The properties of " + package.GetExports()[ (size_t) materialExport ].objectName + " cannot be read: " + reader.GetError() );
            return depth > 0;
        }
        if ( "Material" == className )
        {
            out.masterPath = package.GetSummary().packageName + "." + package.GetExports()[ (size_t) materialExport ].objectName;
            ApplyMaster( package, (UInt32) materialExport, root, resolver, out );
            return true;
        }

        const bool hadStack = !out.layerStack.IsEmpty();
        CORE::CDataNode editorData( "root" );
        if ( !ReadInstanceEditorOnlyData( package, (UInt32) materialExport, editorData ) )
            out.problems.push_back( "The editor-only data of " + package.GetExports()[ (size_t) materialExport ].objectName + " cannot be read: static switches it holds are not known" );
        ApplyInstance( root, editorData, resolver, out );
        if ( !hadStack && !out.layerStack.IsEmpty() && out.layerStack.visible.empty() )
            ReadLayerStates( editorData, out );
        const CORE::CString parentPath = ObjectPathOf( root.FindChild( "Parent" ) );
        if ( parentPath.IsNULLOrEmpty() )
        {
            out.problems.push_back( "The material instance " + out.chain.back() + " has no parent" );
            return true;
        }
        if ( !resolver.ResolveReference( parentPath, ASSETCONVERTER::CAssetReference::KindUsesMaterial, path ) )
        {
            out.problems.push_back( "The parent " + parentPath + " is not in the pack (engine or plugin content): its parameters are not known" );
            return true;
        }
    }
    out.problems.push_back( "The parent chain is deeper than " + CORE::UInt32ToString( MaxChainDepth ) + " levels" );
    return true;
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
