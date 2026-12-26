/*
 *  gucefVECTORGFX: the graph of a board as data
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

#ifndef GUCEF_VECTORGFX_CBOARDGRAPHEXPORTER_H
#define GUCEF_VECTORGFX_CBOARDGRAPHEXPORTER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_VECTORGFX_MACROS_H
#include "gucefVECTORGFX_macros.h"
#define GUCEF_VECTORGFX_MACROS_H
#endif /* GUCEF_VECTORGFX_MACROS_H ? */

#ifndef GUCEF_VECTORGFX_ETYPES_H
#include "gucefVECTORGFX_ETypes.h"
#define GUCEF_VECTORGFX_ETYPES_H
#endif /* GUCEF_VECTORGFX_ETYPES_H ? */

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

class CBoardContext;

/*-------------------------------------------------------------------------*/

/** Nodes, attachments and connections without anything of the drawing, in the order of the ids; connections of ordered ports have their number. */
class GUCEF_VECTORGFX_PUBLIC_CPP CBoardGraphExporter
{
    public:

    static bool Export( const CBoardContext& context, bool withPositions, CORE::CDataNode& graph );

    /**
     *  The graph as lines of text, for a reader of the screen and for scripts: each node below the one it is connected from, in the order of
     *  the connections, with two spaces per level, its attachments first. A node that several lead to is written once in full and then
     *  named with "see above". 'ids' has the element of each line
     */
    static void GetOutline( const CBoardContext& context, CORE::CString::StringVector& lines, GUCEF::vector< UInt64 >& ids );

    private:

    CBoardGraphExporter( void );     /**< not implemented: static functions only */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_CBOARDGRAPHEXPORTER_H ? */
