/*
 *  AssetWorkbenchLib: the cloth, the hair and the rig logic of the model that is shown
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

#include <math.h>
#include <algorithm>

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_ANIMATION_CTRANSFORMHIERARCHYSOLVER_H
#include "gucefANIMATION_CTransformHierarchySolver.h"
#define GUCEF_ANIMATION_CTRANSFORMHIERARCHYSOLVER_H
#endif /* GUCEF_ANIMATION_CTRANSFORMHIERARCHYSOLVER_H ? */

#ifndef ASSETCONVERTERLIB_CDATAFILECODEC_H
#include "AssetConverterLib_CDataFileCodec.h"
#define ASSETCONVERTERLIB_CDATAFILECODEC_H
#endif /* ASSETCONVERTERLIB_CDATAFILECODEC_H ? */

#ifndef ASSETWORKBENCHLIB_SSUBMESHGEOMETRY_H
#include "AssetWorkbenchLib_SSubMeshGeometry.h"
#define ASSETWORKBENCHLIB_SSUBMESHGEOMETRY_H
#endif /* ASSETWORKBENCHLIB_SSUBMESHGEOMETRY_H ? */

#ifndef ASSETWORKBENCHLIB_CISTAGELINESET_H
#include "AssetWorkbenchLib_CIStageLineSet.h"
#define ASSETWORKBENCHLIB_CISTAGELINESET_H
#endif /* ASSETWORKBENCHLIB_CISTAGELINESET_H ? */

#ifndef ASSETWORKBENCHLIB_ESTAGEVISIBILITYKIND_H
#include "AssetWorkbenchLib_EStageVisibilityKind.h"
#define ASSETWORKBENCHLIB_ESTAGEVISIBILITYKIND_H
#endif /* ASSETWORKBENCHLIB_ESTAGEVISIBILITYKIND_H ? */

#include "AssetWorkbenchLib_CModelRigFeatures.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The colour of a strand that the groom has no colours for */
const Float32 DefaultHairColour[ 3 ] = { 0.35f, 0.24f, 0.15f };

CORE::CString
FolderOf( const CORE::CString& name )
{GUCEF_TRACE;

    const Int32 slash = name.HasChar( '/', false );
    return slash < 0 ? CORE::CString() : name.SubstrFromRange( 0, (UInt32) slash );
}

