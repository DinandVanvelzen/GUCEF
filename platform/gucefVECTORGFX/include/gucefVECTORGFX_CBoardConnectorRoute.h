/*
 *  gucefVECTORGFX: the way a connector takes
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

#ifndef GUCEF_VECTORGFX_CBOARDCONNECTORROUTE_H
#define GUCEF_VECTORGFX_CBOARDCONNECTORROUTE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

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

/** the way a connector takes */
class GUCEF_VECTORGFX_PUBLIC_CPP CBoardConnectorRoute
{
    public:

    CBoardConnectorRoute( void );

    /** The corners of straight and elbow routes, or the control points of cubic curves */
    const GUCEF::vector< CVector2D >& GetPoints( void ) const { return m_points; }
    GUCEF::vector< CVector2D >& GetPoints( void ) { return m_points; }

    TBoardRouteStyle GetStyle( void ) const { return m_style; }
    void SetStyle( TBoardRouteStyle value ) { m_style = value; }

    const CSceneRect& GetBounds( void ) const { return m_bounds; }
    CSceneRect& GetBounds( void ) { return m_bounds; }
    void SetBounds( const CSceneRect& value ) { m_bounds = value; }

    const CVector2D& GetLabelPosition( void ) const { return m_labelPosition; }
    CVector2D& GetLabelPosition( void ) { return m_labelPosition; }
    void SetLabelPosition( const CVector2D& value ) { m_labelPosition = value; }

    const CVector2D& GetOrderLabelPosition( void ) const { return m_orderLabelPosition; }
    CVector2D& GetOrderLabelPosition( void ) { return m_orderLabelPosition; }
    void SetOrderLabelPosition( const CVector2D& value ) { m_orderLabelPosition = value; }

    private:

    GUCEF::vector< CVector2D > m_points;
    TBoardRouteStyle m_style;
    CSceneRect m_bounds;
    CVector2D m_labelPosition;
    CVector2D m_orderLabelPosition;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_CBOARDCONNECTORROUTE_H ? */
