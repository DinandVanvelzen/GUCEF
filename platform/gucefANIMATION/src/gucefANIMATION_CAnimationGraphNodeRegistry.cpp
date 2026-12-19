/*
 *  gucefANIMATION: GUCEF module providing skeletal animation: skeletons, poses, clips and retargeting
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

#ifndef GUCEF_ANIMATION_CCLIPNODE_H
#include "gucefANIMATION_CClipNode.h"
#define GUCEF_ANIMATION_CCLIPNODE_H
#endif /* GUCEF_ANIMATION_CCLIPNODE_H ? */

#ifndef GUCEF_ANIMATION_CBLENDSPACENODE_H
#include "gucefANIMATION_CBlendSpaceNode.h"
#define GUCEF_ANIMATION_CBLENDSPACENODE_H
#endif /* GUCEF_ANIMATION_CBLENDSPACENODE_H ? */

#ifndef GUCEF_ANIMATION_CBLENDNODE_H
#include "gucefANIMATION_CBlendNode.h"
#define GUCEF_ANIMATION_CBLENDNODE_H
#endif /* GUCEF_ANIMATION_CBLENDNODE_H ? */

#ifndef GUCEF_ANIMATION_CSELECTNODE_H
#include "gucefANIMATION_CSelectNode.h"
#define GUCEF_ANIMATION_CSELECTNODE_H
#endif /* GUCEF_ANIMATION_CSELECTNODE_H ? */

#ifndef GUCEF_ANIMATION_CADDITIVENODE_H
#include "gucefANIMATION_CAdditiveNode.h"
#define GUCEF_ANIMATION_CADDITIVENODE_H
#endif /* GUCEF_ANIMATION_CADDITIVENODE_H ? */

#ifndef GUCEF_ANIMATION_CLAYERNODE_H
#include "gucefANIMATION_CLayerNode.h"
#define GUCEF_ANIMATION_CLAYERNODE_H
#endif /* GUCEF_ANIMATION_CLAYERNODE_H ? */

#ifndef GUCEF_ANIMATION_CSTATEMACHINENODE_H
#include "gucefANIMATION_CStateMachineNode.h"
#define GUCEF_ANIMATION_CSTATEMACHINENODE_H
#endif /* GUCEF_ANIMATION_CSTATEMACHINENODE_H ? */

#ifndef GUCEF_ANIMATION_CSUBGRAPHNODE_H
#include "gucefANIMATION_CSubGraphNode.h"
#define GUCEF_ANIMATION_CSUBGRAPHNODE_H
#endif /* GUCEF_ANIMATION_CSUBGRAPHNODE_H ? */

#ifndef GUCEF_ANIMATION_CEXTERNALPOSENODE_H
#include "gucefANIMATION_CExternalPoseNode.h"
#define GUCEF_ANIMATION_CEXTERNALPOSENODE_H
#endif /* GUCEF_ANIMATION_CEXTERNALPOSENODE_H ? */

#ifndef GUCEF_ANIMATION_CMODIFIERNODE_H
#include "gucefANIMATION_CModifierNode.h"
#define GUCEF_ANIMATION_CMODIFIERNODE_H
#endif /* GUCEF_ANIMATION_CMODIFIERNODE_H ? */

#ifndef GUCEF_ANIMATION_CPROCEDURALNODE_H
#include "gucefANIMATION_CProceduralNode.h"
#define GUCEF_ANIMATION_CPROCEDURALNODE_H
#endif /* GUCEF_ANIMATION_CPROCEDURALNODE_H ? */

#ifndef GUCEF_ANIMATION_CRETARGETNODE_H
#include "gucefANIMATION_CRetargetNode.h"
#define GUCEF_ANIMATION_CRETARGETNODE_H
#endif /* GUCEF_ANIMATION_CRETARGETNODE_H ? */

#ifndef GUCEF_ANIMATION_CRIGPROGRAMNODE_H
#include "gucefANIMATION_CRigProgramNode.h"
#define GUCEF_ANIMATION_CRIGPROGRAMNODE_H
#endif /* GUCEF_ANIMATION_CRIGPROGRAMNODE_H ? */

#include "gucefANIMATION_CAnimationGraphNodeRegistry.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The factories of the built-in kinds */
class CAnimationGraphNodeRegistry::CBuiltInFactories
{
    public:

    CORE::CTFactory< CIAnimationGraphNode, CClipNode, MT::CMutex > clip;
    CORE::CTFactory< CIAnimationGraphNode, CBlendSpaceNode, MT::CMutex > blendSpace;
    CORE::CTFactory< CIAnimationGraphNode, CBlendNode, MT::CMutex > blend;
    CORE::CTFactory< CIAnimationGraphNode, CSelectNode, MT::CMutex > select;
    CORE::CTFactory< CIAnimationGraphNode, CAdditiveNode, MT::CMutex > additive;
    CORE::CTFactory< CIAnimationGraphNode, CLayerNode, MT::CMutex > layer;
    CORE::CTFactory< CIAnimationGraphNode, CStateMachineNode, MT::CMutex > stateMachine;
    CORE::CTFactory< CIAnimationGraphNode, CSubGraphNode, MT::CMutex > subGraph;
    CORE::CTFactory< CIAnimationGraphNode, CExternalPoseNode, MT::CMutex > externalPose;
    CORE::CTFactory< CIAnimationGraphNode, CModifierNode, MT::CMutex > modifier;
    CORE::CTFactory< CIAnimationGraphNode, CProceduralNode, MT::CMutex > procedural;
    CORE::CTFactory< CIAnimationGraphNode, CRetargetNode, MT::CMutex > retarget;
    CORE::CTFactory< CIAnimationGraphNode, CRigProgramNode, MT::CMutex > rigProgram;
};