/** The name of a mesh as the documents and the files are compared by: without folder, extension and the characters a file name has no use for */
CORE::CString
MeshKey( const CORE::CString& name )
{GUCEF_TRACE;

    const Int32 slash = name.HasChar( '/', false );
    CORE::CString key = ( slash < 0 ? name : name.SubstrFromRange( (UInt32) slash + 1, name.Length() ) ).Lowercase();
    const CORE::CString extension = ".mesh";
    if ( key.Length() > extension.Length() && key.SubstrFromRange( key.Length() - extension.Length(), key.Length() ) == extension )
        key = key.SubstrFromRange( 0, key.Length() - extension.Length() );
    CORE::CString plain;
    for ( UInt32 i=0; i<key.ByteSize()-1; ++i )
    {
        const char c = key.C_String()[ i ];
        plain += ( c >= 'a' && c <= 'z' ) || ( c >= '0' && c <= '9' ) || (UInt8) c >= 0x80 ? c : '_';
    }
    return plain;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const Float32 CModelRigFeatures::LongestStep = 0.25f;
const CORE::CString CModelRigFeatures::HairLines = "Hair";

/*-------------------------------------------------------------------------*/

CModelRigFeatures::CModelRigFeatures( CIWorkbenchStage& stage )
    : m_stage( stage )
    , m_model( GUCEF_NULL )
    , m_meshName()
    , m_skeleton()
    , m_shown( true )
    , m_problems()
    , m_world()
    , m_matrices()
    , m_cloths()
    , m_clothSubMeshes()
    , m_clothPose()
    , m_clothPositions()
    , m_clothNormals()
    , m_clothFailed( false )
    , m_clothStarts( true )
    , m_hairNames()
    , m_hairPoints()
    , m_hairJoints()
    , m_hairWeights()
    , m_hairLines()
    , m_hairDrawn( false )
    , m_rigLogic()
    , m_parameters()
    , m_rigLogicName()
    , m_hasRigLogic( false )
    , m_controlsSet( false )
    , m_controls()
    , m_weightOfShape()
    , m_localPose()
    , m_modelPose()
{GUCEF_TRACE;

    for ( UInt32 f=0; f<(UInt32) FEATURE_COUNT; ++f )
        m_enabled[ f ] = true;
    m_rigLogic.SetWeightSink( this );
}

/*-------------------------------------------------------------------------*/

CModelRigFeatures::~CModelRigFeatures()
{GUCEF_TRACE;

    Detach();
    m_rigLogic.SetWeightSink( GUCEF_NULL );
}

/*-------------------------------------------------------------------------*/

const char*
CModelRigFeatures::GetFeatureName( EFeature feature )
{GUCEF_TRACE;

    switch ( feature )
    {
        case FEATURE_CLOTH:     return "Cloth";
        case FEATURE_HAIR:      return "Hair";
        case FEATURE_RIG_LOGIC: return "Rig logic";
        default:                return "";
    }
}

/*-------------------------------------------------------------------------*/

void
CModelRigFeatures::AddProblem( const CORE::CString& problem )
{GUCEF_TRACE;

    m_problems.push_back( problem );
    GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CModelRigFeatures: " << m_meshName << ": " << problem );
}

/*-------------------------------------------------------------------------*/

void
CModelRigFeatures::Attach( CIStageModel& model, const CORE::CString& meshName )
{GUCEF_TRACE;

    Detach();
    if ( !model.IsLoaded() )
        return;
    m_model = &model;
    m_meshName = meshName;
    if ( model.HasSkeleton() )
        m_skeleton = model.GetSkeletonDefinition();
    ReadCloths();
    ReadHair();
    ReadRigLogic();
}

/*-------------------------------------------------------------------------*/

void
CModelRigFeatures::Detach( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_model )
    {
        m_model->GetDeformedSurface().Detach();
        ClearHair();
    }
    for ( size_t c=0; c<m_cloths.size(); ++c )
        GUCEF_DELETE m_cloths[ c ];
    m_cloths.clear();
    m_clothSubMeshes.clear();
    m_clothPositions.clear();
    m_clothNormals.clear();
    m_clothFailed = false;
    m_clothStarts = true;
    m_hairNames.clear();
    m_hairPoints.clear();
    m_hairJoints.clear();
    m_hairWeights.clear();
    m_hairLines.clear();
    m_rigLogicName.Clear();
    m_hasRigLogic = false;
    m_controlsSet = false;
    m_controls.clear();
    m_weightOfShape.clear();
    m_problems.clear();
    m_shown = true;
    m_skeleton = ANIMATION::TSkeletonDefinitionPtr();
    m_meshName.Clear();
    m_model = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CModelRigFeatures::ReadDocuments( const char* kind, CORE::CString::StringVector& names, GUCEF::vector< CORE::CDataNode >& documents )
{GUCEF_TRACE;

    names.clear();
    documents.clear();
    const CORE::CString extension = CORE::CString( "." ) + kind + ".";
    const CORE::CString folder = FolderOf( m_meshName );
    CORE::CString::StringVector found;
    m_model->ListResources( CORE::CString( "*" ) + extension + "*", found );
    for ( size_t i=0; i<found.size(); ++i )
    {
        if ( FolderOf( found[ i ] ) != folder )
            continue;
        CORE::CDynamicBuffer bytes( true );
        CORE::CDataNode tree;
        if ( !m_model->OpenResource( found[ i ], bytes ) || !ASSETCONVERTER::CDataFileCodec::FromBuffer( bytes, found[ i ], tree ) )
        {
            AddProblem( found[ i ] + " cannot be read" );
            continue;
        }
        names.push_back( found[ i ] );
        documents.push_back( tree );
    }
}

/*-------------------------------------------------------------------------*/

void
CModelRigFeatures::ReadCloths( void )
{GUCEF_TRACE;

    CORE::CString::StringVector names;
    GUCEF::vector< CORE::CDataNode > documents;
    ReadDocuments( ANIMATION::CClothDefinition::FileExtension, names, documents );
    for ( size_t d=0; d<documents.size(); ++d )
    {
        ANIMATION::CClothDefinition definition;
        CORE::CString problem;
        if ( !definition.Deserialize( documents[ d ], problem ) )
        {
            AddProblem( names[ d ] + ": " + problem );
            continue;
        }
        const CORE::CString& mesh = definition.GetContent().renderMesh;
        if ( !mesh.IsNULLOrEmpty() && MeshKey( mesh ) != MeshKey( m_meshName ) )
            continue;
        if ( !AddCloth( names[ d ], definition, problem ) )
            AddProblem( names[ d ] + ": " + problem );
    }
}

/*-------------------------------------------------------------------------*/

bool
CModelRigFeatures::AddCloth( const CORE::CString&, const ANIMATION::CClothDefinition& definition, CORE::CString& problem )
{GUCEF_TRACE;

    if ( m_skeleton.IsNULL() )
    {
        problem = "the model has no skeleton for the cloth";
        return false;
    }
    CIStageDeformedSurface::TUInt32Vector subMeshes( definition.GetContent().renderSubMeshes.begin(), definition.GetContent().renderSubMeshes.end() );
    if ( subMeshes.empty() )
        for ( UInt32 s=0; s<m_model->GetSubMeshCount(); ++s )
            subMeshes.push_back( s );
    for ( size_t s=0; s<subMeshes.size(); ++s )
        for ( size_t other=0; other<m_clothSubMeshes.size(); ++other )
            if ( subMeshes[ s ] == m_clothSubMeshes[ other ] )
            {
                problem = "another cloth has the sub mesh " + CORE::UInt32ToString( subMeshes[ s ] ) + " already";
                return false;
            }

    CCloth* cloth = GUCEF_NEW CCloth();
    cloth->definition = definition;
    bool hasNormals = true;
    bool ok = true;
    for ( size_t s=0; ok && s<subMeshes.size(); ++s )
    {
        SSubMeshGeometry geometry;
        CStageBoneAssignments assignments;
        if ( subMeshes[ s ] >= m_model->GetSubMeshCount() || !m_model->ReadSubMesh( subMeshes[ s ], geometry ) || !m_model->ReadBoneAssignments( subMeshes[ s ], assignments ) )
        {
            problem = "the vertices and skin weights of the sub mesh " + CORE::UInt32ToString( subMeshes[ s ] ) + " cannot be read";
            ok = false;
            break;
        }
        cloth->firstVertices.push_back( (UInt32) ( cloth->restPositions.size() / 3 ) );
        cloth->restPositions.insert( cloth->restPositions.end(), geometry.positions.begin(), geometry.positions.end() );
        cloth->restNormals.insert( cloth->restNormals.end(), geometry.normals.begin(), geometry.normals.end() );
        cloth->assignments.push_back( assignments );
        hasNormals = hasNormals && geometry.normals.size() == geometry.positions.size();
    }
    const UInt32 count = (UInt32) ( cloth->restPositions.size() / 3 );
    if ( ok && count != definition.GetRenderVertexCount() )
    {
        problem = "the cloth maps " + CORE::UInt32ToString( definition.GetRenderVertexCount() ) + " vertices, the sub meshes it names have " + CORE::UInt32ToString( count );
        ok = false;
    }
    if ( ok && !cloth->solver.Bind( cloth->definition, *m_skeleton, problem ) )
        ok = false;
    if ( !ok )
    {
        GUCEF_DELETE cloth;
        return false;
    }
    if ( !hasNormals )
        cloth->restNormals.clear();
    cloth->skinnedPositions.assign( cloth->restPositions.size(), 0.0f );
    cloth->skinnedNormals.assign( cloth->restNormals.size(), 0.0f );
    cloth->positions.assign( cloth->restPositions.size(), 0.0f );
    cloth->normals.assign( cloth->restPositions.size(), 0.0f );
    m_cloths.push_back( cloth );
    m_clothSubMeshes.insert( m_clothSubMeshes.end(), subMeshes.begin(), subMeshes.end() );
    m_clothPositions.resize( m_clothPositions.size() + cloth->restPositions.size(), 0.0f );
    m_clothNormals.resize( m_clothPositions.size(), 0.0f );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CModelRigFeatures::ReadHair( void )
{GUCEF_TRACE;

    CORE::CString::StringVector names;
    GUCEF::vector< CORE::CDataNode > documents;
    ReadDocuments( ANIMATION::CHairStrandsDefinition::FileExtension, names, documents );
    GUCEF::vector< ANIMATION::CHairStrandsDefinition > grooms;
    UInt32 points = 0;
    for ( size_t d=0; d<documents.size(); ++d )
    {
        ANIMATION::CHairStrandsDefinition definition;
        CORE::CString problem;
        if ( !definition.Deserialize( documents[ d ], problem ) )
        {
            AddProblem( names[ d ] + ": " + problem );
            continue;
        }
        const ANIMATION::CHairStrandsDefinition::SContent& content = definition.GetContent();
        if ( !content.bindMesh.IsNULLOrEmpty() )
        {
            if ( MeshKey( content.bindMesh ) != MeshKey( m_meshName ) )
                continue;
        }
        else
        if ( !content.nodeName.IsNULLOrEmpty() && ( m_skeleton.IsNULL() || m_skeleton->FindBone( content.nodeName ) < 0 ) )
            continue;       // the groom sits on a node of something else
        bool hasJoints = true;
        for ( size_t b=0; hasJoints && b<content.boneNames.size(); ++b )
            if ( m_skeleton.IsNULL() || m_skeleton->FindBone( content.boneNames[ b ] ) < 0 )
            {
                AddProblem( names[ d ] + ": the model has no joint " + content.boneNames[ b ] );
                hasJoints = false;
            }
        if ( !hasJoints )
            continue;
        grooms.push_back( definition );
        points += definition.GetPointCount();
        m_hairNames.push_back( content.name.IsNULLOrEmpty() ? names[ d ] : content.name );
    }
    const UInt32 stride = points > MaximumHairPoints ? ( points + MaximumHairPoints - 1 ) / MaximumHairPoints : 1;
    for ( size_t g=0; g<grooms.size(); ++g )
        AddGroom( grooms[ g ], stride );
}

/*-------------------------------------------------------------------------*/

void
CModelRigFeatures::AddGroom( const ANIMATION::CHairStrandsDefinition& definition, UInt32 stride )
{GUCEF_TRACE;

    const ANIMATION::CHairStrandsDefinition::SContent& content = definition.GetContent();
    const Int32 nodeJoint = m_skeleton.IsNULL() || content.nodeName.IsNULLOrEmpty() ? -1 : m_skeleton->FindBone( content.nodeName );
    for ( UInt32 g=0; g<(UInt32) content.groups.size(); ++g )
    {
        const ANIMATION::CHairStrandsDefinition::SGroup& group = content.groups[ g ];
        ANIMATION::CHairStrandsDefinition::TUInt32Vector strands;
        definition.GetDrawnStrands( g, strands );
        for ( size_t k=0; k<strands.size(); k+=stride )
        {
            const UInt32 strand = strands[ k ];
            const UInt32 binding = (UInt32) m_hairJoints.size();
            if ( !group.bindJoints.empty() )
            {
                for ( UInt32 j=0; j<group.bindInfluences; ++j )
                {
                    const size_t at = (size_t) strand * group.bindInfluences + j;
                    if ( !( group.bindWeights[ at ] > 0.0f ) )
                        continue;
                    m_hairJoints.push_back( (UInt32) m_skeleton->FindBone( content.boneNames[ group.bindJoints[ at ] ] ) );
                    m_hairWeights.push_back( group.bindWeights[ at ] );
                }
            }
            else
            if ( nodeJoint >= 0 )
            {
                m_hairJoints.push_back( (UInt32) nodeJoint );
                m_hairWeights.push_back( 1.0f );
            }
            m_hairJoints.push_back( 0 );
            m_hairWeights.push_back( -1.0f );

            const UInt32 first = group.strandFirstPoint[ strand ];
            for ( UInt32 p=0; p<group.strandPointCount[ strand ]; ++p )
            {
                CHairPoint point;
                for ( UInt32 a=0; a<3; ++a )
                {
                    point.position[ a ] = group.points[ (size_t) ( first + p ) * 3 + a ];
                    point.colour[ a ] = group.colours.empty() ? DefaultHairColour[ a ] : group.colours[ (size_t) ( first + p ) * 3 + a ];
                }
                point.binding = binding;
                point.isFirst = 0 == p;
                m_hairPoints.push_back( point );
            }
        }
    }
}

/*-------------------------------------------------------------------------*/

UInt32
CModelRigFeatures::CountDriven( const ANIMATION::CRigLogicDefinition& definition ) const
{GUCEF_TRACE;

    UInt32 count = 0;
    const ANIMATION::CRigLogicDefinition::SContent& content = definition.GetContent();
    for ( size_t j=0; j<content.jointNames.size(); ++j )
        count += m_skeleton->FindBone( content.jointNames[ j ] ) >= 0 ? 1 : 0;
    const CIStageMorphWeights& weights = m_model->GetMorphWeights();
    for ( size_t s=0; weights.IsAttached() && s<content.blendShapes.size(); ++s )
        count += weights.FindWeight( content.blendShapes[ s ] ) >= 0 ? 1 : 0;
    return count;
}

/*-------------------------------------------------------------------------*/

void
CModelRigFeatures::ReadRigLogic( void )
{GUCEF_TRACE;

    if ( m_skeleton.IsNULL() )
        return;
    CORE::CString::StringVector names;
    GUCEF::vector< CORE::CDataNode > documents;
    ReadDocuments( ANIMATION::CRigLogicDefinition::FileExtension, names, documents );
    // a model has one rig: of several in the folder the one that drives the most of it
    ANIMATION::CRigLogicDefinition best;
    UInt32 bestCount = 0;
    CORE::CString problem;
    for ( size_t d=0; d<documents.size(); ++d )
    {
        ANIMATION::CRigLogicDefinition definition;
        if ( !definition.Deserialize( documents[ d ], problem ) )
        {
            AddProblem( names[ d ] + ": " + problem );
            continue;
        }
        const UInt32 driven = CountDriven( definition );
        if ( driven <= bestCount )
            continue;
        best = definition;
        bestCount = driven;
        m_rigLogicName = definition.GetContent().name.IsNULLOrEmpty() ? names[ d ] : definition.GetContent().name;
    }
    if ( 0 == bestCount )
        return;
    if ( !m_rigLogic.SetDefinition( best, problem ) || !m_rigLogic.BindParameters( m_parameters, problem ) || !m_rigLogic.Bind( *m_skeleton, GUCEF_NULL, problem ) )
    {
        AddProblem( m_rigLogicName + ": " + problem );
        return;
    }
    const CORE::CString::StringVector& shapes = m_rigLogic.GetDefinition().GetContent().blendShapes;
    m_weightOfShape.assign( shapes.size(), -1 );
    const CIStageMorphWeights& weights = m_model->GetMorphWeights();
    for ( size_t s=0; weights.IsAttached() && s<shapes.size(); ++s )
        m_weightOfShape[ s ] = weights.FindWeight( shapes[ s ] );
    m_modelPose.Reserve( m_skeleton->GetBoneCount() );
    m_hasRigLogic = true;
}

/*-------------------------------------------------------------------------*/

bool
CModelRigFeatures::Has( EFeature feature ) const
{GUCEF_TRACE;

    switch ( feature )
    {
        case FEATURE_CLOTH:     return !m_cloths.empty();
        case FEATURE_HAIR:      return !m_hairPoints.empty();
        case FEATURE_RIG_LOGIC: return m_hasRigLogic;
        default:                return false;
    }
}

/*-------------------------------------------------------------------------*/

CORE::CString
CModelRigFeatures::Describe( EFeature feature ) const
{GUCEF_TRACE;

    if ( !Has( feature ) )
        return CORE::CString();
    if ( FEATURE_RIG_LOGIC == feature )
        return m_rigLogicName;
    CORE::CString text;
    const size_t count = FEATURE_CLOTH == feature ? m_cloths.size() : m_hairNames.size();
    for ( size_t i=0; i<count; ++i )
        text += CORE::CString( i > 0 ? ", " : "" ) + ( FEATURE_CLOTH == feature ? m_cloths[ i ]->definition.GetContent().name : m_hairNames[ i ] );
    return text;
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector&
CModelRigFeatures::GetProblems( void ) const
{GUCEF_TRACE;

    return m_problems;
}

/*-------------------------------------------------------------------------*/

void
CModelRigFeatures::SetEnabled( EFeature feature, bool enabled )
{GUCEF_TRACE;

    if ( (Int32) feature < 0 || (Int32) feature >= (Int32) FEATURE_COUNT || enabled == m_enabled[ feature ] )
        return;
    m_enabled[ feature ] = enabled;
    m_clothStarts = m_clothStarts || FEATURE_CLOTH == feature;
    if ( GUCEF_NULL == m_model )
        return;
    if ( !enabled && FEATURE_CLOTH == feature )
        m_model->GetDeformedSurface().Detach();
    if ( !enabled && FEATURE_HAIR == feature )
        ClearHair();
}

/*-------------------------------------------------------------------------*/

bool
CModelRigFeatures::IsEnabled( EFeature feature ) const
{GUCEF_TRACE;

    return (Int32) feature >= 0 && (Int32) feature < (Int32) FEATURE_COUNT && m_enabled[ feature ];
}

/*-------------------------------------------------------------------------*/

void
CModelRigFeatures::SetShown( bool shown )
{GUCEF_TRACE;

    if ( shown == m_shown )
        return;
    m_shown = shown;
    m_clothStarts = true;
    if ( shown || GUCEF_NULL == m_model )
        return;
    m_model->GetDeformedSurface().Detach();
    ClearHair();
}

/*-------------------------------------------------------------------------*/

void
CModelRigFeatures::SetWorld( const MATH::CTTransform3D< Float32 >& world )
{GUCEF_TRACE;

    m_world = world;
    m_clothStarts = true;
}

/*-------------------------------------------------------------------------*/

void
CModelRigFeatures::OnPose( Float32 seconds, bool jump, const ANIMATION::CPose* pose, const CORE::CString::StringVector& names, const TFloat32Vector& values )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_model )
        return;
    const Float32 step = seconds > LongestStep ? LongestStep : ( seconds > 0.0f ? seconds : 0.0f );
    if ( m_hasRigLogic && m_enabled[ FEATURE_RIG_LOGIC ] )
        ApplyRigLogic( step, pose, names, values );
    const bool cloth = m_shown && m_enabled[ FEATURE_CLOTH ] && !m_cloths.empty() && !m_clothFailed;
    const bool hair = m_shown && m_enabled[ FEATURE_HAIR ] && !m_hairPoints.empty();
    if ( !cloth && !hair )
        return;
    if ( !m_skeleton.IsNULL() && !m_model->GetSkinningMatrices( m_matrices ) )
        return;
    if ( cloth )
        UpdateCloth( step, jump );
    if ( hair )
        UpdateHair();
}

/*-------------------------------------------------------------------------*/

void
CModelRigFeatures::ApplyRigLogic( Float32 seconds, const ANIMATION::CPose* pose, const CORE::CString::StringVector& names, const TFloat32Vector& values )
{GUCEF_TRACE;

    ANIMATION::CRigLogicInstance& instance = m_rigLogic.GetInstance();
    bool fromClip = false;
    for ( size_t n=0; n<names.size() && n<values.size(); ++n )
        fromClip = instance.SetRawControl( names[ n ], values[ n ] ) || instance.SetGuiControl( names[ n ], values[ n ] ) || fromClip;
    for ( GUCEF::map< CORE::CString, Float32 >::const_iterator i=m_controls.begin(); i!=m_controls.end(); ++i )
        if ( !instance.SetRawControl( i->first, i->second ) )
            instance.SetGuiControl( i->first, i->second );
    m_controlsSet = m_controlsSet || fromClip;
    if ( !m_controlsSet || GUCEF_NULL == pose || pose->GetBoneCount() != m_skeleton->GetBoneCount() )
        return;

    m_localPose = *pose;
    ANIMATION::CTransformHierarchySolver::LocalToModel( *m_skeleton, m_localPose, m_modelPose );
    m_rigLogic.Update( seconds, m_parameters );
    m_rigLogic.Apply( m_localPose, m_modelPose, 1.0f );
    m_model->ApplyPose( m_localPose );
    m_model->GetSocketAttachment().UpdatePose( m_localPose );
    if ( m_model->GetMorphWeights().IsAttached() )
        m_model->GetMorphWeights().Apply();
}

/*-------------------------------------------------------------------------*/

void
CModelRigFeatures::OnRigLogicWeights( const ANIMATION::CRigLogicDefinition&, const Float32* blendShapeWeights, UInt32 blendShapeCount, const Float32*, UInt32 )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_model || !m_model->GetMorphWeights().IsAttached() )
        return;
    for ( UInt32 s=0; s<blendShapeCount && s<(UInt32) m_weightOfShape.size(); ++s )
        if ( m_weightOfShape[ s ] >= 0 )
            m_model->GetMorphWeights().SetWeight( (UInt32) m_weightOfShape[ s ], blendShapeWeights[ s ] );
}

