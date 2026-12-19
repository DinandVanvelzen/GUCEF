/*
 *  assetpluginUNITY: the nodes of a scene and the references between their UI components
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

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYUITREE_H
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYUITREE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYREFERENCE_H
#include "assetpluginUNITY_CUnityReference.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYREFERENCE_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYREFERENCE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYUINODEINFO_H
#include "assetpluginUNITY_CUnityUiNodeInfo.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYUINODEINFO_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYUINODEINFO_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_MACROS_H
#include "assetpluginUNITY_macros.h"
#define GUCEF_ASSETPLUGIN_UNITY_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNITY {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The nodes of a scene as the UI conversion reads them, with the lookups its references need. The components of a UI refer to
 *  each other by the file ID of their documents (the handle of a slider, the content of a scroll view); the IDs are those of the
 *  file the nodes were read from, and prefab instances of one prefab repeat them, so a reference is looked for below the node that
 *  holds it first and then below its ancestors, the nearest one winning.
 */
class GUCEF_ASSETPLUGIN_UNITY_EXPORT_CPP CUnityUiTree
{
    public:

    CUnityUiTree( void );

    /** Reads every node of the scene; the scene must outlive the tree and stay as it is */
    void Build( const ASSETCONVERTER::CAssetScene& scene );

    UInt32 GetCount( void ) const;

    const CUnityUiNodeInfo& Get( UInt32 node ) const;

    /** The node whose RectTransform has the file ID, looked for from the node as described above; -1 when none has it */
    Int32 FindRectTransform( UInt32 from, Int64 fileId ) const;

    /** The component with the file ID and the node it is on, looked for from the node as described above; NULL when there is none */
    const CUnityUiComponent* FindComponent( UInt32 from, Int64 fileId, Int32* node = GUCEF_NULL ) const;

    /** The node and the component a reference of a component of 'from' leads to; false for a null reference or no match */
    bool ResolveComponent( UInt32 from, const CUnityReference& reference, const CUnityUiComponent*& component, Int32& node ) const;

    /** The node a reference to a RectTransform of a component of 'from' leads to, -1 when none */
    Int32 ResolveRectTransform( UInt32 from, const CUnityReference& reference ) const;

    /** Whether 'node' is 'ancestor' or below it */
    bool IsInSubtree( UInt32 node, UInt32 ancestor ) const;

    /** The names of the nodes from the root to the node joined with '/' */
    CORE::CString GetPath( UInt32 node ) const;

    /** The nodes with a Canvas that have no Canvas above them, in the order of the scene */
    void GetRootCanvases( GUCEF::vector< UInt32 >& nodes ) const;

    /** The nodes with a RectTransform and a UI component, that have no Canvas at or above them and no such node above them */
    void GetDetachedRoots( GUCEF::vector< UInt32 >& nodes ) const;

    /** Whether the node or a node above it has a Canvas */
    bool IsUnderCanvas( UInt32 node ) const;

    private:

    typedef GUCEF::vector< CUnityUiNodeInfo > TNodeVector;

    Int32 FindBelow( UInt32 node, Int64 fileId, bool components, const CUnityUiComponent*& component ) const;

    TNodeVector m_nodes;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNITY */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYUITREE_H ? */
