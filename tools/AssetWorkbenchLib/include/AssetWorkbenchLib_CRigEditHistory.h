/*
 *  AssetWorkbenchLib: the operations of a rig edit session, with undo and redo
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

#ifndef ASSETWORKBENCHLIB_CRIGEDITHISTORY_H
#define ASSETWORKBENCHLIB_CRIGEDITHISTORY_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef ASSETCONVERTERLIB_CRIGEDITDOCUMENT_H
#include "AssetConverterLib_CRigEditDocument.h"
#define ASSETCONVERTERLIB_CRIGEDITDOCUMENT_H
#endif /* ASSETCONVERTERLIB_CRIGEDITDOCUMENT_H ? */

#ifndef ASSETCONVERTERLIB_CRIGEDITWEIGHTSET_H
#include "AssetConverterLib_CRigEditWeightSet.h"
#define ASSETCONVERTERLIB_CRIGEDITWEIGHTSET_H
#endif /* ASSETCONVERTERLIB_CRIGEDITWEIGHTSET_H ? */

#ifndef ASSETWORKBENCHLIB_MACROS_H
#include "AssetWorkbenchLib_macros.h"
#define ASSETWORKBENCHLIB_MACROS_H
#endif /* ASSETWORKBENCHLIB_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The operation list of a rig edit document as a command history: the operations and a cursor. The operations before the
 *  cursor apply; undo moves the cursor back, redo forward, and a new operation after an undo drops the ones after the cursor.
 *
 *  Every change of the cursor brings a scene to the state "base scene plus the operations before the cursor" through
 *  ASSETCONVERTER::CRigEditApplier, the class the converter's RigEdit post-processor applies the document with. To keep
 *  that cheap the history keeps checkpoints: a copy of the rig data of the applied scene (the nodes, the skins and the joints
 *  and weights of the submeshes) every CheckpointInterval operations. Undo and redo restore the nearest checkpoint at or
 *  before the cursor and re-apply the operations after it; never the whole list from the source.
 *
 *  The base scene is the normalised import of the source, before any operation: what the post-processor gets.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CRigEditHistory
{
    public:

    enum { CheckpointInterval = 16 };
    /** A step with weight sets of this many vertices gets a checkpoint after it: undoing a later step does not apply it again */
    enum { LargeStepVertices = 50000 };

    /** The author of the operations of the person at the workbench, and of those of a document that was read: "user" */
    static const CORE::CString UserAuthor;
    /** The author of the operations of an agent is this ("agent:") followed by the name of its client */
    static const CORE::CString AgentAuthorPrefix;

    CRigEditHistory( void );

    ~CRigEditHistory();

    /**
     *  Starts the history of a document: its operations are the history, all of them applied (the cursor at the end, nothing
     *  modified). 'scene' becomes the base scene with the operations applied. The header of the document (its base, profile and
     *  weight sets) is kept for GetDocument(). False with the reason when the document cannot be applied at all
     */
    bool Reset( const ASSETCONVERTER::CAssetScene& base, const ASSETCONVERTER::CRigEditDocument& document, ASSETCONVERTER::CAssetScene& scene, CORE::CString& problem );

    /** Forgets everything: no operations, no base scene */
    void Clear( void );

    /**
     *  Applies a new operation to the scene (which is the state at the cursor) and keeps it after the cursor; the operations after
     *  the cursor are dropped. The operation gets the next free id. False, with the reason of the applier in 'message' and nothing
     *  kept, when the applier skipped it. 'author' is kept with the operation; empty is UserAuthor
     */
    bool Commit( const CORE::CDataNode& operation, ASSETCONVERTER::CAssetScene& scene, CORE::CString& message, const CORE::CString& author = CORE::CString::Empty );

    typedef GUCEF::vector< CORE::CDataNode > TOperationVector;
    typedef GUCEF::vector< const ASSETCONVERTER::CRigEditWeightSet* > TWeightSetPtrVector;

    /**
     *  Applies operations as one step of the history: one applier applies them in order (a deleteBone with "weightsTo":
     *  "nearestNew" finds the bones that an addChain of the same step adds), and undo and redo take them back and forward
     *  together. More than one operation share the attribute "group", the id of the first. 'weightSets' is empty or has an entry
     *  per operation (NULL for none): the set is kept in the document under "w<id>" and the operation names it as its "result".
     *  All or nothing: false, with the reason of the applier in 'message' and nothing kept, when one of them was skipped
     */
    bool CommitGroup( const TOperationVector& operations, const TWeightSetPtrVector& weightSets, ASSETCONVERTER::CAssetScene& scene, CORE::CString& message,
                      const CORE::CString& author = CORE::CString::Empty );

    /**
     *  Makes the steps from the operation of a serial up to the cursor one step: one undo takes them all back. They must apply
     *  and be of one author; false with nothing changed otherwise
     */
    bool JoinSteps( UInt64 firstSerial );

    /** One operation back: 'scene' becomes the state before it. False when there is nothing to undo */
    bool Undo( ASSETCONVERTER::CAssetScene& scene );

    /** One operation forward again. False when there is nothing to redo */
    bool Redo( ASSETCONVERTER::CAssetScene& scene );

    bool CanUndo( void ) const;
    bool CanRedo( void ) const;

    /** The number of operations that apply (before the cursor) */
    UInt32 GetCursor( void ) const;

    /** The number of operations kept, those after the cursor (to redo) included */
    UInt32 GetOperationCount( void ) const;

    /** The operation at an index, NULL past the end */
    const CORE::CDataNode* GetOperation( UInt32 index ) const;

    /** The author of the operation at an index (UserAuthor, or AgentAuthorPrefix and a client name); empty past the end */
    const CORE::CString& GetAuthor( UInt32 index ) const;

    /** The author of the step Undo() takes back; empty when there is nothing to undo */
    const CORE::CString& GetUndoAuthor( void ) const;

    /** The author of the step Redo() applies again; empty when there is nothing to redo */
    const CORE::CString& GetRedoAuthor( void ) const;

    /**
     *  The serial of the operation at an index, unique among the operations of every history of the process: it names the
     *  operation while the history keeps it, whatever is undone and redone around it. 0 past the end
     */
    UInt64 GetSerial( UInt32 index ) const;

    /** Whether the operation of a serial applies: it is before the cursor */
    bool IsApplied( UInt64 serial ) const;

    /** Whether an author is that of an agent */
    static bool IsAgentAuthor( const CORE::CString& author );

    /** The document as it applies now: the header of the document of Reset() with the operations before the cursor, and only the weight sets they name */
    void GetDocument( ASSETCONVERTER::CRigEditDocument& document ) const;

    /** The state at the cursor is the one that was saved (or loaded) */
    void MarkSaved( void );

    /** Whether the operations that apply differ from those that were saved (or loaded) */
    bool IsModified( void ) const;

    /** The number of checkpoints kept, the one of the base scene included */
    UInt32 GetCheckpointCount( void ) const;

    /** How many operations the last Undo() or Redo() applied after restoring a checkpoint */
    UInt32 GetLastReapplyCount( void ) const;

    const ASSETCONVERTER::CAssetScene& GetBaseScene( void ) const;

    /** Whether an operation only changes skin weights: autoWeights, paintWeights or setWeights */
    static bool IsWeightOperation( const CORE::CDataNode& operation );

    /**
     *  Compacts the weight operations of a document: weight operations that follow one another
     *  with nothing else between them are merged, per submesh, into one setWeights operation with the final values of every vertex
     *  they list (later values win). It keeps the place, the id and the group of the first of them. A document applies to the same
     *  scene before and after. The number of operations merged away; false with the reason (the document unchanged) when a weight
     *  set cannot be read
     */
    static bool Compact( ASSETCONVERTER::CRigEditDocument& document, UInt32& mergedAway, CORE::CString& problem );

    private:

    /** The rig data of a scene: what operations change */
    class SRigState
    {
        public:

        ASSETCONVERTER::CAssetScene::TNodeVector nodes;
        ASSETCONVERTER::CAssetScene::TUInt32Vector rootNodes;
        ASSETCONVERTER::CAssetScene::TSkinVector skins;
        GUCEF::vector< GUCEF::vector< UInt32 > > joints;     /**< per submesh, meshes in order */
        GUCEF::vector< GUCEF::vector< Float32 > > weights;
        GUCEF::vector< UInt32 > influences;
        CORE::CDataNode rig;
        UInt32 cursor;                                       /**< the operations applied in this state */
    
        SRigState( void ) : nodes(), rootNodes(), skins(), joints(), weights(), influences(), rig(), cursor( 0 ) {}
    };
    typedef GUCEF::vector< SRigState > TRigStateVector;

    static void Capture( const ASSETCONVERTER::CAssetScene& scene, UInt32 cursor, SRigState& state );
    static void Restore( const SRigState& state, ASSETCONVERTER::CAssetScene& scene );

    /** Applies the operations [from, to) to the scene; false when one was skipped */
    bool ApplyRange( UInt32 from, UInt32 to, ASSETCONVERTER::CAssetScene& scene, CORE::CString& message ) const;

    /** Brings the scene to the state of the cursor from the nearest checkpoint */
    void MoveTo( UInt32 cursor, ASSETCONVERTER::CAssetScene& scene );

    /** Whether the cursor lies between two steps of the history: not inside a group of operations */
    bool IsStepBoundary( UInt32 cursor ) const;
    /** The checkpoint nearest at or before the cursor */
    size_t FindCheckpoint( UInt32 cursor ) const;
    /** Whether an operation names a weight set of LargeStepVertices vertices or more */
    bool IsLargeOperation( UInt32 index ) const;
    /** Drops the checkpoints after the cursor */
    void DropCheckpointsAfter( UInt32 cursor );

    UInt32 GetNextId( void ) const;

    /** Adds the operations [from, to) and the weight sets they name to a tree of the header */
    void BuildTree( UInt32 from, UInt32 to, CORE::CDataNode& tree ) const;

    typedef std::pair< UInt32, UInt32 > TUInt32Pair;

    /** Whether the submeshes of the scene are those the base of the document was made of */
    static bool MatchesFingerprints( const ASSETCONVERTER::CRigEditDocument& header, const ASSETCONVERTER::CAssetScene& scene );

    static void MergeWeightSets( const GUCEF::vector< ASSETCONVERTER::CRigEditWeightSet >& sets, ASSETCONVERTER::CRigEditWeightSet& merged );

    CRigEditHistory( const CRigEditHistory& src );
    CRigEditHistory& operator=( const CRigEditHistory& src );

    private:

    ASSETCONVERTER::CAssetScene m_base;
    ASSETCONVERTER::CRigEditDocument m_header;      /**< the document without its operations and weight sets */
    CORE::CDataNode m_sets;                         /**< the weight sets by their keys: kept apart so that a commit costs what it adds, not what there is */
    bool m_checkFingerprints;                       /**< the base of the document does not match the source: the applier checks every time */
    TOperationVector m_operations;
    CORE::CString::StringVector m_authors;          /**< the author of each operation, by index */
    GUCEF::vector< UInt64 > m_serials;              /**< the serial of each operation, by index */
    TRigStateVector m_checkpoints;                  /**< by cursor, the first one that of the base scene */
    UInt32 m_cursor;
    UInt32 m_savedCursor;
    bool m_savedValid;                              /**< the operations up to the saved cursor are still those that were saved */
    UInt32 m_lastReapplied;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CRIGEDITHISTORY_H ? */