/*-------------------------------------------------------------------------*/

void
CModelRigFeatures::Skin( CCloth& cloth ) const
{GUCEF_TRACE;

    const bool hasNormals = !cloth.restNormals.empty();
    for ( size_t s=0; s<cloth.assignments.size(); ++s )
    {
        const CStageBoneAssignments& assignments = cloth.assignments[ s ];
        const UInt32 influences = assignments.GetInfluencesPerVertex();
        const UInt32 end = s + 1 < cloth.firstVertices.size() ? cloth.firstVertices[ s + 1 ] : (UInt32) ( cloth.restPositions.size() / 3 );
        for ( UInt32 v=cloth.firstVertices[ s ]; v<end; ++v )
        {
            const Float32* p = &cloth.restPositions[ (size_t) v * 3 ];
            const Float32* n = hasNormals ? &cloth.restNormals[ (size_t) v * 3 ] : GUCEF_NULL;
            Float32 position[ 3 ] = { 0.0f, 0.0f, 0.0f };
            Float32 normal[ 3 ] = { 0.0f, 0.0f, 0.0f };
            Float32 total = 0.0f;
            for ( UInt32 k=0; k<influences; ++k )
            {
                const Float32 weight = assignments.GetWeight( v - cloth.firstVertices[ s ], k );
                const UInt32 joint = assignments.GetJoint( v - cloth.firstVertices[ s ], k );
                if ( !( weight > 0.0f ) || joint >= (UInt32) m_matrices.size() )
                    continue;
                const MATH::CTMatrix4D< Float32 >& m = m_matrices[ joint ];
                for ( UInt32 r=0; r<3; ++r )
                {
                    position[ r ] += weight * ( m( r, 0 ) * p[ 0 ] + m( r, 1 ) * p[ 1 ] + m( r, 2 ) * p[ 2 ] + m( r, 3 ) );
                    if ( hasNormals )
                        normal[ r ] += weight * ( m( r, 0 ) * n[ 0 ] + m( r, 1 ) * n[ 1 ] + m( r, 2 ) * n[ 2 ] );
                }
                total += weight;
            }
            const Float32 scale = total > 0.0f ? 1.0f / total : 1.0f;
            const Float32 length = sqrtf( normal[ 0 ] * normal[ 0 ] + normal[ 1 ] * normal[ 1 ] + normal[ 2 ] * normal[ 2 ] );
            for ( UInt32 r=0; r<3; ++r )
            {
                cloth.skinnedPositions[ (size_t) v * 3 + r ] = total > 0.0f ? position[ r ] * scale : p[ r ];
                if ( hasNormals )
                    cloth.skinnedNormals[ (size_t) v * 3 + r ] = length > 1e-12f ? normal[ r ] / length : n[ r ];
            }
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CModelRigFeatures::UpdateCloth( Float32 seconds, bool jump )
{GUCEF_TRACE;

    CIStageDeformedSurface& surface = m_model->GetDeformedSurface();
    if ( !surface.IsAttached() )
    {
        CORE::CString problem;
        if ( !surface.Attach( m_clothSubMeshes, problem ) )
        {
            m_clothFailed = true;
            AddProblem( "the cloth cannot be shown: " + problem );
            return;
        }
        m_clothStarts = true;
    }
    const UInt32 count = m_skeleton->GetBoneCount();
    if ( m_clothPose.GetBoneCount() != count )
        m_clothPose.Reserve( count );
    for ( UInt32 j=0; j<count; ++j )
    {
        MATH::CTTransform3D< Float32 > joint;
        if ( m_model->GetJointTransform( j, STAGEJOINTSPACE_POSED_MODEL, joint ) )
            m_clothPose.SetTransform( j, joint );
    }

    size_t at = 0;
    for ( size_t c=0; c<m_cloths.size(); ++c )
    {
        CCloth& cloth = *m_cloths[ c ];
        if ( jump || m_clothStarts )
            cloth.solver.Reset( m_clothPose, m_world );
        else
            cloth.solver.Step( seconds, m_clothPose, m_world );
        Skin( cloth );
        if ( !cloth.solver.ResolveRender( cloth.skinnedPositions, cloth.skinnedNormals, cloth.positions, cloth.normals ) )
        {
            cloth.positions = cloth.skinnedPositions;
            if ( cloth.skinnedNormals.size() == cloth.normals.size() )
                cloth.normals = cloth.skinnedNormals;
        }
        std::copy( cloth.positions.begin(), cloth.positions.end(), m_clothPositions.begin() + at );
        std::copy( cloth.normals.begin(), cloth.normals.end(), m_clothNormals.begin() + at );
        at += cloth.positions.size();
    }
    m_clothStarts = false;
    surface.Write( m_clothPositions, m_clothNormals );
    m_stage.MarkDirty();
}

/*-------------------------------------------------------------------------*/

void
CModelRigFeatures::UpdateHair( void )
{GUCEF_TRACE;

    size_t segments = 0;
    for ( size_t i=0; i<m_hairPoints.size(); ++i )
        segments += m_hairPoints[ i ].isFirst ? 0 : 1;
    m_hairLines.resize( segments * 2 );
    size_t line = 0;
    SStageLineVertex before;
    for ( size_t i=0; i<m_hairPoints.size(); ++i )
    {
        const CHairPoint& point = m_hairPoints[ i ];
        const Float32* p = point.position;
        Float32 q[ 3 ] = { 0.0f, 0.0f, 0.0f };
        Float32 total = 0.0f;
        for ( size_t k=point.binding; m_hairWeights[ k ] >= 0.0f; ++k )
        {
            if ( m_hairJoints[ k ] >= (UInt32) m_matrices.size() )
                continue;
            const MATH::CTMatrix4D< Float32 >& m = m_matrices[ m_hairJoints[ k ] ];
            for ( UInt32 r=0; r<3; ++r )
                q[ r ] += m_hairWeights[ k ] * ( m( r, 0 ) * p[ 0 ] + m( r, 1 ) * p[ 1 ] + m( r, 2 ) * p[ 2 ] + m( r, 3 ) );
            total += m_hairWeights[ k ];
        }
        SStageLineVertex now;
        now.x = total > 0.0f ? q[ 0 ] : p[ 0 ];
        now.y = total > 0.0f ? q[ 1 ] : p[ 1 ];
        now.z = total > 0.0f ? q[ 2 ] : p[ 2 ];
        now.r = point.colour[ 0 ];
        now.g = point.colour[ 1 ];
        now.b = point.colour[ 2 ];
        if ( !point.isFirst )
        {
            m_hairLines[ line++ ] = before;
            m_hairLines[ line++ ] = now;
        }
        before = now;
    }
    CIStageLineSet* lines = m_stage.GetLineSet( HairLines );
    if ( GUCEF_NULL == lines )
        return;
    lines->SetVisibilityKind( STAGEVISIBILITY_CONTENT );
    lines->SetLines( m_hairLines );
    lines->SetVisible( true );
    m_hairDrawn = true;
}

/*-------------------------------------------------------------------------*/

void
CModelRigFeatures::ClearHair( void )
{GUCEF_TRACE;

    if ( !m_hairDrawn )
        return;
    m_hairDrawn = false;
    if ( !m_stage.IsInitialized() )
        return;
    CIStageLineSet* lines = m_stage.GetLineSet( HairLines );
    if ( GUCEF_NULL != lines )
        lines->Clear();
    m_stage.MarkDirty();
}

/*-------------------------------------------------------------------------*/

bool
CModelRigFeatures::SetControl( const CORE::CString& name, Float32 value )
{GUCEF_TRACE;

    if ( !m_hasRigLogic )
        return false;
    const ANIMATION::CRigLogicInstance& instance = m_rigLogic.GetInstance();
    if ( ANIMATION::CRigLogicInstance::InvalidIndex == instance.FindRawControl( name ) && ANIMATION::CRigLogicInstance::InvalidIndex == instance.FindGuiControl( name ) )
        return false;
    m_controls[ name ] = value;
    m_controlsSet = true;
    return true;
}

/*-------------------------------------------------------------------------*/

Float32
CModelRigFeatures::GetControl( const CORE::CString& name ) const
{GUCEF_TRACE;

    GUCEF::map< CORE::CString, Float32 >::const_iterator found = m_controls.find( name );
    return m_controls.end() == found ? 0.0f : found->second;
}

/*-------------------------------------------------------------------------*/

void
CModelRigFeatures::GetControlNames( CORE::CString::StringVector& names ) const
{GUCEF_TRACE;

    names.clear();
    if ( !m_hasRigLogic )
        return;
    const ANIMATION::CRigLogicDefinition::SContent& content = m_rigLogic.GetDefinition().GetContent();
    names = content.guiControls;
    names.insert( names.end(), content.rawControls.begin(), content.rawControls.end() );
}

/*-------------------------------------------------------------------------*/

void
CModelRigFeatures::ResetControls( void )
{GUCEF_TRACE;

    m_controls.clear();
    m_controlsSet = false;
    if ( m_hasRigLogic )
        m_rigLogic.Reset();
}

/*-------------------------------------------------------------------------*/

bool
CModelRigFeatures::IsRigLogicActive( void ) const
{GUCEF_TRACE;

    return m_hasRigLogic && m_controlsSet && m_enabled[ FEATURE_RIG_LOGIC ];
}

/*-------------------------------------------------------------------------*/

const CModelRigFeatures::TFloat32Vector&
CModelRigFeatures::GetClothPositions( void ) const
{GUCEF_TRACE;

    static const TFloat32Vector none;
    return GUCEF_NULL != m_model && m_model->GetDeformedSurface().IsAttached() ? m_clothPositions : none;
}

/*-------------------------------------------------------------------------*/

UInt32
CModelRigFeatures::GetHairPointCount( void ) const
{GUCEF_TRACE;

    return m_hairDrawn ? (UInt32) m_hairPoints.size() : 0;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
