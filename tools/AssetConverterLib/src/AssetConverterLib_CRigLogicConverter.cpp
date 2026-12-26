/*
 *  AssetConverterLib: the rig logic of the scene as a gucefANIMATION definition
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

#ifndef ASSETCONVERTERLIB_CDATAFILECODEC_H
#include "AssetConverterLib_CDataFileCodec.h"
#define ASSETCONVERTERLIB_CDATAFILECODEC_H
#endif /* ASSETCONVERTERLIB_CDATAFILECODEC_H ? */

#include "AssetConverterLib_CRigLogicConverter.h"

namespace GUCEF {
namespace ASSETCONVERTER {

const char* const CRigLogicConverter::FileExtension = "guprig";

namespace {

template< typename TTarget, typename TSource >
void
CopyTable( const TSource& from, TTarget& to )
{
    to.inputs = from.inputs;
    to.outputs = from.outputs;
    to.from = from.from;
    to.to = from.to;
    to.slope = from.slope;
    to.cut = from.cut;
}

}

/*-------------------------------------------------------------------------*/

bool
CRigLogicConverter::ToDefinition( const CAssetScene& scene, UInt32 index, ANIMATION::CRigLogicDefinition& definition, CConversionReport& report, const CORE::CString& source )
{GUCEF_TRACE;

    if ( (size_t) index >= scene.m_rigLogics.size() )
    {
        report.AddError( source, "rigLogics", "rig logic " + CORE::UInt32ToString( index ) + " is not in the scene: it has " + CORE::UInt64ToString( scene.m_rigLogics.size() ) );
        return false;
    }
    return ToDefinition( scene.m_rigLogics[ index ], &scene, definition, report, source );
}

/*-------------------------------------------------------------------------*/

bool
CRigLogicConverter::ToDefinition( const CAssetRigLogic& rig, const CAssetScene* scene, ANIMATION::CRigLogicDefinition& definition, CConversionReport& report, const CORE::CString& source )
{GUCEF_TRACE;

    const CORE::CString subject = rig.name.IsNULLOrEmpty() ? CORE::CString( "rig logic" ) : "rig logic " + rig.name;
    CORE::CString problem;
    if ( !rig.IsValid( problem ) )
    {
        report.AddError( source, subject, problem + ": the rig logic is not converted" );
        return false;
    }
    if ( rig.extras.GetAttributeValueOrChildValueByName( "jointRepresentationNonDefault" ).AsBool( false ) )
    {
        report.AddError( source, subject, "the layer jbmd of the rig states a translation or scale representation other than a vector, or a rotation representation that is neither Euler angles nor a quaternion: the runtime has no evaluation for them, the rig logic is not converted" );
        return false;
    }

    ANIMATION::CRigLogicDefinition::SContent c;
    c.name = rig.name;
    c.lodCount = rig.lodCount;
    c.guiControls = rig.guiControls;
    c.rawControls = rig.rawControls;
    c.blendShapes = rig.blendShapes;
    c.animatedMaps = rig.animatedMaps;

    // the joints are named after the nodes of the skin
    const CAssetSkin* skin = ( GUCEF_NULL != scene && rig.skin >= 0 && (size_t) rig.skin < scene->m_skins.size() ) ? &scene->m_skins[ rig.skin ] : GUCEF_NULL;
    c.jointNames.resize( rig.jointOfOutput.size() );
    UInt32 notInSkin = 0;
    for ( size_t j=0; j<rig.jointOfOutput.size(); ++j )
    {
        const UInt32 skinJoint = rig.jointOfOutput[ j ];
        if ( CAssetRigLogic::NoJoint == skinJoint )
        {
            ++notInSkin;
            continue;
        }
        if ( GUCEF_NULL == skin || (size_t) skinJoint >= skin->joints.size() || skin->joints[ skinJoint ] >= scene->m_nodes.size() )
        {
            report.AddError( source, subject, "joint " + CORE::UInt64ToString( j ) + " of the rig is joint " + CORE::UInt32ToString( skinJoint ) + " of the skin " + CORE::Int32ToString( rig.skin ) + ", which the scene does not have: the rig logic is not converted" );
            return false;
        }
        c.jointNames[ j ] = scene->m_nodes[ skin->joints[ skinJoint ] ].name;
    }
    if ( notInSkin > 0 )
        report.AddInfo( source, subject, CORE::UInt32ToString( notInSkin ) + " joints of the rig are not in the skin: they get no name and are left alone by the runtime" );

    c.neutralTranslations = rig.neutralTranslations;
    c.neutralRotations = rig.neutralRotations;
    c.neutralRotationsAreQuaternions = rig.neutralRotationsAreQuaternions;
    c.rotationOrder = rig.rotationOrder;
    c.jointRotationRepresentations = rig.jointRotationRepresentations;
    c.rotationSigns = rig.rotationSigns;
    c.quaternionSpace = rig.quaternionSpace;
    c.quaternionSpaceDeterminant = rig.quaternionSpaceDeterminant;
    for ( int pass=0; pass<2; ++pass )
    {
        const CAssetRigLogic::SRotationSetup::TVector& from = 0 == pass ? rig.twists : rig.swings;
        ANIMATION::CRigLogicDefinition::SRotationSetup::TVector& to = 0 == pass ? c.twists : c.swings;
        for ( size_t s=0; s<from.size(); ++s )
        {
            ANIMATION::CRigLogicDefinition::SRotationSetup setup;
            setup.twistAxis = from[ s ].twistAxis;
            setup.blendWeights = from[ s ].blendWeights;
            setup.outputJoints = from[ s ].outputJoints;
            setup.inputControls = from[ s ].inputControls;
            to.push_back( setup );
        }
    }
    CopyTable( rig.guiToRaw, c.guiToRaw );
    CopyTable( rig.rawToAnimatedMaps, c.rawToAnimatedMaps );
    c.animatedMapLods = rig.animatedMapLods;
    c.psdCount = rig.psdCount;
    c.psdRows = rig.psdRows;
    c.psdColumns = rig.psdColumns;
    c.psdValues = rig.psdValues;
    c.jointRows = rig.jointRows;
    c.solverInputCount = rig.solverInputCount;
    // the runtime wants a bound for the inputs of the groups: the DNA of a rig states the number of inputs the joints read, which is
    // less than that bound when an input in between is not read (the groups name the inputs by their index in the input vector)
    c.jointColumns = rig.jointColumns;
    for ( size_t g=0; g<rig.jointGroups.size(); ++g )
        for ( size_t i=0; i<rig.jointGroups[ g ].inputs.size(); ++i )
            if ( rig.jointGroups[ g ].inputs[ i ] >= c.jointColumns )
                c.jointColumns = rig.jointGroups[ g ].inputs[ i ] + 1;
    for ( size_t g=0; g<rig.jointGroups.size(); ++g )
    {
        ANIMATION::CRigLogicDefinition::SJointGroup group;
        group.lods = rig.jointGroups[ g ].lods;
        group.inputs = rig.jointGroups[ g ].inputs;
        group.outputs = rig.jointGroups[ g ].outputs;
        group.values = rig.jointGroups[ g ].values;
        group.joints = rig.jointGroups[ g ].joints;
        c.jointGroups.push_back( group );
    }
    c.blendShapeLods = rig.blendShapeLods;
    c.blendShapeInputs = rig.blendShapeInputs;
    c.blendShapeOutputs = rig.blendShapeOutputs;
    for ( size_t s=0; s<rig.rbfSolvers.size(); ++s )
    {
        const CAssetRigLogic::SRbfSolver& from = rig.rbfSolvers[ s ];
        ANIMATION::CRigLogicDefinition::SRbfSolver solver;
        solver.name = from.name;
        solver.rawControlIndices = from.rawControls;
        solver.poseIndices = from.poses;
        solver.targetValues = from.targetValues;
        solver.radius = from.radius;
        solver.automaticRadius = from.automaticRadius;
        solver.weightThreshold = from.weightThreshold;
        solver.solverType = from.solverType;
        solver.distanceMethod = from.distanceMethod;
        solver.normalizeMethod = from.normalizeMethod;
        solver.functionType = from.functionType;
        solver.twistAxis = from.twistAxis;
        c.rbfSolvers.push_back( solver );
    }
    for ( size_t p=0; p<rig.rbfPoses.size(); ++p )
    {
        ANIMATION::CRigLogicDefinition::SRbfPose pose;
        pose.scale = rig.rbfPoses[ p ].scale;
        pose.inputControlIndices = rig.rbfPoses[ p ].inputControls;
        pose.outputControlIndices = rig.rbfPoses[ p ].outputControls;
        pose.outputControlWeights = rig.rbfPoses[ p ].outputWeights;
        c.rbfPoses.push_back( pose );
    }
    c.rbfLodSolvers = rig.rbfLodSolvers;
    c.mlControlNames = rig.mlControls;
    c.ml = rig.ml;

    ANIMATION::CRigLogicDefinition converted;
    converted.SetContent( c );
    if ( !converted.IsValid( problem ) )
    {
        report.AddError( source, subject, "the runtime refuses the rig logic: " + problem );
        return false;
    }
    definition = converted;
    const CORE::CString unevaluated = rig.extras.GetAttributeValueOrChildValueByName( "unevaluatedLayers" ).AsString( CORE::CString::Empty );
    if ( !unevaluated.IsNULLOrEmpty() )
        report.AddWarning( source, subject, "layers of the source rig that the runtime does not evaluate: " + unevaluated );
    if ( rig.solvers.GetNrOfDirectChildNodes() > 0 )
    {
        CORE::CString layers;
        for ( const CORE::CDataNode* layer = rig.solvers.GetFirstChild(); GUCEF_NULL != layer; layer = layer->GetNext() )
            layers += ( layers.IsNULLOrEmpty() ? "" : ", " ) + layer->GetName();
        report.AddWarning( source, subject, "layers of the source rig that are not decoded and not evaluated (" + layers + "): the joint and blend shape values that depend on them are missing" );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRigLogicConverter::ToFile( const ANIMATION::CRigLogicDefinition& definition, CORE::CDynamicBuffer& bytes, CConversionReport& report, const CORE::CString& source, const CORE::CString& fileName )
{GUCEF_TRACE;

    CORE::CString problem;
    if ( !definition.IsValid( problem ) )
    {
        report.AddError( source, fileName, "the rig logic cannot be written: " + problem );
        return false;
    }
    if ( !CDataFileCodec::IsCodecAvailable( fileName ) )
    {
        report.AddError( source, fileName, "the rig logic file \"" + fileName + "\" names no data node codec that is registered: the last extension is the codec (\"" + CDataFileCodec::GetCodecName( fileName ) + "\")" );
        return false;
    }
    CORE::CDataNode tree;
    if ( !definition.Serialize( tree ) )
    {
        report.AddError( source, fileName, "the rig logic cannot be written: an array does not fit the 32 bit size of its text" );
        return false;
    }
    if ( !CDataFileCodec::ToBuffer( tree, fileName, bytes ) )
    {
        report.AddError( source, fileName, "the rig logic cannot be written with the codec \"" + CDataFileCodec::GetCodecName( fileName ) + "\"" );
        return false;
    }
    return true;
}

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */
