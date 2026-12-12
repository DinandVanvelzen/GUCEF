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

#ifndef GUCEF_VECTORGFX_CFIELDNODE_H
#define GUCEF_VECTORGFX_CFIELDNODE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_VECTORGFX_MACROS_H
#include "gucefVECTORGFX_macros.h"
#define GUCEF_VECTORGFX_MACROS_H
#endif /* GUCEF_VECTORGFX_MACROS_H ? */

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_VECTORGFX_CFIELDBATCH_H
#include "gucefVECTORGFX_CFieldBatch.h"
#define GUCEF_VECTORGFX_CFIELDBATCH_H
#endif /* GUCEF_VECTORGFX_CFIELDBATCH_H ? */

#ifndef GUCEF_VECTORGFX_CFIELDREADCONTEXT_H
#include "gucefVECTORGFX_CFieldReadContext.h"
#define GUCEF_VECTORGFX_CFIELDREADCONTEXT_H
#endif /* GUCEF_VECTORGFX_CFIELDREADCONTEXT_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VECTORGFX {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A node of a field graph. A node gives a number per point (a scalar) or a point per point (a coordinate node: warps and swirls move
 *  the points that other nodes sample at). Nodes are made by kind through CFieldGraph::RegisterNodeKind, so a library or a plugin can
 *  add kinds.
 */
class GUCEF_VECTORGFX_PUBLIC_CPP CFieldNode
{
    public:

    CFieldNode( void );
    virtual ~CFieldNode();

    /** Reads the settings of the node; false (and a logged error) when they are not valid */
    virtual bool Read( const CORE::CDataNode& node, const CFieldReadContext& context ) = 0;

    /** True when the node gives points (3 numbers per point) instead of one number per point */
    virtual bool GivesPoints( void ) const;

    /**
     *  Evaluates the node for the points of the batch. 'inputs' holds the values of the nodes of GetInputs(), in that order: for each a
     *  pointer to 'count' numbers, or to 3 * 'count' numbers for a coordinate node and for the sample points themselves (an empty input
     *  name). 'output' takes 'count' numbers, or 3 * 'count' for a coordinate node.
     */
    virtual void Evaluate( const CFieldBatch& batch, const Float64* const* inputs, Float64* output ) const = 0;

    /** The names of the nodes this node reads; an empty name stands for the sample points */
    const GUCEF::vector< CORE::CString >& GetInputs( void ) const;

    /** The names of the inputs that are coordinate inputs (3 numbers per point) */
    bool IsPointInput( UInt32 index ) const;

    protected:

    /** Adds an input; 'points' when the input is a coordinate input (the sample points when 'name' is empty or "p") */
    void AddInput( const CORE::CString& name, bool points );

    private:

    CFieldNode( const CFieldNode& src );
    CFieldNode& operator=( const CFieldNode& src );

    GUCEF::vector< CORE::CString > m_inputs;
    GUCEF::vector< bool > m_pointInputs;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_CFIELDNODE_H ? */
