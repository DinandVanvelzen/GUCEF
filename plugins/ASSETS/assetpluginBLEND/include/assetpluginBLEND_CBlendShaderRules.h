/*
 *  assetpluginBLEND: The rules from shader nodes to the slots of a material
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

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDSHADERRULES_H
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDSHADERRULES_H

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

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDNODEEVALUATOR_H
#include "assetpluginBLEND_CBlendNodeEvaluator.h"
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDNODEEVALUATOR_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDNODEEVALUATOR_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDSHADERRESULT_H
#include "assetpluginBLEND_CBlendShaderResult.h"
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDSHADERRESULT_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDSHADERRESULT_H ? */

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
 *  The rules that turn the shader nodes of a material into the slots of a metallic-roughness material: the sockets of
 *  the Principled BSDF of the two generations (Blender 2.79 to 3.6 and 4.0 and later, which names its inputs after the
 *  layers of the model: Coat, Sheen, Subsurface Weight, Specular IOR Level, Emission Color), and a table of the legacy
 *  shaders (Diffuse, Glossy, Emission, Transparent, Glass, EEVEE Specular, Mix Shader). Shaders that have no counterpart
 *  are recorded in the result as not carried over.
 */
class GUCEF_ASSETPLUGIN_BLEND_EXPORT_CPP CBlendShaderRules
{
    public:

    CBlendShaderRules( const CBlendNodeGraph& graph, const CBlendNodeEvaluator& evaluator );

    /** Reads the shader that feeds a surface input into the result */
    void Read( const CBlendNodeGraph::CSource& surface, CBlendShaderResult& result ) const;

    /** The name of the input of a Principled BSDF that gives the slot, in the sockets of the generation; NULL when it has none */
    static const char* GetSocketName( CBlendShaderResult::ESlot slot, bool isVersion2 );

    /** Whether the Principled BSDF has the inputs of the layered model of Blender 4.0 and later */
    static bool IsPrincipledVersion2( const CBlendStructView& node );

    private:

    CBlendShaderRules( const CBlendShaderRules& src );                /**< not implemented */
    CBlendShaderRules& operator=( const CBlendShaderRules& src );     /**< not implemented */

    void ReadInput( CBlendShaderResult& result, const CBlendStructView& node, const char* inputName, const CBlendNodeGraph::TViewVector& groups, CBlendShaderResult::ESlot slot ) const;
    void ReadNormal( CBlendShaderResult& result, const CBlendStructView& node, const CBlendNodeGraph::TViewVector& groups ) const;
    void ReadPrincipled( const CBlendNodeGraph::CSource& surface, CBlendShaderResult& result ) const;
    void ReadMix( const CBlendNodeGraph::CSource& surface, CBlendShaderResult& result ) const;
    void ReadLegacy( const CBlendNodeGraph::CSource& surface, CBlendShaderResult& result ) const;

    private:

    const CBlendNodeGraph& m_graph;
    const CBlendNodeEvaluator& m_evaluator;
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

#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDSHADERRULES_H ? */
