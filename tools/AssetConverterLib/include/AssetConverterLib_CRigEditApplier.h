/*
 *  AssetConverterLib: applies the operations of a rig edit document to a scene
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

#ifndef ASSETCONVERTERLIB_CRIGEDITAPPLIER_H
#define ASSETCONVERTERLIB_CRIGEDITAPPLIER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_MATH_MATRICES_H
#include "gucefMATH_matrices.h"
#define GUCEF_MATH_MATRICES_H
#endif /* GUCEF_MATH_MATRICES_H ? */

#ifndef ASSETCONVERTERLIB_CRIGEDITDOCUMENT_H
#include "AssetConverterLib_CRigEditDocument.h"
#define ASSETCONVERTERLIB_CRIGEDITDOCUMENT_H
#endif /* ASSETCONVERTERLIB_CRIGEDITDOCUMENT_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CAssetScene;
class CAssetSubMesh;
class CConversionReport;

/**
 *  Applies the operations of a rig edit document (CRigEditDocument), in order, to a scene in normalised intermediate
 *  space. The converter's RigEdit post-processor and the workbench's rig session both use it, so the session shows
 *  what the cook produces.
 *
 *  - Bones are found by node name; a name that occurs more than once is addressed as "name#n", n the occurrence in
 *    depth-first order of the hierarchy (from 0). A plain name that occurs more than once is ambiguous: the operation
 *    is skipped.
 *  - The bind of a joint is the inverse of its inverse bind matrix; of a node that is no joint, its world transform.
 *    A new or moved joint gets its node transform from the bind of its parent (B_parent^-1 * B) and its inverse bind
 *    matrix from B, so the two always agree. Re-parenting keeps the world transform of the moved nodes.
 *  - New joints are appended to the skin: the indices of existing joints only change when a joint is deleted, and the
 *    submesh joint indices follow (CAssetScene::RemoveNodes).
 *  - A scene without a skin gets one when an operation needs it: a root node named after the skin ("Armature" when the
 *    base names none) holding a root joint "Root" ("RigEditRoot" when that name is taken). Vertices of a submesh that a
 *    weight set makes skinned but that the set does not list get weight 1 on the root joint.
 *  - Weight sets replace the influences of the vertices they list and are normalised; a submesh gets more influences
 *    per vertex when a set needs them.
 *  - A weight set whose submesh no longer has the fingerprint of the base (source drift) is transferred
 *    by closest point when it carries the positions of its vertices: each vertex of the submesh within the point
 *    radius of a stored position takes its weights (CSkinWeightTransfer), the others keep theirs; the operation is
 *    reported as degraded (an approximation). A set without positions, or one that matches no vertex, is skipped.
 *  - deleteBone with "weightsTo": "nearestNew" holds the weights of the deleted bone until Finish(): they then go to
 *    the nearest bone the document added (by segment distance), or to the parent of the deleted bone when it added none.
 *  - mirrorBones { "bones": [ names ], "plane": "x=0", "nameRule": "auto", "flipAxis", "from", "existing": "keep",
 *    "weights": true, "tolerance" } mirrors joints of one side to the other (CRigMirrorPlane: no negative scales).
 *    The names come from CBoneNameMirror; a bone whose name names no side is its own mirror image when it lies within
 *    the tolerance of the plane, and else is mirrored as "<name>_mirror". A mirrored bone hangs from the mirror image of
 *    the parent of its source, else from that parent. A counterpart that exists already keeps its bind ("existing":
 *    "keep", degraded when it is not where the mirror image would be) or takes the mirrored one ("update", its children
 *    keep their place); applying the operation again therefore adds nothing. Roles go along to the mirrored bones.
 *    Weights are mirrored by position (CSkinWeightMirror) from the side the listed bones are on, or the side "from"
 *    ("+" or "-") names; vertices without a mirror are counted in the outcome, which is then degraded. Listing a bone
 *    and its counterpart, or bones of both sides without "from", is refused. The tolerance is in the units of the
 *    intermediate; without one CSkinWeightMirror::GetDefaultTolerance() applies.
 *  - An operation that cannot be applied (a missing bone, a name that already exists, a cycle) is skipped, the rest of
 *    the document still applies. Every outcome is reported to the CConversionReport (skipped: AddSkipped, degraded:
 *    AddApproximation) and listed in GetOutcomes(): { "id", "op", "outcome": "applied|skipped|degraded", "message" }.
 *  - Roles (addBone, addChain, setRole) are collected in GetRoles(), bone name to role, for the sidecar: they are not
 *    glTF data and do not change the scene.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CRigEditApplier
{
    public:

    static const CORE::CString TypeName;

    CRigEditApplier( void );

    /**
     *  Applies the whole document: Begin(), every operation, Finish(). 'currentSourceSha256' is the SHA-256 of the
     *  source as it is now, empty when unknown. False only when the document cannot be applied at all.
     */
    bool Apply( const CRigEditDocument& document, CAssetScene& scene, CConversionReport& report, const CORE::CString& currentSourceSha256 = CORE::CString::Empty );

    /** Starts applying the document to the scene: selects the skin and compares the base with the scene (source drift) */
    bool Begin( const CRigEditDocument& document, CAssetScene& scene, CConversionReport& report, const CORE::CString& currentSourceSha256 = CORE::CString::Empty );

    /** Applies one operation (of the document given to Begin(), for its weight sets); false when it was skipped */
    bool ApplyOperation( const CORE::CDataNode& operation );

    /** Places the weights held for later operations and ends the run */
    void Finish( void );

    /** The skin the operations work on, -1 when there is none (yet) */
    Int32 GetSkinIndex( void ) const;

    const CORE::CDataNode& GetOutcomes( void ) const;
    const CORE::CDataNode& GetRoles( void ) const;

    UInt32 GetAppliedCount( void ) const;
    UInt32 GetSkippedCount( void ) const;
    UInt32 GetDegradedCount( void ) const;

    /** Whether the base fingerprint of the submesh differed from the scene at Begin() */
    bool IsSubMeshDrifted( UInt32 mesh, UInt32 subMesh ) const;

    private:

    typedef GUCEF::vector< UInt32 > TUInt32Vector;
    typedef GUCEF::vector< Float32 > TFloatVector;
    typedef MATH::TFloat32Matrix4D TMatrix;

    CRigEditApplier( const CRigEditApplier& src );
    CRigEditApplier& operator=( const CRigEditApplier& src );

    bool AddBone( const CORE::CDataNode& op, CORE::CString& message );
    bool AddChain( const CORE::CDataNode& op, CORE::CString& message );
    bool InsertBone( const CORE::CDataNode& op, CORE::CString& message );
    bool DeleteBone( const CORE::CDataNode& op, CORE::CString& message, bool& degraded );
    bool RenameBone( const CORE::CDataNode& op, CORE::CString& message );
    bool ReparentBone( const CORE::CDataNode& op, CORE::CString& message );
    bool SetBind( const CORE::CDataNode& op, CORE::CString& message );
    bool SetRole( const CORE::CDataNode& op, CORE::CString& message );
    bool ApplyWeights( const CORE::CDataNode& op, CORE::CString& message, bool& degraded );
    bool MirrorBones( const CORE::CDataNode& op, CORE::CString& message, bool& degraded );

    /** The node with the name ("name#n" for the n-th of several); -1 with the reason in 'message' */
    Int32 ResolveNode( const CORE::CString& name, CORE::CString& message ) const;
    bool NameExists( const CORE::CString& name ) const;
    void DepthFirst( TUInt32Vector& order ) const;

    bool EnsureSkin( void );
    Int32 JointIndexOf( UInt32 node ) const;
    TMatrix GetBindWorld( UInt32 node ) const;
    bool SetLocalFromBind( UInt32 node, const TMatrix& bindWorld );
    void SetParentKeepWorld( UInt32 node, Int32 newParent );
    UInt32 AddJoint( const CORE::CString& name, Int32 parent, const TMatrix& bindWorld );
    Int32 NearestJoint( const Float32* position, const TUInt32Vector& candidates ) const;
    void AddInfluence( CAssetSubMesh& subMesh, UInt32 vertex, UInt32 joint, Float32 weight );
    void WidenInfluences( CAssetSubMesh& subMesh, UInt32 influences );
    static void NormaliseVertex( CAssetSubMesh& subMesh, UInt32 vertex );
    void SetJointBind( UInt32 node, const TMatrix& bindWorld, const TMatrix& inverseBind, bool keepChildren );
    void WriteWeights( CAssetSubMesh& subMesh, const CRigEditWeightSet& set, const GUCEF::vector< Int32 >& jointOf, GUCEF::set< UInt32 >& listed );
    void PlacePending( const GUCEF::vector< UInt8 >& place );
    void DropPending( UInt32 mesh, UInt32 subMesh, const GUCEF::set< UInt32 >& vertices );
    void RemovePending( const GUCEF::vector< UInt8 >& remove );
    void RecordOutcome( const CORE::CDataNode& op, const char* outcome, const CORE::CString& message );

    const CRigEditDocument* m_document;
    CAssetScene* m_scene;
    CConversionReport* m_report;
    Int32 m_skin;
    CORE::CString m_skinName;
    CORE::CString::StringSet m_drifted;
    CORE::CString::StringVector m_newBones;
    TUInt32Vector m_pendingMesh;
    TUInt32Vector m_pendingSubMesh;
    TUInt32Vector m_pendingVertex;
    TFloatVector m_pendingWeight;
    CORE::CString::StringVector m_pendingFallback;
    CORE::CDataNode m_outcomes;
    CORE::CDataNode m_roles;
    UInt32 m_applied;
    UInt32 m_skipped;
    UInt32 m_degraded;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CRIGEDITAPPLIER_H ? */
