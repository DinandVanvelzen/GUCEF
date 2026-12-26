/*
 *  gucefVECTORGFX: arranges a graph in layers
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

#ifndef GUCEF_VECTORGFX_CBOARDLAYEREDLAYOUT_H
#define GUCEF_VECTORGFX_CBOARDLAYEREDLAYOUT_H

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

/**
 *  Layers along the direction of the connections. The same input gives the same places. The order of the connections is
 *  taken from their keys and never changed.
 */
class GUCEF_VECTORGFX_PUBLIC_CPP CBoardLayeredLayout
{
    public:

    static bool Arrange( const CBoardContext& context, const CBoardFolding& folding, const CBoardMeasure& measure, const CBoardLayoutRequest& request, TBoardLayoutPositionVector& positions );

    private:

    CBoardLayeredLayout( void );     /**< not implemented: static functions only */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_CBOARDLAYEREDLAYOUT_H ? */
