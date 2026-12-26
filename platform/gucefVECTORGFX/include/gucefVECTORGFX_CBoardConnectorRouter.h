/*
 *  gucefVECTORGFX: finds the way of a connector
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

#ifndef GUCEF_VECTORGFX_CBOARDCONNECTORROUTER_H
#define GUCEF_VECTORGFX_CBOARDCONNECTORROUTER_H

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

#ifndef GUCEF_VECTORGFX_ESCENETYPES_H
#include "gucefVECTORGFX_ESceneTypes.h"
#define GUCEF_VECTORGFX_ESCENETYPES_H
#endif /* GUCEF_VECTORGFX_ESCENETYPES_H ? */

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

class CBoardConnector;
class CBoardConnectorRoute;
class CShapePath;

/*-------------------------------------------------------------------------*/

/** finds the way of a connector */
class GUCEF_VECTORGFX_PUBLIC_CPP CBoardConnectorRouter
{
    public:

    static bool Route( const CBoardConnector& connector, const CVector2D& start, EBoardSide startSide, const CVector2D& end, EBoardSide endSide, Float64 margin, CBoardConnectorRoute& route );

    /** The points of straight lines along the route; a curve becomes a number of them */
    static void Flatten( const CBoardConnectorRoute& route, GUCEF::vector< CVector2D >& points );

    /** A point on the route, a distance away from its start or its end, but not behind its middle */
    static CVector2D GetPointNearEnd( const CBoardConnectorRoute& route, Float64 distance, bool fromStart );

    /** From a point to the route */
    static Float64 GetDistance( const CBoardConnectorRoute& route, const CVector2D& point );

    static bool MakePath( const CBoardConnectorRoute& route, CShapePath& path );

    private:

    CBoardConnectorRouter( void );     /**< not implemented: static functions only */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_CBOARDCONNECTORROUTER_H ? */
