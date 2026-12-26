/*
 *  gucefVECTORGFX: walks the connections of a board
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

#ifndef GUCEF_VECTORGFX_CBOARDGRAPHQUERY_H
#define GUCEF_VECTORGFX_CBOARDGRAPHQUERY_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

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

#ifndef GUCEF_VECTORGFX_CBOARDCONNECTOR_H
#include "gucefVECTORGFX_CBoardConnector.h"
#define GUCEF_VECTORGFX_CBOARDCONNECTOR_H
#endif /* GUCEF_VECTORGFX_CBOARDCONNECTOR_H ? */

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

class CSceneDocument;

/*-------------------------------------------------------------------------*/

/** Walks the graph that the connections of a document make. Results are in the order of the connections, then of the ids. */
class GUCEF_VECTORGFX_PUBLIC_CPP CBoardGraphQuery
{
    public:

    explicit CBoardGraphQuery( const CSceneDocument& document );

    ~CBoardGraphQuery();

    /** Of a port, or of all with an empty id */
    void GetConnections( UInt64 elementId, EBoardDirection direction, const CORE::CString& portId, TBoardConnectorVector& connections ) const;

    void GetTargets( UInt64 elementId, GUCEF::vector< UInt64 >& ids ) const;

    void GetSources( UInt64 elementId, GUCEF::vector< UInt64 >& ids ) const;

    /** Nodes without a connection to an input */
    void GetRoots( GUCEF::vector< UInt64 >& ids ) const;

    /** Everything below it, without itself */
    void GetReachable( UInt64 elementId, GUCEF::set< UInt64 >& ids ) const;

    /** Everything below that cannot be reached from outside of the set and what is below it */
    void GetExclusivelyBelow( const GUCEF::set< UInt64 >& elementIds, GUCEF::set< UInt64 >& ids ) const;

    void GetPathToRoots( UInt64 elementId, GUCEF::set< UInt64 >& elementIds, GUCEF::set< UInt64 >& connectorIds ) const;

    /** Whether the target leads to the source already, without the connector that is to be replaced */
    bool WouldMakeCycle( UInt64 sourceId, UInt64 targetId, UInt64 ignoredConnectorId = 0 ) const;

    /** The node of an end: an attachment has a zone, and its parent is the node */
    UInt64 GetNodeId( UInt64 elementId ) const;

    private:

    CBoardGraphQuery( const CBoardGraphQuery& src );              /**< not implemented */
    CBoardGraphQuery& operator=( const CBoardGraphQuery& src );   /**< not implemented */

    const CSceneDocument* m_document;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_CBOARDGRAPHQUERY_H ? */
