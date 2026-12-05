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

#ifndef GUCEF_ANIMATION_CANIMATIONGRAPHDEFINITION_H
#define GUCEF_ANIMATION_CANIMATIONGRAPHDEFINITION_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CIDATANODESERIALIZABLE_H
#include "gucefCORE_CIDataNodeSerializable.h"
#define GUCEF_CORE_CIDATANODESERIALIZABLE_H
#endif /* GUCEF_CORE_CIDATANODESERIALIZABLE_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONCLIP_H
#include "gucefANIMATION_CAnimationClip.h"
#define GUCEF_ANIMATION_CANIMATIONCLIP_H
#endif /* GUCEF_ANIMATION_CANIMATIONCLIP_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONGRAPHNODEDEFINITION_H
#include "gucefANIMATION_CAnimationGraphNodeDefinition.h"
#define GUCEF_ANIMATION_CANIMATIONGRAPHNODEDEFINITION_H
#endif /* GUCEF_ANIMATION_CANIMATIONGRAPHNODEDEFINITION_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONPARAMETERBLOCK_H
#include "gucefANIMATION_CAnimationParameterBlock.h"
#define GUCEF_ANIMATION_CANIMATIONPARAMETERBLOCK_H
#endif /* GUCEF_ANIMATION_CANIMATIONPARAMETERBLOCK_H ? */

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

class CAnimationGraphDefinition;

/** A shared, immutable graph definition */
typedef CORE::CTSharedPtr< const CAnimationGraphDefinition, MT::CMutex > TAnimationGraphDefinitionPtr;

/*-------------------------------------------------------------------------*/

