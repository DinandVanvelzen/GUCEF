/*
 *  AssetWorkbenchLib: the viewport tool that adds a chain of bones along a tube of the model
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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#include "gucefCORE_Logging.h"
#include "AssetConverterLib_CRigEditDocument.h"
#include "AssetWorkbenchLib_CRigEditOperations.h"
#include "AssetWorkbenchLib_CAddChainTool.h"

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

typedef CRigSurfaceProbe::TFitter TFitter;

GEOMETRY::CDebugDrawList::TPoint
ToDraw( const CRigAuthoringTool::TPoint& p )
{
    return GEOMETRY::CDebugDrawList::TPoint( (Float32) p.x, (Float32) p.y, (Float32) p.z );
}

/** "Tail_03" -> "Tail"; a name without a "_<digits>" end stays */
CORE::CString
ChainPrefixOf( const CORE::CString& joint )
{
    const Int32 underscore = joint.HasChar( '_', false );
    if ( underscore <= 0 )
        return joint;
    const CORE::CString digits = joint.SubstrToIndex( (UInt32) underscore + 1, false );
    if ( digits.IsNULLOrEmpty() )
        return joint;
    const char* text = digits.C_String();
    for ( UInt32 i=0; i+1<digits.ByteSize(); ++i )
        if ( text[ i ] < '0' || text[ i ] > '9' )
            return joint;
    return joint.SubstrToIndex( (UInt32) underscore, true );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CAddChainTool::CAddChainTool( CIWorkbenchStage& stage, const COrbitController& controller, CRigSelection& selection, CRigEditSession& session )
    : CRigAuthoringTool( stage, controller, selection, session )
    , m_options()
    , m_attach()
    , m_hasTip( false )
    , m_tip()
    , m_hasPreview( false )
    , m_fit()
    , m_names()
    , m_replaced()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAddChainTool::~CAddChainTool()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CAddChainTool::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ASSETWORKBENCH::CAddChainTool";
    return classTypeName;
}

/*-------------------------------------------------------------------------*/

