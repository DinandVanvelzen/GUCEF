/*
 *  gucefVECTORGFX: GUCEF module providing vector graphics: shapes, paints, rasterizing and drawings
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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_VECTORGFX_CFIELDCELLSNODE_H
#include "gucefVECTORGFX_CFieldCellsNode.h"
#define GUCEF_VECTORGFX_CFIELDCELLSNODE_H
#endif /* GUCEF_VECTORGFX_CFIELDCELLSNODE_H ? */

#ifndef GUCEF_VECTORGFX_CFIELDCOMBINENODE_H
#include "gucefVECTORGFX_CFieldCombineNode.h"
#define GUCEF_VECTORGFX_CFIELDCOMBINENODE_H
#endif /* GUCEF_VECTORGFX_CFIELDCOMBINENODE_H ? */

#ifndef GUCEF_VECTORGFX_CFIELDCONSTANTNODE_H
#include "gucefVECTORGFX_CFieldConstantNode.h"
#define GUCEF_VECTORGFX_CFIELDCONSTANTNODE_H
#endif /* GUCEF_VECTORGFX_CFIELDCONSTANTNODE_H ? */

#ifndef GUCEF_VECTORGFX_CFIELDCOORDNODE_H
#include "gucefVECTORGFX_CFieldCoordNode.h"
#define GUCEF_VECTORGFX_CFIELDCOORDNODE_H
#endif /* GUCEF_VECTORGFX_CFIELDCOORDNODE_H ? */

#ifndef GUCEF_VECTORGFX_CFIELDCRATERSNODE_H
#include "gucefVECTORGFX_CFieldCratersNode.h"
#define GUCEF_VECTORGFX_CFIELDCRATERSNODE_H
#endif /* GUCEF_VECTORGFX_CFIELDCRATERSNODE_H ? */

#ifndef GUCEF_VECTORGFX_CFIELDFUNCTIONNODE_H
#include "gucefVECTORGFX_CFieldFunctionNode.h"
#define GUCEF_VECTORGFX_CFIELDFUNCTIONNODE_H
#endif /* GUCEF_VECTORGFX_CFIELDFUNCTIONNODE_H ? */

#ifndef GUCEF_VECTORGFX_CFIELDMIXNODE_H
#include "gucefVECTORGFX_CFieldMixNode.h"
#define GUCEF_VECTORGFX_CFIELDMIXNODE_H
#endif /* GUCEF_VECTORGFX_CFIELDMIXNODE_H ? */

#ifndef GUCEF_VECTORGFX_CFIELDNOISENODE_H
#include "gucefVECTORGFX_CFieldNoiseNode.h"
#define GUCEF_VECTORGFX_CFIELDNOISENODE_H
#endif /* GUCEF_VECTORGFX_CFIELDNOISENODE_H ? */

#ifndef GUCEF_VECTORGFX_CFIELDSPOTNODE_H
#include "gucefVECTORGFX_CFieldSpotNode.h"
#define GUCEF_VECTORGFX_CFIELDSPOTNODE_H
#endif /* GUCEF_VECTORGFX_CFIELDSPOTNODE_H ? */

#ifndef GUCEF_VECTORGFX_CFIELDSWIRLNODE_H
#include "gucefVECTORGFX_CFieldSwirlNode.h"
#define GUCEF_VECTORGFX_CFIELDSWIRLNODE_H
#endif /* GUCEF_VECTORGFX_CFIELDSWIRLNODE_H ? */

#ifndef GUCEF_VECTORGFX_CFIELDWARPNODE_H
#include "gucefVECTORGFX_CFieldWarpNode.h"
#define GUCEF_VECTORGFX_CFIELDWARPNODE_H
#endif /* GUCEF_VECTORGFX_CFIELDWARPNODE_H ? */

#include "gucefVECTORGFX_CFieldNodeKindRegistry.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VECTORGFX {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

CFieldNode*
CreateFieldNoiseNode( void )
{GUCEF_TRACE;

    return GUCEF_NEW CFieldNoiseNode();
}

/*-------------------------------------------------------------------------*/

CFieldNode*
CreateFieldWarpNode( void )
{GUCEF_TRACE;

    return GUCEF_NEW CFieldWarpNode();
}

/*-------------------------------------------------------------------------*/

CFieldNode*
CreateFieldSwirlNode( void )
{GUCEF_TRACE;

    return GUCEF_NEW CFieldSwirlNode();
}

/*-------------------------------------------------------------------------*/

CFieldNode*
CreateFieldCellsNode( void )
{GUCEF_TRACE;

    return GUCEF_NEW CFieldCellsNode();
}

/*-------------------------------------------------------------------------*/

CFieldNode*
CreateFieldCratersNode( void )
{GUCEF_TRACE;

    return GUCEF_NEW CFieldCratersNode();
}

/*-------------------------------------------------------------------------*/

CFieldNode*
CreateFieldSpotNode( void )
{GUCEF_TRACE;

    return GUCEF_NEW CFieldSpotNode();
}

/*-------------------------------------------------------------------------*/

CFieldNode*
CreateFieldCoordNode( void )
{GUCEF_TRACE;

    return GUCEF_NEW CFieldCoordNode();
}

/*-------------------------------------------------------------------------*/

CFieldNode*
CreateFieldConstantNode( void )
{GUCEF_TRACE;

    return GUCEF_NEW CFieldConstantNode();
}

/*-------------------------------------------------------------------------*/

CFieldNode*
CreateFieldCombineAddNode( void )
{GUCEF_TRACE;

    return GUCEF_NEW CFieldCombineNode( CFieldCombineNode::OPERATION_ADD );
}

/*-------------------------------------------------------------------------*/

