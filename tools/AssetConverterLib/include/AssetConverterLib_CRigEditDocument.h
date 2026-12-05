/*
 *  AssetConverterLib: the rig edit document of an asset: the rig operations a user authored on the intermediate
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

#ifndef ASSETCONVERTERLIB_CRIGEDITDOCUMENT_H
#define ASSETCONVERTERLIB_CRIGEDITDOCUMENT_H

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

#ifndef GUCEF_MATH_TRANSFORMS_H
#include "gucefMATH_transforms.h"
#define GUCEF_MATH_TRANSFORMS_H
#endif /* GUCEF_MATH_TRANSFORMS_H ? */

#ifndef ASSETCONVERTERLIB_CRIGEDITWEIGHTSET_H
#include "AssetConverterLib_CRigEditWeightSet.h"
#define ASSETCONVERTERLIB_CRIGEDITWEIGHTSET_H
#endif /* ASSETCONVERTERLIB_CRIGEDITWEIGHTSET_H ? */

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

/**
 *  The rig edit document of an asset (<asset path without extension>.rigedit.json beside the .conversion.json in the
 *  intermediate): a DataNode tree, stored as JSON through the VFS.
 *
 *  { "format": "gucef.rigedit", "version": 1, "asset": "<asset path>",
 *    "space": { "units": "metre", "up": "+Y", "basis": "intermediate" },
 *    "base": { "sourceSha256": "..", "skin": "..", "jointCount": n,
 *              "subMeshes": [ { "mesh": 0, "subMesh": 0, "vertexCount": n, "positionHash": ".." } ] },
 *    "profile": { "id": "..", "mappingFile": "" },
 *    "operations": [ { "id": 1, "op": "addBone", ... } ],
 *    "weightSets": { "w3": { see CRigEditWeightSet } } }
 *
 *  Coordinates are those of the normalised intermediate (metres, +Y up). Transforms ("bindWorld") are
 *  { "t": [ x, y, z ], "r": [ x, y, z, w ], "s": [ x, y, z ] }. Operations hold absolute results (bind transforms,
 *  weight sets), never deltas, so applying a document to a fresh import always gives the same scene.
 *
 *  The tree is kept as read: attributes the reader does not know inside a known operation survive a save. An
 *  operation it does not know is an error, and so is a version newer than CurrentVersion: the reader never guesses.
 *  Older versions are brought up to date by Upgrade(). Version 0 is a document without a "version" member (or with 0):
 *  "format" and "space" may be missing and operations may lack their "id"; the upgrade adds them.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CRigEditDocument
{
    public:

    static const CORE::CString FormatName;
    static const UInt32 CurrentVersion = 1;
    static const CORE::CString FileSuffix;

    static const CORE::CString OpAddBone;
    static const CORE::CString OpAddChain;
    static const CORE::CString OpInsertBone;
    static const CORE::CString OpDeleteBone;
    static const CORE::CString OpRenameBone;
    static const CORE::CString OpReparentBone;
    static const CORE::CString OpSetBind;
    static const CORE::CString OpSetRole;
    static const CORE::CString OpAutoWeights;
    static const CORE::CString OpPaintWeights;
    static const CORE::CString OpSetWeights;
    static const CORE::CString OpMirrorBones;

    /** A new, empty document of the current version */
    CRigEditDocument( void );

    /** Makes this a new, empty document of the current version */
    void Clear( void );

    const CORE::CDataNode& GetTree( void ) const;

    /**
     *  Takes the tree as the document: upgrades an older version and checks it. False, with the reason in 'problem' and
     *  this document unchanged, for another format, a newer version, an unknown operation or a broken operation list.
     */
    bool SetTree( const CORE::CDataNode& tree, CORE::CString& problem );

    /** Reads the document from a JSON file of the VFS, as SetTree() takes it */
    bool Load( const CORE::CString& vfsPath, CORE::CString& problem );

    /** Writes the document to the VFS as canonical JSON, atomically (a reader sees the old file or the new one) */
    bool Save( const CORE::CString& vfsPath ) const;

    /** Brings a tree of an older version to the current one; false for a newer version or another format */
    static bool Upgrade( CORE::CDataNode& tree, CORE::CString& problem );

    static bool IsKnownOperation( const CORE::CString& op );

    /** The path of the document of an asset of the intermediate: the path without its extension plus ".rigedit.json" */
    static CORE::CString GetDocumentPath( const CORE::CString& intermediateAssetPath );

    UInt32 GetVersion( void ) const;

    CORE::CString GetAsset( void ) const;
    void SetAsset( const CORE::CString& assetPath );

    /** The "base" member: what the document was made against; GUCEF_NULL when there is none */
    const CORE::CDataNode* GetBase( void ) const;

    /**
     *  Records the scene as the base: the source SHA-256, the skin (its name and joint count; empty and 0 when the
     *  scene has no skin with that index) and the fingerprint of every submesh of every mesh.
     */
    void SetBase( const CAssetScene& scene, const CORE::CString& sourceSha256, Int32 skinIndex );

    UInt32 GetOperationCount( void ) const;

    /** The operations in the order they apply; GUCEF_NULL past the end */
    const CORE::CDataNode* GetOperation( UInt32 index ) const;

    /** Appends an operation of the kind with the next free id; the node to fill in */
    CORE::CDataNode* AddOperation( const CORE::CString& op );

    /** Reads the weight set with the key; false with the reason in 'problem' when it is missing or broken */
    bool GetWeightSet( const CORE::CString& key, CRigEditWeightSet& set, CORE::CString& problem ) const;

    /** Stores the weight set under the key, replacing one with that key */
    void SetWeightSet( const CORE::CString& key, const CRigEditWeightSet& set );

    /** The fingerprint hash of the positions of a submesh: SHA-256 of the positions quantised to 1e-5 (little-endian Int32) */
    static CORE::CString ComputePositionHash( const CAssetSubMesh& subMesh );

    /** Reads { "t", "r", "s" }; missing parts are identity. False when a present part has the wrong number of values */
    static bool ReadTransform( const CORE::CDataNode& node, MATH::TFloat32Transform3D& transform );

    /** Writes { "t", "r", "s" } into the node, replacing those members */
    static void WriteTransform( const MATH::TFloat32Transform3D& transform, CORE::CDataNode& node );

    /**
     *  The TRS of a bind or node matrix. An exact decomposition first; a bind that comes from inverting a Float32
     *  inverse bind matrix is often a little off orthogonal (small finger bones can fail the decomposition
     *  tolerance), so then the axes are orthonormalised (Gram-Schmidt, first axis kept), the column lengths kept as scale
     *  and a mirror kept as a negative first scale. False for a matrix with a zero or dependent axis.
     */
    static bool MatrixToTransform( const MATH::TFloat32Matrix4D& matrix, MATH::TFloat32Transform3D& transform );

    private:

    static bool Check( const CORE::CDataNode& tree, CORE::CString& problem );

    CORE::CDataNode m_tree;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CRIGEDITDOCUMENT_H ? */
