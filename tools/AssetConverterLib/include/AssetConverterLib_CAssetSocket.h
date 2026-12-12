/*
 *  AssetConverterLib: a named attachment point below a node of an asset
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

#ifndef ASSETCONVERTERLIB_CASSETSOCKET_H
#define ASSETCONVERTERLIB_CASSETSOCKET_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_MATH_TRANSFORMS_H
#include "gucefMATH_transforms.h"
#define GUCEF_MATH_TRANSFORMS_H
#endif /* GUCEF_MATH_TRANSFORMS_H ? */

#ifndef ASSETCONVERTERLIB_MACROS_H
#include "AssetConverterLib_macros.h"
#define ASSETCONVERTERLIB_MACROS_H
#endif /* ASSETCONVERTERLIB_MACROS_H ? */

#ifndef ASSETCONVERTERLIB_ETYPES_H
#include "AssetConverterLib_ETypes.h"
#define ASSETCONVERTERLIB_ETYPES_H
#endif /* ASSETCONVERTERLIB_ETYPES_H ? */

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
 *  A socket: a named attachment point (weapon hand, effect origin) that hangs below a node of the asset, usually a bone.
 *  Its transform is relative to that node, in the coordinate system of the scene: the normalisation converts it like
 *  the local transform of a child node. The animation exporter writes the sockets of a skeleton as an
 *  ANIMATION::CSocketSet next to the skeleton file.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CAssetSocket
{
    public:

    typedef GUCEF::vector< CAssetSocket > TSocketVector;

    CORE::CString name;
    UInt32 node;                    /**< the node (bone) it hangs below */
    Float32 translation[ 3 ];
    Float32 rotation[ 4 ];          /**< x, y, z, w */
    Float32 scale[ 3 ];

    /** The identity below node 0 */
    CAssetSocket( void );

    /** The transform of the socket relative to its node */
    MATH::TFloat32Transform3D GetTransform( void ) const;

    void SetTransform( const MATH::TFloat32Transform3D& transform );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CASSETSOCKET_H ? */
