/*
 *  assetpluginUNREAL: Converts a BlendSpace asset of Unreal into an animation graph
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALBLENDSPACECONVERTER_H
#include "assetpluginUNREAL_CUnrealBlendSpaceConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALBLENDSPACECONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALBLENDSPACECONVERTER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALBLENDSPACEREADER_H
#include "assetpluginUNREAL_CUnrealBlendSpaceReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALBLENDSPACEREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALBLENDSPACEREADER_H ? */

#ifndef ASSETCONVERTERLIB_CASSETREFERENCE_H
#include "AssetConverterLib_CAssetReference.h"
#define ASSETCONVERTERLIB_CASSETREFERENCE_H
#endif /* ASSETCONVERTERLIB_CASSETREFERENCE_H ? */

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

CORE::CString
CUnrealBlendSpaceConverter::AnimationNameOf( const CORE::CString& objectPath )
{GUCEF_TRACE;

    CORE::CString name = objectPath;
    const Int32 colon = name.HasChar( ':', true );
    if ( colon >= 0 )
        name = name.SubstrFromRange( 0, (UInt32) colon );
    Int32 start = name.HasChar( '.', false );
    if ( start < 0 )
        start = name.HasChar( '/', false );
    return start >= 0 ? name.SubstrFromRange( (UInt32) start + 1, name.Length() ) : name;
}

/*-------------------------------------------------------------------------*/

static CORE::CString
AxisParameterName( const CUnrealBlendSpace& blendSpace, UInt32 axis, const CORE::CString& given )
{GUCEF_TRACE;

    if ( !given.IsNULLOrEmpty() )
        return given;
    if ( !blendSpace.axes[ axis ].name.IsNULLOrEmpty() )
        return blendSpace.axes[ axis ].name;
    return 0 == axis ? "x" : "y";
}

/*-------------------------------------------------------------------------*/

static void
AddNumber( CORE::CDataNode* array, Float64 value )
{GUCEF_TRACE;

    array->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_FLOAT32 )->SetValue( CORE::CVariant( (Float32) value ) );
}

/*-------------------------------------------------------------------------*/

static void
AddRange( CORE::CDataNode& node, const char* name, const CUnrealBlendSpace::SAxis& axis )
{GUCEF_TRACE;

    if ( !( axis.maximum > axis.minimum ) )
        return;
    CORE::CDataNode* range = node.AddChild( name, GUCEF_DATATYPE_ARRAY );
    AddNumber( range, axis.minimum );
    AddNumber( range, axis.maximum );
}

/*-------------------------------------------------------------------------*/

static void
AddGrid( CORE::CDataNode& node, const CUnrealBlendSpace& blendSpace )
{GUCEF_TRACE;

    const UInt32 axes = blendSpace.twoDimensions ? 2 : 1;
    CORE::CDataNode* grid = node.AddChild( "grid", GUCEF_DATATYPE_OBJECT );
    CORE::CDataNode* divisions = grid->AddChild( "divisions", GUCEF_DATATYPE_ARRAY );
    CORE::CDataNode* minimum = grid->AddChild( "min", GUCEF_DATATYPE_ARRAY );
    CORE::CDataNode* maximum = grid->AddChild( "max", GUCEF_DATATYPE_ARRAY );
    for ( UInt32 a=0; a<axes; ++a )
    {
        AddNumber( divisions, blendSpace.axes[ a ].gridDivisions > 0 ? blendSpace.axes[ a ].gridDivisions : 1 );
        AddNumber( minimum, blendSpace.axes[ a ].minimum );
        AddNumber( maximum, blendSpace.axes[ a ].maximum );
    }
    CORE::CDataNode* elements = grid->AddChild( "elements", GUCEF_DATATYPE_ARRAY );
    for ( size_t e=0; e<blendSpace.grid.size(); ++e )
    {
        CORE::CDataNode* element = elements->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_ARRAY );
        for ( UInt32 k=0; k<3; ++k )
        {
            if ( blendSpace.grid[ e ].samples[ k ] < 0 || !( blendSpace.grid[ e ].weights[ k ] > 0.0f ) )
                continue;
            CORE::CDataNode* pair = element->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_ARRAY );
            AddNumber( pair, blendSpace.grid[ e ].samples[ k ] );
            AddNumber( pair, blendSpace.grid[ e ].weights[ k ] );
        }
    }
}

/*-------------------------------------------------------------------------*/