bool
CAddChainTool::Start( CORE::CString& problem )
{GUCEF_TRACE;

    if ( !m_session.IsActive() )
    {
        problem = "Start joint edit (Bind) first: chains are added to the rig edit session";
        return false;
    }
    if ( GUCEF_NULL == m_session.GetSurfaceProbe() )
    {
        problem = "The surface of the model is not known: a chain cannot be fitted in it";
        return false;
    }
    const CORE::CString attach = m_selection.GetPrimary();
    if ( attach.IsNULLOrEmpty() || CRigEditOperations::FindSkinOf( m_session.GetScene(), m_session.GetScene().FindNode( attach ) ) < 0 )
    {
        problem = "Select the joint the chain hangs from first (for a model without a skeleton: Add bone makes the root bone)";
        return false;
    }
    m_attach = attach;
    m_hasTip = false;
    m_hasPreview = false;
    m_fit = TFitter::SResult();
    UpdateNames();
    Activate( "Add chain from " + m_attach + ": click the end of the chain on the surface of the model, the tail tip (Esc cancels)" );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CAddChainTool::OnEnded( void )
{GUCEF_TRACE;

    m_hasTip = false;
    m_hasPreview = false;
    m_fit = TFitter::SResult();
}

/*-------------------------------------------------------------------------*/

void
CAddChainTool::SetOptions( const SChainOptions& options )
{GUCEF_TRACE;

    m_options = options;
    m_options.Clamp();
    UpdateNames();
    if ( IsActive() && m_hasTip )
    {
        CORE::CString message;
        if ( !Fit( message ) )
            SetInstruction( message );
    }
    else
    {
        InvalidatePreview();
        NotifyObservers( StateChangedEvent );
    }
}

/*-------------------------------------------------------------------------*/

const SChainOptions&
CAddChainTool::GetOptions( void ) const
{GUCEF_TRACE;

    return m_options;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CAddChainTool::GetAttach( void ) const
{GUCEF_TRACE;

    return m_attach;
}

/*-------------------------------------------------------------------------*/

bool
CAddChainTool::HasPreview( void ) const
{GUCEF_TRACE;

    return m_hasPreview;
}

/*-------------------------------------------------------------------------*/

const CRigSurfaceProbe::TFitter::SResult&
CAddChainTool::GetFit( void ) const
{GUCEF_TRACE;

    return m_fit;
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector&
CAddChainTool::GetChainNames( void ) const
{GUCEF_TRACE;

    return m_names;
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector&
CAddChainTool::GetReplacedJoints( void ) const
{GUCEF_TRACE;

    return m_replaced;
}

/*-------------------------------------------------------------------------*/

void
CAddChainTool::UpdateNames( void )
{GUCEF_TRACE;

    m_names.clear();
    m_replaced.clear();
    if ( !m_session.IsActive() || m_attach.IsNULLOrEmpty() )
        return;
    const ASSETCONVERTER::CAssetScene& scene = m_session.GetScene();
    CRigEditOperations::GetDescendantJoints( scene, m_attach, m_replaced );
    // the names of replaced joints are free again: they go before the chain is added
    CORE::CString::StringSet freed;
    if ( m_options.replaceDescendants )
        freed.insert( m_replaced.begin(), m_replaced.end() );
    for ( UInt32 attempt=1; attempt<100000; ++attempt )
    {
        const CORE::CString prefix = 1 == attempt ? m_options.name : m_options.name + CORE::UInt32ToString( attempt );
        m_names.clear();
        bool free = true;
        for ( UInt32 i=1; i<=m_options.boneCount && free; ++i )
        {
            const CORE::CString name = prefix + ( i < 10 ? "_0" : "_" ) + CORE::UInt32ToString( i );
            free = scene.FindNode( name ) < 0 || freed.find( name ) != freed.end();
            m_names.push_back( name );
        }
        if ( free )
            break;
    }
}

/*-------------------------------------------------------------------------*/

CORE::CString
CAddChainTool::DescribeFitFailure( TFitter::EFitStatus status )
{GUCEF_TRACE;

    switch ( status )
    {
        case TFitter::FITSTATUS_NO_PATH: return "The end cannot be reached over the surface from the attach joint: click a point of the same part of the model";
        case TFitter::FITSTATUS_DEGENERATE: return "The chain would have no length: click a point further from the attach joint";
        case TFitter::FITSTATUS_INVALID_PARAMETERS: return "The chain cannot be fitted with these options";
        case TFitter::FITSTATUS_NOT_PREPARED: return "The surface of the model is not known";
        default: return "The chain cannot be fitted";
    }
}

/*-------------------------------------------------------------------------*/

bool
CAddChainTool::FitFrom( const CORE::CString& attach, const TPoint& tip, UInt32 boneCount, TFitter::SResult& fit, CORE::CString& message )
{GUCEF_TRACE;

    CRigSurfaceProbe* probe = m_session.GetSurfaceProbe();
    if ( GUCEF_NULL == probe )
    {
        message = "The surface of the model is not known";
        return false;
    }
    TFitter::SParameters parameters;
    if ( !GetJointPosition( attach, parameters.attachJoint ) )
    {
        message = "The attach joint " + attach + " is not in the rig any more";
        return false;
    }
    parameters.attachUp = GetJointUp( attach );
    parameters.tip = tip;
    parameters.boneCount = boneCount;
    parameters.spacing = m_options.tapered ? TFitter::SPACING_TAPERED : TFitter::SPACING_EVEN;
    const UInt64 start = MT::PrecisionTickCount();
    const bool fitted = TFitter::FITSTATUS_OK == probe->FitChain( parameters, fit ) && fit.joints.size() == (size_t) boneCount + 1;
    const UInt64 resolution = MT::PrecisionTimerResolution();
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CAddChainTool: The fit of " << boneCount << " bones from " << attach << " took " << ( 0 == resolution ? 0 : ( MT::PrecisionTickCount() - start ) * 1000 / resolution )
        << " ms on " << probe->GetWeldedVertexCount() << " welded vertices: " << ( fitted ? CORE::CString( "fitted" ) : DescribeFitFailure( fit.status ) ) );
    if ( !fitted )
    {
        message = DescribeFitFailure( fit.status );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAddChainTool::Fit( CORE::CString& message )
{GUCEF_TRACE;

    m_hasPreview = false;
    InvalidatePreview();
    if ( !FitFrom( m_attach, m_tip, m_options.boneCount, m_fit, message ) )
        return false;
    m_hasPreview = true;
    CORE::CString text = "Add chain: " + CORE::UInt32ToString( m_options.boneCount ) + " bones (" + m_names.front() + " .. " + m_names.back() + ") along " +
                         CORE::FloatToString( (Float32) m_fit.length ) + " m from " + m_attach;
    if ( m_options.replaceDescendants && !m_replaced.empty() )
        text += ", replacing " + CORE::UInt32ToString( (UInt32) m_replaced.size() ) + " joints below it";
    SetInstruction( text + ". Enter or Create adds it, a click sets another end, Esc cancels" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAddChainTool::PickSurface( const TPoint& point, const TVector& normal, CORE::CString& message )
{GUCEF_TRACE;

    if ( !IsActive() )
    {
        message = "The tool is not active";
        return false;
    }
    m_tip = point;
    m_hasTip = true;
    UpdateNames();
    return Fit( message );
}

/*-------------------------------------------------------------------------*/

bool
CAddChainTool::Accept( CORE::CString& message )
{GUCEF_TRACE;

    if ( !IsActive() || !m_hasPreview )
    {
        message = "Click the end of the chain on the surface first";
        return false;
    }
    CRigEditOperations::TOperationVector operations;
    if ( m_options.replaceDescendants )
    {
        // the weights of the removed joints go to the nearest new bone
        for ( size_t i=0; i<m_replaced.size(); ++i )
            operations.push_back( CRigEditOperations::MakeDeleteBone( m_replaced[ i ], "nearestNew", CORE::CString::Empty ) );
    }
    CRigEditOperations::TMatrixVector binds;
    CRigEditOperations::GetChainBinds( m_fit, binds );
    const Float64 tip[ 3 ] = { m_tip.x, m_tip.y, m_tip.z };
    operations.push_back( CRigEditOperations::MakeAddChain( m_attach, m_names, binds, CRigEditOperations::ChainRole, tip, m_options.boneCount,
                                                            m_options.tapered ? "tapered" : "even" ) );
    if ( !m_session.CommitGroup( operations, CRigEditHistory::TWeightSetPtrVector(), message ) )
        return false;
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CAddChainTool: Added the chain " << m_names.front() << " .. " << m_names.back() << " from " << m_attach << ", "
        << CORE::FloatToString( (Float32) m_fit.length ) << " m" << ( m_options.replaceDescendants ? ", replacing " + CORE::UInt32ToString( (UInt32) m_replaced.size() ) + " joints" : CORE::CString::Empty ) );
    const CORE::CString attach = m_attach;
    const CORE::CString::StringVector names = m_names;
    const bool weights = m_options.autoWeights;
    message = "Added " + CORE::UInt32ToString( (UInt32) names.size() ) + " bones from " + attach;
    FinishCommitted( names );
    if ( weights )
    {
        if ( m_session.StartAutoWeights( names, attach ) )
            message += "; automatic weights are being computed";
        else
            message += "; automatic weights did not start: " + m_session.GetProblem();
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAddChainTool::Refit( const CORE::CString& chainJoint, UInt32 boneCount, CORE::CString& message )
{GUCEF_TRACE;

    const CRigEditHistory* history = m_session.GetHistory();
    if ( !m_session.IsActive() || GUCEF_NULL == history )
    {
        message = "There is no rig edit session";
        return false;
    }
    if ( boneCount < (UInt32) SChainOptions::MinBoneCount || boneCount > (UInt32) SChainOptions::MaxBoneCount )
    {
        message = "The bone count must lie between " + CORE::UInt32ToString( SChainOptions::MinBoneCount ) + " and " + CORE::UInt32ToString( SChainOptions::MaxBoneCount );
        return false;
    }
    // the last applied addChain that added the joint
    const CORE::CDataNode* chain = GUCEF_NULL;
    for ( UInt32 i=history->GetCursor(); i>0 && GUCEF_NULL == chain; --i )
    {
        const CORE::CDataNode* op = history->GetOperation( i - 1 );
        if ( GUCEF_NULL == op || ASSETCONVERTER::CRigEditDocument::OpAddChain != op->GetAttributeValueOrChildValueByName( "op" ).AsString() )
            continue;
        const CORE::CDataNode* joints = op->FindChild( "joints" );
        for ( const CORE::CDataNode* joint = GUCEF_NULL != joints ? joints->GetFirstChild() : GUCEF_NULL; GUCEF_NULL != joint; joint = joint->GetNext() )
            if ( chainJoint == joint->GetAttributeValueOrChildValueByName( "name" ).AsString() )
                chain = op;
    }
    if ( GUCEF_NULL == chain )
    {
        message = chainJoint + " is not a joint of a chain added in this rig edit document";
        return false;
    }
    const CORE::CDataNode* tipNode = chain->FindChild( "tip" );
    Float64 tip[ 3 ] = { 0.0, 0.0, 0.0 };
    UInt32 k = 0;
    for ( const CORE::CDataNode* value = GUCEF_NULL != tipNode ? tipNode->GetFirstChild() : GUCEF_NULL; GUCEF_NULL != value; value = value->GetNext(), ++k )
        if ( k < 3 )
            tip[ k ] = value->GetValue().AsFloat64( 0.0 );
    if ( 3 != k )
    {
        message = "The chain of " + chainJoint + " has no tip to fit it to again";
        return false;
    }
    const CORE::CString attach = chain->GetAttributeValueOrChildValueByName( "attach" ).AsString();
    CORE::CString::StringVector oldNames;
    const CORE::CDataNode* joints = chain->FindChild( "joints" );
    for ( const CORE::CDataNode* joint = joints->GetFirstChild(); GUCEF_NULL != joint; joint = joint->GetNext() )
    {
        const CORE::CString name = joint->GetAttributeValueOrChildValueByName( "name" ).AsString();
        if ( m_session.GetScene().FindNode( name ) >= 0 )
            oldNames.push_back( name );
    }
    const CORE::CString spacing = chain->GetAttributeValueOrChildValueByName( "spacing" ).AsString();
    const bool tapered = m_options.tapered;
    m_options.tapered = "even" != spacing;
    TFitter::SResult fit;
    const bool fitted = FitFrom( attach, TPoint( tip[ 0 ], tip[ 1 ], tip[ 2 ] ), boneCount, fit, message );
    m_options.tapered = tapered;
    if ( !fitted )
        return false;

    // the new joints take the names of the chain: the old ones go first in the same step
    const CORE::CString prefix = ChainPrefixOf( chainJoint );
    CORE::CString::StringSet freed( oldNames.begin(), oldNames.end() );
    CORE::CString::StringVector names;
    for ( UInt32 i=1; i<=boneCount; ++i )
    {
        const CORE::CString name = prefix + ( i < 10 ? "_0" : "_" ) + CORE::UInt32ToString( i );
        if ( m_session.GetScene().FindNode( name ) >= 0 && freed.find( name ) == freed.end() )
        {
            message = "The name " + name + " is taken by a bone outside the chain";
            return false;
        }
        names.push_back( name );
    }
    CRigEditOperations::TOperationVector operations;
    for ( size_t i=0; i<oldNames.size(); ++i )
        operations.push_back( CRigEditOperations::MakeDeleteBone( oldNames[ i ], "nearestNew", CORE::CString::Empty ) );
    CRigEditOperations::TMatrixVector binds;
    CRigEditOperations::GetChainBinds( fit, binds );
    operations.push_back( CRigEditOperations::MakeAddChain( attach, names, binds, CRigEditOperations::ChainRole, tip, boneCount, "even" == spacing ? "even" : "tapered" ) );
    if ( !m_session.CommitGroup( operations, CRigEditHistory::TWeightSetPtrVector(), message ) )
        return false;
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CAddChainTool: Fitted the chain of " << chainJoint << " again with " << boneCount << " bones from " << attach );
    message = "The chain from " + attach + " has " + CORE::UInt32ToString( boneCount ) + " bones now";
    m_selection.Select( names.front() );
    if ( m_options.autoWeights )
    {
        if ( m_session.StartAutoWeights( names, attach ) )
            message += "; automatic weights are being computed";
        else
            message += "; automatic weights did not start: " + m_session.GetProblem();
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CAddChainTool::BuildPreview( GEOMETRY::CDebugDrawList& list )
{GUCEF_TRACE;

    const CRigSurfaceProbe* probe = m_session.GetSurfaceProbe();
    const Float32 size = GUCEF_NULL != probe ? (Float32) probe->GetSize() : 1.0f;
    const UInt8 layer = (UInt8) PreviewLayer;
    const UInt8 xray = (UInt8) GEOMETRY::CDebugDrawList::DRAWFLAG_XRAY;
    const UInt8 solid = (UInt8) ( xray | GEOMETRY::CDebugDrawList::DRAWFLAG_SOLID );
    // the joints that go: red
    if ( m_options.replaceDescendants )
    {
        const UInt32 red = GEOMETRY::CDebugDrawList::MakeColour( 240, 80, 70, 255 );
        for ( size_t i=0; i<m_replaced.size(); ++i )
        {
            TPoint position;
            if ( GetJointPosition( m_replaced[ i ], position ) )
                list.AddSphere( ToDraw( position ), size * 0.006f, red, layer, xray );
        }
    }
    if ( m_hasTip )
        list.AddSphere( ToDraw( m_tip ), size * 0.006f, PreviewMarkColour, layer, xray );
    if ( !m_hasPreview )
        return;
    for ( size_t i=0; i<m_fit.joints.size(); ++i )
    {
        if ( i > 0 )
        {
            list.AddSegment( ToDraw( m_fit.joints[ i - 1 ] ), ToDraw( m_fit.joints[ i ] ), PreviewBoneColour, layer, xray );
            list.AddSphere( ToDraw( m_fit.joints[ i ] ), size * 0.008f, PreviewJointColour, layer, solid );
        }
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