/*-------------------------------------------------------------------------*/

CAnimationGraphNodeRegistry::CAnimationGraphNodeRegistry( void )
    : m_builtIn( GUCEF_NEW CBuiltInFactories() )
    , m_factory( false, true )
{GUCEF_TRACE;

    RegisterNodeKind( CClipNode::KindName, m_builtIn->clip );
    RegisterNodeKind( CBlendSpaceNode::KindName1D, m_builtIn->blendSpace );
    RegisterNodeKind( CBlendSpaceNode::KindName2D, m_builtIn->blendSpace );
    RegisterNodeKind( CBlendNode::KindName, m_builtIn->blend );
    RegisterNodeKind( CSelectNode::KindName, m_builtIn->select );
    RegisterNodeKind( CAdditiveNode::KindName, m_builtIn->additive );
    RegisterNodeKind( CLayerNode::KindName, m_builtIn->layer );
    RegisterNodeKind( CStateMachineNode::KindName, m_builtIn->stateMachine );
    RegisterNodeKind( CSubGraphNode::KindName, m_builtIn->subGraph );
    RegisterNodeKind( CExternalPoseNode::KindName, m_builtIn->externalPose );
    RegisterNodeKind( CModifierNode::KindName, m_builtIn->modifier );
    RegisterNodeKind( CProceduralNode::KindName, m_builtIn->procedural );
    RegisterNodeKind( CRetargetNode::KindName, m_builtIn->retarget );
    RegisterNodeKind( CRigProgramNode::KindName, m_builtIn->rigProgram );
}

/*-------------------------------------------------------------------------*/

CAnimationGraphNodeRegistry::~CAnimationGraphNodeRegistry()
{GUCEF_TRACE;

    m_factory.UnregisterAllConcreteFactories();
    GUCEF_DELETE m_builtIn;
    m_builtIn = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CAnimationGraphNodeRegistry::RegisterNodeKind( const CORE::CString& kind, TNodeFactory& factory )
{GUCEF_TRACE;

    if ( kind.IsNULLOrEmpty() )
        return false;
    m_factory.RegisterConcreteFactory( kind, &factory );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CAnimationGraphNodeRegistry::UnregisterNodeKind( const CORE::CString& kind )
{GUCEF_TRACE;

    if ( m_factory.IsConstructible( kind ) )
        m_factory.UnregisterConcreteFactory( kind );
}

/*-------------------------------------------------------------------------*/

bool
CAnimationGraphNodeRegistry::IsRegistered( const CORE::CString& kind ) const
{GUCEF_TRACE;

    return m_factory.IsConstructible( kind );
}

/*-------------------------------------------------------------------------*/

void
CAnimationGraphNodeRegistry::ObtainKindNames( CORE::CString::StringSet& kinds ) const
{GUCEF_TRACE;

    TNodeAbstractFactory::TKeySet keys;
    m_factory.ObtainKeySet( keys );
    TNodeAbstractFactory::TKeySet::const_iterator i = keys.begin();
    while ( i != keys.end() )
    {
        kinds.insert( *i );
        ++i;
    }
}

/*-------------------------------------------------------------------------*/

CAnimationGraphNodeRegistry::TNodePtr
CAnimationGraphNodeRegistry::CreateNode( const CORE::CString& kind ) const
{GUCEF_TRACE;

    if ( kind.IsNULLOrEmpty() )
        return TNodePtr();
    return m_factory.Create( kind );
}

/*-------------------------------------------------------------------------*/

bool
CAnimationGraphNodeRegistry::ValidateNode( const CAnimationGraphNodeDefinition& definition ,
                                           const CAnimationParameterBlock& parameters      ,
                                           CORE::CString::StringVector& inputs             ,
                                           CORE::CString& problem                          ) const
{GUCEF_TRACE;

    TNodePtr node = CreateNode( definition.kind );
    if ( node.IsNULL() )
    {
        problem = "unknown node kind \"" + definition.kind + "\"";
        return false;
    }
    return node->ValidateSettings( definition, parameters, inputs, problem );
}

/*-------------------------------------------------------------------------*/

void
CAnimationGraphNodeRegistry::CollectClipPaths( const CAnimationGraphNodeDefinition& definition, CORE::CString::StringSet& paths ) const
{GUCEF_TRACE;

    TNodePtr node = CreateNode( definition.kind );
    if ( !node.IsNULL() )
        node->GetClipPaths( definition, paths );
}

/*-------------------------------------------------------------------------*/

CAnimationGraphNodeRegistry::TNodeAbstractFactory&
CAnimationGraphNodeRegistry::GetAbstractFactory( void )
{GUCEF_TRACE;

    return m_factory;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