static void
AddSmoothing( CORE::CDataNode& node, const CUnrealBlendSpace& blendSpace, CORE::CString::StringVector& notes )
{GUCEF_TRACE;

    const UInt32 axes = blendSpace.twoDimensions ? 2 : 1;
    bool any = false;
    for ( UInt32 a=0; a<axes; ++a )
        if ( blendSpace.axes[ a ].smoothingTime > 0.0 )
            any = true;
    if ( !any )
        return;
    CORE::CDataNode* smoothing = node.AddChild( "smoothing", GUCEF_DATATYPE_ARRAY );
    for ( UInt32 a=0; a<axes; ++a )
    {
        const CUnrealBlendSpace::SAxis& axis = blendSpace.axes[ a ];
        CORE::CDataNode* entry = smoothing->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        if ( axis.smoothingTime > 0.0 )
        {
            entry->SetAttribute( "type", axis.smoothingType );
            entry->SetAttribute( "time", (Float32) axis.smoothingTime );
            entry->SetAttribute( "dampingRatio", (Float32) axis.dampingRatio );
            if ( axis.maxSpeed > 0.0 )
                entry->SetAttribute( "maxSpeed", (Float32) axis.maxSpeed );
            notes.push_back( "blend space smoothing " + axis.smoothingType + " approximated" );
        }
        else
            entry->SetAttribute( "time", 0.0f );
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
CUnrealBlendSpaceConverter::AddToScene( CUnrealPackage& package, UInt32 exportIndex, const CUnrealObjectPathResolver& resolver, ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report )
{GUCEF_TRACE;

    const CUnrealPackage::TExportVector& exports = package.GetExports();
    const CORE::CString subject = exportIndex < exports.size() ? exports[ exportIndex ].objectName : CORE::CString( "BlendSpace" );

    CUnrealBlendSpaceReader reader;
    CUnrealBlendSpace blendSpace;
    if ( !reader.Read( package, exportIndex, blendSpace ) )
    {
        report.AddSkipped( "unreal", subject, "Class BlendSpace: the blend space cannot be read: " + reader.GetError() );
        return false;
    }
    if ( blendSpace.samples.empty() )
    {
        report.AddSkipped( "unreal", subject, "Class BlendSpace: the blend space has no samples" );
        return false;
    }
    if ( !blendSpace.skeletonPath.IsNULLOrEmpty() )
    {
        CORE::CString skeletonVfsPath;
        resolver.ResolveReference( blendSpace.skeletonPath, ASSETCONVERTER::CAssetReference::KindDependsOn, skeletonVfsPath, true );
    }

    ASSETCONVERTER::CAssetAnimationGraph graph;
    graph.name = blendSpace.name;
    graph.units = "source:unreal";
    const UInt32 axes = blendSpace.twoDimensions ? 2 : 1;
    CORE::CString names[ 2 ];
    for ( UInt32 a=0; a<axes; ++a )
    {
        names[ a ] = AxisParameterName( blendSpace, a, CORE::CString::Empty );
        if ( 1 == a && names[ 1 ] == names[ 0 ] )
            names[ 1 ] = names[ 0 ] + "_y";
        ASSETCONVERTER::CAssetAnimationGraph::SParameter parameter;
        parameter.name = names[ a ];
        parameter.type = "float";
        parameter.defaultValue[ 0 ] = (Float32) blendSpace.axes[ a ].minimum;
        parameter.hasRange = blendSpace.axes[ a ].maximum > blendSpace.axes[ a ].minimum;
        parameter.minimum = (Float32) blendSpace.axes[ a ].minimum;
        parameter.maximum = (Float32) blendSpace.axes[ a ].maximum;
        parameter.origin = "blend space axis " + CORE::UInt32ToString( a );
        graph.AddParameter( parameter );
    }

    CORE::CString::StringVector notes = blendSpace.notes;
    if ( !BuildNode( blendSpace, resolver, "blendSpace", names[ 0 ], names[ 1 ], graph, notes ) )
    {
        CORE::CString reason = notes.empty() ? CORE::CString( "the node cannot be built" ) : notes.back();
        report.AddSkipped( "unreal", subject, "Class BlendSpace: " + reason );
        return false;
    }
    graph.root = "blendSpace";
    scene.m_animationGraphs.push_back( graph );

    for ( size_t n=0; n<notes.size(); ++n )
        report.AddApproximation( "unreal", subject, notes[ n ] );
    report.AddInfo( "unreal", subject, "blend space " + blendSpace.name + ": " + CORE::UInt64ToString( blendSpace.samples.size() ) + " samples, " + ( blendSpace.twoDimensions ? "2D" : "1D" ) + ", " +
                    ( blendSpace.useGrid ? "grid" : ( blendSpace.twoDimensions ? ( blendSpace.triangles.empty() ? "triangulated by position" : "triangles" ) : "segments" ) ) );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealBlendSpaceConverter::BuildNode( const CUnrealBlendSpace& blendSpace, const CUnrealObjectPathResolver& resolver, const CORE::CString& nodeId, const CORE::CString& parameterX, const CORE::CString& parameterY,
                                       ASSETCONVERTER::CAssetAnimationGraph& graph, CORE::CString::StringVector& notes )
{GUCEF_TRACE;

    if ( blendSpace.samples.empty() )
    {
        notes.push_back( "the blend space has no samples" );
        return false;
    }
    const bool twoDimensions = blendSpace.twoDimensions;

    // the clips first: a sample without animation cannot be played
    GUCEF::vector< UInt32 > clipIndices;
    for ( size_t s=0; s<blendSpace.samples.size(); ++s )
    {
        const CUnrealBlendSpace::SSample& sample = blendSpace.samples[ s ];
        if ( sample.animationPath.IsNULLOrEmpty() )
        {
            notes.push_back( "blend space sample " + CORE::UInt64ToString( s ) + " has no animation" );
            return false;
        }
        CORE::CString vfsPath;
        if ( !resolver.ResolveReference( sample.animationPath, ASSETCONVERTER::CAssetReference::KindDependsOn, vfsPath ) )
        {
            notes.push_back( "blend space sample " + CORE::UInt64ToString( s ) + " animation " + sample.animationPath + " is not in the pack: its clip will not load" );
            vfsPath = CUnrealObjectPathResolver::PackageNameOf( sample.animationPath );
        }
        clipIndices.push_back( graph.AddClip( vfsPath, AnimationNameOf( sample.animationPath ) ) );
    }

    CORE::CDataNode* node = graph.AddNode( nodeId, twoDimensions ? "blendSpace2D" : "blendSpace1D" );
    if ( GUCEF_NULL == node )
    {
        notes.push_back( "the node id " + nodeId + " is not usable" );
        return false;
    }
    if ( twoDimensions )
    {
        node->SetAttribute( "parameterX", AxisParameterName( blendSpace, 0, parameterX ) );
        node->SetAttribute( "parameterY", AxisParameterName( blendSpace, 1, parameterY ) );
        AddRange( *node, "rangeX", blendSpace.axes[ 0 ] );
        AddRange( *node, "rangeY", blendSpace.axes[ 1 ] );
        if ( blendSpace.axes[ 0 ].wrap && blendSpace.axes[ 0 ].maximum > blendSpace.axes[ 0 ].minimum )
            node->SetAttribute( "wrapX", true );
        if ( blendSpace.axes[ 1 ].wrap && blendSpace.axes[ 1 ].maximum > blendSpace.axes[ 1 ].minimum )
            node->SetAttribute( "wrapY", true );
    }
    else
    {
        node->SetAttribute( "parameter", AxisParameterName( blendSpace, 0, parameterX ) );
        AddRange( *node, "range", blendSpace.axes[ 0 ] );
        if ( blendSpace.axes[ 0 ].wrap && blendSpace.axes[ 0 ].maximum > blendSpace.axes[ 0 ].minimum )
            node->SetAttribute( "wrap", true );
    }

    CORE::CDataNode* samples = node->AddChild( "samples", GUCEF_DATATYPE_ARRAY );
    for ( size_t s=0; s<blendSpace.samples.size(); ++s )
    {
        const CUnrealBlendSpace::SSample& sample = blendSpace.samples[ s ];
        CORE::CDataNode* entry = samples->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        entry->SetAttribute( "clip", ASSETCONVERTER::CAssetAnimationGraph::ClipToken( clipIndices[ s ] ) );
        if ( twoDimensions )
        {
            CORE::CDataNode* at = entry->AddChild( "at", GUCEF_DATATYPE_ARRAY );
            AddNumber( at, sample.position[ 0 ] );
            AddNumber( at, sample.position[ 1 ] );
        }
        else
            entry->SetAttribute( "at", (Float32) sample.position[ 0 ] );
        if ( sample.rateScale > 0.0 && sample.rateScale != 1.0 )
            entry->SetAttribute( "speed", (Float32) sample.rateScale );
        else
        if ( !( sample.rateScale > 0.0 ) )
            notes.push_back( "blend space sample " + CORE::UInt64ToString( s ) + " has the rate " + CORE::DoubleToString( sample.rateScale ) + ", played at the rate 1" );
    }

    if ( blendSpace.useGrid )
        AddGrid( *node, blendSpace );
    else
    if ( twoDimensions && !blendSpace.triangles.empty() )
    {
        CORE::CDataNode* triangles = node->AddChild( "triangles", GUCEF_DATATYPE_ARRAY );
        for ( size_t t=0; t+2<blendSpace.triangles.size(); t+=3 )
        {
            CORE::CDataNode* triangle = triangles->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_ARRAY );
            for ( UInt32 k=0; k<3; ++k )
                AddNumber( triangle, blendSpace.triangles[ t + k ] );
        }
    }
    AddSmoothing( *node, blendSpace, notes );
    if ( blendSpace.weightSpeed > 0.0 )
    {
        node->SetAttribute( "weightSpeed", (Float32) blendSpace.weightSpeed );
        node->SetAttribute( "weightEaseInOut", blendSpace.weightEaseInOut );
    }
    if ( !blendSpace.loop )
        node->SetAttribute( "loop", CORE::CString( "once" ) );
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
