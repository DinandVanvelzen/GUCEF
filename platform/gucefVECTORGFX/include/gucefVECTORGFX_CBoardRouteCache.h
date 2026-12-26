/*
 *  gucefVECTORGFX: the ways of the connectors of a board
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

#ifndef GUCEF_VECTORGFX_CBOARDROUTECACHE_H
#define GUCEF_VECTORGFX_CBOARDROUTECACHE_H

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

#ifndef GUCEF_VECTORGFX_CBOARDCONNECTORROUTE_H
#include "gucefVECTORGFX_CBoardConnectorRoute.h"
#define GUCEF_VECTORGFX_CBOARDCONNECTORROUTE_H
#endif /* GUCEF_VECTORGFX_CBOARDCONNECTORROUTE_H ? */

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
class CBoardContext;
class CBoardMeasure;
class CSceneDocument;

/*-------------------------------------------------------------------------*/

typedef GUCEF::map< UInt64, CBoardConnectorRoute > TBoardConnectorRouteMap;

/** Keeps the way of each connector and makes only those again whose ends moved. */
class GUCEF_VECTORGFX_PUBLIC_CPP CBoardRouteCache
{
    public:

    CBoardRouteCache( void );

    ~CBoardRouteCache();

    const CBoardConnectorRoute* GetRoute( const CBoardContext& context, const CBoardMeasure& measure, UInt64 connectorId );

    const CBoardConnectorRoute* FindRoute( UInt64 connectorId ) const;

    /** Of a connector that does not have to be in the document, such as one that is dragged; nothing is kept */
    static bool MakeRoute( const CBoardContext& context, const CBoardMeasure& measure, const CBoardConnector& connector, CBoardConnectorRoute& route );

    /** The connectors of the element */
    void InvalidateElement( const CSceneDocument& document, UInt64 elementId );

    void InvalidateConnector( UInt64 connectorId );

    void Clear( void );

    /** How many ways were made since the start */
    UInt64 GetComputedCount( void ) const;

    private:

    CBoardRouteCache( const CBoardRouteCache& src );              /**< not implemented */
    CBoardRouteCache& operator=( const CBoardRouteCache& src );   /**< not implemented */

    TBoardConnectorRouteMap m_routes;
    UInt64 m_computedCount;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_CBOARDROUTECACHE_H ? */
