/*
 *  gucefVECTORGFX: arranges a tree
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

#ifndef GUCEF_VECTORGFX_CBOARDTREELAYOUT_H
#define GUCEF_VECTORGFX_CBOARDTREELAYOUT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_VECTORGFX_MACROS_H
#include "gucefVECTORGFX_macros.h"
#define GUCEF_VECTORGFX_MACROS_H
#endif /* GUCEF_VECTORGFX_MACROS_H ? */

#ifndef GUCEF_VECTORGFX_ETYPES_H
#include "gucefVECTORGFX_ETypes.h"
#define GUCEF_VECTORGFX_ETYPES_H
#endif /* GUCEF_VECTORGFX_ETYPES_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDLAYOUTPOSITION_H
#include "gucefVECTORGFX_CBoardLayoutPosition.h"
#define GUCEF_VECTORGFX_CBOARDLAYOUTPOSITION_H
#endif /* GUCEF_VECTORGFX_CBOARDLAYOUTPOSITION_H ? */

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

#ifndef GUCEF_VECTORGFX_CSCENERECT_H
#include "gucefVECTORGFX_CSceneRect.h"
#define GUCEF_VECTORGFX_CSCENERECT_H
#endif /* GUCEF_VECTORGFX_CSCENERECT_H ? */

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
class CBoardFolding;
class CBoardLayoutRequest;
class CBoardMeasure;

/*-------------------------------------------------------------------------*/

/** Children under or beside their parent in the order of their connections; several roots stand side by side. The same input gives the same places. */
class GUCEF_VECTORGFX_PUBLIC_CPP CBoardTreeLayout
{
    public:

    /**
     *  The nodes that a layout places, by index: ids, rectangles of today, and the targets of each in the order of its
     *  connections. False when there are none
     */
    static bool GetGraph( const CBoardContext& context, const CBoardFolding& folding, const CBoardMeasure& measure, const CBoardLayoutRequest& request,
                          GUCEF::vector< UInt64 >& ids, TSceneRectVector& rects, GUCEF::vector< GUCEF::vector< UInt32 > >& targets );

    static bool Arrange( const CBoardContext& context, const CBoardFolding& folding, const CBoardMeasure& measure, const CBoardLayoutRequest& request, TBoardLayoutPositionVector& positions );

    private:

    CBoardTreeLayout( void );     /**< not implemented: static functions only */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_CBOARDTREELAYOUT_H ? */
