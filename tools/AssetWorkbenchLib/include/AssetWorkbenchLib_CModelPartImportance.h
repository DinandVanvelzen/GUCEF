/*
 *  AssetWorkbenchLib: how much detail the parts of a model get, as a pack item names them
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

#ifndef ASSETWORKBENCHLIB_CMODELPARTIMPORTANCE_H
#define ASSETWORKBENCHLIB_CMODELPARTIMPORTANCE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTITEM_H
#include "AssetConverterLib_CPackProjectItem.h"
#define ASSETCONVERTERLIB_CPACKPROJECTITEM_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTITEM_H ? */

#ifndef ASSETCONVERTERLIB_CSURFACEPART_H
#include "AssetConverterLib_CSurfacePart.h"
#define ASSETCONVERTERLIB_CSURFACEPART_H
#endif /* ASSETCONVERTERLIB_CSURFACEPART_H ? */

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
 *  What the workbench needs to show and edit the importance of the parts of a model (CSurfacePart). An item of a pack project without parts has the importance
 *  that CSurfaceImportance gives by the names of the joints.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CModelPartImportance
{
    public:

    typedef ASSETCONVERTER::CSurfacePart CPart;
    typedef CPart::TKind TPartKind;
    typedef CPart::TPartVector TPartVector;
    typedef GUCEF::vector< Float32 > TFloatVector;

    static const CORE::CString MemberName;          /**< "parts" */
    static const Float32 DefaultImportance;         /**< 1 */

    /** The index of the part; -1 when it is not named */
    static Int32 Find( const TPartVector& parts, TPartKind kind, const CORE::CString& name );

    /** Gives a part an importance, which adds it when it is not named; false with the reason for a value that is none */
    static bool Set( TPartVector& parts, TPartKind kind, const CORE::CString& name, Float32 importance, CORE::CString& problem );

    /** Takes a part out, so that it has the importance of what it is in; false when it is not named */
    static bool Remove( TPartVector& parts, TPartKind kind, const CORE::CString& name );

    /** Adds the operation that gives the item these parts to the operations of CPackProjectSession::EditItems(); without parts the item has no list */
    static void AddChange( const ASSETCONVERTER::CPackProjectItem& item, const TPartVector& parts, CORE::CDataNode& operations );

    /** The parts as the rule "SurfaceImportance" of a conversion, the way that the build of a pack gives it those of an item; without parts it has nothing */
    static void MakeRule( const TPartVector& parts, CORE::CDataNode& rule );

    /**
     *  What of the scene can be named, each once, with the importance that the parts of its own kind give it: nodes with geometry in or below them, submeshes,
     *  materials and joints. The parts follow that are none of these: names with a *, and names that the model does not have.
     */
    static void GetPartsOfModel( const ASSETCONVERTER::CAssetScene& scene, const TPartVector& parts, TPartVector& found );

    /** The importance of each vertex of a submesh of the mesh that the node shows */
    static void GetVertexImportance( const ASSETCONVERTER::CAssetScene& scene, UInt32 node, UInt32 subMesh, const TPartVector& parts, TFloatVector& importance );

    /** Whether each vertex of a submesh is in the part */
    static void GetVerticesOfPart( const ASSETCONVERTER::CAssetScene& scene, UInt32 node, UInt32 subMesh, TPartKind kind, const CORE::CString& name, GUCEF::vector< bool >& isInPart );

    private:

    CModelPartImportance( void );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CMODELPARTIMPORTANCE_H ? */
