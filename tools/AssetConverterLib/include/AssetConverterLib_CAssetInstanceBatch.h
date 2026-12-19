/*
 *  AssetConverterLib: library with the asset conversion pipeline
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

#ifndef ASSETCONVERTERLIB_CASSETINSTANCEBATCH_H
#define ASSETCONVERTERLIB_CASSETINSTANCEBATCH_H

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

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Many copies of one mesh asset as a flat list of transforms below a node. The transforms are relative to the node;
 *  ten floats per instance: translation xyz, rotation xyzw, scale xyz. A value type.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CAssetInstanceBatch
{
    public:

    typedef GUCEF::vector< CAssetInstanceBatch > TInstanceBatchVector;
    typedef GUCEF::vector< Float32 > TFloatVector;

    static const UInt32 FloatsPerInstance = 10;

    CORE::CString name;
    UInt32 node;                                    /**< the node the transforms are relative to */
    CORE::CString source;                           /**< VFS path of the mesh asset (or prefab) every instance shows */
    CORE::CString prefab;                           /**< the name of the CAssetPrefab of this scene that every instance shows (an embedded mesh template); empty: none. 'source' stays the VFS path of the mesh asset for reporting */
    Int32 mesh;                                     /**< a mesh of this scene instead of 'source'; -1: none */
    Int32 foliageType;                              /**< index into CAssetScene::foliageTypes; -1: none */
    CORE::CString::StringVector overrideMaterials;
    Float32 cullStart;                              /**< 0: no limit */
    Float32 cullEnd;                                /**< 0: no limit */
    Float32 windDisableDistance;                    /**< 0: never */
    bool castShadows;
    TFloatVector transforms;
    CORE::CDataNode extras;                         /**< facts of the source: counts of the procedural and skipped instances, the name of the component */

    CAssetInstanceBatch( void );

    UInt32 GetInstanceCount( void ) const;

    void AddInstance( const Float32 translation[ 3 ], const Float32 rotation[ 4 ], const Float32 scale[ 3 ] );

    /** The values of instance 'index'; the outputs are not written for an index out of range */
    void GetInstance( UInt32 index, Float32 translation[ 3 ], Float32 rotation[ 4 ], Float32 scale[ 3 ] ) const;

    /** The axis aligned bounds of the instance positions; false when there are no instances */
    bool GetPositionBounds( Float32 min[ 3 ], Float32 max[ 3 ] ) const;

    /**
     *  Converts to another coordinate system: v' = scale * P v for the positions, the rotation as P R P^T (the vector
     *  part times the determinant), the scales as the sum of the absolute axis mapping, the distances times the scale.
     *  P is column-major, the determinant -1 for a mirror.
     */
    void ConvertSpace( const Float32 p[ 9 ], Float32 scale, Float32 determinant );

    /** Everything but the transforms; the attribute "count" is the number of instances */
    bool SerializeMetadata( CORE::CDataNode& node ) const;

    /** Reads what SerializeMetadata() writes; the transforms are left alone */
    bool DeserializeMetadata( const CORE::CDataNode& node );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CASSETINSTANCEBATCH_H ? */
