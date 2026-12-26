/*
 *  gucefVECTORGFX: a connection that somebody wants to make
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

#ifndef GUCEF_VECTORGFX_CBOARDCONNECTIONREQUEST_H
#define GUCEF_VECTORGFX_CBOARDCONNECTIONREQUEST_H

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

#ifndef GUCEF_VECTORGFX_CBOARDCONNECTOREND_H
#include "gucefVECTORGFX_CBoardConnectorEnd.h"
#define GUCEF_VECTORGFX_CBOARDCONNECTOREND_H
#endif /* GUCEF_VECTORGFX_CBOARDCONNECTOREND_H ? */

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

/** a connection that somebody wants to make */
class GUCEF_VECTORGFX_PUBLIC_CPP CBoardConnectionRequest
{
    public:

    CBoardConnectionRequest( void );

    /** Not owned */
    const CSceneDocument* GetDocument( void ) const { return m_document; }
    void SetDocument( const CSceneDocument* value ) { m_document = value; }

    const CBoardConnectorEnd& GetSource( void ) const { return m_source; }
    void SetSource( const CBoardConnectorEnd& value ) { m_source = value; }

    const CBoardConnectorEnd& GetTarget( void ) const { return m_target; }
    void SetTarget( const CBoardConnectorEnd& value ) { m_target = value; }

    /** The connector that is reconnected, 0 for a new one */
    UInt64 GetReplacedConnectorId( void ) const { return m_replacedConnectorId; }
    void SetReplacedConnectorId( UInt64 value ) { m_replacedConnectorId = value; }

    /** Asked for a connection that a file has */
    bool IsLoading( void ) const { return m_isLoading; }
    void SetIsLoading( bool value ) { m_isLoading = value; }

    private:

    const CSceneDocument* m_document;
    CBoardConnectorEnd m_source;
    CBoardConnectorEnd m_target;
    UInt64 m_replacedConnectorId;
    bool m_isLoading;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_CBOARDCONNECTIONREQUEST_H ? */
