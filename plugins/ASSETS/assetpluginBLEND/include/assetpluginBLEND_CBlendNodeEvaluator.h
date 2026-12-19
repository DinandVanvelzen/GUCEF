/*
 *  assetpluginBLEND: The evaluation of the sockets of a node tree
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

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDNODEEVALUATOR_H
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDNODEEVALUATOR_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                    //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDSTRUCTVIEW_H
#include "assetpluginBLEND_CBlendStructView.h"
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDSTRUCTVIEW_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDSTRUCTVIEW_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDNODEGRAPH_H
#include "assetpluginBLEND_CBlendNodeGraph.h"
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDNODEGRAPH_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDNODEGRAPH_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDNODEVALUE_H
#include "assetpluginBLEND_CBlendNodeValue.h"
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDNODEVALUE_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDNODEVALUE_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_MACROS_H
#include "assetpluginBLEND_macros.h"
#define GUCEF_ASSETPLUGIN_BLEND_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                   //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace BLEND {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Reads what a socket of a node tree stands for: follows the links to the nodes that make values and folds what can be
 *  carried over into a CBlendNodeValue. Carried over are constants (also of Value and RGB nodes), the texels of Image
 *  Texture nodes (colour, alpha or one channel, through Separate Color nodes), Math nodes (add, subtract, multiply and
 *  divide with a constant), Invert, and Mix nodes with a constant factor (a mix of constants, the choice of one input, a
 *  multiplication with a constant colour). Everything else is a value that names its node as not carried over.
 */
class GUCEF_ASSETPLUGIN_BLEND_EXPORT_CPP CBlendNodeEvaluator
{
    public:

    CBlendNodeEvaluator( const CBlendNodeGraph& graph );

    /** The value of an input of a node, in the context of the group nodes the node is in */
    CBlendNodeValue Evaluate( const CBlendStructView& node, const CORE::CString& inputName, const CBlendNodeGraph::TViewVector& groups ) const;

    /** The value of a source that the graph traced */
    CBlendNodeValue EvaluateSource( const CBlendNodeGraph::CSource& source ) const;

    private:

    CBlendNodeEvaluator( const CBlendNodeEvaluator& src );                /**< not implemented */
    CBlendNodeEvaluator& operator=( const CBlendNodeEvaluator& src );     /**< not implemented */

    CBlendNodeValue EvaluateImage( const CBlendNodeGraph::CSource& source ) const;
    CBlendNodeValue EvaluateSeparate( const CBlendNodeGraph::CSource& source ) const;
    CBlendNodeValue EvaluateCombine( const CBlendNodeGraph::CSource& source ) const;
    CBlendNodeValue EvaluateMath( const CBlendNodeGraph::CSource& source ) const;
    CBlendNodeValue EvaluateInvert( const CBlendNodeGraph::CSource& source ) const;
    CBlendNodeValue EvaluateMix( const CBlendNodeGraph::CSource& source ) const;
    void ReadCoordinates( const CBlendNodeGraph::CSource& source, CBlendNodeValue& value ) const;

    private:

    const CBlendNodeGraph& m_graph;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                   //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace BLEND */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDNODEEVALUATOR_H ? */
