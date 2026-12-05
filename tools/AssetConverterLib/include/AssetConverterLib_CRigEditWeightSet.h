/*
 *  AssetConverterLib: a weight set of a rig edit document: the influences of some vertices of one submesh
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

#ifndef ASSETCONVERTERLIB_CRIGEDITWEIGHTSET_H
#define ASSETCONVERTERLIB_CRIGEDITWEIGHTSET_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef ASSETCONVERTERLIB_MACROS_H
#include "AssetConverterLib_macros.h"
#define ASSETCONVERTERLIB_MACROS_H
#endif /* ASSETCONVERTERLIB_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

class CAssetSubMesh;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The absolute result of a weight operation of a rig edit document (autoWeights, paintWeights, setWeights): for the
 *  listed vertices of one submesh, 'influences' joints and weights each. The joints are indices into 'boneTable', the
 *  bone names, so a set survives the renumbering of the joints of the skin.
 *
 *  In the document the arrays are base64 text of little-endian values ("encoding": "base64-le"): 'vertices' UInt32[n],
 *  'joints' UInt16[n * influences], 'weights' Float32[n * influences]. The encoding is byte-exact both ways on every
 *  platform. Serialize() writes only the members it knows and leaves the other attributes of the node as they are.
 *
 *  'positions' (attribute "positionsOf", Float32[n * 3], optional) are the positions of the listed vertices when the
 *  set was made, in the space of the document. With them the set survives a changed source:
 *  CRigEditApplier transfers it by closest point onto a submesh whose fingerprint differs.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CRigEditWeightSet
{
    public:

    typedef GUCEF::vector< UInt32 > TUInt32Vector;
    typedef GUCEF::vector< UInt16 > TUInt16Vector;
    typedef GUCEF::vector< Float32 > TFloatVector;

    static const CORE::CString Encoding;

    UInt32 mesh;
    UInt32 subMesh;
    UInt32 influences;
    TUInt32Vector vertices;
    TUInt16Vector joints;
    TFloatVector weights;
    TFloatVector positions;     /**< empty, or x, y, z of every listed vertex ("positionsOf") */
    CORE::CString::StringVector boneTable;

    CRigEditWeightSet( void );

    UInt32 GetVertexCount( void ) const;

    /** Whether the arrays have the sizes 'influences' asks for and every joint index is in the bone table; 'problem' says what is wrong */
    bool IsValid( CORE::CString& problem ) const;

    /** Fills 'positions' from the submesh the set belongs to; false (and no positions) when a listed vertex is not in it */
    bool CapturePositions( const CAssetSubMesh& subMesh );

    bool HasPositions( void ) const;

    bool Serialize( CORE::CDataNode& node ) const;

    /** Reads the set; false with the reason in 'problem' for an unknown encoding, broken base64 or arrays of the wrong size */
    bool Deserialize( const CORE::CDataNode& node, CORE::CString& problem );

    static CORE::CString EncodeUInt32( const TUInt32Vector& values );
    static CORE::CString EncodeUInt16( const TUInt16Vector& values );
    static CORE::CString EncodeFloat32( const TFloatVector& values );
    static bool DecodeUInt32( const CORE::CString& text, TUInt32Vector& values );
    static bool DecodeUInt16( const CORE::CString& text, TUInt16Vector& values );
    static bool DecodeFloat32( const CORE::CString& text, TFloatVector& values );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CRIGEDITWEIGHTSET_H ? */
