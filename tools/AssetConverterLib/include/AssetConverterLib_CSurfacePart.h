/*
 *  AssetConverterLib: a named part of a model and how much its detail matters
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

#ifndef ASSETCONVERTERLIB_CSURFACEPART_H
#define ASSETCONVERTERLIB_CSURFACEPART_H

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
 *  A part of a model with its importance, see CSurfaceImportance. As settings, in the "parts" of an item of a pack project or of the rule "SurfaceImportance":
 *
 *      "parts": [ { "kind": "joint", "name": "head", "importance": 2 }, { "kind": "material", "name": "under*", "importance": 0 } ]
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CSurfacePart
{
    public:

    /** What the name belongs to */
    enum EKind
    {
        KIND_NODE = 0,      /**< "node": the meshes of a node and of those below it */
        KIND_SUBMESH,       /**< "submesh": the number of a submesh, or the name of its mesh, a slash and the number */
        KIND_MATERIAL,      /**< "material": the submeshes with it */
        KIND_JOINT          /**< "joint": what follows a joint of the skeleton or one below it, by the weights */
    };
    typedef enum EKind TKind;

    typedef GUCEF::vector< CSurfacePart > TPartVector;

    static const Float32 MaxImportance;     /**< 4 */

    TKind m_kind;
    CORE::CString m_name;     /**< with * for any characters; upper and lower case are the same */
    Float32 m_importance;     /**< 0 for a part that only needs its shape, 1 for one like the others, up to MaxImportance */

    CSurfacePart( void );

    CSurfacePart( TKind theKind, const CORE::CString& theName, Float32 theImportance );

    ~CSurfacePart();

    bool Matches( const CORE::CString& text ) const;

    /** Writes the parts as the entries of an array */
    static void Serialize( const TPartVector& parts, CORE::CDataNode& list );

    /** Replaces the parts by the entries of an array; false, with the problem and without parts, for a value that is not allowed */
    static bool Deserialize( const CORE::CDataNode& list, TPartVector& parts, CORE::CString& problem );

    static CORE::CString KindToString( TKind kind );

    /** False, with 'kind' unchanged, for another text */
    static bool StringToKind( const CORE::CString& text, TKind& kind );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CSURFACEPART_H ? */
