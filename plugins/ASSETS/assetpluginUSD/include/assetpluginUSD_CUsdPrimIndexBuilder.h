/*
 *  assetpluginUSD: GUCEF asset converter plugin: USD import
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
#ifndef GUCEF_ASSETPLUGIN_USD_CUSDPRIMINDEXBUILDER_H
#define GUCEF_ASSETPLUGIN_USD_CUSDPRIMINDEXBUILDER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_USD_MACROS_H
#include "assetpluginUSD_macros.h"
#define GUCEF_ASSETPLUGIN_USD_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_USD_MACROS_H ? */

#ifndef GUCEF_ASSETPLUGIN_USD_CUSDPRIMINDEX_H
#include "assetpluginUSD_CUsdPrimIndex.h"
#define GUCEF_ASSETPLUGIN_USD_CUSDPRIMINDEX_H
#endif /* GUCEF_ASSETPLUGIN_USD_CUSDPRIMINDEX_H ? */

#ifndef GUCEF_ASSETPLUGIN_USD_CUSDLISTOPCOMPOSER_H
#include "assetpluginUSD_CUsdListOpComposer.h"
#define GUCEF_ASSETPLUGIN_USD_CUSDLISTOPCOMPOSER_H
#endif /* GUCEF_ASSETPLUGIN_USD_CUSDLISTOPCOMPOSER_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace USD {

class CUsdStage;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Composes the index of one prim: the prim itself, its inherits, variants, references, payloads and specializes
 *  (the strength order LIVRPS: local, inherits, variants, relocates, references and payloads, specializes), and what the
 *  prim takes over from its parent. Variant selections can be authored by weaker opinions than the variant sets, so the
 *  composition repeats until the selections stay the same.
 */
class GUCEF_ASSETPLUGIN_USD_EXPORT_CPP CUsdPrimIndexBuilder
{
    public:

    explicit CUsdPrimIndexBuilder( const CUsdStage& stage );

    /** Builds the index of the prim at 'path'; false when the parent has no index */
    bool Build( const CUsdPath& path, CUsdPrimIndex& out );

    private:

    typedef GUCEF::vector< CUsdPrimNode > TNodeVector;

    CUsdPrimIndexBuilder( const CUsdPrimIndexBuilder& src );                /**< not implemented */
    CUsdPrimIndexBuilder& operator=( const CUsdPrimIndexBuilder& src );     /**< not implemented */

    /** The nodes the prim starts from: the root node, or the nodes of the parent moved down to the prim */
    bool MakeSeeds( const CUsdPath& path, TNodeVector& seeds, bool& isProxy, CUsdPrimIndex& out );

    /** Composes the nodes of the seeds with the arcs they author, with the current variant selections */
    void Compose( const TNodeVector& seeds, TNodeVector& nodes );

    void AddWithArcs( const CUsdPrimNode& node, TNodeVector& nodes, TNodeVector& specializes, CORE::CString::StringVector& chain );

    void AddClassNodes( const CUsdPrimNode& node, const CUsdPath& classPath, CUsdPrimNode::EArc arc, TNodeVector& target, CORE::CString::StringVector& chain );

    void AddVariants( const CUsdPrimNode& node, TNodeVector& nodes, TNodeVector& specializes, CORE::CString::StringVector& chain );

    void AddReferences( const CUsdPrimNode& node, const char* field, CUsdPrimNode::EArc arc, TNodeVector& nodes, TNodeVector& specializes, CORE::CString::StringVector& chain );

    /** The items of a list operation field over the specs of the node, weakest first; the tags are the indexes of the layers that authored the items */
    void ComposeItems( const CUsdPrimNode& node, const char* field, CUsdListOpComposer::TItemVector& items, CUsdListOpComposer::TTagVector& tags ) const;

    /** Collects the variant selections of the nodes, strongest first */
    void CollectSelections( const TNodeVector& nodes, CORE::CString::StringVector& sets, CORE::CString::StringVector& selections ) const;

    bool FindSelection( const CORE::CString& set, CORE::CString& selection ) const;

    const CUsdStage* m_stage;
    CUsdPath m_primPath;
    CORE::CString::StringVector m_selectionSets;
    CORE::CString::StringVector m_selections;
    CORE::CString::StringVector m_warnings;
    const TNodeVector* m_currentNodes;
    TNodeVector* m_currentSpecializes;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace USD */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_USD_CUSDPRIMINDEXBUILDER_H ? */