/**
 *  An animation graph as loaded from a .animgraph.json file: the parameters with
 *  their defaults, the nodes, the root node, and the clips the nodes play. Shared, immutable once finalised, by every
 *  instance that uses it (TAnimationGraphDefinitionPtr).
 *  Finalize(), which Deserialize() runs, validates the graph and precomputes what instances use:
 *  - every node id is unique, the root exists, every kind is known and its settings are valid (parameter names exist
 *    and have a type that fits, required members are there);
 *  - the nodes of every sub-graph node (kind "subGraph", "graph": the path of a graph file) join the graph: the
 *    nodes the root of the sub-graph reaches are added after the nodes of the file, their ids prefixed with the id of
 *    the sub-graph node and '/', and the root of the sub-graph becomes the input of the sub-graph node. Parameters are
 *    bound by name: every parameter of the sub-graph must be a parameter of this graph of the same type. The clips
 *    the sub-graph holds are taken over. Sub-graphs are held by path (SetSubGraph()); Read() loads the missing ones
 *    through the VFS, and a graph that includes itself is refused;
 *  - the inputs of every node exist and are resolved to indices; a node is the input of one node at most and the
 *    graph has no cycles (the states of a state machine are its inputs; its transitions are no edges);
 *  - the evaluation order (the nodes reachable from the root, every node after its inputs) and the names of the sync
 *    groups that nodes share.
 *  Problems are reported with the path of the node, "nodes[2] 'locomotion': samples[1]: ...". Nodes that the root
 *  does not reach are allowed and left out of instances (a warning is logged).
 *  The kinds are those of the node registry of the module (CAnimationGraphNodeRegistry): the built-in clip,
 *  blendSpace1D, blendSpace2D, blend, select, additive, layer, stateMachine, subGraph, externalPose, modifier and
 *  procedural, and the kinds of plugins.
 *  Clips are held by their path as the nodes name them: SetClip() for clips made or loaded by the caller,
 *  LoadClips() to load the missing ones through the VFS. Building, finalising and loading allocate.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CAnimationGraphDefinition : public CORE::CIDataNodeSerializable
{
    public:

    typedef GUCEF::vector< UInt32 > TUInt32Vector;

    /** The value of the format member of the DataNode form */
    static const char* const FormatName;

    /** The version of the DataNode form that is written, and the highest that is read */
    static const UInt32 FormatVersion = 1;

    CAnimationGraphDefinition( void );
    CAnimationGraphDefinition( const CAnimationGraphDefinition& src );
    virtual ~CAnimationGraphDefinition() GUCEF_VIRTUAL_OVERRIDE;
    CAnimationGraphDefinition& operator=( const CAnimationGraphDefinition& src );

    void Clear( void );

    /*---------------------------------------------------------------------*/
    /*  Building; every change undoes the finalisation                     */
    /*---------------------------------------------------------------------*/

    void SetProfileId( const CORE::CString& profileId );
    const CORE::CString& GetProfileId( void ) const;

    CAnimationParameterBlock& GetParameters( void );
    const CAnimationParameterBlock& GetParameters( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** Adds a node of the file (after the nodes of the file, before those of sub-graphs); returns its index */
    UInt32 AddNode( const CAnimationGraphNodeDefinition& node );

    void SetRootId( const CORE::CString& rootId );
    const CORE::CString& GetRootId( void ) const;

    /** Validates and precomputes; false, with the reason, leaves the definition not finalised */
    bool Finalize( CORE::CString* problem = GUCEF_NULL );

    bool IsFinalized( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /*---------------------------------------------------------------------*/
    /*  Nodes                                                              */
    /*---------------------------------------------------------------------*/

    UInt32 GetNodeCount( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** The nodes of the file, the first nodes; the others, after Finalize(), come from sub-graphs */
    UInt32 GetAuthoredNodeCount( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** 'index' must be below GetNodeCount() */
    const CAnimationGraphNodeDefinition& GetNode( UInt32 index ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** The index of the node with the id, -1 when there is none */
    Int32 FindNode( const CORE::CString& id ) const;

    /** Finalised: the index of the root node */
    UInt32 GetRootIndex( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** Finalised: the nodes the root reaches, every node after its inputs, the root last */
    const TUInt32Vector& GetEvaluationOrder( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** Finalised: the sync groups that nodes name ("sync"), by index */
    UInt32 GetSyncGroupCount( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;
    const CORE::CString& GetSyncGroupName( UInt32 index ) const;
    Int32 FindSyncGroup( const CORE::CString& name ) const;

    /*---------------------------------------------------------------------*/
    /*  Clips                                                              */
    /*---------------------------------------------------------------------*/

    /** The paths of the clips the nodes the root reaches play (finalised: only those; else of every node) */
    void GetClipPaths( CORE::CString::StringSet& paths ) const;

    /** Holds a clip under the path the nodes name it by; a NULL clip removes it */
    void SetClip( const CORE::CString& path, const TAnimationClipPtr& clip );

    /** The clip of the path, NULL when it is not held */
    TAnimationClipPtr GetClip( const CORE::CString& path ) const;

    /** Whether every clip of GetClipPaths() is held; 'missing' receives the paths that are not */
    bool HasAllClips( CORE::CString::StringSet* missing = GUCEF_NULL ) const;

    /**
     *  Loads every clip of GetClipPaths() that is not held, and the reference clips of additive clips, through the VFS
     *  (CAnimationResourceLoader, synchronous). False, with the reason, when one cannot be loaded; the others stay.
     */
    bool LoadClips( CORE::CString* reason = GUCEF_NULL );

    /*---------------------------------------------------------------------*/
    /*  Sub-graphs                                                         */
    /*---------------------------------------------------------------------*/

    /** The paths of the graphs the sub-graph nodes of the file name */
    void GetSubGraphPaths( CORE::CString::StringSet& paths ) const;

    /** Holds a finalised graph under the path the sub-graph nodes name it by; a NULL graph removes it */
    void SetSubGraph( const CORE::CString& path, const TAnimationGraphDefinitionPtr& graph );

    /** The graph of the path, NULL when it is not held */
    TAnimationGraphDefinitionPtr GetSubGraph( const CORE::CString& path ) const;

    /**
     *  Loads every graph of GetSubGraphPaths() that is not held through the VFS (CAnimationResourceLoader, synchronous,
     *  with their own sub-graphs and clips). False, with the reason, when one cannot be loaded or includes itself.
     */
    bool LoadSubGraphs( CORE::CString* reason = GUCEF_NULL );

    /*---------------------------------------------------------------------*/
    /*  The DataNode form                                                  */
    /*---------------------------------------------------------------------*/

    /** Writes the file form: format, version, profile, parameters, root, the nodes of the file */
    virtual bool Serialize( CORE::CDataNode& domRootNode                        ,
                            const CORE::CDataNodeSerializableSettings& settings ) const GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  Reads, loads the missing sub-graphs (LoadSubGraphs()) and finalises; invalid data fails, logs the problem and
     *  leaves the definition unchanged. The clips and sub-graphs held before are kept.
     */
    virtual bool Deserialize( const CORE::CDataNode& domRootNode                  ,
                              const CORE::CDataNodeSerializableSettings& settings ) GUCEF_VIRTUAL_OVERRIDE;

    /** As Deserialize(), giving the reason */
    bool Read( const CORE::CDataNode& domRootNode, CORE::CString& problem );

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    typedef GUCEF::vector< CAnimationGraphNodeDefinition > TNodeVector;
    typedef GUCEF::map< CORE::CString, TAnimationClipPtr > TClipMap;
    typedef GUCEF::map< CORE::CString, TAnimationGraphDefinitionPtr > TSubGraphMap;

    /** Adds the nodes of the sub-graph of the sub-graph node 'index'; 'root' receives the index of its root */
    bool ExpandSubGraph( UInt32 index, UInt32& root, CORE::CString& problem );

    /** The input names of a node and the validation of its settings by its kind */
    bool ValidateNode( const CAnimationGraphNodeDefinition& node, CORE::CString::StringVector& inputs, CORE::CString& problem ) const;

    void CollectClipPaths( const CAnimationGraphNodeDefinition& node, CORE::CString::StringSet& paths ) const;

    private:

    CORE::CString m_profileId;
    CAnimationParameterBlock m_parameters;
    TNodeVector m_nodes;
    UInt32 m_authoredNodeCount;
    CORE::CString m_rootId;
    UInt32 m_rootIndex;
    TUInt32Vector m_evaluationOrder;
    CORE::CString::StringVector m_syncGroups;
    TClipMap m_clips;
    TSubGraphMap m_subGraphs;
    bool m_finalized;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CANIMATIONGRAPHDEFINITION_H ? */