CFieldNode*
CreateFieldCombineMulNode( void )
{GUCEF_TRACE;

    return GUCEF_NEW CFieldCombineNode( CFieldCombineNode::OPERATION_MUL );
}

/*-------------------------------------------------------------------------*/

CFieldNode*
CreateFieldCombineMaxNode( void )
{GUCEF_TRACE;

    return GUCEF_NEW CFieldCombineNode( CFieldCombineNode::OPERATION_MAX );
}

/*-------------------------------------------------------------------------*/

CFieldNode*
CreateFieldCombineMinNode( void )
{GUCEF_TRACE;

    return GUCEF_NEW CFieldCombineNode( CFieldCombineNode::OPERATION_MIN );
}

/*-------------------------------------------------------------------------*/

CFieldNode*
CreateFieldMixNode( void )
{GUCEF_TRACE;

    return GUCEF_NEW CFieldMixNode();
}

/*-------------------------------------------------------------------------*/

CFieldNode*
CreateFieldFunctionClampNode( void )
{GUCEF_TRACE;

    return GUCEF_NEW CFieldFunctionNode( CFieldFunctionNode::FUNCTION_CLAMP );
}

/*-------------------------------------------------------------------------*/

CFieldNode*
CreateFieldFunctionAbsNode( void )
{GUCEF_TRACE;

    return GUCEF_NEW CFieldFunctionNode( CFieldFunctionNode::FUNCTION_ABS );
}

/*-------------------------------------------------------------------------*/

CFieldNode*
CreateFieldFunctionPowNode( void )
{GUCEF_TRACE;

    return GUCEF_NEW CFieldFunctionNode( CFieldFunctionNode::FUNCTION_POW );
}

/*-------------------------------------------------------------------------*/

CFieldNode*
CreateFieldFunctionSmoothstepNode( void )
{GUCEF_TRACE;

    return GUCEF_NEW CFieldFunctionNode( CFieldFunctionNode::FUNCTION_SMOOTHSTEP );
}

/*-------------------------------------------------------------------------*/

CFieldNode*
CreateFieldFunctionRemapNode( void )
{GUCEF_TRACE;

    return GUCEF_NEW CFieldFunctionNode( CFieldFunctionNode::FUNCTION_REMAP );
}

/*-------------------------------------------------------------------------*/

CFieldNode*
CreateFieldFunctionCurveNode( void )
{GUCEF_TRACE;

    return GUCEF_NEW CFieldFunctionNode( CFieldFunctionNode::FUNCTION_CURVE );
}

/*-------------------------------------------------------------------------*/

CFieldNode*
CreateFieldFunctionTerraceNode( void )
{GUCEF_TRACE;

    return GUCEF_NEW CFieldFunctionNode( CFieldFunctionNode::FUNCTION_TERRACE );
}

}

/*-------------------------------------------------------------------------*/

CFieldNodeKindRegistry::CFieldNodeKindRegistry( void )
    : m_lock()
    , m_kinds()
{GUCEF_TRACE;

    m_kinds[ "noise" ] = &CreateFieldNoiseNode;
    m_kinds[ "warp" ] = &CreateFieldWarpNode;
    m_kinds[ "swirl" ] = &CreateFieldSwirlNode;
    m_kinds[ "cells" ] = &CreateFieldCellsNode;
    m_kinds[ "craters" ] = &CreateFieldCratersNode;
    m_kinds[ "spot" ] = &CreateFieldSpotNode;
    m_kinds[ "coord" ] = &CreateFieldCoordNode;
    m_kinds[ "constant" ] = &CreateFieldConstantNode;
    m_kinds[ "add" ] = &CreateFieldCombineAddNode;
    m_kinds[ "mul" ] = &CreateFieldCombineMulNode;
    m_kinds[ "max" ] = &CreateFieldCombineMaxNode;
    m_kinds[ "min" ] = &CreateFieldCombineMinNode;
    m_kinds[ "mix" ] = &CreateFieldMixNode;
    m_kinds[ "clamp" ] = &CreateFieldFunctionClampNode;
    m_kinds[ "abs" ] = &CreateFieldFunctionAbsNode;
    m_kinds[ "pow" ] = &CreateFieldFunctionPowNode;
    m_kinds[ "smoothstep" ] = &CreateFieldFunctionSmoothstepNode;
    m_kinds[ "remap" ] = &CreateFieldFunctionRemapNode;
    m_kinds[ "curve" ] = &CreateFieldFunctionCurveNode;
    m_kinds[ "terrace" ] = &CreateFieldFunctionTerraceNode;
}

/*-------------------------------------------------------------------------*/

bool
CFieldNodeKindRegistry::Register( const CORE::CString& kind, TNodeCreator creator )
{GUCEF_TRACE;

    MT::CScopeMutex scope( m_lock );
    if ( GUCEF_NULL == creator || m_kinds.find( kind ) != m_kinds.end() )
        return false;
    m_kinds[ kind ] = creator;
    return true;
}

/*-------------------------------------------------------------------------*/

CFieldNode*
CFieldNodeKindRegistry::Create( const CORE::CString& kind ) const
{GUCEF_TRACE;

    TNodeCreator creator = GUCEF_NULL;
    {
        MT::CScopeMutex scope( m_lock );
        TKindMap::const_iterator k = m_kinds.find( kind );
        if ( k != m_kinds.end() )
            creator = (*k).second;
    }
    return GUCEF_NULL != creator ? creator() : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CFieldNodeKindRegistry::GetKinds( TStringVector& kinds ) const
{GUCEF_TRACE;

    MT::CScopeMutex scope( m_lock );
    kinds.clear();
    for ( TKindMap::const_iterator i = m_kinds.begin(); i != m_kinds.end(); ++i )
        kinds.push_back( (*i).first );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
