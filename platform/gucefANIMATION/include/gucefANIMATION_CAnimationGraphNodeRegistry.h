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

#ifndef GUCEF_ANIMATION_CANIMATIONGRAPHNODEREGISTRY_H
#define GUCEF_ANIMATION_CANIMATIONGRAPHNODEREGISTRY_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CTABSTRACTFACTORY_H
#include "CTAbstractFactory.h"
#define GUCEF_CORE_CTABSTRACTFACTORY_H
#endif /* GUCEF_CORE_CTABSTRACTFACTORY_H ? */

#ifndef GUCEF_CORE_CTFACTORY_H
#include "CTFactory.h"
#define GUCEF_CORE_CTFACTORY_H
#endif /* GUCEF_CORE_CTFACTORY_H ? */

#ifndef GUCEF_ANIMATION_CIANIMATIONGRAPHNODE_H
#include "gucefANIMATION_CIAnimationGraphNode.h"
#define GUCEF_ANIMATION_CIANIMATIONGRAPHNODE_H
#endif /* GUCEF_ANIMATION_CIANIMATIONGRAPHNODE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The node kinds of animation graphs by kind name: an abstract factory of
 *  CIAnimationGraphNode. The built-in kinds "clip", "blendSpace1D", "blendSpace2D", "blend", "select", "additive",
 *  "layer", "stateMachine", "subGraph", "externalPose", "modifier", "procedural", "retarget" and "rigProgram" are registered from the start; plugins register factories
 *  of their own kinds (CORE::CTFactory< CIAnimationGraphNode, CMyNode, MT::CMutex >) and unregister them before they
 *  unload, once no graph instance uses a node of theirs. A registration replaces the kind of that name.
 *  Graph definitions validate the settings of a node through a node made for the check (ValidateNode()); graph
 *  instances make their nodes with CreateNode(). Observers of GetAbstractFactory() learn of registrations and removals
 *  through its events. The module's registry is owned by CAnimationGlobal. Thread-safe; creating allocates.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CAnimationGraphNodeRegistry
{
    public:

    typedef CORE::CTAbstractFactory< CORE::CString, CIAnimationGraphNode, MT::CMutex > TNodeAbstractFactory;
    typedef TNodeAbstractFactory::TFactory TNodeFactory;
    typedef TNodeAbstractFactory::TProductPtr TNodePtr;

    CAnimationGraphNodeRegistry( void );

    ~CAnimationGraphNodeRegistry();

    /** Adds a node kind, or replaces the one of that name. The factory stays owned by the caller and must outlive the registration */
    bool RegisterNodeKind( const CORE::CString& kind, TNodeFactory& factory );

    void UnregisterNodeKind( const CORE::CString& kind );

    bool IsRegistered( const CORE::CString& kind ) const;

    /** The names of the registered kinds */
    void ObtainKindNames( CORE::CString::StringSet& kinds ) const;

    /** A node of the kind, NULL for an unknown kind */
    TNodePtr CreateNode( const CORE::CString& kind ) const;

    /** Validates the settings of a node definition by its kind and lists its inputs; false, with the reason, for an unknown kind */
    bool ValidateNode( const CAnimationGraphNodeDefinition& definition ,
                       const CAnimationParameterBlock& parameters      ,
                       CORE::CString::StringVector& inputs             ,
                       CORE::CString& problem                          ) const;

    /** Adds the paths of the clips a node definition plays, by its kind; nothing for an unknown kind */
    void CollectClipPaths( const CAnimationGraphNodeDefinition& definition, CORE::CString::StringSet& paths ) const;

    /** The abstract factory, for its registration events */
    TNodeAbstractFactory& GetAbstractFactory( void );

    private:

    CAnimationGraphNodeRegistry( const CAnimationGraphNodeRegistry& src );              /**< not implemented */
    CAnimationGraphNodeRegistry& operator=( const CAnimationGraphNodeRegistry& src );   /**< not implemented */

    private:

    class CBuiltInFactories;

    CBuiltInFactories* m_builtIn;
    mutable TNodeAbstractFactory m_factory;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CANIMATIONGRAPHNODEREGISTRY_H ? */
